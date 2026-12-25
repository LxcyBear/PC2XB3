"""Failure logs: one text file about every map of a conversion, saved in the crashes folder when the user asks for it.

Nothing is sent anywhere. Private details (the Windows user name, folder paths, email addresses) are left out, so a log
can be shared.
"""
import os, platform, re, time
from pathlib import Path

# PC2XB3's own folder, also in the packaged app, where this file sits inside the bundle's library folder.
from pc2xb3 import ROOT, VERSION
FOLDER = ROOT/'crashes'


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
    text = re.sub(r'\b(?:gh[a-z]_|github_pat_)\w+', '<token>', text)
    for name in git_names(): text = re.sub(r'(?i)(?<!\w)' + re.escape(name) + r'(?!\w)', '<user>', text)
    # Any other absolute path keeps only its last two parts: enough to tell which file, nothing about the PC.
    text = re.sub(r'(?i)\b[a-z]:[\\/](?:[^\\/:*?"<>|\r\n]+[\\/])*([^\\/:*?"<>|\r\n]+[\\/][^\\/:*?"<>|\r\n\'",]+)', r'<path>/\1', text)
    return text


def git_names():
    """The names in the user's git settings. They are often a GitHub name."""
    try: settings = (Path.home()/'.gitconfig').read_text('utf8', 'replace')
    except OSError: return []
    return [n.strip().strip('"') for n in re.findall(r'^\s*(?:name|user|login)\s*=\s*(.+)$', settings, re.M | re.I) if len(n.strip()) > 2]


def last_error(since=0):
    """The whole error of the last failed tool, unless it is from before the given time and so of another map."""
    f = ROOT/'.cache'/'last-error.txt'
    try: return f.read_text('utf8', 'replace') if f.stat().st_mtime >= since else ''
    except OSError: return ''


def section(what, result, reasons=(), console=(), error=''):
    """Everything about one map, or about the program itself."""
    lines = [f'==== {what}: {result} ====', '']
    if reasons: lines += ['WHY', *[f'- {r}' for r in reasons], '']
    if console: lines += ['CONSOLE', *[l.rstrip() for l in console if l.strip()], '']
    if error.strip(): lines += ['WHOLE ERROR', *error.strip().splitlines(), '']
    return '\n'.join(lines)


def build(sections):
    """The text of a log. sections: (what, result, details) for every map."""
    return redact('\n'.join([
        f'PC2XB3 {VERSION}', f'{platform.system()} {platform.release()} ({platform.version()})', f'Python {platform.python_version()}', time.strftime('%Y-%m-%d %H:%M'), '',
        'RESULTS', *[f'- {what}: {result}' for what, result, _ in sections], '', *[section(what, result, **details) for what, result, details in sections]]))


def save(text):
    """Write a log under a name of its own and return its path."""
    FOLDER.mkdir(exist_ok=True); stem = time.strftime('failure-%Y%m%d-%H%M%S'); path = FOLDER/f'{stem}.txt'; n = 1
    while path.exists(): n += 1; path = FOLDER/f'{stem}-{n}.txt'
    path.write_text(text, 'utf8'); return path
