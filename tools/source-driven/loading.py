"""loading.py MAP_DIR TEMPLATE_LOAD.ff IMAGE [--video VIDEO.bik]
Write <map>_load.ff and <map>_load.bik, the loading screen of a map, from the author's picture or video.

The game loads <map>_load.ff before the map. It is the retail file of the stock map with the picture replaced.
"""
import argparse, io, json, os, struct, subprocess, sys
from dataclasses import replace
from pathlib import Path
from PIL import Image
from bink import still
from t4.graph import Zone, require
from t4.helpers import helper
from t4.writer import fastfile, replay, store
from t4_iwi import DXT1, decode_iwi

ZONES = Path('.cache/zones')
PICTURE = 'loadscreen_zombie_factory'


def picture(path):
    if path.suffix.lower() != '.iwi': return Image.open(path).convert('RGB')
    raw = path.read_bytes(); w, h, fmt, _, _, pixels = decode_iwi(raw, 2)
    if raw[4] in (11, 12, 13):
        kind = {11: 1, 12: 2, 13: 3}[raw[4]]
        return Image.frombytes('RGBA', (w, h), pixels[:w*h//2 if kind == 1 else w*h], 'bcn', kind).convert('RGB')
    require(raw[4] in (1, 2), 'unsupported loading screen format')
    return Image.frombytes('RGBA', (w, h), pixels[:4*w*h], 'raw', 'BGRA').convert('RGB')


def tiled(image):
    """1024x1024 DXT1 in the console's memory order."""
    dds = io.BytesIO(); image.resize((1024, 1024), Image.Resampling.LANCZOS).save(dds, format='DDS', pixel_format='DXT1')
    linear = dds.getvalue()[128:]; exe = helper('TextureEncode')
    job = struct.pack('<5I?', len(linear), 1024, 1024, DXT1, 1, False) + linear + bytes(4)
    out = subprocess.run([exe] if exe.suffix != '.dll' else ['dotnet', exe], input=job, stdout=subprocess.PIPE, check=True).stdout
    base, nt, np = struct.unpack_from('<3I', out)
    return out[12:12+nt], out[12+nt:12+nt+np]


def zone(folder, template, image):
    name = folder.name; index = {os.path.normcase(k): v for k, v in json.loads((ZONES/'index.json').read_text()).items()}
    h = index[os.path.normcase(template.resolve())]['zone']; z = Zone(ZONES/(h+'.zone'), ZONES/(h+'.jsonl'))
    texture, pixels = tiled(image); new = {}
    def text(span, value): b = value.encode() + b'\0'; new[span] = replace(span, data=b, size=len(b), count=len(b))
    shown = next(a for a in z.assets if a.name == PICTURE)
    at = {s.typ: s for s in shown.spans}
    require(at['unsigned char'].size == len(pixels) and bytes(at['D3DTexture'].data)[4:] == texture[4:], 'unexpected template picture')
    new[at['unsigned char']] = replace(at['unsigned char'], data=pixels); text(at['XString'], 'loadscreen_' + name)
    marker = next(a for a in z.assets if a.name == template.stem)
    text(next(s for s in marker.spans if s.typ == 'XString'), name + '_load')
    out = folder/(name + '_load.ff'); store(out, fastfile(replay(z, lambda s: new.get(s, s))[1], 6))
    seen = folder.parent/'load.jsonl'
    subprocess.run(['node', 'tools/oat-xenon/schema/observe.mjs', 'T4Xenon', out, seen], check=True, stdout=subprocess.DEVNULL)
    made = Zone(out, seen); seen.unlink()
    require([a.kind for a in made.roots] == [a.kind for a in z.roots] and 'loadscreen_' + name in [a.name for a in made.assets], 'loading zone')


if __name__ == '__main__':
    p = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    p.add_argument('map', type=Path); p.add_argument('template', type=Path); p.add_argument('image', type=Path)
    p.add_argument('--video', type=Path, help="the author's own loading video")
    a = p.parse_args(); folder = a.map.resolve(); image = picture(a.image)
    zone(folder, a.template, image)
    video = a.video.read_bytes() if a.video else b''
    if video[:4] == b'BIKi' and struct.unpack_from('<I', video, 20)[0] <= 1280 and struct.unpack_from('<I', video, 24)[0] <= 720 and len(video) <= 64 << 20: print("> Using the author's loading video")
    else: video = still(image)
    store(folder/(folder.name + '_load.bik'), video)
