"""Updates PC2XB3 from its GitHub releases.

The package for this platform is downloaded, checked against the SHA-256 that GitHub publishes for it and unpacked
into .update. A small script then waits for PC2XB3 to close, copies the new files over the old ones and starts it
again. Settings, the cache and finished maps are left as they are.
"""
import hashlib, json, os, re, shutil, subprocess, sys, tarfile, urllib.request, zipfile
from pathlib import Path

REPO = 'LxcyBear/PC2XB3'
KEEP = ('.cache', '.update', 'output', 'crashes', 'pc2xb3.json', 'pc2xb3-bo1.json')      # never replaced


def order(version):
    """A sortable form of 1.2.3, 1.2.3-beta.4 and v1.2.3. A release sorts after its betas."""
    m = re.fullmatch(r'v?(\d+)\.(\d+)\.(\d+)(?:-([a-z]+)\.?(\d+))?', version.strip())
    if not m: return None
    major, minor, patch, stage, n = m.groups()
    return int(major), int(minor), int(patch), (0, stage, int(n)) if stage else (1, '', 0)


def package_name(version):
    return f'PC2XB3-{version}-windows.zip' if os.name == 'nt' else f'PC2XB3-{version}-linux.tar.gz'


def get(url, timeout=10):
    from pc2xb3 import VERSION
    request = urllib.request.Request(url, headers={'User-Agent': f'PC2XB3/{VERSION}', 'Accept': 'application/vnd.github+json'})
    return urllib.request.urlopen(request, timeout=timeout)


def newest(current):
    """(version, download url, sha256) of the newest release with a package for this platform, if newer than current."""
    with get(f'https://api.github.com/repos/{REPO}/releases?per_page=20') as r: releases = json.load(r)
    best = None
    for release in releases:
        version = release['tag_name'].lstrip('v')
        if release['draft'] or order(version) is None: continue
        asset = next((a for a in release['assets'] if a['name'] == package_name(version)), None)
        digest = (asset or {}).get('digest') or ''
        if asset and digest.startswith('sha256:') and (best is None or order(version) > order(best[0])):
            best = version, asset['browser_download_url'], digest[7:]
    return best if best and order(best[0]) > order(current) else None


def download(url, sha256, root, progress=lambda done, total: None):
    """Download and unpack a package into root/.update/new. Returns the unpacked PC2XB3 folder."""
    work = root/'.update'
    if work.exists(): shutil.rmtree(work)
    work.mkdir(); archive = work/url.rsplit('/', 1)[1]; digest = hashlib.sha256()
    with get(url, timeout=60) as r, archive.open('wb') as out:
        total = int(r.headers.get('Content-Length') or 0); done = 0
        while chunk := r.read(1 << 20):
            out.write(chunk); digest.update(chunk); done += len(chunk); progress(done, total)
    if digest.hexdigest() != sha256.lower():
        shutil.rmtree(work); raise ValueError('the download is damaged: its SHA-256 does not match the release')
    new = work/'new'
    if archive.suffix == '.zip':
        with zipfile.ZipFile(archive) as z: safe(new, z.namelist()); z.extractall(new)
    else:
        with tarfile.open(archive) as t: safe(new, t.getnames()); t.extractall(new, filter='tar')
    archive.unlink()
    app = new/'PC2XB3'
    if not (app/('PC2XB3.exe' if os.name == 'nt' else 'PC2XB3')).is_file(): raise ValueError('the download does not contain PC2XB3')
    return app


def safe(folder, names):
    for n in names:
        if not (folder/n).resolve().is_relative_to(folder.resolve()): raise ValueError(f'unsafe path in the download: {n}')


def install(app, root, pid, restart):
    """Start a script that waits for process pid to end, copies app over root and optionally starts PC2XB3 again."""
    if os.name == 'nt':
        script = root/'.update-install.cmd'      # outside .update, which it removes
        skip = ' '.join(k for k in KEEP if not k.endswith('.json')); files = ' '.join(k for k in KEEP if k.endswith('.json'))
        script.write_text('\r\n'.join([
            '@echo off',
            ':wait',
            f'tasklist /FI "PID eq {pid}" /NH 2>nul | find " {pid} " >nul && (ping -n 2 127.0.0.1 >nul & goto wait)',
            f'robocopy "{app}" "{root}" /E /R:30 /W:1 /NFL /NDL /NJH /NJS /NP /XD {skip} /XF {files} >nul',
            f'if %ERRORLEVEL% GEQ 8 (echo The update could not be copied. The new version is in "{app}" & pause & exit /b 1)',
            f'rmdir /s /q "{root/".update"}"',
            *([f'start "" "{root/"PC2XB3.exe"}"'] if restart else []),
            '(goto) 2>nul & del "%~f0"', '']), 'utf8')
        hidden, group, breakaway = 0x08000000, 0x00000200, 0x01000000
        try: subprocess.Popen(['cmd', '/c', str(script)], creationflags=hidden | group | breakaway, close_fds=True, cwd=root)
        except OSError: subprocess.Popen(['cmd', '/c', str(script)], creationflags=hidden | group, close_fds=True, cwd=root)       # not allowed to leave its job
    else:
        script = root/'.update/install.sh'
        script.write_text('\n'.join([
            '#!/bin/sh',
            f'while kill -0 {pid} 2>/dev/null; do sleep 1; done',
            f'cp -a "{app}/." "{root}/" || exit 1',
            f'rm -rf "{root/".update"}"',
            *([f'exec "{root/"PC2XB3"}"'] if restart else []), '']), 'utf8')
        script.chmod(0o755); subprocess.Popen(['sh', str(script)], start_new_session=True, close_fds=True)


def check_cli(args):
    """pc2xb3-cli update: install the newest release."""
    from pc2xb3 import FROZEN, ROOT, VERSION, stop
    print('Checking for updates...', flush=True)
    try: found = newest(VERSION)
    except OSError as e: stop(f'could not reach GitHub: {e}')
    if not found: print(f'PC2XB3 {VERSION} is the newest version'); return
    version, url, sha256 = found
    print(f'PC2XB3 {version} is available', flush=True)
    if args.check: return
    if not FROZEN: stop('this copy runs from source. Update it with git pull')
    app = download(url, sha256, ROOT, lambda done, total: print(f'\r  downloading {done >> 20} of {total >> 20} MB', end='', flush=True)); print()
    install(app, ROOT, os.getpid(), restart=False)
    print(f'PC2XB3 {version} will be installed as soon as this program closes')
