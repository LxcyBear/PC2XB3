"""Checks that need no game files. Run: python3 -m unittest discover tests"""
import importlib.util, io, struct, sys, tempfile, unittest, zlib
from unittest import mock
from types import SimpleNamespace
from pathlib import Path
ROOT = Path(__file__).resolve().parents[1]
sys.path[:0] = [str(ROOT), str(ROOT/'tools/source-driven'), str(ROOT/'tools/oat-xenon'), str(ROOT/'t5')]
from PIL import Image
from map_listing import CREDIT, listing
from t4.graph import Ref, Span
from t4.textures import ARGB, DXT1, DXT5, complete, halve
from t4.writer import Writer
import blackops, crash_report, pc2xb3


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


class BlackOps(unittest.TestCase):
    def test_key_is_only_taken_whole(self):
        with tempfile.TemporaryDirectory() as d:
            f = Path(d)/'key.txt'
            for text, good in (('ab'*32 + '\n', True), ('ab'*31, False), ('key: ' + 'ab'*32, False)):
                f.write_text(text); self.assertEqual(blackops.read_key(f), 'ab'*32 if good else None)
            self.assertIsNone(blackops.read_key(Path(d)/'none.txt'))

    def test_missing_files_are_named(self):
        with tempfile.TemporaryDirectory() as d:
            d = Path(d); (d/'main').mkdir(); (d/'main/iw_00.iwd').touch(); (d/'BlackOps.exe').touch()
            state = {n: (s, t) for n, s, t in blackops.prerequisites({'pc': d, 'xbox': d})}
            self.assertEqual(state['PC Black Ops'][0], 'OK')
            self.assertEqual(state['Xbox 360 Black Ops'][0], 'MISSING'); self.assertIn('common_zombie.ff', state['Xbox 360 Black Ops'][1])
            self.assertEqual(state['Zone key file'], ('MISSING', 'file not chosen'))

    def test_the_patch_wins_over_the_map_and_the_map_over_the_mod(self):
        with tempfile.TemporaryDirectory() as d:
            for n in ('mod', 'zombie_x', 'zombie_x_patch', 'other'): (Path(d)/(n + '.ff')).touch()
            self.assertEqual([f.stem for f in blackops.sources(Path(d)/'zombie_x.ff')], ['zombie_x_patch', 'zombie_x', 'mod'])

    def test_a_name_that_another_map_has(self):
        with tempfile.TemporaryDirectory() as d:
            out = Path(d); name = lambda n, t: blackops.free_name(n, t, out)
            def made(n, t): (out/n).mkdir(); (out/n/'map.arena').write_text(blackops.arena(n, dict(longname=t)))
            self.assertEqual(name('zombie_test', 'DATA'), 'zombie_test'); made('zombie_test', 'DATA')
            self.assertEqual(name('zombie_test', 'DATA'), 'zombie_test')
            self.assertEqual(name('zombie_test', 'Jungle Pyramid V2'), 'zombie_jungle_pyramid_v2'); made('zombie_jungle_pyramid_v2', 'Jungle Pyramid V2')
            self.assertEqual(name('zombie_test', 'Jungle Pyramid V2'), 'zombie_jungle_pyramid_v2')
            self.assertEqual(name('zombie_test', 'Jungle  Pyramid: V2'), 'zombie_jungle_pyramid_v2_2')
            self.assertFalse(blackops.unplayable(name('zombie_test', 'A very long title that goes on and on')))
            self.assertEqual(name('zombie_test', '\u2605'), 'zombie_test_2')

    def test_rename_a_map(self):
        from bo1.rename import Rename
        r = Rename('zombie_test', 'zombie_new')
        for old, new in {'maps/zombie_test.d3dbsp': 'maps/zombie_new.d3dbsp', 'zombie_test': 'zombie_new', 'vision/zombie_test.vision': 'vision/zombie_new.vision',
                         'sp/configstrings/configstrings_pc_zombie_test_zom.csv': 'sp/configstrings/configstrings_pc_zombie_new_zom.csv',
                         'maps/zombie_test_fx.gsc': None, 'maps/zombie_testmap.gsc': None, 'menu_map_zombie_test': None}.items():
            self.assertEqual(r.name(old.encode()), (new or old).encode())
        self.assertEqual(r.script(b'maps\\zombie_test_fx::main(); a = maps\\zombie_test::go; zombie_test_go(); if(level.script == "zombie_test") x("menu_map_zombie_test");'),
                         b'maps\\zombie_test_fx::main(); a = maps\\zombie_new::go; zombie_test_go(); if(level.script == "zombie_new") x("menu_map_zombie_test");')

    @unittest.skipIf(blackops.unbuilt(), 'needs T5Zone, which setup builds')
    def test_block_lengths_do_not_cross_the_read_buffer(self):
        import os, random, subprocess
        ring, noise, amount = 0x60000, random.Random(1).randbytes(0xBFC0*12), 20000
        env = {**os.environ, 'T5_ZONE_KEY': '11'*32}
        run = lambda *a: subprocess.run([str(blackops.zone_tool()), *map(str, a)], env=env, check=True, capture_output=True)
        with tempfile.TemporaryDirectory() as d:
            zone, ff, back = (Path(d)/n for n in ('a.zone', 'a.ff', 'b.zone'))
            for _ in range(20):         # change how much of one piece compresses until a length lands on the edge
                data = bytes(36) + noise[:amount] + bytes(0xBFC0 - amount) + noise[0xBFC0:]
                zone.write_bytes(struct.pack('>I', len(data) - 36) + data[4:]); run('encode', zone, ff, 'test')
                out, at, near = ff.read_bytes(), 0x13C, ring
                while at < ring + 0xC000:
                    if ring - 4 < at < ring: break
                    if abs(at + 2 - ring) < abs(near): near = at + 2 - ring
                    at += 4 + struct.unpack_from('>I', out, at)[0]
                else: amount -= near; continue
                break
            else: self.fail('no length reached the edge')
            self.assertEqual(out[at:ring], bytes(ring - at))
            self.assertTrue(0 < struct.unpack_from('>I', out, ring)[0] < 0xC000)
            run('decode', ff, back); self.assertEqual(back.read_bytes(), zone.read_bytes())

    def test_a_gun_without_its_partner_is_kept(self):
        from bo1.build import drop_partners
        from bo1.graph import Ref, Span
        text = lambda s: Span('XString', 4, 1, len(s) + 1, 1, len(s) + 1, s + b'\0')
        def gun(alt, left):
            body = Span('WeaponDef', 4, 4, 1, 0x600, 0x600, bytes(0x56a) + b'\1' + bytes(0x95), refs=[Ref(0x590, text(left))])
            return Span('WeaponVariantDef', 4, 4, 1, 0x20, 0x20, bytes(0x20), refs=[Ref(8, body), Ref(0x14, text(alt))])
        lost, g = [], gun(b'gl_zm', b'tmplh_zm')
        drop_partners(g, {'gl_zm'}.__contains__, lost.append)
        self.assertEqual((lost, g.string(0x14), g.child(8).string(0x590), g.child(8).data[0x56a]), (['tmplh_zm'], b'gl_zm', b'', 0))
        lost, g = [], gun(b'', b'tmplh_zm')
        drop_partners(g, {'tmplh_zm'}.__contains__, lost.append)
        self.assertEqual((lost, g.child(8).data[0x56a]), ([], 1))

    def test_only_what_nothing_uses_is_left_out(self):
        from types import SimpleNamespace
        from bo1.build import unused
        from bo1.graph import KINDS, Asset, Ref, Span
        zone = SimpleNamespace(label='test')
        def asset(kind, name, *uses):
            return Asset(zone, KINDS.index(kind), name, [Span(kind, 4, 4, 1, 4*len(uses) or 4, 4*len(uses) or 4, bytes(4*len(uses) or 4), refs=[Ref(4*i, u) for i, u in enumerate(uses)])])
        shown, lost = asset('image', 'shown'), asset('image', 'lost'); both = asset('image', 'both')
        wall, old = asset('material', 'wall', shown, both), asset('material', 'old', lost, both)
        world, prop = asset('gfxworld', 'map', wall), asset('xmodel', 'prop', old)
        named, joined = asset('xmodel', 'named_by_script'), asset('xmodel', 'zombie_body_3')
        everything = [shown, lost, both, wall, old, world, prop, named, joined]
        gone = unused(everything, lambda a: a, {b'named_by_script', b'zombie_body_'})
        self.assertEqual({a.name for a in gone}, {'prop', 'old', 'lost'})

    def test_heavy_models_get_simpler_versions(self):
        from bo1.detail import VERTEX, add_levels
        from bo1.graph import Ref, Span
        n = 24; points = [(x*4.0, y*4.0, 0.0) for y in range(n+1) for x in range(n+1)]         # a flat sheet
        verts = b''.join(VERTEX.pack(*p, 1.0, 255, 255, 255, 255, p[0]/96, p[1]/96, 7, 7) for p in points)
        quads = [y*(n+1)+x for y in range(n) for x in range(n)]
        tris = b''.join(struct.pack('<6H', q, q+1, q+n+1, q+1, q+n+2, q+n+1) for q in quads); count = 2*n*n
        def model(lods=1):
            rigid = Span('XRigidVertList', 4, 4, 1, 12, 12, struct.pack('<4HI', 0, len(points), 0, count, 0xffffffff))
            surfs = Span('XSurface', 4, 4, 1, 68, 68, struct.pack('<4H60x', 1, 0, len(points), count), refs=[
                Ref(32, Span('GfxPackedVertex', 6, 16, len(points), 32, len(verts), verts)), Ref(40, rigid), Ref(12, Span('XSurfaceTri16', 5, 16, count, 6, len(tris), tris))])
            h = bytearray(252); h[6] = 1; struct.pack_into('<f2HI', h, 40, 3000.0, 1, 0, 0x80000000); struct.pack_into('<f', h, 188, 60.0); struct.pack_into('<H', h, 216, lods)
            return Span('XModel', 4, 4, 1, 252, 252, bytes(h), refs=[Ref(32, surfs), Ref(36, Span('Material*', 4, 4, 1, 4, 4, bytes(4))), Ref(220, Span('XModelHighMipBounds', 4, 4, 1, 16, 16, bytes(16)))])
        self.assertIsNone(add_levels(model(), 5)); self.assertIsNone(add_levels(model(2), 500))      # few copies; has some already
        old = model(); m = add_levels(old, 500); surfs = m.child(32)
        self.assertEqual((m.data[6], struct.unpack_from('<H', m.data, 216)[0], surfs.count, m.child(36).count, m.child(220).size), (3, 3, 3, 3, 48))
        self.assertEqual([struct.unpack_from('<f2H', m.data, 40 + 32*i) for i in range(3)], [(480.0, 1, 0), (1440.0, 1, 1), (3000.0, 1, 2)])
        kept = [struct.unpack_from('<2H', surfs.data, 68*i + 4) for i in range(3)]
        self.assertEqual(kept[0], (len(points), count)); self.assertLessEqual(kept[1][1], count*.4); self.assertLessEqual(kept[2][1], count*.12)
        for i, (v, t) in enumerate(kept):
            index = struct.unpack(f'<{3*t}H', surfs.child(68*i + 12).data); self.assertLess(max(index), v)
            self.assertEqual(surfs.child(68*i + 40).data[2:4], struct.pack('<H', v))
            corners = [VERTEX.unpack_from(surfs.child(68*i + 32).data, 32*k)[:3] for k in range(v)]
            self.assertEqual([f(p[k] for p in corners) for k in (0, 1) for f in (min, max)], [0, 96, 0, 96])      # the outline stays
        self.assertEqual((old.data[6], old.child(32).count), (1, 1))

    def test_collision_tree_children_keep_their_order(self):
        from bo1.fields import convert
        out = convert('cLeafBrushNode_s', struct.pack('<BxhIffHH', 1, 0, 0x8033601, 283.5, 894.0, 70, 256))
        self.assertEqual(bytes(out), struct.pack('>BxhIffHH', 1, 0, 0x8033601, 283.5, 894.0, 70, 256))

    def test_sound_lengths_and_loops(self):
        from bo1 import sounds
        pcm = sounds.decode(sounds.ADPCM, 24000, 1, 0, bytes(262 * 4))       # four silent blocks that do not say their length
        self.assertEqual(len(pcm), 4 * 512 * 2 * 2)
        name = Span('XString', 4, 1, 1, 6, 6, b'a.wav\0')
        s = Span('LoadedSound', 4, 4, 1, 60, 60, bytes(60), refs=[Ref(0, name)])
        x = sounds.SoundSource().silence(s, 'test'); v = struct.unpack('>15I', x.data)
        self.assertEqual((v[2], v[8], v[10], v[13]), (1024, sounds.XMA, 0, len(x.refs[2].target.data)))
        self.assertEqual((x.string(0), len(x.refs[1].target.data)), (b'a.xm4', 4 * v[11]))

    def test_image_pack(self):
        from bo1 import textures
        self.assertEqual(textures.split(1024, 1024, 11, textures.DXT1), [128, 32, 8])       # as the stock ones
        self.assertEqual(textures.split(512, 512, 10, textures.DXT5), [64, 16, 4, 4])
        self.assertEqual(textures.split(1024, 64, 11, textures.DXT5), [32])
        self.assertEqual(textures.split(64, 64, 7, textures.DXT1), [])
        big, small = b'b' * 8192, b's' * 4096
        with tempfile.TemporaryDirectory() as d:
            pack = textures.ImagePack(Path(d)/'m.pak')
            self.assertEqual([pack.add(big + small, [2]), pack.add(big + big, [2]), pack.add(big + small, [2])], [0, 2, 0])
            pack.close(); b = (Path(d)/'m.pak').read_bytes(); self.assertEqual(len(list(Path(d).iterdir())), 1)
        h = struct.unpack_from('>7I4I4H', b)
        self.assertEqual(h[3:], (4, 2048, 2048, 1, 7, 1, 11, 3, 4, 2, 4, 4))
        read = lambda i: b[h[7+i]*2048:][:h[11+i]*2048]
        self.assertEqual([read(i) for i in range(4)], [big, small, big, big])

    def test_compressed_images_are_copied_as_they_are(self):
        from bo1 import textures
        with tempfile.TemporaryDirectory() as d:
            d = Path(d); other = textures.ImagePack(d/'dlc.pak'); other.add(b'x' * 8192, [1])
            self.assertEqual(other.copy([(b'L' * 2048, 1), (b'S' * 6144, 0)]), 2); other.close()
            source = textures.TextureSource(); source.pack = textures.ImagePack(d/'m.pak'); source.pack.add(b'y' * 4096, [])
            extra = textures.PackedImages(None, None, d/'dlc.pak'); source.extra = [extra]
            with (d/'dlc.pak').open('rb') as f: h = struct.unpack('>7I4I4H', f.read(52))
            extra.starts, extra.counts = h[7:11], h[11:]
            x = bytearray(156); x[144] = 2; struct.pack_into('>I', x, 92, 3 << 24 | 3); struct.pack_into('>I', x, 104, 3 << 24 | 2)
            out = source.copy(Span('GfxImage', 0, 4, 1, 52, 52, bytes(52)), extra, Span('GfxImage', 0, 4, 1, 156, 156, bytes(x)))
            self.assertEqual([struct.unpack_from('>I', out.data, at)[0] for at in (92, 104)], [3 << 24 | 2, 3 << 24 | 1])
            source.pack.close(); b = (d/'m.pak').read_bytes(); h = struct.unpack_from('>7I3I3H', b)
            self.assertEqual(h[10:], (2, 0x8001, 3)); self.assertEqual([b[s*2048:s*2048+1] for s in h[7:10]], [b'y', b'L', b'S'])

    def test_sound_pack(self):
        from bo1 import sounds
        a, b = b'a' * 4096, b'b' * 2048
        source = sounds.SoundSource(); s = Span('StreamedSound', 4, 4, 1, 8, 8, bytes(8), refs=[Ref(0, Span('XString', 4, 1, 1, 6, 6, b'a.wav\0'))])
        for k, d in (('a', a), ('b', b), ('a', a)): x = source.streamed(s, k, 2, 1, 100, d)
        self.assertEqual(x.data[8:].hex(), '00001000' '00000064' '03000000' 'bb80' '02' '01')
        self.assertEqual(len(source.pack_data), 2)          # the same audio is stored once
        source.plan[s] = x; f = Span('SoundFile', 4, 4, 1, 8, 8, bytes(8), refs=[Ref(0, s)])
        alias = Span('snd_alias_t', 4, 4, 2, 84, 168, bytes(168), refs=[Ref(84 + 16, f)])
        flags = struct.unpack('>42I', source.aliases(alias, struct.pack('>42I', *[0xffff7fff] * 42)))
        self.assertEqual((flags[5], flags[21 + 5]), (0xffff7fff, 0xffffbfff))       # loaded became streamed
        pack = sounds.pack_file(source.pack_data); head = struct.unpack_from('>9I', pack)
        self.assertEqual((head[0], *head[3:]), (0x70616b32, 2, 2048, 2048, 0, 1, 3))
        self.assertEqual((pack[head[7]*2048:][:4096], pack[head[8]*2048:]), (a, b))
        self.assertEqual(len(sounds.pack_file([])), 2048)

    def test_arena_values_stay_on_one_line(self):
        text = blackops.arena('zombie_x', dict(longname='The "Best"\nMap', author=''))
        self.assertIn('longname\t\t"The Best Map"', text); self.assertNotIn('author', text)
        with tempfile.TemporaryDirectory() as d:
            (Path(d)/'map.arena').write_text(text); self.assertEqual(pc2xb3.arena_title(Path(d), 'zombie_x'), 'The Best Map')

    def test_own_versions_of_stock_scripts(self):
        import struct
        from collections import Counter
        from types import SimpleNamespace as N
        from bo1.build import Build, KINDS, script_text
        def raw(name, text, order):
            z = zlib.compress(text); body = text if name.endswith('.atr') else struct.pack(order + 'II', len(text), len(z)) + z + b'\0'
            return N(name=name, header=N(refs=[N(at=8, target=N(data=body))]))
        b = Build.__new__(Build); b.own_scripts, b.log = {}, Counter()
        kind = KINDS.index('rawfile'); b.base_assets = {(kind, 'maps/_a.gsc'): raw('maps/_a.gsc', b'main()\n{\n}\n\0', '>')}
        self.assertEqual(script_text(raw('x.atr', b'anim\0', '<'), '<'), b'anim\0')
        b.keep_script('maps/_a.gsc', script_text(raw('maps/_a.gsc', b'// same\r\nmain()\r\n{\r\n}\0', '<'), '<')); self.assertEqual(b.own_scripts, {})
        b.keep_script('maps/_A.gsc', b'main()\n{\n\tb();\n}\0'); self.assertEqual(b.own_scripts, {'maps/_a.gsc': b'main()\n{\nb();\n}\n'})

    def test_added_levels(self):
        from bo1.textures import add_levels, BLOCKS, COMPRESSED, DXN
        one = lambda v: bytes([v, v]) + bytes(6)         # a block of one value of an alpha, red or green channel
        color = bytes.fromhex('00f800f800000000')        # a red block
        for fmt in COMPRESSED:
            size = BLOCKS[fmt][1]; block = one(200) + one(40) if fmt == DXN else (b'\xff' * 8 + color)[-size:]
            levels, data = add_levels(128, 64, fmt, block * (32 * 16))
            self.assertEqual((levels, len(data) // size), (8, 512 + 128 + 32 + 8 + 2 + 1 + 1 + 1))
            half = data[512 * size:][:size]
            if fmt == DXN: self.assertEqual((half[0], half[8]), (200, 40))
            else: self.assertEqual(half[-8:-6], color[:2])

    def test_simpler_shaders(self):
        from bo1.build import simpler
        self.assertEqual(simpler('mc_l_sm_b0c0d0n0s0_hero')[:2], ['mc_l_sm_b0c0n0s0_hero', 'mc_l_sm_b0c0d0n0_hero'])
        self.assertEqual(simpler('mc_l_sm_a0c0'), ['mc_l_sm_b0c0'])
        self.assertEqual(simpler('l_sm_r0c0n0_b1c1'), []); self.assertEqual(simpler('wc_effect'), []); self.assertEqual(simpler('mc_l_r0c0'), ['mc_l_sm_r0c0'])

    def test_title_from_the_map_files(self):
        with tempfile.TemporaryDirectory() as d:
            f = Path(d)/'zombie_x.ff'; (Path(d)/'mod.arena').write_text('{\n\tmap\t"zombie_x"\n\tlongname\t"MOD_LEVEL_X_CAPS"\n}')
            self.assertEqual(blackops.own_title(f), 'X')
            f.write_bytes(bytes(12) + zlib.compress(b'\xffzombie_x\0MOD_LEVEL_X_CAPS\0\xff\xff^1Map X\0MOD_LEVEL_X_CAPS\0Other\0MOD_LEVEL_Y\0'))
            self.assertEqual(blackops.own_title(f), 'Map X')

    def test_title_from_the_mod_folder(self):
        with tempfile.TemporaryDirectory() as d:
            for folder, title in ('BabelTower', 'Babel Tower'), ('apartment', 'Apartment'), ("Clippy's World", "Clippy's World"), ('mods', 'X'):
                f = Path(d)/folder/'zombie_x.ff'; f.parent.mkdir(); f.with_name('mod.ff').write_bytes(b'')
                self.assertEqual(blackops.own_title(f), title)
            f.with_name('mod.arena').write_text('{\n\tmap\t"zombie_x"\n\tlongname\t"KOWMOD_ZOMBIE_X_CAPS"\n}\n')      # a text no file has
            self.assertEqual(blackops.own_title(f), 'X')


class BlackOpsLoading(unittest.TestCase):
    def setUp(self):
        spec = importlib.util.spec_from_file_location('bo1_loading', pc2xb3.ROOT/'t5/loading.py')
        self.m = importlib.util.module_from_spec(spec); spec.loader.exec_module(self.m)
        self.folder = tempfile.TemporaryDirectory(); self.addCleanup(self.folder.cleanup); self.d = Path(self.folder.name)
        self.stock = self.d/'stock.bik'; self.stock.write_bytes(b'stock')

    def head(self, width=1280, height=720, rate=30, size=10**6, frames=300):
        return struct.pack('<4s10I', b'BIKi', size, frames, 0, frames, width, height, rate, 1, 0, 0)

    def test_only_movies_the_console_keeps_up_with(self):
        self.assertTrue(self.m.plays(self.head()))
        for heavy in (dict(width=1920, height=1080), dict(rate=60), dict(size=10**8), dict(frames=0)): self.assertFalse(self.m.plays(self.head(**heavy)), heavy)
        self.assertFalse(self.m.plays(b'')); self.assertFalse(self.m.plays(b'BIKf' + self.head()[4:]))

    def test_long_movies_are_cut(self):
        def movie(count, rate=2):
            body = [bytes([n])*(n+1)*2 for n in range(count)]; at = 44 + 12 + 4*(count+1); table = []
            for b in body: table.append(at | (not table)); at += len(b)
            return struct.pack('<4s10I', b'BIKi', at-8, count, max(map(len, body)), count, 1280, 720, rate, 1, 0, 1) + b'soundtrack!!' + struct.pack(f'<{count+1}I', *table, at) + b''.join(body)
        self.assertEqual(self.m.shorten(movie(90)), movie(60))
        for n in (60, 10): self.assertEqual(self.m.shorten(movie(n)), movie(n))

    def test_picture_with_a_shorter_name_then_a_screenshot(self):
        colour = lambda: self.m.own_picture(self.d, 'zombie_x').resize((1, 1)).getpixel((0, 0))
        self.assertIsNone(self.m.own_picture(self.d, 'zombie_x'))
        (self.d/'screenshots').mkdir(); (self.d/'screenshots/shot0000.jpg').write_bytes(b'broken')
        Image.new('RGB', (64, 64), (0, 0, 0)).save(self.d/'screenshots/shot0001.jpg'); self.assertEqual(colour(), (0, 0, 0))
        (self.d/'images').mkdir(); iwi = struct.pack('<3s3B3H4x8I', b'IWi', 13, 1, 2, 8, 8, 1, *[48+256]*8)
        (self.d/'images/preview_x.iwi').write_bytes(iwi + bytes((40, 80, 200, 255))*64); self.assertEqual(colour(), (200, 80, 40))
        (self.d/'images/menu_zombie_x.iwi').write_bytes(iwi + bytes((0, 0, 255, 255))*64); self.assertEqual(colour(), (255, 0, 0))

    def test_picture_that_the_arena_names(self):
        (self.d/'images').mkdir(); iwi = struct.pack('<3s3B3H4x8I', b'IWi', 13, 1, 2, 8, 8, 1, *[48+256]*8)
        (self.d/'images/omega_preview.iwi').write_bytes(iwi + bytes((40, 80, 200, 255))*64); self.assertIsNone(self.m.own_picture(self.d, 'zombie_x'))
        (self.d/'mod.arena').write_text('{\n\tmap\t"zombie_y"\n\tloadscreen\t"other"\n}\n{\n\tmap\t"zombie_x"\n\tloadscreen\t"Omega_preview"\n}\n')
        self.assertEqual(self.m.own_picture(self.d, 'zombie_x').getpixel((0, 0)), (200, 80, 40))

    def test_the_middle_of_a_movie_is_past_its_fade_in(self):
        import av
        class Frame:
            def __init__(self, n): self.n = n
            def to_image(self): return Image.new('RGB', (1, 1), (self.n, 0, 0))
        class Video:
            streams = SimpleNamespace(video=[SimpleNamespace(frames=0)])         # what av says of a Bink movie
            def __enter__(self): return self
            def __exit__(self, *_): pass
            def decode(self, video): return map(Frame, range(100))
        (self.d/'a.bik').write_bytes(self.head(frames=100))
        with mock.patch.object(av, 'open', lambda _: Video()): self.assertEqual(self.m.frame(self.d/'a.bik').getpixel((0, 0)), (50, 0, 0))

    def test_movie_then_picture_then_stock(self):
        self.assertEqual(self.m.make(self.d, 'zombie_x', self.stock)[:2], (b'stock', None))
        colour = lambda image: image.resize((1, 1)).getpixel((0, 0))
        (self.d/'images').mkdir(); iwi = struct.pack('<3s3B3H4x8I', b'IWi', 13, 1, 2, 8, 8, 1, *[48+256]*8) + bytes((40, 80, 200, 255))*64
        (self.d/'images/preview_zombie_x.iwi').write_bytes(iwi)
        movie, image, _ = self.m.make(self.d, 'zombie_x', self.stock)
        self.assertEqual((movie[:4], colour(image)), (b'BIKi', (200, 80, 40)))
        (self.d/'Video').mkdir(); (self.d/'Video/Zombie_X_load.bik').write_bytes(self.head())
        self.assertEqual(self.m.make(self.d, 'zombie_x', self.stock)[0], self.head())
        heavy = self.m.still(Image.new('RGB', (1280, 720), (10, 200, 10))); heavy = heavy[:28] + struct.pack('<I', 60) + heavy[32:]
        (self.d/'Video/Zombie_X_load.bik').write_bytes(heavy)
        movie, image, _ = self.m.make(self.d, 'zombie_x', self.stock)
        self.assertTrue(self.m.plays(movie)); self.assertEqual(colour(image), (200, 80, 40))
        dds = self.m.preview(image); self.assertEqual((dds[:4], dds[84:88], len(dds)), (b'DDS ', b'DXT1', 128 + 512*256))


class Window(unittest.TestCase):
    def test_each_game_opens_its_own_menu(self):
        import tkinter, gui
        look, gui.App.look_for_update = gui.App.look_for_update, lambda self: None
        try: app = gui.App()
        except tkinter.TclError as e: self.skipTest(f'no display: {e}')
        finally: gui.App.look_for_update = look
        try:
            app.withdraw(); self.assertIsNone(app.menu); menus = []
            for game, folders in zip(gui.GAMES, ({'pc', 'xbox', 'codxe_patch', 'sdk'}, {'pc', 'xbox', 'key', 'dlc', 'sdk'})):
                app.open(game); app.update_idletasks(); menus.append(app.menu)
                self.assertEqual((app.menu.game, set(app.menu.paths)), (game, folders))
                self.assertLessEqual(app.menu.go.winfo_rooty() + app.menu.go.winfo_reqheight(), app.winfo_rooty() + app.winfo_height())
                app.choose(); self.assertIsNone(app.menu)
            app.open(gui.GAMES[0]); self.assertIs(app.menu, menus[0])
            menus[0].process = object(); menus[0].refresh(); self.assertEqual(str(menus[0].switch.cget('state')), 'disabled'); menus[0].process = None
        finally: app.destroy()


if __name__ == '__main__':
    unittest.main()
