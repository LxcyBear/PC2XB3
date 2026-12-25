"""The Black Ops half of PC2XB3: the same steps as the World at War half, with this game's files and tools.

  bo1 setup --pc PC_GAME --xbox XBOX_GAME --key KEY_FILE [--sdk XBOX_360_SDK]      once
  bo1 check                                                   is everything in place?
  bo1 list FOLDER                                             maps found in a folder
  bo1 convert MAP [MAP ...] [--title T --author A]            a mod folder or its map .ff
"""
import hashlib, json, os, re, shutil, struct, sys, zlib
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path
import pc2xb3
from pc2xb3 import AUDIO, EXE, ROOT, arena_title, file_hash, find_sdk, lacking, maps_in, missing_for_setup, nearby, run, script, stop, tell, unpacked

T5 = ROOT/'t5'
CONFIG = ROOT/'pc2xb3-bo1.json'
CACHE = ROOT/'.cache/bo1'
OUTPUT = ROOT/'output/Black Ops'
OBSERVERS = T5/'schema/prebuilt'
# Zones the game loads before every zombies map, then the ones that lend compiled shaders and stock assets.
BASE = ('common_zombie', 'code_post_gfx')
STOCK = ('zombie_pentagon', 'zombie_theater', 'flashpoint', 'mp_duga')
SHADERS = ('mp_hanoi', 'mp_crisis', 'common_mp', 'mp_radiation', 'int_escape', 'mp_russianbase', 'creek_1', 'rebirth', 'pow')      # opened for a map with shaders the others lack
# The console plays <map>_load.bik while a map loads and waits forever without one. This one is for maps with
# no movie or picture of their own.
LOADING = 'zombie_theater_load.bik'
CREDIT = 'Converted Using PC2XB3 made by Lxcy'      # as in tools/source-driven/map_listing.py
FOLDERS = (('pc', 'PC Black Ops', 'The folder with BlackOps.exe, main and zone'),
           ('xbox', 'Xbox 360 Black Ops', 'The extracted game: default.xex, common_zombie.ff and so on'),
           ('key', 'Zone key file', 'A text file with the 64 character key that Xbox 360 Black Ops fast files are locked with'),
           ('dlc', 'Rezurrection (optional)', 'The extracted Xbox 360 download, with zombie_moon.ff and so on: pictures of the newer perks'),
           ('sdk', 'Xbox 360 SDK (optional)', "Needed for the map authors' own sounds"))
# The Rezurrection download: Moon has the pictures of PhD Flopper, Stamin-Up, Deadshot and Mule Kick, and the World at War
# maps have others that custom maps use. Each with the image pack its pictures are in.
DLC = {'zombie_moon.ff': 'img_dlc5.pak', **{f'zombie_cod5_{n}.ff': 'img_dlc1.pak' for n in ('asylum', 'factory', 'sumpf', 'prototype')}}
ENCODER = 'bo1-encoder.exe'         # made from the SDK by setup: World at War's stream encoder with 8 KB blocks
NO_SOUND = ("warning: without the Xbox 360 SDK, the map authors' own sounds are silent. Stock sounds still work. "
            'Run setup again with --sdk to include them')
# Unpacked size in MB of the largest map's PC fast files that has run, in Xenia (Kowloon).
PROVEN = 277
# The most memory in MB a converted map has needed and still run (Blacksite Omega). CoD Xe makes the room: without
# its smaller first streaming buffer the game has about 137.
MEMORY = 179


PROJECTS = (T5/'T5Zone', ROOT/'tools/source-driven/TextureEncode')


def helper(project):
    """A helper program: ready made in a release, built by setup in a copy that runs from source."""
    ready = ROOT/'bin'/(project.name + EXE)
    return ready if ready.is_file() else project/'bin/Release/net8.0'/(project.name + EXE)


def zone_tool(): return helper(PROJECTS[0])


def unbuilt(): return [p for p in PROJECTS if not helper(p).is_file()]


def read_key(path):
    """The key as text, or None when the file does not hold one."""
    try: text = Path(path).read_text('utf8').strip()
    except (OSError, UnicodeDecodeError): return None
    return text if re.fullmatch('[0-9a-fA-F]{64}', text) else None


def settings():
    if not CONFIG.exists(): stop('run setup for Black Ops first')
    return {k: Path(v) for k, v in json.loads(CONFIG.read_text('utf8')).items()}


def missing_files(key, folder):
    """(file, where it comes from) for every file that a chosen folder lacks. key is the folder's name in FOLDERS."""
    names, where = dict(pc=(['BlackOps.exe'], 'the PC game'), xbox=([n + '.ff' for n in BASE + STOCK + SHADERS] + [LOADING], 'the game disc'),
                        dlc=([*DLC, *dict.fromkeys(DLC.values())], 'DLC: Rezurrection')).get(key, ([], ''))
    return [(n, where) for n in names if not (folder/n).is_file()]


def pc_game(folder):
    if not folder: return 'folder not chosen', 'Press Browse and choose the folder that holds BlackOps.exe, main and zone'
    bad = lacking(folder, ['BlackOps.exe'])
    if not bad: return ('', '') if list((folder/'main').glob('*.iwd')) else (f'not found in {folder}: main/*.iwd, the game\'s textures and sounds', 'Verify the game\'s files in Steam, or install it again')
    right = nearby(folder, 'BlackOps.exe')
    return bad, f'The right folder looks like {right}. Press Browse and choose that one' if right else 'This is not the Black Ops folder. Choose the one that holds BlackOps.exe, main and zone'


def xbox_game(folder):
    if not folder: return 'folder not chosen', 'Press Browse and choose the folder of the extracted Xbox 360 game, with default.xex and common_zombie.ff'
    bad = lacking(folder, [n + '.ff' for n in BASE + STOCK + SHADERS] + [LOADING])
    if not bad: return '', ''
    if (folder/'common_zombie.ff').is_file(): return bad, 'The game was not extracted completely. Extract the disc again'
    right = nearby(folder, 'common_zombie.ff')
    if right: return bad, f'The right folder looks like {right}. Press Browse and choose that one'
    if folder.is_dir() and any(p.suffix.lower() == '.iso' for p in folder.iterdir()): return bad, 'This folder has a disc image (.iso). Extract it first, then choose the folder with default.xex and common_zombie.ff'
    return bad, 'This is not the extracted Xbox 360 game. Choose the folder with default.xex and common_zombie.ff. The PC version\'s files do not work here'


def prerequisites(paths):
    """(name, 'OK', 'MISSING' or 'WARNING', detail, what to do) for everything a conversion needs. paths may lack entries."""
    def need(name, bad, fix='', fine=''): return name, 'MISSING' if bad else 'OK', bad or fine, fix if bad else ''
    pc, xbox, key, dlc, sdk = (paths.get(k) for k in ('pc', 'xbox', 'key', 'dlc', 'sdk'))
    found = [need('Converter tools', *pc2xb3.tools_missing((('PIL', 'Pillow'),), ['node'] + (['dotnet'] if unbuilt() else []), [OBSERVERS/n for n in ('T5.wasm', 'T5Xenon.wasm')])),
             need('PC Black Ops', *pc_game(pc), str(pc)), need('Xbox 360 Black Ops', *xbox_game(xbox), str(xbox))]
    bad = 'file not chosen' if not key else f'not found: {key}' if not key.is_file() else '' if read_key(key) else 'the file must hold the 64 character key and nothing else'
    found.append(need('Zone key file', bad, 'Press Browse and choose a text file with only the 64 character key (0-9 and A-F) in it'))
    if dlc: found.append(need('Rezurrection', lacking(dlc, [*DLC, *dict.fromkeys(DLC.values())]), 'Choose the folder of the extracted Xbox 360 Rezurrection download, or leave the box empty', str(dlc)))
    else: found.append(('Rezurrection', 'WARNING', 'not chosen, so perks and other things from the downloadable maps have plain pictures', 'Optional. Choose the folder of your extracted Xbox 360 Rezurrection download'))
    found.append(pc2xb3.sound_encoder(sdk, (AUDIO/ENCODER).is_file(), 'silent'))
    used = settings() if CONFIG.exists() else {}
    if not used: bad = 'not done yet'
    elif any(paths.get(k) and os.path.normcase(paths[k]) != os.path.normcase(v) for k, v in used.items()): bad = 'the folders have changed since the last setup'
    elif os.path.normcase(dlc or '') != os.path.normcase(used.get('dlc', '')): bad = 'the Rezurrection folder has changed since the last setup'
    elif unbuilt() or not all((used['xbox']/(n + '.ff')).is_file() and all(p.is_file() for p in stock_files(used['xbox']/(n + '.ff'))) for n in BASE + STOCK + SHADERS): bad = 'not complete'
    else: bad = ''
    yield from pc2xb3.finish(found, need('Setup', bad, 'Press Configure Tool'))


def map_problems(f):
    """Why a map cannot be converted, as far as its files tell before trying."""
    out = pc2xb3.map_problems(f, [f, *(p for p in sources(f) if p != f)], 473)
    if unplayable(f.stem): out.append(f'The game cannot start a map called {f.stem}. Names have up to 31 letters, digits and _')
    return out


def unplayable(name): return len(name) > 31 or not re.fullmatch(r'\w+', name)


def has_encoder(sdk): return (sdk/'lib/x64/vs2010/xmaencoder.lib').is_file()


def observer_id(family):
    return hashlib.sha256((OBSERVERS/(family + '.wasm')).read_bytes()).hexdigest()[:8]


def stock_files(f):
    """Where the unpacked copy of a console fast file and its layout are kept."""
    name = f'{f.stem}-{file_hash(f)[:12]}'
    return CACHE/'zones'/(name + '.zone'), CACHE/'zones'/f'{name}-{observer_id("T5Xenon")}.jsonl'


def observe(family, source, out):
    """Write the layout of a zone. It appears under its name only when it is complete."""
    part = out.with_name(f'{out.name}.part'); part.unlink(missing_ok=True)
    run('node', T5/'schema/observe.mjs', family, source, part, OBSERVERS, quiet=True)
    part.replace(out)


def read_stock(f):
    zone, layout = stock_files(f); zone.parent.mkdir(parents=True, exist_ok=True)
    if not zone.is_file():
        part = zone.with_name('part-' + zone.name)
        run(zone_tool(), 'decode', f, part, quiet=True); part.replace(zone)
    if not layout.is_file(): observe('T5Xenon', zone, layout)
    return zone, layout


def read_pc(f):
    layout = CACHE/'zones'/f'{f.stem}-{file_hash(f)[:12]}-{observer_id("T5")}.jsonl'; layout.parent.mkdir(parents=True, exist_ok=True)
    if not layout.is_file(): observe('T5', f, layout)
    return f, layout


def use_key(paths):
    """Hand the key to T5Zone through the environment, so it is never on a command line, in a log or in the settings."""
    key = read_key(paths['key'])
    if not key: stop(f'{paths["key"]} does not hold a Black Ops zone key')
    os.environ['T5_ZONE_KEY'] = key


def setup(args):
    paths = dict(pc=args.pc.resolve(), xbox=args.xbox.resolve(), key=args.key.resolve())
    if args.dlc: paths['dlc'] = args.dlc.resolve()
    missing = missing_for_setup(prerequisites(dict(paths, sdk=args.sdk or find_sdk())))
    if missing: stop('setup cannot start yet. Missing:\n' + missing)
    use_key(paths)
    for project in unbuilt(): print('building', project.name, flush=True); run('dotnet', 'build', '-c', 'Release', project, quiet=True)
    sdk = args.sdk or find_sdk()
    if sdk and not (AUDIO/ENCODER).exists():
        if not has_encoder(sdk): stop(f'{sdk} has no lib/x64/vs2010/xmaencoder.lib. Reinstall the Xbox 360 SDK with its Windows x64 libraries')
        AUDIO.mkdir(parents=True, exist_ok=True); print('making', ENCODER, flush=True)
        script(ROOT/'tools/oat-xenon/xma/build_encoder.py', sdk.resolve(), AUDIO/ENCODER, '--stream', '--block-kb', '8', quiet=True)
    elif not (AUDIO/ENCODER).exists(): print(NO_SOUND)
    print('reading the stock game files', flush=True)
    files = [paths['xbox']/(n + '.ff') for n in BASE + STOCK + SHADERS] + ([paths['dlc']/n for n in DLC] if args.dlc else [])
    with ThreadPoolExecutor(3) as pool:
        for f, _ in zip(files, pool.map(read_stock, files)): print('  ' + f.stem, flush=True)
    CONFIG.write_text(json.dumps({k: str(v) for k, v in paths.items()}, indent=1) + '\n', 'utf8')
    print('ready')


def check(_):
    missing = 0
    for name, state, detail, fix in prerequisites(dict(settings() if CONFIG.exists() else {}, sdk=find_sdk())):
        print(f'{name}: {state}' + (f' ({detail})' if detail else '')); missing += state == 'MISSING'
        if fix: print(f'  -> {fix}')
    if missing: stop('not ready')
    print('PC2XB3', pc2xb3.VERSION, 'is ready for Black Ops')


def sources(f):
    """The PC fast files of a map in the order the game lets them win."""
    return [p for p in (f.with_name(f.stem + '_patch.ff'), f, f.with_name('mod.ff')) if p.is_file()]


def size_rating(f):
    """('OK' or 'WARNING', reason, short text), from the unpacked size of the map's fast files."""
    try: size = sum(map(unpacked, sources(f)))
    except (OSError, struct.error, ValueError): size = 0
    if not size: return 'WARNING', 'The size of this map could not be read, so it may be too large for the console.', 'This map may be compatible.'
    says = f'Its fast files unpack to {size:.0f} MB'
    if size <= PROVEN: return 'OK', f'This map should fit. {says}, and a map of {PROVEN} MB has run in Xenia.', 'This map is compatible.'
    return 'WARNING', f'This map may be too large. {says}, and the largest that has run is {PROVEN} MB.', f'This map may be compatible. Size: {size:.0f} MB'


def list_maps(args):
    for f in maps_in(args.folder): print(f'{size_rating(f)[0]}\t{arena_title(f.parent, f.stem)}\t{f}')


def own_title(f):
    """The author's title of a map. mod.arena has it, or the name of a text in the map's fast files.
    Without one it is the name of the mod's folder, or made from the file's name."""
    title = arena_title(f.parent, f.stem)
    label = r'(?:MOD|MENU)_\w+|[A-Z\d]+(?:_[A-Z\d]+){2,}'      # MOD_TITLE, KOWMOD_ZOMBIE_KOW_CAPS
    if title != f.stem and not re.fullmatch(label, title): return title
    names = [m[2] for a in sorted(f.parent.glob('*.arena')) for m in re.finditer(r'\bmap"?\s+"(\w+)"[^{}]*?\blongname"?\s+"(\w+)"', a.read_text('latin1'), re.I) if m[1].lower() == f.stem.lower() and re.fullmatch(label, m[2])]
    for source in sources(f) if names else ():
        try: data = zlib.decompressobj().decompress(source.read_bytes()[12:])
        except (OSError, zlib.error): continue
        # A text is stored in front of its name.
        for text in re.findall(rb'([\x20-\x7e]{1,60})\0' + names[0].encode() + rb'\0', data):
            text = re.sub(r'\^\d', '', text.decode()).strip()
            if text and text.lower() != f.stem.lower(): return text       # a menu has the map's name there
    folder = f.parent.resolve().name
    if f.with_name('mod.ff').is_file() and folder.lower() not in ('mod', 'mods', 'usermaps', f.stem.lower()):
        folder = re.sub('(?<=[a-z])(?=[A-Z])', ' ', folder.replace('_', ' ')).strip()      # BabelTower
        return folder.title() if folder.islower() else folder
    return re.sub('^(zombie|zm)_', '', f.stem, flags=re.I).replace('_', ' ').strip().title() or f.stem


def convert(args):
    pc2xb3.convert_all(args, maps_in, convert_one)


def arena(name, fields):
    """map.arena, which CoD Xe's Custom Maps list reads. Values are one line without quotes."""
    clean = lambda v: re.sub(r'[\s"]+', ' ', v).strip()
    lines = [f'\t{k}\t\t"{clean(v)}"' for k, v in dict(map=name, **fields).items() if clean(v)]
    return '{\n' + '\n'.join(lines) + '\n}\n'


def convert_one(args, source):
    paths = settings(); source = source.resolve(); name = source.stem
    if not source.is_file() or source.suffix.lower() != '.ff': stop(f'{source} is not a fast file')
    if name.lower().endswith(('_load', '_patch')) or name.lower() == 'mod': stop('pass the main map fast file')
    if unplayable(name): stop(f'the game cannot start a map called {name}')
    rating, why, _ = size_rating(source)
    if rating != 'OK': print('  size warning: ' + why, flush=True)
    use_key(paths); folder = source.parent; title = args.title or own_title(source)
    print(f'converting {title}', flush=True); pc2xb3.told.clear(); tell('progress', 1)
    with ThreadPoolExecutor(3) as pool:
        pc = pool.map(read_pc, sources(source)); zones = pool.map(read_stock, [paths['xbox']/(n + '.ff') for n in BASE + STOCK + SHADERS])
        pc, zones = list(pc), list(zones)
    tell('progress', 10); work = CACHE/'maps'/name; work.mkdir(parents=True, exist_ok=True); zone = work/(name + '.zone')
    options = [x for pair in pc for x in ('--pc', *pair)]
    for i, pair in enumerate(zones): options += ['--base' if i < len(BASE) else '--stock' if i < len(BASE + STOCK) else '--shaders', *pair]
    if 'dlc' in paths:
        for n, pack in DLC.items(): options += ['--extra-images', *read_stock(paths['dlc']/n), paths['dlc']/pack]
    # Like the game, a later archive's files win over an earlier one's.
    for archive in sorted(folder.glob('*.iwd'), reverse=True): options += ['--iwd', archive]
    script(T5/'convert_zone.py', zone, name, *options, '--images', folder, '--game', paths['pc']/'main', *(['--encoder', AUDIO/ENCODER] if (AUDIO/ENCODER).is_file() else []), '--audio-cache', CACHE/'audio', '--summary', work/'summary.txt', quiet=True, share=(15, 85))
    for line in (work/'summary.txt').read_text('utf8').splitlines(): print('  ' + line, flush=True)
    with zone.open('rb') as f: needs = struct.unpack('>I', f.read(4))[0] / 2**20
    print(f'  the map needs {needs:.0f} MB of memory', flush=True)
    if needs > MEMORY: print(f'  warning: the largest map that has loaded needs {MEMORY} MB, so this one may not', flush=True)
    out = args.out.resolve()/name; out.mkdir(parents=True, exist_ok=True); part = work/(name + '.ff')
    run(zone_tool(), 'encode', zone, part, name, quiet=True); shutil.move(part, out/(name + '.ff')); zone.unlink()
    for pack in (f'{name}.pak', f'{name}_snd.all.pak', f'{name}_snd.english.pak'):       # its streamed pictures and sounds
        if (work/pack).is_file(): shutil.move(work/pack, out/pack)
        else: (out/pack).unlink(missing_ok=True)      # of an earlier conversion
    tell('progress', 93); shutil.rmtree(out/'scripts', ignore_errors=True)      # of an earlier conversion
    if (work/'scripts').is_dir(): shutil.move(work/'scripts', out/'scripts')
    script(T5/'loading.py', folder, name, out, '--stock', paths['xbox']/LOADING, *(['--image', args.preview.resolve()] if args.preview else []), quiet=True)
    text = f'{args.description.strip()} {CREDIT}'.strip()
    (out/'map.arena').write_bytes(arena(name, dict(longname=title, author=args.author, revision=args.map_version, description=text)).encode('cp1252', 'replace'))     # the game's fonts have one byte a letter
    tell('progress', 100)
    print(f'Copy the folder {name} into the usermaps folder of CoD Xe\'s Black Ops folder')


def add_commands(sub):
    """The bo1 commands of the command line tool."""
    import argparse
    game = sub.add_parser('bo1', help='the same commands for Black Ops maps', description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = game.add_subparsers(required=True)
    s = sub.add_parser('setup', help='build the helper and read the stock game files'); s.set_defaults(go=setup)
    s.add_argument('--pc', type=Path, required=True, help='PC game folder with main/ and zone/')
    s.add_argument('--xbox', type=Path, required=True, help='extracted Xbox 360 game folder with the .ff files')
    s.add_argument('--key', type=Path, required=True, help='text file with the 64 character key of the Xbox 360 fast files')
    s.add_argument('--dlc', type=Path, help='folder of the extracted Xbox 360 Rezurrection download, for pictures of the newer perks')
    s.add_argument('--sdk', type=Path, help="Xbox 360 SDK folder, for the map authors' own sounds. Found by itself when installed")
    sub.add_parser('check', help='check that everything is in place').set_defaults(go=check)
    l = sub.add_parser('list', help='list the maps in a folder'); l.set_defaults(go=list_maps); l.add_argument('folder', type=Path)
    c = sub.add_parser('convert', help='convert one or more maps'); c.set_defaults(go=convert)
    c.add_argument('map', type=Path, nargs='+', help="a mod folder, a folder of mod folders, or a map's main .ff")
    c.add_argument('--preview', type=Path, help="picture for the map list and the loading screen, instead of the author's own")
    c.add_argument('--title'); c.add_argument('--author', default=''); c.add_argument('--map-version', default=''); c.add_argument('--description', default='')
    c.add_argument('--allow-too-large', action='store_true', help='also convert maps that are too large for a real console')
    c.add_argument('--out', type=Path, default=OUTPUT)
