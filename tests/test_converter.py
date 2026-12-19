"""Checks that need no game files. Run: python3 -m unittest discover tests"""
import sys, tempfile, unittest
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

    def test_title_from_mod_arena(self):
        with tempfile.TemporaryDirectory() as d:
            (Path(d)/'mod.arena').write_text('{\n\tmap "mak"\n\tlongname "MENU_LEVEL_MAK"\n}\n{\n\tmap\t"my_map"\n\tlongname\t"My Map"\n}\n')
            self.assertEqual(pc2xb3.arena_title(Path(d), 'my_map'), 'My Map')
            self.assertEqual(pc2xb3.arena_title(Path(d), 'mak'), 'mak')


if __name__ == '__main__':
    unittest.main()
