"""Checks that need no game files. Run: python3 -m unittest discover tests"""
import io, struct, sys, tempfile, unittest
from types import SimpleNamespace
from pathlib import Path
ROOT = Path(__file__).resolve().parents[1]
sys.path[:0] = [str(ROOT), str(ROOT/'tools/source-driven'), str(ROOT/'tools/oat-xenon')]
from PIL import Image
from map_listing import CREDIT, listing
from t4.graph import Ref, Span
from t4.textures import DXT1, DXT5, halve
from t4.writer import Writer
import pc2xb3


class Textures(unittest.TestCase):
    def test_halve_keeps_colour_and_size(self):
        for fmt, size in ((DXT1, 512*512//2), (DXT5, 512*512)):
            block = (b'\xff\xff\0\0\0\0\0\0' if fmt == DXT5 else b'') + b'\x00\xf8\x00\xf8\0\0\0\0'      # solid red
            out = halve(block*(size//len(block)), 512, 512, fmt)
            self.assertEqual(len(out), size//4)
            image = Image.frombytes('RGBA', (256, 256), out, 'bcn', 1 if fmt == DXT1 else 3)
            self.assertEqual(image.getextrema(), ((255, 255), (0, 0), (0, 0), (255, 255)))

    def test_small_images_are_kept(self):
        self.assertIsNone(halve(bytes(256*256//2), 256, 256, DXT1))


class Geometry(unittest.TestCase):
    def test_identical_vertices_are_stored_once(self):
        vertices = lambda fill: Span('GfxPackedVertex', 4, 16, 2, 32, 64, bytes([fill])*64)
        root = lambda *v: Span('Root', 4, 4, 1, 4*len(v), 4*len(v), bytes(4*len(v)), refs=[Ref(4*i, x) for i, x in enumerate(v)])
        a, b, c = vertices(1), vertices(1), vertices(2)
        w = Writer(); w.copy(root(a, b, c))
        self.assertEqual(w.addresses[a], w.addresses[b])
        self.assertNotEqual(w.addresses[a], w.addresses[c])
        self.assertEqual(w.shared, 64)


class Listing(unittest.TestCase):
    def test_author_text_comes_first(self):
        with tempfile.TemporaryDirectory() as d:
            folder = Path(d).resolve()/'example'; folder.mkdir()
            listing(folder, 'example', 'Example', 'Mapped by Someone', 'Someone', version='1.2')
            self.assertIn(f' description "Mapped by Someone. Version 1.2. {CREDIT}"', (folder/'map.arena').read_text())

    def test_preview_sizes(self):
        with tempfile.TemporaryDirectory() as d:
            picture = Path(d)/'p.png'; Image.new('RGB', (640, 480), 'red').save(picture)
            for size in ((512, 512), (512, 256)):
                folder = Path(d).resolve()/str(size[1])/'example'; folder.mkdir(parents=True)
                listing(folder, 'example', 'Example', '', capture=picture, size=size)
                with Image.open(folder/'preview.dds') as image: self.assertEqual(image.size, size)

    def test_title_from_mod_arena(self):
        with tempfile.TemporaryDirectory() as d:
            (Path(d)/'mod.arena').write_text('{\n\tmap "mak"\n\tlongname "MENU_LEVEL_MAK"\n}\n{\n\tmap\t"my_map"\n\tlongname\t"My Map"\n}\n')
            self.assertEqual(pc2xb3.arena_title(Path(d), 'my_map'), 'My Map')
            self.assertEqual(pc2xb3.arena_title(Path(d), 'mak'), 'mak')


    def test_console_name_file(self):
        import json
        with tempfile.TemporaryDirectory() as d:
            folder = Path(d).resolve()/'example'; folder.mkdir()
            listing(folder, 'example', 'Example', 'Text')
            self.assertEqual(json.loads((folder/'map.json').read_text())['name'], 'Example')


class Folders(unittest.TestCase):
    def test_maps_are_found_in_mod_folders(self):
        with tempfile.TemporaryDirectory() as d:
            for name in ('one/one.ff', 'one/mod.ff', 'one/one_load.ff', 'one/one_patch.ff', 'one/localized_one.ff', 'two/b.ff', 'two/a.ff'):
                f = Path(d)/name; f.parent.mkdir(exist_ok=True); f.touch()
            self.assertEqual([m.stem for m in pc2xb3.maps_in(Path(d))], ['one', 'a', 'b'])
            self.assertEqual([m.stem for m in pc2xb3.maps_in(Path(d)/'one')], ['one'])


class Prerequisites(unittest.TestCase):
    def test_missing_files_are_named(self):
        with tempfile.TemporaryDirectory() as d:
            d = Path(d); (d/'pc/zone/english').mkdir(parents=True); (d/'pc/main').mkdir(); (d/'pc/main/iw_00.iwd').touch()
            (d/'pc/zone/english/common.ff').touch()
            state = {n: (s, t) for n, s, t in pc2xb3.prerequisites({'pc': d/'pc'})}
            self.assertEqual(state['PC World at War'], ('MISSING', 'not found: code_post_gfx.ff'))
            self.assertEqual(state['Xbox 360 World at War'], ('MISSING', 'folder not chosen'))
            (d/'pc/zone/english/code_post_gfx.ff').touch()
            self.assertEqual({n: s for n, s, _ in pc2xb3.prerequisites({'pc': d/'pc'})}['PC World at War'], 'OK')


class Sizes(unittest.TestCase):
    def test_ratings(self):
        with tempfile.TemporaryDirectory() as d:
            for mb, rating in ((100, 'OK'), (220, 'WARNING'), (400, 'TOO LARGE')):
                f = Path(d)/f'map{mb}.ff'; f.write_bytes(b'IWffu100' + bytes(4) + __import__('zlib').compress(struct.pack('<I', mb << 20) + bytes(100)))
                self.assertAlmostEqual(pc2xb3.unpacked(f), mb)
                self.assertEqual(pc2xb3.size_rating(f)[0], rating, mb)


class CodXe(unittest.TestCase):
    def test_patch_is_found_in_old_and_new_layouts(self):
        for place in ('game/_codxe/zone', '_codxe/games/t4/zone'):
            with tempfile.TemporaryDirectory() as d:
                d = Path(d).resolve(); (d/'game').mkdir(); patch = d/place/'patch.ff'
                self.assertIsNone(pc2xb3.find_patch(d/'game'))
                patch.parent.mkdir(parents=True); patch.touch()
                self.assertEqual(pc2xb3.find_patch(d/'game'), patch)


class Maps(unittest.TestCase):
    """build_map reads the zone index when it is loaded, so its rules are tested from a folder with an empty one."""
    @classmethod
    def setUpClass(cls):
        import os
        here = os.getcwd()
        with tempfile.TemporaryDirectory() as d:
            (Path(d)/'.cache/zones').mkdir(parents=True); (Path(d)/'.cache/zones/index.json').write_text('{}')
            os.chdir(d)
            try: import build_map
            finally: os.chdir(here)
        cls.m = build_map

    def test_every_map_keeps_its_own_lightmaps(self):
        def image(name, size, xenon=False):
            load = SimpleNamespace(data=struct.pack('<BB3HII', 1, 2, 8, 8, 1, 21, size))
            return SimpleNamespace(name=name, external=False, zone=SimpleNamespace(xenon=xenon), header=SimpleNamespace(child=lambda at: load))
        self.assertTrue(self.m.embedded(image('*lightmap0_primary', 256)))
        self.assertTrue(self.m.embedded(image('$outdoor', 256)))
        self.assertFalse(self.m.embedded(image('$identitynormalmap', 256)))
        self.assertFalse(self.m.embedded(image('brick_c', 0)))

    def test_only_copied_reverb_is_removed(self):
        clean = lambda t: self.m.REVERB.sub(rb'//\g<0>', t)
        copied = b'\tsetAmbientRoomReverb ("outside","stoneroom", 1, 0.65);\r\n'; own = b'\tsetAmbientRoomReverb ("outside","cave", 1, 0.3);\r\n'
        self.assertEqual(clean(copied + own), b'//' + copied + own)


class LoadingVideo(unittest.TestCase):
    def test_both_frames_show_the_picture(self):
        import av
        from PIL import ImageChops, ImageStat
        from bink import still
        picture = Image.linear_gradient('L').resize((1280, 720)).convert('RGB'); picture.paste((200, 30, 60), (0, 0, 640, 360))
        with av.open(io.BytesIO(still(picture))) as video: frames = [f.to_image() for f in video.decode(video=0)]
        self.assertEqual([f.size for f in frames], [(1280, 720)]*2)
        for f in frames: self.assertLess(max(ImageStat.Stat(ImageChops.difference(f, picture)).mean), 4)


if __name__ == '__main__':
    unittest.main()
