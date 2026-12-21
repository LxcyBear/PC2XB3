"""Crash reports: what PC2XB3 sends to GitHub when a conversion fails or the program errors, only when the user agrees.

Nothing is sent without the user seeing the report first. Private details (the Windows user name, folder paths, email
addresses) are removed. With the GitHub CLI signed in, the issue is posted directly; otherwise GitHub's new issue page
opens filled in, and the user submits it.
"""
from __future__ import annotations

import hashlib, json, os, platform, re, shutil, subprocess, sys, urllib.parse, webbrowser
from pathlib import Path

# PC2XB3's own folder, also in the packaged app, where this file sits inside the bundle's library folder.
from pc2xb3 import ROOT
REPO = 'LxcyBear/PC2XB3'
SEEN = ROOT/'.cache'/'reported.json'
URL_LIMIT = 7000            # GitHub refuses longer new-issue links


def redact(text):
    """Remove what identifies the user or their PC."""
    home = os.path.expanduser('~')
    user = os.environ.get('USERNAME') or os.environ.get('USER') or Path(home).name
    for p in sorted({home, home.replace('\\', '/'), str(ROOT), str(ROOT).replace('\\', '/')}, key=len, reverse=True):
        if p and len(p) > 3:
            text = re.sub(re.escape(p), '<PC2XB3>' if p.replace('\\', '/') == str(ROOT).replace('\\', '/') else '<home>', text, flags=re.I)
    if user and len(user) > 2:
        text = re.sub(r'(?i)(?<![\w])' + re.escape(user) + r'(?![\w])', '<user>', text)
    text = re.sub(r'[\w.+-]+@[\w-]+\.[\w.-]+', '<email>', text)
    # Any other absolute path keeps only its last two parts: enough to tell which file, nothing about the PC.
    text = re.sub(r'(?i)\b[a-z]:[\\/](?:[^\\/:*?"<>|\r\n]+[\\/])*([^\\/:*?"<>|\r\n]+[\\/][^\\/:*?"<>|\r\n\'",]+)', r'<path>/\1', text)
    return text


def signature(text):
    """The same crash in the same version is only offered once."""
    lines = [l for l in text.splitlines() if re.match(r'\s*\w*(Error|Exception)\b.*:', l) and not l.lstrip().startswith(('System.', 'Unhandled'))]
    key = (lines[-1] if lines else text[-300:]).strip()
    key = re.sub(r'0x[0-9a-f]+|\d+', '#', key)
    from pc2xb3 import VERSION
    return hashlib.sha1(f'{VERSION}|{key}'.encode()).hexdigest()[:16]


SETTINGS = ROOT/'.cache'/'crash-reports.json'


def asking():
    try: return json.loads(SETTINGS.read_text('utf8')).get('ask', True)
    except (OSError, ValueError): return True


def stop_asking():
    SETTINGS.parent.mkdir(exist_ok=True); SETTINGS.write_text(json.dumps({'ask': False}), 'utf8')


def seen(sig):
    try: return sig in json.loads(SEEN.read_text('utf8'))
    except (OSError, ValueError): return False


def remember(sig):
    try: known = json.loads(SEEN.read_text('utf8'))
    except (OSError, ValueError): known = []
    SEEN.parent.mkdir(exist_ok=True); SEEN.write_text(json.dumps((known + [sig])[-200:]), 'utf8')


def build(kind, what, console=(), error=None):
    """Title and body of the issue. kind: 'conversion' or 'program'. what: the map name or a short description."""
    from pc2xb3 import VERSION
    if error is None:
        try: error = (ROOT/'.cache'/'last-error.txt').read_text('utf8', 'replace')
        except OSError: error = ''
    error_lines = error.strip().splitlines()[-120:]
    console_lines = [l.rstrip() for l in console if l.strip()][-60:]
    # The real error, not the helper programs' shutdown noise after it (System.IO..., Unhandled exception).
    real = lambda l: re.match(r'\s*\w*(Error|Exception)\b.*:', l) and not l.lstrip().startswith(('System.', 'Unhandled'))
    last = next((l.strip() for l in reversed(error_lines or console_lines) if real(l)), '')
    title = f'[{kind}] {what}: {last}' if last else f'[{kind}] {what} failed'
    body = '\n'.join([
        f'**PC2XB3** {VERSION}  ',
        f'**Windows** {platform.release()} ({platform.version()})  ',
        f'**Python** {platform.python_version()}  ',
        f'**{"Map" if kind == "conversion" else "Where"}** {what}',
        '',
        '### Console',
        '```', *console_lines, '```',
        '',
        '### Error',
        '```', *error_lines, '```',
        '',
        '_Sent from PC2XB3\'s crash reporter. Private details were removed before sending._',
    ])
    return redact(title)[:180], redact(body)


def gh():
    """The GitHub CLI, if it is installed and signed in."""
    exe = shutil.which('gh')
    if not exe: return None
    flags = 0x08000000 if os.name == 'nt' else 0
    try:
        ok = subprocess.run([exe, 'auth', 'status'], capture_output=True, timeout=20, creationflags=flags).returncode == 0
    except (OSError, subprocess.TimeoutExpired): return None
    return exe if ok else None


def send(title, body, clip=None):
    """Post the issue. Returns (how, detail): ('posted', url), ('browser', note) or ('failed', reason)."""
    exe = gh()
    if exe:
        try:
            r = subprocess.run([exe, 'issue', 'create', '-R', REPO, '--title', title, '--body-file', '-'], input=body,
                               capture_output=True, text=True, encoding='utf8', timeout=60,
                               creationflags=0x08000000 if os.name == 'nt' else 0)
            if r.returncode == 0: return 'posted', r.stdout.strip().splitlines()[-1]
        except (OSError, subprocess.TimeoutExpired): pass
    link = lambda b: f'https://github.com/{REPO}/issues/new?' + urllib.parse.urlencode({'title': title, 'body': b})
    note = ''
    if len(link(body)) > URL_LIMIT:
        # Too long for a link: the full report goes on the clipboard, the link carries the start of it.
        (clip or copy)(body); note = 'The full report is on your clipboard: paste it into the issue in place of the shortened one.'
        short = body
        while len(link(short + '\n\n(shortened: paste the full report from the clipboard)')) > URL_LIMIT: short = short[:int(len(short)*0.9)]
        body = short + '\n\n(shortened: paste the full report from the clipboard)'
    try: webbrowser.open(link(body))
    except Exception as e: return 'failed', str(e)
    return 'browser', note or 'Check the issue in your browser, then press Submit new issue.'


def copy(text):
    try:
        import tkinter
        t = tkinter.Tk(); t.withdraw(); t.clipboard_clear(); t.clipboard_append(text); t.update(); t.destroy()
    except Exception:
        if os.name == 'nt': subprocess.run('clip', input=text.encode('utf-16le'), shell=True)
