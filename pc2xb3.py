#!/usr/bin/env python3
"""PC2XB3: convert PC World at War custom zombie maps to Xbox 360 user maps for CodXe.

  setup --pc PC_GAME --xbox XBOX_GAME [--codxe-patch PATCH.FF] [--sdk XBOX_360_SDK]     once
  check                                                                              is everything in place?
  list FOLDER                                                                        maps found in a folder
  convert MAP [MAP ...] [--title T --author A --preview IMAGE --out DIR]             a mod folder or its map .ff

You supply your own copy of both games. Originals are only read, never changed.
"""
import argparse, hashlib, json, os, runpy, shutil, subprocess, sys, zipfile
from pathlib import Path

VERSION = '0.1.0-beta.2'
FROZEN = getattr(sys, 'frozen', False)      # the packaged Windows release
ROOT = Path(sys.executable if FROZEN else __file__).resolve().parent
TOOLS = ROOT/'tools/source-driven'
CONFIG = ROOT/'pc2xb3.json'
AUDIO = ROOT/'.cache/audio'
SCHEMA = ROOT/'.cache/schema'
PREBUILT = ROOT/'tools/oat-xenon/schema/prebuilt'
PC_FILES = ('common', 'code_post_gfx')
LOADING = 'nazi_zombie_factory_load'
XBOX_FILES = (LOADING, 'common', 'code_post_gfx', 'nazi_zombie_factory', 'nazi_zombie_factory_patch', 'nazi_zombie_sumpf',
              'nazi_zombie_asylum', 'nazi_zombie_prototype', 'ber1', 'ber2', 'ber3', 'ber3b', 'mak', 'oki2', 'oki3',
              'pby_fly', 'pel1', 'pel1a', 'pel1b', 'pel2', 'see1', 'see2', 'sniper')
HELPERS = ('TextureEncode', 'AnimEncode')
WORKERS = {'encode1.exe': (), 'stream-encoder.exe': ('--stream',)}


def stop(message):
    sys.stdout.flush(); sys.exit('pc2xb3: ' + message)


def run(*command, quiet=False):
    """Run a tool. With quiet, show only its progress lines, and the end of its output when it fails."""
    env = dict(os.environ, PYTHONPATH=os.pathsep.join(map(str, (TOOLS, ROOT/'tools/oat-xenon'))), PYTHONUTF8='1',
               PATH=str(ROOT/'bin') + os.pathsep + os.environ.get('PATH', ''))
    process = subprocess.Popen([str(c) for c in command], cwd=ROOT, env=env, text=True, encoding='utf8', errors='replace',
                               stdout=subprocess.PIPE, stderr=subprocess.STDOUT)
    lines = []
    for line in process.stdout:
        lines.append(line)
        if line.startswith('> '): print('  ' + line[2:], end='', flush=True)
        elif not quiet: print('  ' + line, end='', flush=True)
    if process.wait():
        if quiet: print(''.join(lines)[-3000:])
        stop(f'{name_of(command)} failed ({process.returncode})')


def name_of(command):
    return next(Path(str(c)).name for c in command if c not in (sys.executable, '--script'))


def script(path, *args, **options):
    run(sys.executable, *(['--script'] if FROZEN else []), path, *args, **options)


def settings():
    if not CONFIG.exists(): stop('run setup first')
    return {k: Path(v) for k, v in json.loads(CONFIG.read_text('utf8')).items()}


def index():
    path = ROOT/'.cache/zones/index.json'
    return json.loads(path.read_text()) if path.exists() else {}


def add(family, files):
    """Index fast files that are new or changed. Every one must load cleanly in the layout reader."""
    known = index()
    todo = [f for f in files if str(f) not in known or 'zone' not in known[str(f)]
            or known[str(f)]['source'] != hashlib.sha256(f.read_bytes()).hexdigest()]
    if todo: script(TOOLS/'index_zones.py', family, *todo)
    known = index()
    bad = [f'{f.name}: {known[str(f)].get("error")}' for f in files if 'zone' not in known[str(f)]]
    if bad: stop('could not read ' + '; '.join(bad))


def ready_made():
    return all((ROOT/'bin'/(n + '.exe')).exists() for n in HELPERS)


def problems(paths):
    """Everything missing before a conversion can run."""
    out = []
    if sys.version_info < (3, 11): out.append('Python 3.11 or newer')
    try:
        import PIL
        if tuple(map(int, PIL.__version__.split('.')[:2])) < (11, 2): out.append('Pillow 11.2 or newer')
    except ImportError: out.append('Pillow (pip install -r requirements.txt)')
    try: import av
    except ImportError: out.append('PyAV (pip install -r requirements.txt)')
    path = str(ROOT/'bin') + os.pathsep + os.environ.get('PATH', '')
    tools = ['node'] + ([] if ready_made() else ['dotnet']) + ([] if os.name == 'nt' else ['wine'])
    out += [f'{t} on the PATH' for t in tools if not shutil.which(t, path=path)]
    out += [f'{paths["pc"]}/main/*.iwd'] if not list((paths['pc']/'main').glob('*.iwd')) else []
    for name in PC_FILES:
        f = paths['pc']/'zone/english'/(name+'.ff')
        if not f.is_file(): out.append(str(f))
    for name in XBOX_FILES:
        f = paths['xbox']/(name+'.ff')
        if not f.is_file(): out.append(str(f))
    if not paths['codxe_patch'].is_file(): out.append(str(paths['codxe_patch']))
    return out


NO_SOUND = ("warning: without the Xbox 360 SDK, the map authors' own sounds are left out. Stock sounds still work. "
            "Run setup again with --sdk to include them")


def missing_encoders():
    return [n for n in WORKERS if not (AUDIO/n).exists()]


def find_sdk():
    places = [os.environ.get('XEDK'), *(Path(p)/'Microsoft Xbox 360 SDK' for p in (os.environ.get('ProgramFiles(x86)'), os.environ.get('ProgramFiles')) if p)]
    return next((Path(p) for p in places if p and (Path(p)/'lib/x64/vs2010/xmaencoder.lib').is_file()), None)


def find_patch(xbox):
    """CodXe's patch.ff: in the game folder (r351), or in _codxe/games/t4 of the drive that holds it (r431)."""
    places = [d/'_codxe/games/t4/zone/patch.ff' for d in (xbox, *xbox.parents)] + [xbox/'_codxe/zone/patch.ff', xbox/'patch.ff']
    return next((p for p in places if p.is_file()), None)


def setup(args):
    args.sdk = args.sdk or find_sdk(); args.codxe_patch = args.codxe_patch or find_patch(args.xbox)
    if not args.codxe_patch: stop('CodXe\'s patch.ff was not found in the Xbox game folder. Give it with --codxe-patch')
    paths = dict(pc=args.pc.resolve(), xbox=args.xbox.resolve(), codxe_patch=args.codxe_patch.resolve())
    missing = problems(paths)
    if missing: stop('missing:\n  ' + '\n  '.join(missing))
    for d in (AUDIO, SCHEMA, ROOT/'.cache/zones', ROOT/'.cache/textures'): d.mkdir(parents=True, exist_ok=True)
    for name in ('T4.wasm', 'T4Xenon.wasm'):
        if not (SCHEMA/name).exists(): shutil.copy2(PREBUILT/name, SCHEMA/name)
    if not ready_made():
        for project in HELPERS:
            print('building', project, flush=True); run('dotnet', 'build', '-c', 'Release', TOOLS/project, quiet=True)
    if args.sdk:
        if not (args.sdk/'lib/x64/vs2010/xmaencoder.lib').is_file(): stop(f'{args.sdk} has no lib/x64/vs2010/xmaencoder.lib. Reinstall the Xbox 360 SDK with its Windows x64 libraries')
        for name, flags in WORKERS.items():
            if not (AUDIO/name).exists(): print('making', name, flush=True); script(ROOT/'tools/oat-xenon/xma/build_encoder.py', args.sdk.resolve(), AUDIO/name, *flags, quiet=True)
    elif missing_encoders(): print(NO_SOUND)
    print('reading the stock game files, which takes a few minutes the first time', flush=True)
    add('pc', [paths['pc']/'zone/english'/(n+'.ff') for n in PC_FILES])
    add('xbox', [paths['xbox']/(n+'.ff') for n in XBOX_FILES] + [paths['codxe_patch']])
    CONFIG.write_text(json.dumps({k: str(v) for k, v in paths.items()}, indent=1) + '\n', 'utf8')
    print('ready')


def check(_):
    missing = problems(settings()) + [str(p) for p in (SCHEMA/'T4.wasm', SCHEMA/'T4Xenon.wasm') if not p.exists()]
    if missing: stop('missing:\n  ' + '\n  '.join(missing))
    if missing_encoders(): print(NO_SOUND)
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


def maps_in(path):
    """The main fast files in a mod folder, or in a folder of mod folders."""
    path = Path(path)
    if path.is_file(): return [path]
    found = []
    for folder in [path, *sorted(p for p in path.iterdir() if p.is_dir())]:
        for f in sorted(folder.glob('*.ff')):
            n = f.stem.lower()
            if n not in ('mod', 'patch', 'common') and not n.endswith(('_load', '_patch')) and not n.startswith('localized_'): found.append(f)
    return found


def list_maps(args):
    for f in maps_in(args.folder): print(f'{arena_title(f.parent, f.stem)}\t{f}')


def convert(args):
    maps = []
    for m in args.map:
        if not m.exists(): stop(f'{m} does not exist')
        found = maps_in(m)
        if not found: stop(f'no map found in {m}')
        maps += found
    if len(maps) > 1 and (args.title or args.preview or args.crop): stop('--title, --preview and --crop are for one map at a time')
    failed = []
    for n, m in enumerate(maps, 1):
        if len(maps) > 1: print(f'[{n}/{len(maps)}] {m.stem}', flush=True)
        try: convert_one(args, m)
        except SystemExit as e:
            if len(maps) == 1: raise
            print(e, flush=True); failed.append(m.stem)
    if failed: stop(f'{len(maps)-len(failed)} of {len(maps)} maps converted. Failed: ' + ', '.join(failed))


def convert_one(args, source):
    paths = settings(); source = source.resolve(); name = source.stem
    if not source.is_file() or source.suffix.lower() != '.ff': stop(f'{source} is not a fast file')
    if name.endswith(('_load', '_patch')) or name == 'mod' or name.startswith('localized_'): stop('pass the main map fast file')
    folder = source.parent
    add('pc', [f for f in sorted(folder.glob('*.ff')) if not f.stem.endswith('_load')])
    title = args.title or arena_title(folder, name)
    builds = ROOT/'.cache/maps'/name; n = 1
    while (builds/f'v{n}').exists(): n += 1
    print(f'converting {title}', flush=True)
    if missing_encoders(): print(NO_SOUND, flush=True)
    script(TOOLS/'build_map.py', source, f'v{n}', '--title', title, '--main', paths['pc']/'main', '--xbox', paths['xbox'],
        '--codxe-patch', paths['codxe_patch'], '--budget', args.budget, '--reverb', args.reverb, *(['--extra', *[e.resolve() for e in args.extra]] if args.extra else []), quiet=True)
    work = builds/f'v{n}'; report = json.loads((work/'report.json').read_text())
    for kind, items in {**report['failed'], **{'not found: '+k: v for k, v in report['missing'].items()}}.items(): print(f'  {kind}: {", ".join(map(str, items[:6]))}')
    if report['failed']: stop(f'the map did not convert completely. See {work/"report.json"}')
    image = args.preview.resolve() if args.preview else loading_screen(folder, name, work)
    if image is None: print('  no loading screen found, so the map has no preview. Add one with --preview')
    if image:
        video = folder/(name + '_load.bik')
        add('xbox', [paths['xbox']/(LOADING + '.ff')])
        script(TOOLS/'loading.py', work/name, paths['xbox']/(LOADING + '.ff'), image, *(['--video', video] if video.is_file() else []))
    out = args.out.resolve(); out.mkdir(parents=True, exist_ok=True)
    menu = paths['codxe_patch'].with_name('patch_ui.ff')
    if menu.is_file(): add('xbox', [menu])
    elif image: print('  warning: there is no patch_ui.ff beside CodXe\'s patch.ff, so the preview is made for the newest CodXe')
    script(TOOLS/'export.py', work/name, out, *(['--patch-ui', menu] if menu.is_file() else []), '--title', title, '--author', args.author, '--version', args.map_version,
        '--description', args.description, *(['--image', image] if image else []), *(['--crop', args.crop] if args.crop else []))
    print(f'{report["budget"]["after"]} MB of console memory. Copy the folder into CodXe\'s usermaps folder')


p = argparse.ArgumentParser(prog='pc2xb3-cli' if FROZEN else 'pc2xb3.py', description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
p.add_argument('--version', action='version', version='PC2XB3 ' + VERSION)
sub = p.add_subparsers(required=True)
s = sub.add_parser('setup', help='build the helpers and read the stock game files'); s.set_defaults(go=setup)
s.add_argument('--pc', type=Path, required=True, help='PC game folder with main/ and zone/')
s.add_argument('--xbox', type=Path, required=True, help='extracted Xbox 360 game folder with the .ff files and sounds')
s.add_argument('--codxe-patch', type=Path, help='patch.ff from the zone folder of your CodXe version. Found by itself when CodXe is with the game')
s.add_argument('--sdk', type=Path, help="Xbox 360 SDK folder, for the map authors' own sounds. Found by itself when installed")
sub.add_parser('check', help='check that everything is in place').set_defaults(go=check)
l = sub.add_parser('list', help='list the maps in a folder'); l.set_defaults(go=list_maps); l.add_argument('folder', type=Path)
c = sub.add_parser('convert', help='convert one or more maps'); c.set_defaults(go=convert)
c.add_argument('map', type=Path, nargs='+', help="a mod folder, a folder of mod folders, or a map's main .ff")
c.add_argument('--title'); c.add_argument('--author', default=''); c.add_argument('--map-version', default=''); c.add_argument('--description', default='')
c.add_argument('--preview', type=Path, help='image for the map list'); c.add_argument('--crop', help='x,y,w,h of the preview')
c.add_argument('--extra', type=Path, nargs='*', default=[], help='more fast files the mod loads')
c.add_argument('--budget', type=int, default=178, help='memory limit in MB. 181 is proven on a real console')
c.add_argument('--reverb', choices=('auto', 'keep'), default='auto', help='auto removes echo that was copied unchanged from a stock map')
c.add_argument('--out', type=Path, default=ROOT/'output')
def main(argv=None):
    argv = sys.argv[1:] if argv is None else argv
    if FROZEN and argv[:1] == ['--script']:      # the packaged program is also the Python that runs the tools
        sys.path[:0] = [str(Path(argv[1]).parent), *os.environ['PYTHONPATH'].split(os.pathsep)]
        sys.argv = argv[1:]; runpy.run_path(argv[1], run_name='__main__'); return
    args = p.parse_args(argv); args.go(args)


if __name__ == '__main__': main()
