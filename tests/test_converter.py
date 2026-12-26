"""Checks that need no game files. Run: python3 -m unittest discover tests"""
import io, struct, sys, tempfile, unittest
from unittest import mock
from types import SimpleNamespace
from pathlib import Path
ROOT = Path(__file__).resolve().parents[1]
sys.path[:0] = [str(ROOT), str(ROOT/'tools/source-driven'), str(ROOT/'tools/oat-xenon')]
from PIL import Image
from map_listing import CREDIT, listing
from t4.graph import Ref, Span
from t4.textures import ARGB, DXT1, DXT5, complete, halve
from t4.writer import Writer
import crash_report, pc2xb3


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


class SmallLevels(unittest.TestCase):
    def test_left_out_levels_are_made(self):
        blocks = lambda n: max(1, (512 >> n)//4)**2
        nine = b''.join(bytes([n])*8*blocks(n) for n in range(9))
        data, levels = complete(nine, 512, 512, DXT1, 9)
        self.assertEqual((levels, len(data)), (10, len(nine) + 8)); self.assertEqual(data[:len(nine)], nine); self.assertEqual(data[-8:], bytes([8])*8)
        data, levels = complete(nine[:8*sum(map(blocks, range(4)))], 512, 512, DXT1, 4)
        self.assertEqual((levels, len(data)), (10, 8*sum(map(blocks, range(10)))))
        data, levels = complete(bytes([100])*(8*4*4 + 4*2*4), 8, 4, ARGB, 2)
        self.assertEqual((levels, len(data), set(data)), (4, (32 + 8 + 2 + 1)*4, {100}))

    def test_complete_images_are_kept(self):
        data = bytes(8*sum(max(1, (64 >> n)//4)**2 for n in range(7)))
        self.assertEqual(complete(data, 64, 64, DXT1, 7), (data, 7))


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
            state = {n[0]: n for n in pc2xb3.prerequisites({'pc': d/'pc'})}
            self.assertEqual(state['PC World at War'][1:3], ('MISSING', 'zone/english/code_post_gfx.ff'))
            self.assertEqual(state['Xbox 360 World at War'][1:3], ('MISSING', 'folder not chosen'))
            (d/'pc/zone/english/code_post_gfx.ff').touch()
            self.assertEqual({n[0]: n[1] for n in pc2xb3.prerequisites({'pc': d/'pc'})}['PC World at War'], 'OK')

    def test_missing_downloadable_maps_are_explained(self):
        with tempfile.TemporaryDirectory() as d:
            d = Path(d)
            for n in pc2xb3.XBOX_FILES:
                if n != 'nazi_zombie_sumpf': (d/(n + '.ff')).touch()
            self.assertEqual(pc2xb3.missing_files('xbox', d), [('nazi_zombie_sumpf.ff', 'DLC: Map Pack 2 (Shi No Numa)')])
            self.assertEqual(pc2xb3.lacking('xbox', d), 'nazi_zombie_sumpf.ff (DLC: Map Pack 2 (Shi No Numa))')


class MapProblems(unittest.TestCase):
    def test_files_of_the_wrong_kind_are_named(self):
        with tempfile.TemporaryDirectory() as d:
            f = Path(d)/'a.ff'
            for head, words in ((b'IWffu100\x83\x01\0\0', None), (b'IWffu100\0\0\x01\x83', 'Xbox 360'), (b'IWffu100\xd9\x01\0\0', 'Black Ops'), (b'<html>404 not', 'damaged'), (b'', 'damaged')):
                f.write_bytes(head); why = pc2xb3.map_problems(f)
                self.assertEqual(len(why), 1 if words else 0, head)
                if words: self.assertIn(words, why[0])
            f.unlink(); self.assertIn('cannot be opened', pc2xb3.map_problems(f)[0])


class FailureLogs(unittest.TestCase):
    def test_a_log_holds_the_reason_and_nothing_private(self):
        with tempfile.TemporaryDirectory() as d, mock.patch.object(crash_report, 'FOLDER', Path(d)/'crashes'), mock.patch.dict('os.environ', USERNAME='someone'):
            text = crash_report.build([('Good map', 'Done', dict(console=['converting Good map'])), ('Example (nazi_zombie_x)', 'Failed', dict(
                console=['reading C:\\Users\\someone\\mods\\x\\x.ff', 'mail a.b@example.com'], error='ValueError: bad', reasons=['texture y is not in the map']))])
            for _ in range(2): path = crash_report.save(text)
            self.assertEqual(len(list((Path(d)/'crashes').iterdir())), 2)
            saved = path.read_text('utf8'); self.assertIn('- Good map: Done', saved); self.assertIn('converting Good map', saved); self.assertIn('texture y is not in the map', saved); self.assertIn('ValueError: bad', saved)
            self.assertNotIn('someone', saved); self.assertNotIn('example.com', saved)

    def test_an_older_error_is_not_mixed_in(self):
        with tempfile.TemporaryDirectory() as d, mock.patch.object(crash_report, 'ROOT', Path(d)):
            f = Path(d)/'.cache/last-error.txt'; f.parent.mkdir(); f.write_text('old')
            self.assertEqual(crash_report.last_error(f.stat().st_mtime + 5), ''); self.assertEqual(crash_report.last_error(f.stat().st_mtime), 'old')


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

    def build(self, named=(), stock=(), roles=None):
        b = object.__new__(self.m.Build)
        b.sources = [SimpleNamespace(by_key={k: None for k in named})]; b.g = {k: k for k in stock}
        b.by = {}; b.sub = {}; b.absent = set(); b.roles = roles or {}; b.tex = SimpleNamespace(own=lambda n: False, index={})
        return b

    def test_a_model_that_was_never_shipped_is_the_empty_model(self):
        b = self.build([(5, 'weapon_gone')], [(5, 'void')])
        self.assertEqual(b.substitute((5, 'weapon_gone')), ((5, 'void'), 'stock')); self.assertEqual(b.absent, {(5, 'weapon_gone')})
        self.assertEqual(b.substitute((5, 'not_named_by_the_map')), (None, 'missing'))

    def test_a_missing_picture_is_replaced_by_its_use(self):
        stock = [(9, n) for n in ('$gray', '$identitynormalmap', '$black')]
        b = self.build(stock=stock, roles={'a_col': 2, 'a_nml': 5, 'a_spc': 8, 'odd': 11})
        for name, stand_in in (('a_col', '$gray'), ('a_nml', '$identitynormalmap'), ('a_spc', '$black')):
            self.assertEqual(b.substitute((9, name)), ((9, stand_in), 'stock')); self.assertEqual(b.sub[name], stand_in)
        self.assertEqual(b.substitute((9, 'odd')), (None, 'missing'))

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
