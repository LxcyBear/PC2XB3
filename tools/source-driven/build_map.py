"""Convert any PC World at War custom zombie map to a CodXe user map.

  build_map.py MAP.ff VERSION --title T [--description D] [--author A] [--library factory,...]

The map, its mod.ff and its _patch.ff supply the content. Stock assets come from the
user's own Xbox copy by exact identity, and anything that only exists on the PC is
converted. Nothing is stubbed: whatever can't be resolved is listed in report.json.
"""
import heapq, os, re, sys, json, zipfile, struct, subprocess, argparse, collections, time
from dataclasses import replace
from pathlib import Path, PurePosixPath
from t4.graph import Asset, Ref, Span, Zone, KINDS, require, sha
from t4.writer import SHARED, Writer, fastfile, store
from t4.textures import TextureSource
from t4.worlds import WorldEncoder
from t4.sounds import Audio, stem, name_hash, stream_hash, text
from map_listing import listing
from inventory import names

PROVEN=207     # MB: the largest map that has run on a real console (TMG Alcatraz)
LONG_SOUND=1<<20; SOUND_POOL=1600; SOUND_SPARE=64     # over ~10 s of audio streams from the pak; room for the stock zones loaded later
RUMBLES=('damage_heavy','damage_light','grenade_rumble','artillery_rumble','explosion_generic','barrel_explosion','tank_rumble','tank_fire','defaultweapon_fire','defaultweapon_melee')
ZONES=Path('.cache/zones'); INDEX={os.path.normcase(k):v for k,v in json.loads((ZONES/'index.json').read_text()).items()}
K={n:i for i,n in enumerate(KINDS)}
WORLD={12,13,14,15,17,18}
SKIP={K['menulist'],K['menu'],K['font'],K['uimap'],K['snddriverglobals'],K['aitype'],K['mptype'],K['character'],K['xmodelalias'],K['packindex'],K['gameworld_mp']}
GLOBAL=('common','code_post_gfx','patch')

def load(path):
    opened()
    r=INDEX[os.path.normcase(path)]; h=r['zone']
    return Zone(ZONES/(h+'.zone'),ZONES/(h+'.jsonl'),label=Path(path).stem)
def indexed(path):
    p=os.path.normcase(path.resolve()); require(p in INDEX and 'zone' in INDEX[p],('not indexed',p)); return p

def fname(s): return stem(s)
def embedded(a):
    """Is this an image that the map's compiler made, with its pixels in the fast file?"""
    return (a.name[0]=='*' or a.name=='$outdoor') and not a.zone.xenon and not a.external and struct.unpack('<BB3HII',a.header.child(4).data[:16])[6]>0
def digest(a):
    """Comparable content of an asset, ignoring platform encodings."""
    h=a.header; e='>' if a.zone.xenon else '<'; x=a.zone.xenon; k=KINDS[a.kind]
    refs=lambda kinds:tuple(sorted({(r.target.kind,r.target.identity[1]) for s in a.spans for r in s.refs if isinstance(r.target,Asset) and r.target.kind in kinds}))
    if k=='xmodel':
        s=next((r.target for r in h.refs if r.at==32),None)
        surf=[struct.unpack_from(e+'2H',s.data,i*s.width+2) for i in range(s.count)] if s is not None and s.typ=='XSurface' else []
        return surf,tuple(sorted({r.target.identity[1] for s in a.spans if s.typ.startswith('Material') for r in s.refs if isinstance(r.target,Asset)})),bytes(h.data[4:7])
    if k=='sound':
        out=[]
        for s in a.spans:
            if s.typ=='snd_alias_t':      # volumes, distances and so on, which authors tune
                d=bytearray(s.data)
                for r in s.refs: d[r.at:r.at+4]=bytes(4)
                rows=struct.unpack(f'{e}{len(d)//4}I',d); out.append(('p',repr([rows[i+6:i+46] for i in range(0,len(rows),46)])))
            if s.typ!='SoundFile': continue
            if s.data[0]==1: out.append(('l',fname(next(r.target.name for r in s.refs)).removeprefix(',')))
            else: out.append(('s',fname(s.string(8).decode('latin1')+'/'+s.string(12).decode('latin1'))))
        return sorted(v.split('/')[-1] for _,v in out)
    if k=='material':
        return tuple(sorted({(r.target.kind,r.target.identity[1]) for s in a.spans for r in s.refs if isinstance(r.target,Asset) and r.target.kind==9}))
    if k=='fx':
        n=struct.unpack_from(e+'3I',h.data,16) if len(h.data)>=28 else ()
        return n,refs({6,5,27})
    if k in('rawfile','stringtable','localize'):
        return tuple(bytes(s.data).rstrip(b'\0') for s in a.spans if s.typ in('XString','const char','char','unsigned char','std::uint8_t'))
    return None

def joaat(s):
    h=0
    for c in s.encode(): h=((c|32)^(33*h))&0xffffffff
    return h
MAPS={joaat(m+n):m+n for m in ('colorMap','normalMap','specularMap','detailMap') for n in ('','1','2','3','4')}
def layers(name):
    '''(family, [(blend, maps, sco)]) of a lit technique set name such as l_sm_r0c0n0_sco_b1c1'''
    m=re.fullmatch(r'((?:\w+?_)?l)_h?sm((?:_[a-z]\dc\d(?:[dnsq]\d)*(?:_sco)?)+)((?:_[a-z]+)*)',name)
    if not m: return None
    return (m[1],m[3]),[(x[1],frozenset(x[2][::2]),bool(x[3])) for x in re.finditer(r'_([a-z])\dc\d((?:[dnsq]\d)*)(_sco)?',m[2])]

# Built-in images that stand in for one that is missing, by what a material uses it for.
NEUTRAL={2:'$gray',5:'$identitynormalmap',8:'$black'}

class Build:
    def __init__(self,args):
        self.args=args; src=Path(args.map); self.name=src.stem
        self.t0=time.time()
        folder=src.parent
        # Later wins: the map, then the mod, then the patch.
        self.pc=load(src)
        self.sources=[self.pc]
        # The PC game loads the language companions of common and of the map by itself. Authors use them
        # for extra models and weapons.
        auto=[p for p in (folder/'localized_common.ff',folder/f'localized_{self.name}.ff') if p.exists() and p not in args.extra]
        for p in auto: require(os.path.normcase(p) in INDEX,(p,'not indexed'))
        for p in (*auto,*args.extra,folder/'mod.ff',folder/(self.name+'_patch.ff')):
            if os.path.normcase(p) in INDEX and p!=src: self.sources.append(load(p))
        self.pccommon=[load(indexed(args.main.parent/'zone/english'/(n+'.ff'))) for n in ('common','code_post_gfx')]
        self.globals=[load(indexed(args.codxe_patch if n=='patch' else args.xbox/(n+'.ff'))) for n in GLOBAL]
        self.library=[]                  # (name set, path, zone loaded on demand)
        for n in args.library.split(','):
            q=indexed(args.xbox/(n+'.ff'))
            self.library.append([{(K[kk],nn.lower()) for kk,nn in opened(names(INDEX[q]['zone'])) if not nn.startswith(',')},q,None])
        for f in sorted(args.xbox.glob('mp_*.ff')):     # multiplayer zones last: skies and props custom maps borrow
            q=os.path.normcase(f.resolve())
            if not f.stem.endswith('_load') and 'zone' in INDEX.get(q,{}):
                self.library.append([{(K[kk],nn.lower()) for kk,nn in opened(names(INDEX[q]['zone'])) if not nn.startswith(',')},q,None])
        self.by={}
        for z in self.sources:
            for k,a in z.by_key.items():
                if not a.external: self.by[k]=(a,z)
        self.g={}; self.streamedLoaded=set()
        for z in self.globals:
            for k,a in z.by_key.items():
                if not a.external: self.g[k]=a
        self.pcg={}
        for z in self.pccommon:
            for k,a in z.by_key.items():
                if not a.external: self.pcg.setdefault(k,a)
        self.images=set()
        self.archives=sorted(folder.glob('*.iwd'))
        self.tex=TextureSource(args.main,Path('.cache/textures'),self.archives)
        self.audio=Audio(Path('.cache/audio').resolve(),sorted(args.main.glob('*.iwd'))+self.archives,args.xbox)
        self.choice={}; self.why={}; self.missing=collections.defaultdict(set); self.modified=[]; self.sub={}; self.edits=[]; self.looseFiles=[]; self.found={}; self.need={}; self.swapped=set(); self.stateFix=0; self.roles=None; self.absent=set()
        self.enc=WorldEncoder([None],self.pc,lambda a:self.pick(a) is not None and a.identity not in self.absent)
        # In a mod folder the PC game reads scripts from the archives before the fast files. Authors update
        # them there, so the fast file often holds only an old template.
        plain=lambda b: bytes(b).rstrip(b'\0').replace(b'\r\n',b'\n').strip()
        self.newer=[]
        for p in self.archives:             # later archives win
            with zipfile.ZipFile(p) as z:
                for n in z.namelist():
                    k=(33,n.lower())
                    if not k[1].endswith(('.gsc','.csc','.atr')): continue
                    old=self.by[k][0] if k in self.by else self.pcg.get(k)
                    if old is None or not any(r.at==8 for r in old.header.refs): continue
                    b=z.read(n)
                    if plain(old.header.child(8).data)==plain(b): continue
                    b=b.rstrip(b'\0')+b'\0'
                    h=Span('RawFile',0,4,1,12,12,bytes(4)+struct.pack('>I',len(b)-1)+bytes(4),refs=[Ref(0,text(k[1])),Ref(8,Span('char',4,1,len(b),1,len(b),b))])
                    new=Asset(self.g[(8,'2d')].zone,33,k[1],[h,h.refs[1].target],root=0)
                    self.by[k]=(new,None)
                    if k[1] not in self.newer: self.newer.append(k[1])
        self.renames()
    def renames(self):
        # CodXe loads its own patch.ff over everything, the map's patch included. A map script of the same
        # name never runs, so it gets a name of its own, and the map's scripts refer to that.
        self.rename={}
        for k,a in self.globals[GLOBAL.index('patch')].by_key.items():
            if k[0]==33 and k[1].startswith('maps/') and k in self.by and self.by[k][1] is not self.pc and (digest(self.by[k][0])!=digest(a) or any(x.search(bytes(a.header.child(8).data)) for x,_ in PLATFORM)):
                s=Path(k[1]).stem; self.rename[s]=s+'_map'
    def final(self,a):
        s=Path(a.name).stem
        return str(PurePosixPath(a.name).with_stem(self.rename[s])) if a.kind==33 and s in self.rename else a.name
    def native(self,k):
        a=self.g.get(k)
        if a: return a
        for i,(have,_,_) in enumerate(self.library):
            if k in have:
                a=self.lib(i).by_key.get(k)
                if a and not a.external: return a
    def lib(self,i):
        row=self.library[i]
        if row[2] is None: row[2]=load(row[1])
        return row[2]
    def pick(self,a,k=None):
        """Final asset for an identity, or None."""
        k=k or a.identity
        if a is not None and k[0]==11: k=(11,stem(k[1]))
        if k in self.choice: return self.choice[k]
        self.choice[k]=None
        r,why=self._pick(a,k)
        self.choice[k]=r; self.why[k]=why
        if r is None: self.missing[KINDS[k[0]]].add(k[1])
        return r
    def _pick(self,a,k):
        if k[0]==11: cand=self.by.get(k) or self.by.get((11,k[1]+'.wav'))
        else: cand=self.by.get(k)
        n=self.native(k)
        if cand is None and a is not None and a.zone is self.pc and not a.external: cand=(a,self.pc)
        if cand is None:
            if n: return n,'stock'
            p=self.pcg.get(k) or (self.pcg.get((11,k[1]+'.wav')) if k[0]==11 else None)
            if p and k[0] not in (7,8): cand=(p,p.zone)
            else: return self.substitute(k)
        c,z=cand
        if k[0] in WORLD: return c,'world'
        if k[0] in (7,8):
            return (n,'stock') if n else self.substitute(k)
        if n is None: return self.custom(c),'converted'
        if not self.changed(c,n,k): return n,'stock'
        if self.g.get(k) is n:
            # The PC map itself never overrides common, only its mod and patch do. Texture overrides (a map file
            # under a stock name, which the PC prefers) are not taken yet: replacing stock detail and normal maps
            # this way broke player and tree shading on the console (Super Mario 64).
            if z is self.pc or k[0] not in (25,33,34): 
                self.modified.append((KINDS[k[0]],c.name,'kept global')); return n,'stock'
            self.modified.append((KINDS[k[0]],c.name,'patch')); return self.custom(c),'override'
        self.modified.append((KINDS[k[0]],c.name,'converted'))
        return self.custom(c),'converted'
    def changed(self,c,n,k):
        # Lightmaps, reflection probes and the open sky map are inside the map file, and every map uses the same names for them.
        if k[0]==9: return self.tex.own(c.name) or embedded(c)
        if k[0]==33 and k[1].startswith('maps/') and Path(k[1]).stem in self.rename: return True
        if k[0]==33 and self.args.reverb=='auto' and REVERB.search(bytes(c.header.child(8).data)): return True
        if k[0]==25 and k in self.pcg and digest(self.pcg[k])==digest(c): return False
        if k[0] in (5,6,10,27,25,33,34):
            return digest(c)!=digest(n)
        if k[0]==26:
            return self.weapon(c)!=self.weapon(n)
        return False
    def weapon(self,a):
        out=[]
        for s in a.spans:
            e=self.enc.encode(s); d=bytearray(e.data or b'')
            for r in e.refs:
                if r.at is not None: d[r.at:r.at+4]=b'\1\1\1\1'
            out.append((bytes(d),tuple(r.target.identity if isinstance(r.target,Asset) else 0 for r in e.refs)))
        return out
    def custom(self,c):
        """Check that a PC asset can be encoded, and prepare its payload."""
        k=KINDS[c.kind]
        if k=='image' and c.header not in self.enc.overrides:
            try: self.enc.overrides[c.header]=self.tex.encode(c)
            except KeyError:
                other=self.tex.sibling(c.name)
                if not other:
                    # The PC draws its default here too. A missing normal, gloss or tint map has a neutral built-in.
                    neutral={5:'$identitynormalmap',8:'$black'}.get(c.header.data[11],'$black' if c.header.data[11]>=12 else None)
                    if neutral:
                        self.sub[c.name]=neutral; return self.g[(9,neutral)]
                    if c.header.data[11]==2:    # colour: plain grey, like a texture that failed to load
                        self.sub[c.name]='$gray'; return self.g[(9,'$gray')]
                    self.missing['image file'].add(c.name); return None
                self.sub[c.name]=other; self.enc.overrides[c.header]=self.tex.encode(c,other)
            except ValueError as e:
                if 'pixel format' in str(e):    # wavelet compressed: the retail image of that name, or a neutral map
                    n=self.native(c.identity)
                    if n: self.sub[c.name]='retail '+n.name; return n
                    if c.header.data[11] in (5,8):
                        q={5:'$identitynormalmap',8:'$black'}[c.header.data[11]]; self.sub[c.name]=q; return self.g[(9,q)]
                self.missing['image reason'].add(f'{c.name}: {e!r}'[:160]); return None
        if k=='loadedsound' and c.header not in self.enc.overrides:
            if not any(r.at==4 for r in c.header.refs): self.missing['empty sound'].add(c.name); return None    # no samples in the author's file
            n=stem(c.name); r=self.audio.samples({n:bytes(c.header.child(4).data)})
            if n not in r: return None
            self.enc.overrides[c.header]=r[n]
        if k=='sound' and c.header not in self.enc.overrides: return self.alias(c)
        if k=='rawfile': self.script(c)
        if k=='material' and c.header not in self.enc.overrides:
            try: self.neutral(c)
            except ValueError as e: self.missing['material reason'].add(f'{c.name}: {e}'[:200]); return None
        if k=='xanim':
            try: self.enc.encode(c.header)
            except ValueError as e: self.missing['xanim reason'].add(f'{c.name}: {e}'[:200]); return None
        return c
    def script(self,c):
        for r in c.header.refs:
            if r.at!=8 or r.target in self.enc.overrides or r.delta: continue
            d=bytes(r.target.data)
            for rx,new in PLATFORM:
                d,n=rx.subn(new,d)
                if n: self.edits.append((c.name,new.decode('latin1','replace')[:40],n))
            if self.args.reverb=='auto':
                d,n=REVERB.subn(rb'//\g<0>',d)
                if n: self.edits.append((c.name,'copied stock reverb removed',n))
            for old,new in self.rename.items():
                d,n=re.subn(rb'(?i)(?<=[\\/])'+old.encode()+rb'\b(?=\s*(?:::|;))',new.encode(),d)
                if n: self.edits.append((c.name,new,n))
            # Start-up calls into a script that the author never shipped stop the map from loading.
            def absent(m):
                f=m[2].decode('latin1').replace('\\','/').lower()+c.name[-4:]; k=(33,f)
                if Path(f).stem in self.rename.values(): return m[0]
                if k in self.by or k in self.pcg or self.native(k) or self.loose(f): return m[0]
                self.edits.append((c.name,'call into absent '+f,1)); return m[1]+b'level.absent_script = undefined; //'+m[0][len(m[1]):]
            d=re.sub(rb'(?m)^([ \t]*)((?:maps|clientscripts)(?:\\\w+)+)::\w+\(\s*\)\s*;',absent,d)
            # A variable read with getdvar is text. Comparing it with GetDvarInt of the same dvar fails
            # every time, so polling loops raise script errors for the whole game. Compare text with text.
            for v,q in sorted(set(re.findall(rb'(?i)\b(\w+)\s*=\s*getdvar\s*\(\s*"(\w+)"\s*\)',d))):
                d,n=re.subn(rb'(?i)\bGetDvarInt(\s*\(\s*"'+q+rb'"\s*\)\s*[!=]=\s*'+v+rb'\b)',rb'GetDvar\1',d)
                if n: self.edits.append((c.name,'text dvar compare '+q.decode(),n))
            if re.search(rb'openMenu\(\s*game\["tom_music_player"\]\s*\)',d) and b'menuresponse' in d:
                d,n=self.song_menu(d)
                if n: self.edits.append((c.name,'music player menu drawn by script',n))
            if re.search(rb'primaryWeapons\.size\s*>=\s*2\b',d) and b'GetWeaponsListPrimaries' in d:
                # Black Ops perk packs give Mule Kick by setting self.inventorySize = 3, but the stock weapon scripts
                # take the held gun at two weapons no matter what, so the perk never worked (on the PC either).
                # Honour inventorySize when a map sets it; maps that never do keep the stock limit of two.
                d,n=re.subn(rb'primaryWeapons\.size\s*>=\s*2\b',rb'primaryWeapons.size >= self pc2xb3_weapon_limit()',d)
                end=len(d.rstrip(b'\0'))
                d=d[:end]+b'\npc2xb3_weapon_limit()\n{\n\tif( isDefined( self.inventorySize ) && self.inventorySize > 2 )\n\t\treturn self.inventorySize;\n\treturn 2;\n}\n'+d[end:]
                self.edits.append((c.name,'weapon limit follows inventorySize (Mule Kick)',n))
            if c.name==f'maps/{self.name}.gsc':
                # The PC ignores rumble that was never registered; the console stops with "Could not play rumble".
                # Register the stock rumbles first thing, before any script can wait and miss the precache window.
                stock=[n for n in RUMBLES if (33,'rumble/'+n) in self.g]
                calls=b''.join(b'PrecacheRumble( "'+n.encode()+b'" ); ' for n in stock)
                d,n=re.subn(rb'(?m)^(main\s*\(\s*\)\s*\{)',lambda m:m[1]+b'\n\t'+calls+b'// console: rumble registered up front',d,count=1)
                if n: self.edits.append((c.name,'stock rumbles registered',len(stock)))
                hud=self.hud_images()
                if hud:
                    shaders=sorted({s for s,*_ in hud})
                    calls=b''.join(b'PrecacheShader( "'+s.encode()+b'" ); ' for s in shaders)+b'level thread pc2xb3_hud_images(); '
                    d,n=re.subn(rb'(?m)^(main\s*\(\s*\)\s*\{)',lambda m:m[1]+b'\n\t'+calls+b'// console: HUD menu images drawn by script',d,count=1)
                    if n:
                        rows=''.join(f'\te[e.size] = self pc2xb3_hud_image( "{s}", {x:g}, {y:g}, {w:g}, {h:g}, "{hz}", "{vt}", {a:g} );\n' for s,x,y,w,h,hz,vt,a in hud)
                        end=len(d.rstrip(b'\0'))
                        d=d[:end]+b'\n'+(Path(__file__).parent/'t4'/'hud_images.gsc').read_text().replace('//ITEMS\n',rows).encode('latin1')+d[end:]
                        self.edits.append((c.name,'HUD menu images drawn by script',len(hud)))
            if c.name=='maps/ugxm_init.gsc':
                # UGX Mod freezes everyone at the start and waits for the host to start the game from its vote
                # menu. PC menus are not converted, so the console would wait forever: play Classic, UGX's default.
                # Keep UGX's own vote code, which sets the defaults when it opens, and end the vote at once. Works for
                # UGX Mod 1.0 (players[0] waits) and 1.1 (level waits, and shows a waiting for host message until then).
                d,n=re.subn(rb'(?m)^([ \t]*)(?:players\[0\]|level)\s+waittill\(\s*"voting_complete"\s*\)\s*;',
                            rb'\1wait 0.05; level notify("voting_complete"); players[0] notify("voting_complete"); // no vote menu on the console',d)
                if n: self.edits.append((c.name,'UGX vote skipped: Classic',n))
            if c.name=='maps/dlc2_util.gsc':
                # The author's missing entity check only works in developer mode. Without it, setup
                # threads for absent features spin forever on undefined values.
                i=d.index(b'modderHelp( Entity'); j=d.index(b'\n}',i); k=d.rindex(b'return false;',i,j)
                d=d[:k]+b'return !isDefined( Entity );'+d[k+13:]; self.edits.append((c.name,'missing entity check',1))
            if d!=bytes(r.target.data):
                self.enc.overrides[r.target]=replace(r.target,data=d,size=len(d),count=len(d))
                h=self.enc.pc(c.header) if not c.zone.xenon else c.header; b=bytearray(h.data)
                struct.pack_into('>I',b,4,len(d)-1); self.enc.overrides[c.header]=replace(h,data=b)
            if self.final(c)!=c.name:
                h=self.enc.overrides.get(c.header) or (c.header if c.zone.xenon else self.enc.pc(c.header))
                self.enc.overrides[c.header]=replace(h,refs=[Ref(0,text(self.final(c))) if x.at==0 else x for x in h.refs])
    def hud_images(self):
        '''Plain images the map adds to its HUD menus (Super Mario 64's ammo backdrop). PC menus are not converted:
        the console keeps its own HUD, so these are drawn by script at the same place, size and anchor.
        Only items with no condition and no text, whose material the map itself supplies.'''
        if hasattr(self,'_hud'): return self._hud
        self._hud=[]; lst=self.by.get((K['menulist'],'ui/hud.menu'))
        if not lst: return self._hud
        HORZ=('subleft','left','center','right','fullscreen','noscale','alignto640','center_safearea')
        VERT=('subtop','top','middle','bottom','fullscreen','noscale','alignto480','center_safearea')
        def menus(span,seen):
            for r in span.refs:
                t=r.target
                if isinstance(t,Asset):
                    if t.kind==K['menu']: yield t
                elif id(t) not in seen and t.typ!='XString': seen.add(id(t)); yield from menus(t,seen)
        for m in menus(lst[0].header,set()):
            h=m.header
            if not any(r.at==284 for r in h.refs): continue
            mx,my=struct.unpack_from('<2f',bytes(h.data),4)
            for r in h.child(284).refs:
                it=r.target; d=bytes(it.data)
                if {q.at for q in it.refs}-{0,152} or not any(q.at==152 for q in it.refs): continue
                # Owner draws are code-driven (compass, ticker...); 116 only paints the background behind the ammo counter.
                if struct.unpack_from('<i',d,64)[0] not in (0,116): continue
                mat=it.child(152)
                if not isinstance(mat,Asset) or mat.kind!=6 or self.native(mat.identity) or mat.identity not in self.by: continue
                x,y,w,hh,hz,vt=struct.unpack_from('<4f2i',d,4); a=struct.unpack_from('<f',d,100)[0]
                if w<=0 or hh<=0 or a<=0 or not (0<=hz<len(HORZ) and 0<=vt<len(VERT)): continue
                self._hud.append((mat.name,mx+x,my+y,w,hh,HORZ[hz],VERT[vt],round(a,3)))
        return self._hud
    def song_menu(self,d):
        # Tom_bmx's music player opens a PC menu and waits for its "menuresponse". The console has no such menu, so
        # draw the song list from script (t4/song_menu.gsc) and answer the same way.
        rows=[]
        for m in re.finditer(rb'case\s+"(\w+)"\s*:\s*song\s*=\s*"([^"]*)"',d):
            n=m[2].decode('latin1'); label={'':'Stop the music','closed':'Close'}.get(n) or re.sub(r'\d+$','',n).replace('_',' ').strip().title()
            rows.append((m[1].decode('latin1'),label.replace('"','')))
        if not rows: return d,0
        d,n=re.subn(rb'(\w+)\s+openMenu\(\s*(game\["tom_music_player"\])\s*\)\s*;',rb'\1 thread console_song_menu( \2 ); // PC menu drawn by script',d)
        d=d.replace(b'"Press F To',b'"Press &&1 To')
        rows=''.join(f'\tnames[names.size] = "{l}"; answers[answers.size] = "{r}";\n' for r,l in rows)
        # The script text ends with its terminating NUL: the function goes before it, or the parser never sees it.
        end=len(d.rstrip(b'\0'))
        return d[:end]+b'\n'+(Path(__file__).parent/'t4'/'song_menu.gsc').read_text().replace('//ROWS\n',rows).encode('latin1')+d[end:],n
    def to_stream(self):
        '''Map sounds that go in the pak instead of memory. The console holds 1600 loaded sounds in all, the stock
        ones included, and only short ones (gunshots, footsteps) need to be in memory for instant play.'''
        if not hasattr(self,'_stream'):
            own={a.name:len(a.header.child(4).data) for a in self.pc.assets if a.kind==11 and not a.external
                 and any(r.at==4 for r in a.header.refs) and (11,a.name) not in self.g}
            stock=len({n for (k,n) in self.g if k==11})
            # A map over the console's proven size streams more: everything but short sounds (--stream-above).
            limit=self.args.stream_above<<10 if self.args.stream_above else LONG_SOUND
            long=[n for n,size in own.items() if size>limit]
            rest=sorted((n for n in own if n not in long),key=lambda n:-own[n])
            over=max(0,stock+len(own)-len(long)-(SOUND_POOL-SOUND_SPARE))
            self._stream=set(long)|set(rest[:over])
        return self._stream
    def alias(self,c):
        h=c.header; v=h.child(4); kept=[]; at={r.at:r for r in v.refs}; n=c.name
        for i in range(v.count):
            if 184*i+20 not in at: self.missing['alias without a file'].add(n); continue    # blank row in the author's sound table
            f=at[184*i+20].target; new=None
            if f.data[0]==1:
                src=next(r.target for r in f.refs)
                if src.name in self.to_stream() and self.audio.stream_wave(stem(src.name),bytes(src.header.child(4).data)):
                    path=self.audio.where(stem(src.name)); d,_,b=path.rpartition('/')
                    new=Span('SoundFile',4,4,1,20,20,bytes([2,1,0,0])+struct.pack('>I',stream_hash(path))+bytes(12),refs=[Ref(8,text(d.replace('/','\\'))),Ref(12,text(b))])
                    self.streamedLoaded.add(stem(src.name))
                else:
                    s=self.pick(src)
                    if s: new=Span('SoundFile',4,4,1,20,20,bytes([1,1])+bytes(18),refs=[Ref(4,s)])
            else:
                path=stem(f.string(8).decode('latin1')+'/'+f.string(12).decode('latin1')).strip('/')
                if self.audio.stream(path):
                    path=self.audio.where(path); d,_,b=path.rpartition('/')     # CodXe r431 finds the loose file by this hash (backslash form); the pak uses it too
                    new=Span('SoundFile',4,4,1,20,20,bytes([2,1,0,0])+struct.pack('>I',stream_hash(path))+bytes(12),refs=[Ref(8,text(d.replace('/','\\'))),Ref(12,text(b))])
                else: self.missing['stream'].add(path)
            if new: kept.append((i,new))
        if not kept: return None
        d=bytearray(); refs=[]
        for j,(i,new) in enumerate(kept):
            row=bytearray(v.data[184*i:184*i+184])
            flags=struct.unpack_from('<I',row,132)[0]          # bits 13-14 repeat the file's type: 1 loaded, 2 streamed
            if new.data[0] in (1,2) and (flags>>13)&3 in (1,2): struct.pack_into('<I',row,132,flags&~0x6000|new.data[0]<<13)
            for o in range(0,184,4): d+=row[o:o+4][::-1]
            for o in (0,8,12,16):
                r=at.get(184*i+o)
                if r: refs.append(Ref(184*j+o,text(bytes(r.target.data[r.delta:]).split(b'\0',1)[0].decode('latin1'))))
            refs.append(Ref(184*j+20,new))
        nv=Span('snd_alias_t',4,4,len(kept),184,len(d),bytes(d),refs=refs)
        self.enc.overrides[h]=Span('snd_alias_list_t',0,4,1,12,12,bytes(8)+struct.pack('>I',len(kept)),refs=[Ref(0,text(n)),Ref(4,nv)])
        return c
    def substitute(self,k):
        if k[0]==8: return self.shader(k),'converted'
        if k[0]==6 and k[1][0]=='*':    # blended world material that the author's linker never produced
            own=[a for (kind,n),(a,z) in self.by.items() if kind==6 and n[0]=='*']
            def common(n):
                i=0
                while i<min(len(n),len(k[1])) and n[i]==k[1][i]: i+=1
                return i,-abs(len(n)-len(k[1])),n
            if own:
                a=max(own,key=lambda a:common(a.identity[1]))
                if common(a.identity[1])[0]>=3: self.sub[k[1]]=a.name; return self.pick(a),'converted'
                shape=lambda n: re.sub(r'\d+','0',n)
                alike=sorted((a for a in own if shape(a.name)==shape(k[1])),key=lambda a:a.name)
                if alike: self.sub[k[1]]=alike[0].name; return self.pick(alike[0]),'converted'
        if k[0]==6 and any((6,k[1]) in z.by_key for z in self.sources):
            # Referenced by the author's models but never linked into the release. The same material may be
            # there under its name without the game prefix. If not, keep the bare reference, as the PC file
            # does, and the engine draws its own default.
            n=re.sub(r'^mc/bo\d_','mc/',k[1])
            if n!=k[1] and (6,n) in self.by: self.sub[k[1]]=n; return self.pick(self.by[(6,n)][0]),'converted'
            like=next(a for a in self.g.values() if a.kind==6)
            self.sub[k[1]]='engine default, as on PC'
            return self.stub(Asset(like.zone,6,k[1],like.spans)),'default'
        if k[0]==5 and (5,'void') in self.g and any(k in z.by_key for z in self.sources):
            # A model the author's weapon names but never shipped. The PC draws its default, the empty model.
            self.sub[k[1]]='void'; self.absent.add(k); return self.g[(5,'void')],'stock'
        if k[0]==33:
            r=self.loose(k[1])
            if r: return r,'converted'
        if k[0]==9 and k[1].startswith('~') and re.search(r'_spe?c|_s-|_glo?s',k[1]):
            # A specular and gloss image the author's linker made but never shipped. The PC draws its default:
            # no shine, which is black on the console as well.
            self.sub[k[1]]='$black'; return self.g[(9,'$black')],'stock'
        if k[0]==9:
            # Named by the author's materials, but in none of the map's or the game's files. The PC draws its default.
            role=self.role(k[1])
            if self.tex.own(k[1]) or k[1] in self.tex.index:      # only its picture is there: describe it like another of its kind
                like=next((x for z in self.sources for x in z.by_key.values() if x.kind==9 and not x.external and not embedded(x) and x.header.data[0]==3 and x.header.data[11]==role),None)
                if like:
                    h=replace(like.header,refs=[Ref(32,text(k[1])) if x.at==32 else x for x in like.header.refs])
                    a=self.custom(Asset(like.zone,9,k[1],[h,*(x.target for x in h.refs if isinstance(x.target,Span))],root=0))
                    if a: self.sub[k[1]]='its picture from the archives'; return a,'converted'
            q=NEUTRAL.get(role)
            if q: self.sub[k[1]]=q; return self.g[(9,q)],'stock'
        return None,'missing'
    def role(self,image):
        '''How the author's materials use an image (2 colour, 5 normal, 8 specular ...), or None.'''
        if self.roles is None:
            self.roles={}
            for z in self.sources:
                for a in z.by_key.values():
                    if a.kind!=6 or a.external: continue
                    for t in (x.target for x in a.header.refs if isinstance(x.target,Span) and x.target.typ=='MaterialTextureDef'):
                        for x in t.refs:
                            if isinstance(x.target,Asset): self.roles.setdefault(x.target.identity[1],t.data[x.at//t.width*t.width+7])
        return self.roles.get(image)
    def needs(self,a):
        """(technique slots, {texture hash}, {constant hash}) a console technique set reads from its material."""
        if a not in self.need:
            slots=set(); tex=set(); con=set(); seen=set()
            def walk(s):
                if s in seen: return
                seen.add(s)
                if s.typ.startswith('MaterialShaderArgument'):
                    for kind,_,h in struct.iter_unpack('>HHI',s.data):
                        if kind==2: tex.add(h)
                        if kind in (0,6): con.add(h)
                for r in s.refs:
                    if isinstance(r.target,Span): walk(r.target)
            for r in a.header.refs:
                if r.at>=12: slots.add((r.at-12)//4)
            walk(a.header); self.need[a]=slots,tex,con
        return self.need[a]
    def shader(self,k):
        '''A console technique set with the same layers and vertex layout. The console often
        only has the variant with more maps, which then get neutral inputs in neutral().'''
        a=self.by.get(k); pc=a[0] if a else self.pcg.get(k)
        want=layers(k[1]) or layers(re.sub(r'^((?:mc|wc)_l)_(?=[a-z]\dc\d)',r'\1_sm_',k[1].replace('_skin','')))     # every lit console set takes the sun shadow
        if pc and not want and '_scroll' in k[1]:    # the console has fewer scrolling variants: keep it still
            r=self.native((8,k[1].replace('_scroll','')))
            if r and r.header.data[4]==pc.header.data[4]: self.sub[k[1]]=r.name; self.swapped.add(k[1]); return r
        if pc and k[1].endswith('_nofog'):
            r=self.native((8,k[1][:-6]))
            if r and r.header.data[4]==pc.header.data[4]: self.sub[k[1]]=r.name; self.swapped.add(k[1]); return r
        # Shadow only surfaces (tree shadow cards): the console has no model form, only the plain and world ones.
        if pc and k[1] in ('mc_shadowcaster','wc_shadowcaster'):
            for n in (k[1],'shadowcaster','wc_shadowcaster'):
                r=self.native((8,n))
                if r and r.header.data[4]==pc.header.data[4]:
                    if n!=k[1]: self.sub[k[1]]=n; self.swapped.add(k[1])
                    return r
        # Ambient lit foliage and props: the console has the _sco form, not every blend letter.
        m=re.fullmatch(r'mc_ambient_([a-z])0c0(_dfoliage)?(_sco)?',k[1])
        if pc and m:
            for c in (m[1],'t','r'):
                n=f'mc_ambient_{c}0c0{m[2] or ""}_sco'; r=self.native((8,n))
                if r and r.header.data[4]==pc.header.data[4]: self.sub[k[1]]=n; self.swapped.add(k[1]); return r
        # Unlit, glowing and video surfaces. Add, multiply and replace are blend states of the material, so one
        # unlit technique serves them all. World geometry also needs it in the emissive passes.
        m=re.fullmatch(r'(?:(mc|wc)_)?(?:unlit|effect|threed)(?:_\w+)?',k[1])      # no prefix: menus and scopes
        if pc and m:
            for n in (f'{m[1]}_unlit' if m[1] else 'unlit',):
                r=self.native((8,n))
                if not r: continue
                h=r.header
                if h.data[4]!=pc.header.data[4]: continue
                at={x.at:x.target for x in h.refs}
                refs=[Ref(0,text(k[1])) if x.at==0 else x for x in h.refs]
                if m[1]=='wc': refs+=[Ref(12+4*i,at[12+16]) for i in (5,6) if 12+4*i not in at]
                nh=replace(h,refs=sorted(refs,key=lambda x:x.at)); self.sub[k[1]]=n; self.swapped.add(k[1])
                return Asset(r.zone,8,k[1],[nh]+[s for s in r.spans if s is not h])
        if not pc or not want: return None
        fmt=pc.header.data[4]; best=None
        pools={n for n in self.g if n[0]==8}.union(*(have for have,_,_ in self.library))
        for family,n in [(f,n) for f in dict.fromkeys((want[0],(want[0][0],''))) for n in sorted(pools)]:
            if best and family!=want[0]: break      # plain form only when the console has nothing with these extras
            if n[0]!=8: continue
            got=layers(n[1])
            if not got or got[0]!=family or len(got[1])!=len(want[1]): continue
            cost=0
            for (m,f,s),(m2,f2,s2) in zip(want[1],got[1]): cost+=20*(m!=m2)+6*len(f-f2)+2*len(f2-f)+(s!=s2)
            cost=(cost,n[1])
            if best is None or cost<best:
                r=self.native(n)
                if r and r.header.data[4]==fmt: best=cost
        if best:
            self.sub[k[1]]=best[1]; self.swapped.add(k[1]); return self.native((8,best[1]))
    def neutral(self,c):
        """Give a material the inputs that its substituted technique set reads on top of its own."""
        h=c.header; ts=next(r.target for r in h.refs if r.at==96)
        if ts.identity[1] not in self.swapped: return
        t=self.pick(ts); slots,tex,con=self.needs(t)
        m=self.enc.material(h); d=bytearray(m.data); refs={r.at:r for r in m.refs}
        rows={}; links={}
        if 84 in refs:
            s=self.enc.encode(refs[84].target)
            for r in s.refs: links[r.at//s.width]=r.target
            for i in range(s.count): rows[struct.unpack_from('>I',s.data,16*i)[0]]=(bytes(s.data[16*i:16*i+16]),links[i])
        for x in tex-set(rows):
            name=MAPS.get(x); require(name,('unknown texture input',t,hex(x)))
            normal=name.startswith(('normal','detail')); spec=name.startswith('spec')
            require(normal or spec,(c,'needs',name,'of',t))
            rows[x]=(struct.pack('>I4B8x',x,ord(name[0]),ord(name[-1]),19,5 if normal else 8),self.g[(9,'$identitynormalmap' if normal else '$black')])
        order=sorted(rows)
        table=b''.join(rows[x][0] for x in order)
        consts={}
        if 88 in refs:
            s=self.enc.encode(refs[88].target)
            for i in range(s.count): b=bytes(s.data[32*i:32*i+32]); consts[b[:4]]=b
        for x in con:
            q=struct.pack('>I',x)
            if q in consts: continue
            b=self.constant(t,q); require(b,('no value for constant',t,hex(x))); consts[q]=b
        ctab=b''.join(consts[q] for q in sorted(consts))
        # A technique without a state entry can't be drawn with: give it the base pass state.
        used=[v for v in d[24:75] if v!=255]
        for i in slots:
            j=i if i<36 else None
            if j is not None and d[24+j]==255 and j not in (1,3): d[24+j]=used[0] if used else 0; self.stateFix+=1
        d[75]=len(order); d[76]=len(consts)
        refs[84]=Ref(84,Span('MaterialTextureDef',4,4,len(order),16,len(table),table,refs=[Ref(16*i+12,rows[x][1]) for i,x in enumerate(order)]))
        if consts: refs[88]=Ref(88,Span('MaterialConstantDef',4,16,len(consts),32,len(ctab),ctab))
        self.enc.overrides[h]=replace(m,data=d,refs=[refs[x] for x in sorted(refs)])
    def constant(self,ts,q):
        """The value retail materials of this technique set use, or failing that any retail material."""
        if not hasattr(self,'consts'):
            self.consts={}
            for i in range(5):
                for a in self.lib(i).assets:
                    if a.kind!=6 or a.external: continue
                    s=next((r.target for r in a.header.refs if r.at==88),None); u=next((r.target.name for r in a.header.refs if r.at==80),None)
                    if s is None: continue
                    for j in range(s.count):
                        b=bytes(s.data[32*j:32*j+32]); self.consts.setdefault((u,b[:4]),b); self.consts.setdefault(b[:4],b)
        return self.consts.get((ts.name,q)) or self.consts.get(q)
    def loose(self,name):
        '''A script the author shipped in the .iwd instead of the fast file.'''
        if name in self.found: return self.found[name]
        self.found[name]=None
        for p in reversed(self.archives):
            with zipfile.ZipFile(p) as z:
                for n in z.namelist():
                    if n.lower()==name:
                        body=z.read(n); b=body.rstrip(b'\0')+b'\0'
                        h=Span('RawFile',0,4,1,12,12,bytes(4)+struct.pack('>I',len(b)-1)+bytes(4),refs=[Ref(0,text(name)),Ref(8,Span('char',4,1,len(b),1,len(b),b))])
                        a=self.found[name]=Asset(self.g[(8,'2d')].zone,33,name,[h,h.refs[1].target]); self.script(a); self.looseFiles.append(name); return a
    def stub(self,a):
        """A named reference to an asset in an always loaded zone, as retail maps have."""
        e=STUBS.get(a.kind)
        size,at=e
        h=Span(a.header.typ,0,4,1,size,size,bytes(size),refs=[Ref(at,text(','+a.name))])
        s=Asset(a.zone,a.kind,','+a.name,[h]); h.owner=None
        return s
STUBS={}
# Differences between the PC and Xbox builds of the same stock scripts. Equal length edits.
PLATFORM=[
    # The UGX mod holds the players still until they vote in a PC menu, which the console doesn't have. Without votes it
    # picks the author's default, classic.
    (re.compile(rb'(?i)players\[0\]\s+waittill\(\s*"voting_complete"\s*\)\s*;'),rb'wait 2;'),
    (re.compile(rb'(?i)(?<![/\w])Se(tDvar\s*\(\s*"ui_gametype")'),rb'//\1'),              # write protected on Xbox
    (re.compile(rb'(?i)maps(\\_zombiemode_weapons_sumpf::init\(\);)'),rb'//ps\1'),       # only for sumpf itself
    # A zone whose info_volume the author never placed has no spawner list, and walking it never ends. The PC kills
    # that thread after a pause; the console times out first.
    (re.compile(rb'if\s*\(\s*!\s*level\.zones\[\s*zkeys\[z\]\s*\]\.is_enabled\s*\)'),rb'if ( !level.zones[ zkeys[z] ].is_enabled || !isDefined( level.zones[ zkeys[z] ].spawners ) )'),
]
# Most authors started from a copy of the Der Riese or Nacht ambience script, which puts one echoing stone room
# around the whole map. The console always applies it. Reverb that the author changed is kept.
REVERB=re.compile(rb'(?im)^[ \t]*setAmbientRoomReverb\s*\(\s*(?:"outside"\s*,\s*"stoneroom"\s*,\s*1\s*,\s*0?\.65|"int_small_room"\s*,\s*"stoneroom"\s*,\s*1\s*,\s*0?\.8'
    rb'|"int_large_room"\s*,\s*"stonecorridor"\s*,\s*1\s*,\s*0?\.8|"(?:darkroom|zombies)"\s*,\s*"stoneroom"\s*,\s*1\s*,\s*1)\s*\)\s*;')
def stub_shapes(zones):
    for z in zones:
        for a in z.assets:
            if a.kind not in STUBS and a.header.data is not None:
                for r in a.header.refs:
                    if isinstance(r.target,Span) and r.target.typ=='XString' and bytes(r.target.data[r.delta:]).split(b'\0')[0].decode('latin1')==a.name:
                        STUBS[a.kind]=(a.header.size,r.at); break

def step(text): print('> '+text,flush=True)
def progress(start,end,done=0,of=1):
    """Percent of this build that is done, for the window. The stages' shares are their usual part of the time."""
    now=int(start+(end-start)*done/max(of,1))
    if os.environ.get('PC2XB3_WINDOW') and now>progress.last: progress.last=now; print('@progress',now,flush=True)
progress.last=0
def opened(result=None):
    """Counts the game and map files read, which is the first part of a build."""
    opened.n+=1; progress(*READ,min(opened.n,60),60); return result
opened.n=0

READ,CONVERT,WORLD_PART,FIT,WRITE=(0,40),(40,70),(70,76),(76,84),(84,100)

def build(args):
    step('Reading the map and the stock game files'); b=Build(args); stub_shapes([b.lib(0),*b.globals])
    name=b.name; enc=b.enc
    out=Path('.cache/maps')/name/args.version
    require(not out.exists(),out)
    step('Converting models, materials, textures and sounds'); progress(*CONVERT)
    roots=[]; seen={}; stubs={}; state={}; failed=collections.defaultdict(list); patch=[]
    def needed(a):
        """dependencies in load order"""
        found=[]; spans=set()
        def walk(s):
            if s in spans: return
            spans.add(s)
            for r in enc.encode(s).refs:
                if isinstance(r.target,Asset): found.append(r.target)
                else: walk(r.target)
        walk(a.header); return found
    resolved={}
    def resolve(a):
        if a in stubs.values(): return a
        r=b.pick(a)
        if r is None: raise ValueError(('unresolved',a.identity))
        if r.identity in stubs and b.why.get(r.identity)!='override': return stubs[r.identity]
        return r
    def visit(a,why=''):
        """True when a and everything below it can be emitted."""
        t=b.pick(a)
        if t is None: return False
        if t in state: return state[t] is not False
        if b.g.get(t.identity) is t:
            if t.identity not in stubs:
                if t.kind not in STUBS: failed['no stub'].append(KINDS[t.kind]); state[t]=False; return False
                stubs[t.identity]=s=b.stub(t); roots.append(s)
            state[t]=True; return True
        state[t]=True
        try: deps=needed(t)
        except Exception as e:
            if args.debug: raise
            failed[f'{KINDS[t.kind]}: {e!r}'[:200]].append(t.name); state[t]=False; return False
        for d in deps:
            if not visit(d):
                failed[f'{KINDS[t.kind]} needs {KINDS[d.kind]} {d.name}'].append(t.name); state[t]=False
                b.choice[t.identity]=None
                return False
        # Replacements of common files go in both. Some CodXe versions don't apply <map>_patch.ff, others need it.
        roots.append(t)
        if b.why.get(t.identity)=='override': patch.append(t)
        return True
    # What the PC keeps in common but every retail Xbox zombie map carries itself.
    for a in b.lib(0).roots:
        if not a.external and a.kind not in WORLD|SKIP|{33,7,8} and a.identity in b.pcg and a.identity not in b.g: visit(a)
    for a in b.lib(0).roots:
        if a.kind==33 and a.name.startswith('shock/') and a.identity not in b.g and a.identity not in b.by: visit(a)
    extra=[]
    want=list(b.by.values())
    for i,(c,z) in enumerate(want):
        progress(*CONVERT,i,len(want))
        if c.root<0 or c.kind in WORLD|SKIP|{7,8}: continue
        if c.kind==33 and c.name in (name,'mod',name+'_patch'): continue
        visit(c)
    # Follow script references. Files that the PC has in common may not be there on the console.
    todo=[a for a in state if a.kind==33 and state[a] and not b.g.get(a.identity) is a]; scanned=set(); lost=set()
    ents=[a for a in b.pc.assets if a.kind==17]
    while todo or ents:
        a=todo.pop() if todo else ents.pop()
        if a in scanned: continue
        scanned.add(a)
        body=b''.join(bytes(s.data) for s in a.spans if s.data is not None and s.typ!='XString')
        if a.kind==33 and not a.name.endswith(('.gsc','.csc','.atr')): continue
        code=re.sub(rb'/\*.*?\*/|//[^\n]*',b'',body,flags=re.S)
        files=set()
        if a.kind==33:
            ext=a.name[-4:]
            for m in re.finditer(rb'#include\s+([\w\\/]+)\s*;|([\w]+(?:[\\/]\w+)+)\s*::',code): files.add(re.sub(r'[\\/]+','/',(m[1] or m[2]).decode()).lower()+ext)
            for m in re.finditer(rb'#using_animtree\s*\(\s*"(\w+)"',code): files.add('animtrees/'+m[1].decode().lower()+'.atr')
        else:
            # Traversal nodes name the script that zombies run to cross them (jump down, climb, quad leaps). Nothing
            # includes those scripts: the game loads them by name, and stops with "Could not find label 'main'".
            for m in re.finditer(rb'"animscript"\s+"(\w+)"',body): files.add('animscripts/traverse/'+m[1].decode().lower()+'.gsc')
        for f in sorted(files):
            k=(33,f); r=b.choice.get(k) or b.pick(None,k)
            if r is None: lost.add((a.name,f)); continue
            if visit(r) and b.g.get(k) is not r: todo.append(r)
        for w in sorted({m[1].decode('latin1').lower() for m in re.finditer(rb'"([\w/ .-]{3,90})"',code)}):
            for kind in (5,6,10,26,27):
                k=(kind,w)
                if k in b.pcg and k not in b.g and k not in b.by:
                    r=b.pick(None,k)
                    if r and r not in state: visit(r); extra.append(KINDS[kind]+' '+w)
    sharp={}
    def streamed(a):
        a=b.pick(a)
        if a not in sharp:
            sharp[a]=False
            for d in needed(a):
                if d.kind==6: hit=streamed(d)
                elif d.kind==9:
                    i=b.pick(d); hit=i is not None and (i.zone.xenon and i.header.data[34]!=0 or i.header in b.tex.hi)
                else: continue
                sharp[a]=sharp[a] or hit
        return sharp[a]
    for a in b.pc.assets:       # everything the world draws must exist before its bounds are built
        if a.kind==18:
            for d in needed(a): require(visit(d),('world needs',d,dict(failed),dict(b.missing)))
    step('Converting the world'); progress(*WORLD_PART)
    enc.stream(streamed)
    worlds=[]
    for kind in (14,15,17,18,12,13):
        for a in b.pc.assets:
            if a.kind==kind: worlds.append(a)
    for i,a in enumerate(worlds):
        progress(*WORLD_PART,i,len(worlds)); require(visit(a),('world asset failed',a,dict(failed),dict(b.missing)))
    # Assets that failed after something else had already used them
    require(not [a for a in roots if state.get(a) is False],'failed asset kept')
    replaced={a.identity for a in patch}; roots=[a for a in roots if a not in stubs.values() or a.identity not in replaced]
    keep=set(roots)
    order=[a for a in roots if a.kind not in WORLD]+[a for a in roots if a.kind in WORLD]
    scripts=enc.scripts
    # Grow the script table to its final size before writing it.
    for a in order:
        done=set()
        def walk(s):
            if s in done: return
            done.add(s)
            for r in enc.encode(s).refs:
                if isinstance(r.target,Span): walk(r.target)
        walk(a.header)
    # The console has 512 MB for everything. A 207 MB map ran on a real one and 226 MB did not, so leave out the
    # largest levels of the author's biggest textures until the map fits. Normal and gloss maps go first.
    def weight(a):
        e=enc.overrides.get(a.header); seen=set()
        def walk(s):
            if s in seen: return 0
            seen.add(s); return s.size+sum(walk(r.target) for r in s.refs if isinstance(r.target,Span))
        return walk(e) if e else sum(s.size for s in a.spans)
    total=sum(weight(a) for a in order); once=set()
    for a in order:                      # the writer stores identical geometry once
        for s in a.spans if a.kind==5 else ():
            if s.typ in SHARED and s.data:
                k=(s.typ,sha(bytes(s.data)))
                if k in once: total-=s.size
                once.add(k)
    step('Fitting the map into console memory'); progress(*FIT)
    start=total
    full=total; trimmed={}
    pool=[(-weight(a)*(1 if a.header.data[8 if a.zone.xenon else 11]==2 else 2),a.name,a) for a in order if a.kind==9 and not a.external and (a.zone.xenon or a.header in b.tex.made and a.header in enc.overrides)]
    heapq.heapify(pool)
    while pool and total>args.budget<<20:
        progress(*FIT,start-total,start-(args.budget<<20))
        _,n,a=heapq.heappop(pool); old=weight(a); e=b.tex.trim(a)
        if e is None: continue
        enc.overrides[a.header]=e; new=weight(a); total-=old-new; trimmed[n]=trimmed.get(n,0)+1
        heapq.heappush(pool,(-new*(1 if a.header.data[8 if a.zone.xenon else 11]==2 else 2),n,a))
    # Still over what has run on a real console: the largest textures may go one size below the usual smallest
    # (64 pixels for colour, 32 for the rest) until the map fits. Maps that already fit never get here.
    low=0
    if total>PROVEN<<20:
        pool=[(-weight(a)*(1 if a.header.data[8 if a.zone.xenon else 11]==2 else 2),a.name,a) for a in order if a.kind==9 and not a.external and (a.zone.xenon or a.header in b.tex.made and a.header in enc.overrides)]
        heapq.heapify(pool)
        while pool and total>PROVEN<<20:
            _,n,a=heapq.heappop(pool); old=weight(a); e=b.tex.trim(a,low=True)
            if e is None: continue
            enc.overrides[a.header]=e; new=weight(a); total-=old-new; trimmed[n]=trimmed.get(n,0)+1; low+=1
            heapq.heappush(pool,(-new*(1 if a.header.data[8 if a.zone.xenon else 11]==2 else 2),n,a))
        if low: print(f'  {low} texture levels below the usual smallest size, so the map fits ({total>>20} MB)',flush=True)
    # 207 MB ran on a real console and 226 MB ran out of memory. In between it may work, so it is only a warning.
    if total>=226<<20 and not args.allow_too_large: failed['too large for a real console'].append(f'{total>>20} MB')
    def emit(items,path,table):
        w=Writer(enc.encode,resolve); data=w.finish(items,table)
        store(path,fastfile(data,args.level))
        obs=path.with_suffix('.jsonl').resolve()
        subprocess.run(['node','tools/oat-xenon/schema/observe.mjs','T4Xenon',path.resolve(),obs],check=True)
        o=Zone(path,obs)
        require([(a.kind,a.name) for a in o.roots]==[(a.kind,stem(a.name) if a.kind==11 else b.final(a)) for a in items],'identity drift')
        require(all(l[1]==l[2] for l in o.limits),o.limits)
        obs.unlink()
        return len(data),w.peak
    step('Writing the Xbox 360 files'); progress(*WRITE)
    count=b.audio.write_pak(out/name/(name+'.pak'),out/name/'sounds')
    hi=0
    for a in order:      # top levels the zone leaves out, where CodXe looks for this map's: its highmip folder
        if a.kind!=9 or a.external: continue
        if a.header in b.tex.hi and a.header in enc.overrides and enc.overrides[a.header].data[34]:
            n,data=b.tex.hi[a.header]; store(out/name/'highmip'/(n+'.hi'),data); hi+=1
        elif a.zone.xenon and a.header not in enc.overrides and a.header.data[34] and (args.xbox/'highmip'/(a.name+'.hi')).is_file():
            store(out/name/'highmip'/(a.name+'.hi'),(args.xbox/'highmip'/(a.name+'.hi')).read_bytes()); hi+=1     # as CodXe's Mario carries them
    progress(*WRITE,1,4); info=emit(order,out/name/(name+'.ff'),scripts)
    progress(*WRITE,3,4); pinfo=emit(patch,out/name/(name+'_patch.ff'),[]) if patch else None
    listing(out/name,name,args.title,args.description,args.author)
    size=collections.Counter()
    for a in order:
        for s in a.spans if a.header not in enc.overrides else [enc.overrides[a.header]]+[r.target for r in enc.overrides[a.header].refs if isinstance(r.target,Span)]:
            size[KINDS[a.kind]]+=s.size
    report=dict(map=name,zone=info,patch=pinfo,patchFiles=[a.name for a in patch],sources=[dict(name=z.path.name,**{k:z.info[k] for k in('source',)}) for z in b.sources],
        sha256=sha((out/name/(name+'.ff')).read_bytes()),
        kinds={k:dict(collections.Counter(b.why.get(a.identity,'stub') if not a.external else 'stub' for a in order if KINDS[a.kind]==k)) for k in sorted({KINDS[a.kind] for a in order})},
        budget=dict(limit=args.budget,before=full>>20,after=total>>20,trimmed=len(trimmed),levels=dict(collections.Counter(trimmed.values())),belowUsualSmallest=low),
        megabytes={k:round(v/2**20,1) for k,v in size.most_common(12)},
        missing={k:sorted(v) for k,v in b.missing.items()},failed=failed,modified=b.modified,substitutedImages=b.sub,stateFixes=b.stateFix,platformEdits=b.edits,missingScripts=sorted(lost),looseScripts=b.looseFiles,archiveScripts=b.newer,textureTree=getattr(enc,'streams',None),fromPcCommon=extra,streams=count,highmip=hi,streamedLoaded=sorted(b.streamedLoaded),badSounds=b.audio.failed,
        droppedModels=sorted(enc.dropped),skippedMenus=sum(c.kind in SKIP for c,_ in want),seconds=round(time.time()-b.t0))
    store(out/'report.json',json.dumps(report,indent=1).encode())
    b.tex.close()
    if enc.anims: enc.anims.close()
    return report

if __name__=='__main__':
    p=argparse.ArgumentParser(description=__doc__,formatter_class=argparse.RawDescriptionHelpFormatter)
    p.add_argument('map'); p.add_argument('version')
    p.add_argument('--title',required=True); p.add_argument('--description',default=''); p.add_argument('--author',default='')
    p.add_argument('--library',default='nazi_zombie_factory,nazi_zombie_factory_patch,nazi_zombie_sumpf,nazi_zombie_asylum,nazi_zombie_prototype,ber1,ber2,ber3,ber3b,mak,oki2,oki3,pby_fly,pel1,pel1a,pel1b,pel2,see1,see2,sniper')
    p.add_argument('--main',type=Path,required=True,help='main folder of the PC game')
    p.add_argument('--xbox',type=Path,required=True,help='extracted Xbox 360 game')
    p.add_argument('--codxe-patch',type=Path,required=True,help='_codxe/zone/patch.ff')
    p.add_argument('--extra',type=Path,nargs='*',default=[]); p.add_argument('--level',type=int,default=2); p.add_argument('--debug',action='store_true')
    p.add_argument('--reverb',choices=('auto','keep'),default='auto',help='auto removes reverb copied unchanged from a stock map')
    p.add_argument('--allow-too-large',action='store_true',help='write maps of 226 MB and more, which run out of memory on a real console')
    p.add_argument('--stream-above',type=int,default=0,help='stream every map sound larger than this many KB (default: only sounds over about 10 seconds)')
    p.add_argument('--budget',type=int,default=178,help='largest map size in MB. 207 ran on a real console, 226 did not; Xenia accepts both')
    r=build(p.parse_args())
    print(json.dumps({k:(v if k not in('missing','failed','modified','patchFiles') else {a:len(c) for a,c in v.items()} if isinstance(v,dict) else len(v)) for k,v in r.items() if k!='sources'})[:2600])
