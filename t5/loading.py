#!/usr/bin/env python3
"""loading.py MOD_FOLDER MAP_NAME OUT_FOLDER --stock MOVIE.bik [--image PICTURE]
Write <map>_load.bik, which the console plays while the map loads, and preview.dds, its picture in the map list.

The author's own movie is kept when it is no heavier than the game's. The console never gets past a larger one, so that
becomes a still picture, as does the author's preview picture when there is no movie. The map only starts when the movie
ends, so a long one is cut to the length of the game's own. A map with neither gets the stock movie.
"""
import argparse, io, re, struct, sys, zipfile
from pathlib import Path
from PIL import Image

HERE = Path(__file__).resolve().parent
sys.path[:0] = [str(HERE), str(HERE.parent/'tools/source-driven')]
from bink import still
from bo1.iwi import decode, ARGB, XRGB, DXT1, DXT3, DXT5

WIDTH, HEIGHT, FRAMES, RATE = 1280, 720, 30, 1300_000       # the limits of the game's own movies: a second, bytes a second
PREVIEW = 512
SECONDS = 30              # of the game's own movies


def plays(movie):
    """Is this a movie the console can keep up with?"""
    if len(movie) < 44 or movie[:4] != b'BIKi': return False
    size, frames, _, _, w, h, rate, per = struct.unpack_from('<8I', movie, 4)
    if not frames or not rate or not per: return False
    return w <= WIDTH and h <= HEIGHT and rate <= FRAMES*per and size*rate <= RATE*frames*per


def shorten(movie, seconds=SECONDS):
    """The start of a movie, unchanged when it is no longer than this. Frames only build on earlier ones, so the rest can go."""
    _, frames, _, _, w, h, rate, per, flags, tracks = struct.unpack_from('<10I', movie, 4); keep = seconds*rate//per
    if frames <= keep: return movie
    table = 44 + 12*tracks; at = struct.unpack_from(f'<{keep+1}I', movie, table); start = table + 4*(keep+1); moved = (at[0] & ~1) - start
    ends = [a & ~1 for a in at]; body = movie[ends[0]:ends[-1]]
    head = struct.pack('<4s10I', movie[:4], start + len(body) - 8, keep, max(b - a for a, b in zip(ends, ends[1:])), keep, w, h, rate, per, flags, tracks)
    return head + movie[44:table] + struct.pack(f'<{keep+1}I', *(a - moved for a in at)) + body       # the lowest bit marks a key frame


def frame(path):
    """The picture in the middle of a movie, which is past any fade in. None when it cannot be read."""
    import av
    with open(path, 'rb') as f: head = f.read(12)
    if len(head) < 12: return None
    middle = struct.unpack_from('<I', head, 8)[0] // 2       # av does not know how many frames a Bink movie has
    try:
        with av.open(str(path)) as video:
            shown = None
            for n, f in enumerate(video.decode(video=0)):
                shown = f
                if n >= middle: break
            return shown and shown.to_image().convert('RGB')
    except (av.FFmpegError, IndexError): return None


def picture(data):
    """An .iwi file as an image, or None for a format that pictures do not come in."""
    try: w, h, fmt, _, cube, pixels = decode(data, 2)
    except (ValueError, struct.error): return None
    if cube: return None
    if fmt in (DXT1, DXT3, DXT5):
        kind = {DXT1: 1, DXT3: 2, DXT5: 3}[fmt]; blocks = ((w+3)//4)*((h+3)//4)
        return Image.frombytes('RGBA', (w, h), pixels[:blocks*(8 if kind == 1 else 16)], 'bcn', kind).convert('RGB')
    if fmt in (ARGB, XRGB): return Image.frombytes('RGBA', (w, h), pixels[:4*w*h], 'raw', 'BGRA').convert('RGB')


def arena_pictures(folder, name):
    """The picture that mod.arena names for the map, which can be called anything."""
    blocks = [b for f in sorted(folder.glob('*.arena')) for b in re.findall(r'\{(.*?)\}', f.read_text('latin1'), re.S)]
    fields = [{k.lower(): v.lower() for k, v in re.findall(r'^\s*"?(\w+)"?\s+"(.*?)"', b, re.M)} for b in blocks]
    return [f['loadscreen'] for f in fields if f.get('map') == name.lower() and f.get('loadscreen')]


def own_picture(folder, name):
    """The author's picture of the map. Like the game, a later archive's files win over an earlier one's."""
    names = dict.fromkeys((name.lower(), name.lower().removeprefix('zombie_')))       # some leave zombie_ out
    wanted = [p + n for n in names for p in ('preview_', 'loadscreen_', 'menu_')] + arena_pictures(folder, name); found = {}
    for archive in sorted(folder.glob('*.iwd')):
        with zipfile.ZipFile(archive) as z:
            for n in z.namelist():
                p = Path(n.lower())
                if p.suffix == '.iwi' and p.stem in wanted: found[p.stem] = z.read(n)
    for p in folder.glob('images/*.iwi'):
        if p.stem.lower() in wanted: found[p.stem.lower()] = p.read_bytes()
    return next((i for i in (picture(found[w]) for w in wanted if w in found) if i), None) or screenshot(folder)


def screenshot(folder):
    """The first one the author took in the game, which it saves in a folder of the mod."""
    for p in sorted(folder.glob('screenshots/*.jpg')):
        try: return Image.open(p).convert('RGB')
        except OSError: pass


def preview(image):
    """A DXT1 .dds file with one level."""
    out = io.BytesIO(); image.resize((PREVIEW, PREVIEW), Image.Resampling.LANCZOS).save(out, format='DDS', pixel_format='DXT1')
    dds = bytearray(out.getvalue()); struct.pack_into('<I', dds, 8, 0x81007); struct.pack_into('<I', dds, 20, PREVIEW*PREVIEW//2); struct.pack_into('<I', dds, 28, 1)
    return bytes(dds)


def make(folder, name, stock, chosen=None):
    """(movie, preview picture or None, what was used)"""
    path = next((p for p in sorted(folder.rglob('*')) if p.name.lower() == f'{name.lower()}_load.bik' and p.is_file()), None)
    movie = path.read_bytes() if path else b''
    image = chosen or own_picture(folder, name)
    if not chosen and plays(movie):
        short = shorten(movie)
        return short, image or frame(path), "the author's movie" + (f', cut to {SECONDS} seconds as the map waits for it' if short is not movie else '')
    screen = chosen or (frame(path) if path else None) or image
    if screen is None: return stock.read_bytes(), None, "Kino der Toten's, as the map has none"
    return still(screen), image or screen, 'a picture' if chosen or not path else "a picture from the author's movie, which is too heavy for the console"


if __name__ == '__main__':
    p = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    p.add_argument('folder', type=Path); p.add_argument('name'); p.add_argument('out', type=Path)
    p.add_argument('--as', dest='new', help='the name of the converted map, when it is another')
    p.add_argument('--stock', type=Path, required=True); p.add_argument('--image', type=Path)
    a = p.parse_args(); chosen = None
    if a.image:
        chosen = picture(a.image.read_bytes()) if a.image.suffix.lower() == '.iwi' else Image.open(a.image).convert('RGB')
        if chosen is None: sys.exit(f'{a.image} cannot be read as a picture')
    movie, image, used = make(a.folder, a.name, a.stock, chosen)
    (a.out/((a.new or a.name) + '_load.bik')).write_bytes(movie); listed = a.out/'preview.dds'
    if image: listed.write_bytes(preview(image))
    else: listed.unlink(missing_ok=True)       # of an earlier conversion
    print('> loading screen: ' + used + ('' if image else '. No picture for the map list. Add one with --preview'))
