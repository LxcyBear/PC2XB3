#!/usr/bin/env python3
"""PC2XB3: convert PC World at War and Black Ops custom zombie maps to Xbox 360 user maps for CodXe.

  setup --pc PC_GAME --xbox XBOX_GAME [--codxe-patch PATCH.FF] [--sdk XBOX_360_SDK]     once
  check                                                                              is everything in place?
  list FOLDER                                                                        maps found in a folder
  convert MAP [MAP ...] [--title T --author A --preview IMAGE --out DIR]             a mod folder or its map .ff
  update [--check]                                                                   install the newest release
  bo1 setup|check|list|convert                                                       the same for Black Ops: see bo1 --help

You supply your own copy of both games. Originals are only read, never changed.
"""
import argparse, hashlib, importlib.util, json, os, runpy, shutil, struct, subprocess, sys, zipfile, zlib
from pathlib import Path

if __name__ == '__main__': sys.modules['pc2xb3'] = sys.modules['__main__']      # blackops and updater import this file by name

VERSION = '0.1.0-beta.6'
FROZEN = getattr(sys, 'frozen', False)      # the packaged release
EXE = '.exe' if os.name == 'nt' else ''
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


WINDOW = bool(os.environ.get('PC2XB3_WINDOW'))      # set by the window, which reads the lines that start with @
told = []


def tell(mark, text):
    """A line for the window only: @progress PERCENT, or @reason TEXT for why a map could not be converted."""
    if mark == 'reason': told.append(text)
    if WINDOW: print(f'@{mark} {text}', flush=True)


def stop(message):
    if not told: tell('reason', message.replace('\n', ' '))
    sys.stdout.flush(); sys.exit('pc2xb3: ' + message)


def run(*command, quiet=False, share=None):
    """Run a tool. With quiet, show only its progress lines, and the end of its output when it fails.
    share is the part of the whole conversion that it does: (from percent, to percent)."""
    env = dict(os.environ, PYTHONPATH=os.pathsep.join(map(str, (TOOLS, ROOT/'tools/oat-xenon'))), PYTHONUTF8='1',
               PATH=str(ROOT/'bin') + os.pathsep + os.environ.get('PATH', ''))
    process = subprocess.Popen([str(c) for c in command], cwd=ROOT, env=env, text=True, encoding='utf8', errors='replace',
                               stdout=subprocess.PIPE, stderr=subprocess.STDOUT)
    lines = []
    for line in process.stdout:
        if line.startswith('@progress '):
            if share: tell('progress', round(share[0] + (share[1] - share[0]) * float(line.split()[1]) / 100))
            continue
        lines.append(line)
        if line.startswith('> '): print('  ' + line[2:], end='', flush=True)
        elif not quiet: print('  ' + line, end='', flush=True)
    if process.wait():
        if quiet:
            log = ROOT/'.cache'/'last-error.txt'; log.parent.mkdir(exist_ok=True); log.write_text(''.join(lines), 'utf8')
            for line in summary(lines): print('  ' + line, flush=True); tell('reason', line)
            print(f'  The whole error is in {log}', flush=True)
        stop(f'{name_of(command)} failed ({process.returncode})')


def summary(lines):
    """A few readable lines for a failed tool, instead of its traceback."""
    import re
    error = next((l.strip() for l in reversed(lines) if re.match(r'\s*\w*(Error|Exception)\b.*:', l) and not l.lstrip().startswith(('System.', 'Unhandled'))), '')
    if not error: return [next((l.strip() for l in reversed(lines) if l.strip()), 'no output')[:200]]
    what = re.search(r"<[^:>]+:(\w+) ([^>]+)>", error)
    reasons = re.findall(r"'([^']+ needs [^']+)': \[([^\]]*)\]", error)
    if what and reasons:
        out = [f'Could not convert {what[1]} {what[2]}, which the map needs:']
        for reason, users in reasons[:4]:
            first = users.split(',')[0].strip(" '")
            words = reason.split(' needs ', 1)
            out.append(f'{words[0]} {first} needs {words[1]}' if first else reason)
        return out
    kind, _, text = error.partition(':')
    return [f'{kind.strip()}: {text.strip()[:240]}']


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
    return all((ROOT/'bin'/(n + EXE)).exists() for n in HELPERS)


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
    paths = dict(pc=args.pc.resolve(), xbox=args.xbox.resolve(), **(dict(codxe_patch=args.codxe_patch.resolve()) if args.codxe_patch else {}))
    missing = missing_for_setup(prerequisites(dict(paths, sdk=args.sdk)))
    if missing: stop('setup cannot start yet. Missing:\n' + missing)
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
    optional('xbox', multiplayer(paths['xbox']))
    CONFIG.write_text(json.dumps({k: str(v) for k, v in paths.items()}, indent=1) + '\n', 'utf8')
    print('ready')


def multiplayer(xbox):
    """The console's multiplayer map zones: a last place to find stock assets, such as the skies custom maps borrow."""
    return [f for f in sorted(Path(xbox).glob('mp_*.ff')) if not f.stem.endswith('_load')]


def optional(family, files):
    """Index fast files that help but are not required: one that cannot be read is skipped."""
    known = index()
    todo = [f for f in files if str(f) not in known or known[str(f)].get('source') != hashlib.sha256(f.read_bytes()).hexdigest()]
    if todo: script(TOOLS/'index_zones.py', family, *todo)


def lacking(folder, names):
    """What a chosen folder lacks, in full, or '' when every file is there."""
    if not folder.is_dir(): return f'this folder does not exist: {folder}'
    gone = [n for n in names if not (folder/n).is_file()]
    if not gone: return ''
    if len(gone) == len(names) > 1: return f'none of the {len(names)} files needed are in {folder}, for example {names[0]}'
    return f'not found in {folder}: ' + ', '.join(gone)


PACKS = dict(asylum='Map Pack 1 (Verruckt)', sumpf='Map Pack 2 (Shi No Numa)', factory='Map Pack 3 (Der Riese)')


def origin(name):
    """Where a file of the Xbox 360 game comes from: its downloadable content, or the disc."""
    return next((f'DLC: {pack}' for part, pack in PACKS.items() if name.startswith('nazi_zombie_' + part)), 'the game disc')


def missing_files(key, folder):
    """(file, where it comes from) for every file that a chosen folder lacks. key is the folder's name in FOLDERS."""
    if key == 'pc': return [(n, 'the PC game, in English') for n in (f'zone/english/{n}.ff' for n in PC_FILES) if not (folder/n).is_file()] + ([] if any((folder/'main').glob('*.iwd')) else [('main/*.iwd', 'the PC game')])
    if key == 'xbox': return [(n, origin(n)) for n in (n + '.ff' for n in XBOX_FILES) if not (folder/n).is_file()]
    return []


def nearby(folder, probe):
    """The folder that was probably meant: the one above or below the chosen folder that has the file."""
    try: places = [folder.parent, folder.parent.parent, *sorted(p for p in folder.iterdir() if p.is_dir())]
    except OSError: places = [folder.parent]
    return next((p for p in places if (p/probe).is_file()), None)


def tools_missing(modules, programs, files):
    """Parts of the converter itself that are not there, and what to do about it."""
    path = str(ROOT/'bin') + os.pathsep + os.environ.get('PATH', '')
    gone = [t for t in programs if not shutil.which(t, path=path)] + [f.name for f in files if not f.is_file()]
    if not FROZEN:
        if sys.version_info < (3, 11): gone.append('Python 3.11 or newer')
        gone += [n for m, n in modules if not importlib.util.find_spec(m)]
        if importlib.util.find_spec('PIL'):
            import PIL
            if tuple(map(int, PIL.__version__.split('.')[:2])) < (11, 2): gone.append('Pillow 11.2 or newer')
    fix = 'Download PC2XB3 again and unpack the whole archive. If files disappear afterwards, look in your antivirus program' if FROZEN else \
          'Run pip install -r requirements.txt, and install the programs that are named here'
    return ('not found: ' + ', '.join(gone), fix) if gone else ('', '')


def pc_game(folder):
    if not folder: return 'folder not chosen', 'Press Browse and choose the folder that holds CoDWaW.exe, main and zone'
    bad = lacking(folder, [f'zone/english/{n}.ff' for n in PC_FILES])
    if not bad: return ('', '') if list((folder/'main').glob('*.iwd')) else (f'not found in {folder}: main/*.iwd, the game\'s textures and sounds', 'Verify the game\'s files in Steam, or install it again')
    right = nearby(folder, 'zone/english/common.ff')
    if right: return bad, f'The right folder looks like {right}. Press Browse and choose that one'
    others = sorted(p.parent.name for p in folder.glob('zone/*/common.ff') if p.parent.name.lower() != 'english')
    if others: return bad, f'This copy of the game is in another language ({", ".join(others)}). PC2XB3 needs the English one. In Steam, change the language of the game to English'
    if (folder/'CoDWaW.exe').is_file() or (folder/'zone').is_dir(): return bad, 'Verify the game\'s files in Steam, or install it again in English'
    return bad, 'This is not the World at War folder. Choose the one that holds CoDWaW.exe, main and zone'


def xbox_game(folder):
    if not folder: return 'folder not chosen', 'Press Browse and choose the folder of the extracted Xbox 360 game, with default.xex and common.ff'
    names = [n + '.ff' for n in XBOX_FILES]; bad = lacking(folder, names)
    if not bad: return '', ''
    right = nearby(folder, 'common.ff')
    if right and not (folder/'common.ff').is_file(): return bad, f'The right folder looks like {right}. Press Browse and choose that one'
    if not (folder/'common.ff').is_file():
        if folder.is_dir() and any(p.suffix.lower() == '.iso' for p in folder.iterdir()): return bad, 'This folder has a disc image (.iso). Extract it first, then choose the folder with default.xex and common.ff'
        return bad, 'This is not the extracted Xbox 360 game. Choose the folder with default.xex and common.ff. The PC version\'s files do not work here'
    gone = [n for n in names if not (folder/n).is_file()]
    maps = [n for n in gone if n.startswith(('nazi_zombie_asylum', 'nazi_zombie_sumpf', 'nazi_zombie_factory'))]
    fixes = []
    packs = {origin(n): [m for m in maps if origin(m) == origin(n)] for n in maps}
    if maps: fixes.append('; '.join(f'{", ".join(files)}: from {pack}' for pack, files in packs.items()) + f'. Extract your download and copy its .ff files into {folder}')
    if len(gone) > len(maps): fixes.append('The game was not extracted completely. Extract the disc again')
    return bad, '. '.join(fixes)


def codxe_file(patch):
    if patch and patch.is_file(): return '', ''
    return (f'not found: {patch}' if patch else 'file not chosen'), 'Press Browse and choose patch.ff in the zone folder of the CodXe version you play with. That folder is beside usermaps'


def prerequisites(paths):
    """(name, 'OK', 'MISSING' or 'WARNING', detail, what to do) for everything a conversion needs. paths may lack entries."""
    def need(name, bad, fix='', fine=''): return name, 'MISSING' if bad else 'OK', bad or fine, fix if bad else ''
    pc, xbox, patch, sdk = (paths.get(k) for k in ('pc', 'xbox', 'codxe_patch', 'sdk'))
    found = [need('Converter tools', *tools_missing((('PIL', 'Pillow'), ('av', 'PyAV')), ['node'] + ([] if ready_made() else ['dotnet']), [PREBUILT/n for n in ('T4.wasm', 'T4Xenon.wasm')])),
             need('PC World at War', *pc_game(pc), str(pc)), need('Xbox 360 World at War', *xbox_game(xbox), str(xbox)), need('CodXe patch.ff', *codxe_file(patch), str(patch))]
    if patch and patch.is_file() and not patch.with_name('patch_ui.ff').is_file():
        found.append(('CodXe patch_ui.ff', 'WARNING', 'not beside patch.ff, so map pictures are made for the newest CodXe', f'Copy patch_ui.ff from the same CodXe version into {patch.parent}'))
    found.append(sound_encoder(sdk, not missing_encoders(), 'left out'))
    if os.name != 'nt' and (not missing_encoders() or sdk) and not shutil.which('wine'): found.append(need('Wine', 'not found', "Install Wine. The map authors' own sounds need it on Linux"))
    used = settings() if CONFIG.exists() else {}; known = index()
    wanted = [used['pc']/'zone/english'/(n + '.ff') for n in PC_FILES] + [used['xbox']/(n + '.ff') for n in XBOX_FILES] + [used['codxe_patch']] if used else []
    if not used: bad = 'not done yet'
    elif any(paths.get(k) and os.path.normcase(paths[k]) != os.path.normcase(v) for k, v in used.items()): bad = 'the folders have changed since the last setup'
    elif any('zone' not in known.get(str(f), {}) for f in wanted) or not all((SCHEMA/n).is_file() for n in ('T4.wasm', 'T4Xenon.wasm')): bad = 'not complete'
    else: bad = ''
    yield from finish(found, need('Setup', bad, 'Press Configure Tool'))


def sound_encoder(sdk, made, without):
    """The optional SDK, as a line of prerequisites."""
    if made: return 'Xbox 360 SDK', 'OK', 'the sound encoder is ready', ''
    if sdk and (sdk/'lib/x64/vs2010/xmaencoder.lib').is_file(): return 'Xbox 360 SDK', 'OK', str(sdk), ''
    why = f'lib/x64/vs2010/xmaencoder.lib is not in {sdk}' if sdk else 'not chosen'
    return 'Xbox 360 SDK', 'WARNING', f"{why}, so the map authors' own sounds are {without}. Stock sounds still work", 'Optional. It is only needed for sounds that a map\'s author added, such as music, guns and voices, and only while Configure Tool runs. Install the Xbox 360 SDK with its Windows x64 libraries, then press Configure Tool'


def finish(found, last):
    """Setup comes last, and can only be done once nothing else is missing. Reading the game files needs room."""
    if last[1] == 'MISSING':
        if any(f[1] == 'MISSING' for f in found): last = (*last[:3], 'First fix what is missing above, then press Configure Tool')
        free = shutil.disk_usage(ROOT).free / 2**30
        if free < 10: found.append(('Disk space', 'WARNING', f'{free:.1f} GB free on the drive with PC2XB3, and setup and conversions need about 10 GB', f'Free some space, or move the PC2XB3 folder to another drive'))
    return [*found, last]


def missing_for_setup(needs):
    """One readable block for everything that keeps setup from starting, or ''."""
    return '\n'.join(f'  {name}: {detail}' + (f'\n    -> {fix}' if fix else '') for name, state, detail, fix in needs if state == 'MISSING' and name != 'Setup')


def check(_):
    missing = 0
    for name, state, detail, fix in prerequisites(dict(settings() if CONFIG.exists() else {}, sdk=find_sdk())):
        print(f'{name}: {state}' + (f' ({detail})' if detail else '')); missing += state == 'MISSING'
        if fix: print(f'  -> {fix}')
    if missing: stop('not ready')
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
        candidates = [f for f in sorted(folder.glob('*.ff')) if f.stem.lower() not in ('mod', 'patch', 'common')
                      and not f.stem.lower().endswith(('_load', '_patch')) and not f.stem.lower().startswith(('localized_', 'ugxm_'))]
        # The zombie maps the author lists in mod.arena. Others in the folder are not played on their own: UGX Mod's
        # ugxm_customize_room is a lobby its menu loads first, and some authors leave older builds of their map.
        listed = arena_maps(folder)
        chosen = [f for f in candidates if f.stem.lower() in listed]
        found += chosen or candidates
    return found


CONSOLE = {b'IWff0100': 'a signed Xbox 360 file', b'IWffu100': 'an Xbox 360 file'}
GAMES = {387: 'World at War', 473: 'Black Ops'}      # the fast file version of each game


def map_problems(f, files=None, version=387):
    """Why a map cannot be converted, as far as its files tell before trying. Empty when nothing is wrong."""
    out = []
    for p in files or sources(f):
        try:
            with p.open('rb') as file: head = file.read(12)
        except OSError: out.append(f'{p.name} cannot be opened. It is missing or in use: {p}'); continue
        if len(head) < 12 or head[:4] != b'IWff': out.append(f'{p.name} is damaged or not a map file. Download or install the map again'); continue
        little, big = struct.unpack('<I', head[8:])[0], struct.unpack('>I', head[8:])[0]
        if little == version: continue
        if big in GAMES: out.append(f'{p.name} is {CONSOLE.get(head[:8], "an Xbox 360 file")} already. Choose the PC version of the map')
        else: out.append(f'{p.name} is not a PC {GAMES[version]} map' + (f', but a {GAMES[little]} one' if little in GAMES else ''))
    return out


def arena_maps(folder):
    """Names of the zombie maps in a mod folder's .arena files, in lower case."""
    import re
    maps = set()
    for f in sorted(folder.glob('*.arena')):
        for block in re.findall(r'\{(.*?)\}', f.read_text('latin1'), re.S):
            field = {k.lower(): v for k, v in re.findall(r'^\s*"?(\w+)"?\s+"(.*?)"', block, re.M)}
            if 'zom' in field.get('gametype', '').split() and field.get('map'): maps.add(field['map'].lower())
    return maps


# Map sizes in MB after the converter has made textures smaller. 207 ran on a real console (TMG Alcatraz, after
# extra texture shrinking) and 226 ran out of memory (the same map before it).
PROVEN, TOO_LARGE = 207, 226
# Above PROVEN, sounds longer than about two seconds stream instead of staying in memory. Short ones (gunshots,
# footsteps) stay loaded so they play at once.
TIGHT_STREAM_KB = 192


def unpacked(f):
    """Size of a fast file in memory, in MB. It is the first number in the file, so nothing else is unpacked."""
    with f.open('rb') as file: start = file.read(1 << 16)
    if start[:8] != b'IWffu100': return 0
    return struct.unpack('<I', zlib.decompressobj().decompress(start[12:], 4))[0] / 2**20


def estimate(unpacked_mb):
    """The smallest size the converter can bring a map to, from the unpacked size of its fast files. Models, sounds and the
    world are 49 to 72% of that, and textures at their smallest take 69 to 77 MB. Within 25 MB on 12 measured maps."""
    return 0.6 * unpacked_mb + 70


def sources(f):
    """The fast files that the converter reads for a map, as build_map.py picks them."""
    names = ('localized_common', 'localized_' + f.stem, 'mod', f.stem + '_patch')
    return [f] + [p for p in (f.parent/(n + '.ff') for n in names) if p.is_file()]


def measured(f):
    """The size from the last conversion of exactly these files, or None."""
    reports = sorted((ROOT/'.cache/maps'/f.stem).glob('v*/report.json'), key=lambda p: p.stat().st_mtime, reverse=True)
    if not reports: return None
    known = {os.path.normcase(k): v for k, v in index().items()}; have = []
    for p in sources(f):        # the setup index links each file to its unpacked contents, which reports name
        entry = known.get(os.path.normcase(p.resolve()), {})
        if 'zone' not in entry or entry['source'] != file_hash(p): return None
        have.append(entry['zone'])
    for p in reports:
        r = json.loads(p.read_text('utf8'))
        if r['budget']['limit'] <= PROVEN and sorted(s['source'] for s in r['sources']) == sorted(have): return r['budget']['after']


def file_hash(p):
    """SHA-256 of a file, remembered while its size and time stay the same."""
    store = ROOT/'.cache/hashes.json'; s = p.stat(); key = f'{os.path.normcase(p.resolve())}|{s.st_size}|{s.st_mtime_ns}'
    try: known = json.loads(store.read_text('utf8'))
    except (OSError, ValueError): known = {}
    if key not in known:
        known[key] = hashlib.sha256(p.read_bytes()).hexdigest()
        try: store.parent.mkdir(parents=True, exist_ok=True); store.write_text(json.dumps(known), 'utf8')
        except OSError: pass
    return known[key]


def size_rating(f):
    """('OK', 'WARNING' or 'TOO LARGE', reason, short text): whether a map fits into the memory of a real console."""
    rating, why, size, known = size_check(f)
    short = {'OK': 'This map is compatible.', 'WARNING': 'This map may be compatible.', 'TOO LARGE': 'This map is likely to not work.'}[rating]
    if rating != 'OK' and size: short += f' Size: {"" if known else "about "}{size:.0f} MB'
    return rating, why, short


def size_check(f):
    try: size = measured(f); known = size is not None; size = size if known else estimate(sum(map(unpacked, sources(f))))
    except (OSError, ValueError, KeyError, struct.error, zlib.error): return 'WARNING', 'The size of this map could not be read, so it may be too large for the console.', 0, False
    rating, why = size_words(size, known)
    return rating, why, size, known


def size_words(size, known):
    says = f'It needs {size:.0f} MB' if known else f'It needs about {size:.0f} MB (estimated from its files)'
    if size <= PROVEN - (0 if known else 15): return 'OK', f'This map should fit on the console. {says if known else "Its files are small enough for the converter to fit it"}. Maps of up to {PROVEN} MB have run on a real one.'
    if size < TOO_LARGE + (0 if known else 25): return 'WARNING', f'This map may be too large for the console. {says}, even with smaller textures. {PROVEN} MB has run on a real console and {TOO_LARGE} MB has not.'
    return 'TOO LARGE', f'This map is too large for the console. {says}, even with smaller textures, and maps of {TOO_LARGE} MB and more ran out of memory. It may still run in Xenia.'


def list_maps(args):
    for f in maps_in(args.folder): print(f'{size_rating(f)[0]}\t{arena_title(f.parent, f.stem)}\t{f}')


def convert(args):
    convert_all(args, maps_in, convert_one)


def convert_all(args, maps_in, convert_one):
    """Convert every map given, going on after one fails."""
    maps = []
    for m in args.map:
        if not m.exists(): stop(f'{m} does not exist')
        found = maps_in(m)
        if not found: stop(f'no map found in {m}')
        maps += found
    if len(maps) > 1 and any(getattr(args, k, None) for k in ('title', 'preview', 'crop')): stop('--title, --preview and --crop are for one map at a time')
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
    rating, why, size, _ = size_check(source)
    if rating == 'TOO LARGE' and not args.allow_too_large: stop(f'{name} was skipped. {why} Use --allow-too-large to convert it anyway')
    if rating != 'OK': print('  size warning: ' + why, flush=True)
    folder = source.parent; told.clear(); tell('progress', 1)
    add('pc', [f for f in sorted(folder.glob('*.ff')) if not f.stem.endswith('_load')])
    new = [f for f in multiplayer(paths['xbox']) if str(f) not in index()]
    if new: print('reading the multiplayer maps once, for the stock assets custom maps borrow', flush=True); optional('xbox', new)
    title = args.title or arena_title(folder, name)
    builds = ROOT/'.cache/maps'/name; n = 1
    while (builds/f'v{n}').exists(): n += 1
    print(f'converting {title}', flush=True)
    if missing_encoders(): print(NO_SOUND, flush=True)
    script(TOOLS/'build_map.py', source, f'v{n}', '--title', title, '--main', paths['pc']/'main', '--xbox', paths['xbox'],
        '--codxe-patch', paths['codxe_patch'], '--budget', args.budget, *(['--stream-above', TIGHT_STREAM_KB] if size > PROVEN else []), *(['--allow-too-large'] if args.allow_too_large else []), '--reverb', args.reverb, *(['--extra', *[e.resolve() for e in args.extra]] if args.extra else []), quiet=True, share=(5, 85))
    work = builds/f'v{n}'; report = json.loads((work/'report.json').read_text())
    for kind, items in {**report['failed'], **{'not found: '+k: v for k, v in report['missing'].items()}}.items():
        line = f'{kind}: {", ".join(map(str, items[:6]))}'; print('  ' + line); tell('reason', line)
    if report['failed']: stop(f'the map did not convert completely. See {work/"report.json"}')
    image = args.preview.resolve() if args.preview else loading_screen(folder, name, work)
    if image is None: print('  no loading screen found, so the map has a black loading screen and no preview. Add one with --preview')
    # Every map gets a loading screen. Without one the game draws its missing texture pattern while the map loads.
    loading = image
    if loading is None:
        from PIL import Image
        loading = work/'loading_black.png'; Image.new('RGB', (64, 64), (8, 8, 8)).save(loading)
    video = folder/(name + '_load.bik')
    add('xbox', [paths['xbox']/(LOADING + '.ff')])
    script(TOOLS/'loading.py', work/name, paths['xbox']/(LOADING + '.ff'), loading, *(['--video', video] if video.is_file() else []))
    out = args.out.resolve(); out.mkdir(parents=True, exist_ok=True)
    menu = paths['codxe_patch'].with_name('patch_ui.ff')
    if menu.is_file(): add('xbox', [menu])
    elif image: print('  warning: there is no patch_ui.ff beside CodXe\'s patch.ff, so the preview is made for the newest CodXe')
    tell('progress', 93)
    script(TOOLS/'export.py', work/name, out, *(['--patch-ui', menu] if menu.is_file() else []), '--title', title, '--author', args.author, '--version', args.map_version,
        '--description', args.description, *(['--image', image] if image else []), *(['--crop', args.crop] if args.crop else []))
    tell('progress', 100)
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
l = sub.add_parser('list', help='list the maps in a folder, and whether they fit on a real console'); l.set_defaults(go=list_maps); l.add_argument('folder', type=Path)
c = sub.add_parser('convert', help='convert one or more maps'); c.set_defaults(go=convert)
c.add_argument('map', type=Path, nargs='+', help="a mod folder, a folder of mod folders, or a map's main .ff")
c.add_argument('--title'); c.add_argument('--author', default=''); c.add_argument('--map-version', default=''); c.add_argument('--description', default='')
c.add_argument('--preview', type=Path, help='image for the map list'); c.add_argument('--crop', help='x,y,w,h of the preview')
c.add_argument('--extra', type=Path, nargs='*', default=[], help='more fast files the mod loads')
c.add_argument('--budget', type=int, default=178, help='memory limit in MB. 207 is proven on a real console')
c.add_argument('--allow-too-large', action='store_true', help='also convert maps that are too large for a real console')
c.add_argument('--reverb', choices=('auto', 'keep'), default='auto', help='auto removes echo that was copied unchanged from a stock map')
c.add_argument('--out', type=Path, default=ROOT/'output')
u = sub.add_parser('update', help='download and install the newest release from GitHub'); u.add_argument('--check', action='store_true', help='only say whether there is one')
u.set_defaults(go=lambda a: updater.check_cli(a))
import updater      # here, because it imports this module


def main(argv=None):
    argv = sys.argv[1:] if argv is None else argv
    if FROZEN and argv[:1] == ['--script']:      # the packaged program is also the Python that runs the tools
        sys.path[:0] = [str(Path(argv[1]).parent), *os.environ['PYTHONPATH'].split(os.pathsep)]
        sys.argv = argv[1:]; runpy.run_path(argv[1], run_name='__main__'); return
    import blackops      # imports this module too
    blackops.add_commands(sub)
    args = p.parse_args(argv); args.go(args)


if __name__ == '__main__': main()
