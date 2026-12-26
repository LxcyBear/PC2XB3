"""Give a map another name, for maps by different authors that share one.

The game finds a map's parts by its name: its world, entities, main scripts, vision and table of strings. Those are renamed, and
the scripts' own mentions of them. Everything else keeps its name, as only the map's own files point at it.
"""
import re
import struct
import zlib
from dataclasses import replace
from .graph import KINDS, Asset

RAWFILE = KINDS.index('rawfile')


class Rename:
    def __init__(self, old, new):
        o = re.escape(old.encode()); self.new = new.encode()
        self.names = re.compile(rb'(?i)(maps/|clientscripts/|vision/|)' + o + rb'(\.d3dbsp|\.gsc|\.csc|\.vision|)')
        self.table = re.compile(rb'(?i)(.*/configstrings_\w+?_)' + o + rb'(_\w+\.csv)')
        self.calls = re.compile(rb'(?i)\b((?:maps|clientscripts)[\\/])' + o + rb'(?=\s*(?:::|;|\.d3dbsp|\.gsc|\.csc))')
        self.quoted = re.compile(rb'(?i)"' + o + rb'"')

    def name(self, text):
        m = self.names.fullmatch(text) or self.table.fullmatch(text)
        return m[1] + self.new + m[2] if m else text

    def script(self, text):
        return self.quoted.sub(lambda _: b'"' + self.new + b'"', self.calls.sub(lambda m: m[1] + self.new, text))

    def zone(self, z):
        """Rename in a PC zone, and return how many names and scripts changed."""
        changed = 0; made = {}
        for a in z.assets:
            if a.external: continue
            for r in a.header.refs:
                if isinstance(r.target, Asset) or r.target.typ != 'XString' or r.at is None: continue
                old = bytes(r.target.data[r.delta:]).split(b'\0', 1)[0]; new = self.name(old)
                if new == old: continue
                if new not in made: made[new] = replace(r.target, data=new + b'\0', size=len(new)+1, count=len(new)+1, refs=[], owner=None)
                r.target, r.delta, r.packed, r.slot = made[new], 0, False, False; changed += 1
            a.name = self.name(a.name.encode('latin1')).decode('latin1')
            if a.kind == RAWFILE and a.name.lower().endswith(('.gsc', '.csc')): changed += self.body(a)
        return changed

    def body(self, a):
        """Rename in the packed text of a script."""
        r = next((r for r in a.header.refs if r.at == 8), None)
        if r is None: return 0
        old = zlib.decompress(bytes(r.target.data)[8:]); new = self.script(old)
        if new == old: return 0
        packed = zlib.compress(new); body = struct.pack('<II', len(new), len(packed)) + packed + b'\0'
        r.target = replace(r.target, data=body, size=len(body), count=len(body), owner=None); r.delta, r.packed, r.slot = 0, False, False
        head = bytearray(a.header.data); struct.pack_into('<I', head, 4, len(body) - 1); a.header.data = bytes(head)
        return 1
