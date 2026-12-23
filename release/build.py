#!/usr/bin/env python3
"""Build the release for this platform, in dist or the folder given: dist/PC2XB3 and dist/PC2XB3-<version>-windows.zip or -linux.tar.gz.

Needs Windows or Linux (x64), Python 3.12 with Tk with `pip install -r requirements.txt pyinstaller`, Node.js 20+ and the .NET 8 SDK or newer.
People who download the result need none of these.
"""
import os, shutil, subprocess, sys, tarfile, zipfile
from pathlib import Path

HERE = Path(__file__).resolve().parent; ROOT = HERE.parent; sys.path.insert(0, str(ROOT))
import pc2xb3

DIST = Path(sys.argv[1]).resolve() if len(sys.argv) > 1 else ROOT/'dist'; APP = DIST/'PC2XB3'; WINDOWS = os.name == 'nt'
BANNED = {'.ff', '.iwd', '.iwi', '.xma', '.xex', '.lib', '.bik', '.zone', '.pak'}      # game, map and SDK files
PROJECTS = [f'tools/source-driven/{n}' for n in pc2xb3.HELPERS] + ['t5/T5Zone']


def run(*command): subprocess.run([str(c) for c in command], check=True, cwd=ROOT)


if APP.exists(): shutil.rmtree(APP)
run(sys.executable, '-m', 'PyInstaller', '--noconfirm', '--distpath', DIST, '--workpath', ROOT/'build', HERE/'pc2xb3.spec')
tracked = subprocess.run(['git', 'ls-files', '--cached', '--others', '--exclude-standard', 'tools', 't5'], cwd=ROOT, capture_output=True, text=True, check=True).stdout.split('\n')
for name in filter(None, tracked):
    if Path(name).suffix in ('.cs', '.csproj', '.cc', '.hpp') or not (ROOT/name).is_file(): continue
    (APP/name).parent.mkdir(parents=True, exist_ok=True); shutil.copy2(ROOT/name, APP/name)
(APP/'bin').mkdir()
for folder in PROJECTS:
    project = Path(folder).name
    run('dotnet', 'publish', ROOT/folder, '-c', 'Release', '-r', 'win-x64' if WINDOWS else 'linux-x64', '--self-contained', '-p:PublishSingleFile=true',
        '-p:PublishTrimmed=true', '-p:InvariantGlobalization=true', '-p:DebugType=none', '-o', ROOT/'build'/project)
    shutil.copy2(ROOT/'build'/project/(project + pc2xb3.EXE), APP/'bin')
node = Path(shutil.which('node')).resolve(); shutil.copy2(node, APP/'bin'/('node' + pc2xb3.EXE))
licences = APP/'licences'; licences.mkdir()
shutil.copy2(HERE/'Node.js-LICENSE.txt', licences)
import importlib.metadata as meta
for package in ('av', 'Pillow'):
    for f in meta.files(package) or ():
        if 'licen' in f.name.lower(): shutil.copy2(f.locate(), licences/f'{package}-{f.name}')
shutil.copy2(next(p for p in (Path(sys.base_prefix)/'LICENSE.txt', Path(sys.base_prefix)/f'lib/python{sys.version_info.major}.{sys.version_info.minor}/LICENSE.txt') if p.is_file()), licences/'Python.txt')
for name in ('LICENSE', 'THIRD_PARTY_NOTICES.md', 'CHANGELOG.md'): shutil.copy2(ROOT/name, APP)
shutil.copy2(HERE/'START HERE.txt', APP)
bad = [f for f in APP.rglob('*') if f.suffix.lower() in BANNED or f.name in pc2xb3.WORKERS or 'zone-key' in f.name]
if bad: sys.exit(f'must not be released: {bad}')
import updater
out = DIST/updater.package_name(pc2xb3.VERSION)
if WINDOWS:
    with zipfile.ZipFile(out, 'w', zipfile.ZIP_DEFLATED, compresslevel=9) as z:
        for f in sorted(APP.rglob('*')):
            if f.is_file(): z.write(f, Path('PC2XB3')/f.relative_to(APP))
else:       # tar keeps the programs executable
    with tarfile.open(out, 'w:gz', compresslevel=9) as t: t.add(APP, 'PC2XB3')
print(out, out.stat().st_size >> 20, 'MB')
