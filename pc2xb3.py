#!/usr/bin/env python3
"""PC2XB3: convert PC World at War custom zombie maps to Xbox 360 user maps for CodXe.

  pc2xb3.py setup --pc PC_GAME --xbox XBOX_GAME --codxe-patch PATCH.FF --sdk XBOX_360_SDK
  pc2xb3.py check
  pc2xb3.py convert MAP.FF [--title T --author A --map-version V --description D --preview IMAGE --out DIR]

You supply your own copy of both games. Originals are only read, never changed.
"""
import argparse, hashlib, json, os, shutil, subprocess, sys, zipfile
from pathlib import Path

VERSION = '0.1.0-beta.1'
ROOT = Path(__file__).resolve().parent
TOOLS = ROOT/'tools/source-driven'
CONFIG = ROOT/'pc2xb3.json'
AUDIO = ROOT/'.cache/audio'
SCHEMA = ROOT/'.cache/schema'
PREBUILT = ROOT/'tools/oat-xenon/schema/prebuilt'
PC_FILES = ('common', 'code_post_gfx')
XBOX_FILES = ('common', 'code_post_gfx', 'nazi_zombie_factory', 'nazi_zombie_factory_patch', 'nazi_zombie_sumpf',
              'nazi_zombie_asylum', 'nazi_zombie_prototype', 'ber1', 'ber2', 'ber3', 'ber3b', 'mak', 'oki2', 'oki3',
              'pby_fly', 'pel1', 'pel1a', 'pel1b', 'pel2', 'see1', 'see2', 'sniper')
WORKERS = {'encode1.exe': (), 'stream-encoder.exe': ('--stream',)}


def stop(message):
    sys.exit('pc2xb3: ' + message)


def run(*command, quiet=False):
    env = dict(os.environ, PYTHONPATH=os.pathsep.join(map(str, (TOOLS, ROOT/'tools/oat-xenon'))))
    result = subprocess.run([str(c) for c in command], cwd=ROOT, env=env, text=True,
                            stdout=subprocess.PIPE if quiet else None, stderr=subprocess.STDOUT if quiet else None)
    if result.returncode:
        if quiet: print(result.stdout[-3000:])
        stop(f'{Path(str(command[0])).name} failed ({result.returncode})')
    return result.stdout


def settings():
    if not CONFIG.exists(): stop('run setup first')
    return {k: Path(v) for k, v in json.loads(CONFIG.read_text()).items()}


def index():
    path = ROOT/'.cache/zones/index.json'
    return json.loads(path.read_text()) if path.exists() else {}


def add(family, files):
    """Index fast files that are new or changed. Every one must load cleanly in the layout reader."""
    known = index()
    todo = [f for f in files if str(f) not in known or 'zone' not in known[str(f)]
            or known[str(f)]['source'] != hashlib.sha256(f.read_bytes()).hexdigest()]
    if todo: run(sys.executable, TOOLS/'index_zones.py', family, *todo)
    known = index()
    bad = [f'{f.name}: {known[str(f)].get("error")}' for f in files if 'zone' not in known[str(f)]]
    if bad: stop('could not read ' + '; '.join(bad))


def problems(paths):
    """Everything missing before a conversion can run."""
    out = []
    if sys.version_info < (3, 11): out.append('Python 3.11 or newer')
    try:
        import PIL
        if tuple(map(int, PIL.__version__.split('.')[:2])) < (11, 2): out.append('Pillow 11.2 or newer')
    except ImportError: out.append('Pillow (pip install -r requirements.txt)')
    tools = ['node', 'dotnet'] + ([] if os.name == 'nt' else ['wine'])
    out += [f'{t} on the PATH' for t in tools if not shutil.which(t)]
    out += [f'{paths["pc"]}/main/*.iwd'] if not list((paths['pc']/'main').glob('*.iwd')) else []
    for name in PC_FILES:
        f = paths['pc']/'zone/english'/(name+'.ff')
        if not f.is_file(): out.append(str(f))
    for name in XBOX_FILES:
        f = paths['xbox']/(name+'.ff')
        if not f.is_file(): out.append(str(f))
    if not paths['codxe_patch'].is_file(): out.append(str(paths['codxe_patch']))
    return out


def setup(args):
    paths = dict(pc=args.pc.resolve(), xbox=args.xbox.resolve(), codxe_patch=args.codxe_patch.resolve())
    missing = problems(paths)
    if missing: stop('missing:\n  ' + '\n  '.join(missing))
    for d in (AUDIO, SCHEMA, ROOT/'.cache/zones', ROOT/'.cache/textures'): d.mkdir(parents=True, exist_ok=True)
    for name in ('T4.wasm', 'T4Xenon.wasm'):
        if not (SCHEMA/name).exists(): shutil.copy2(PREBUILT/name, SCHEMA/name)
    for project in ('TextureEncode', 'AnimEncode'):
        print('building', project); run('dotnet', 'build', '-c', 'Release', TOOLS/project, quiet=True)
    decoder = AUDIO/'decode1'
    if not decoder.exists():
        if args.decoder: shutil.copy2(args.decoder, decoder)
        else:
            compiler = shutil.which('cc') or shutil.which('clang') or stop('a C compiler is required for the audio decoder')
            print('building the audio decoder')
            run(compiler, '-O2', ROOT/'tools/oat-xenon/xma/decode_pcm.c', '-o', decoder,
                '-lavformat', '-lavcodec', '-lswresample', '-lavutil', quiet=True)
    for name, flags in WORKERS.items():
        if (AUDIO/name).exists(): continue
        if not args.sdk: stop('--sdk is required to build the XMA encoder. It links the Xbox 360 SDK, so it cannot be downloaded with this tool')
        print('building', name); run(sys.executable, ROOT/'tools/oat-xenon/xma/build_encoder.py', args.sdk, AUDIO/name, *flags, quiet=True)
    print('reading the stock game files, which takes a few minutes the first time')
    add('pc', [paths['pc']/'zone/english'/(n+'.ff') for n in PC_FILES])
    add('xbox', [paths['xbox']/(n+'.ff') for n in XBOX_FILES] + [paths['codxe_patch']])
    CONFIG.write_text(json.dumps({k: str(v) for k, v in paths.items()}, indent=1) + '\n')
    print('ready')


def check(_):
    missing = problems(settings()) + [str(p) for p in (AUDIO/'decode1', *(AUDIO/n for n in WORKERS), SCHEMA/'T4.wasm', SCHEMA/'T4Xenon.wasm') if not p.exists()]
    if missing: stop('missing:\n  ' + '\n  '.join(missing))
    print('PC2XB3', VERSION, 'is ready')


def arena_title(folder, name):
    """The author's own title from mod.arena."""
    import re
    for f in sorted(folder.glob('*.arena')):
        for block in re.findall(r'\{(.*?)\}', f.read_text('latin1'), re.S):
            field = {k.lower(): v for k, v in re.findall(r'^\s*"?(\w+)"?\s+"(.*?)"', block, re.M)}
            title = field.get('longname', '')
            if field.get('map', '').lower() == name.lower() and title and not title.startswith(('MOD_', 'MENU_')): return title
    return name


def loading_screen(folder, name, work):
    """The author's loading screen, used as the preview when no image is given."""
    wanted = [p + name.lower() for p in ('loadscreen_', 'mission_screen_', 'loadscreen_mod_')]
    for archive in sorted(folder.glob('*.iwd'), reverse=True):
        with zipfile.ZipFile(archive) as z:
            for entry in z.namelist():
                if entry.lower().startswith('images/') and Path(entry).stem.lower() in wanted and entry.lower().endswith('.iwi'):
                    out = work/'preview.iwi'; out.write_bytes(z.read(entry)); return out


def convert(args):
    paths = settings(); source = args.map.resolve(); name = source.stem
    if not source.is_file() or source.suffix.lower() != '.ff': stop(f'{source} is not a fast file')
    if name.endswith(('_load', '_patch')) or name == 'mod' or name.startswith('localized_'): stop('pass the main map fast file')
    folder = source.parent
    add('pc', [f for f in sorted(folder.glob('*.ff')) if not f.stem.endswith('_load')])
    title = args.title or arena_title(folder, name)
    builds = ROOT/'.cache/maps'/name; n = 1
    while (builds/f'v{n}').exists(): n += 1
    print(f'converting {title}')
    run(sys.executable, TOOLS/'build_map.py', source, f'v{n}', '--title', title, '--main', paths['pc']/'main', '--xbox', paths['xbox'],
        '--codxe-patch', paths['codxe_patch'], '--budget', args.budget, *(['--extra', *[e.resolve() for e in args.extra]] if args.extra else []), quiet=True)
    work = builds/f'v{n}'; report = json.loads((work/'report.json').read_text())
    for kind, items in {**report['failed'], **{'not found: '+k: v for k, v in report['missing'].items()}}.items(): print(f'  {kind}: {", ".join(map(str, items[:6]))}')
    if report['failed']: stop(f'the map did not convert completely. See {work/"report.json"}')
    image = args.preview.resolve() if args.preview else loading_screen(folder, name, work)
    if image is None: print('  no loading screen found, so the map has no preview. Add one with --preview')
    out = args.out.resolve(); out.mkdir(parents=True, exist_ok=True)
    run(sys.executable, TOOLS/'export.py', work/name, out, '--title', title, '--author', args.author, '--version', args.map_version,
        '--description', args.description, *(['--image', image] if image else []), *(['--crop', args.crop] if args.crop else []))
    print(f'{report["budget"]["after"]} MB of console memory. Copy the folder to _codxe/usermaps')


p = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
p.add_argument('--version', action='version', version='PC2XB3 ' + VERSION)
sub = p.add_subparsers(required=True)
s = sub.add_parser('setup', help='build the helpers and read the stock game files'); s.set_defaults(go=setup)
s.add_argument('--pc', type=Path, required=True, help='PC game folder with main/ and zone/')
s.add_argument('--xbox', type=Path, required=True, help='extracted Xbox 360 game folder with the .ff files and sounds')
s.add_argument('--codxe-patch', type=Path, required=True, help='_codxe/zone/patch.ff from your CodXe version')
s.add_argument('--sdk', type=Path, help='Xbox 360 SDK folder, to build the XMA encoder')
s.add_argument('--decoder', type=Path, help='an already built decode_pcm')
sub.add_parser('check', help='check that everything is in place').set_defaults(go=check)
c = sub.add_parser('convert', help='convert one map'); c.set_defaults(go=convert)
c.add_argument('map', type=Path, help="the map's main .ff, inside its mod folder")
c.add_argument('--title'); c.add_argument('--author', default=''); c.add_argument('--map-version', default=''); c.add_argument('--description', default='')
c.add_argument('--preview', type=Path, help='image for the map list'); c.add_argument('--crop', help='x,y,w,h of the preview')
c.add_argument('--extra', type=Path, nargs='*', default=[], help='more fast files the mod loads')
c.add_argument('--budget', type=int, default=178, help='memory limit in MB. 181 is proven on a real console')
c.add_argument('--out', type=Path, default=ROOT/'output')
if __name__ == '__main__':
    args = p.parse_args(); args.go(args)
