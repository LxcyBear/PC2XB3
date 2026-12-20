"""export.py MAP_DIR FINAL_DIR --title T --image PNG|IWI [--description --author --version V --crop x,y,w,h]
Place a tested map in the final folder with its preview and credited listing. Replaced versions are kept."""
import argparse,hashlib,os,shutil,struct,sys,tempfile,time
from pathlib import Path
sys.path[:0]=[str(Path(__file__).parent),str(Path(__file__).parents[1]/'oat-xenon')]
from map_listing import listing

def sums(d): return {str(p.relative_to(d)):hashlib.sha256(p.read_bytes()).hexdigest() for p in sorted(d.rglob('*')) if p.is_file()}

a=argparse.ArgumentParser(); a.add_argument('map',type=Path); a.add_argument('final',type=Path)
a.add_argument('--title',required=True); a.add_argument('--image',type=Path)
a.add_argument('--description',default=''); a.add_argument('--author',default=''); a.add_argument('--crop'); a.add_argument('--patch-ui',type=Path,help="CodXe's patch_ui.ff, for the size of its preview picture"); a.add_argument('--version',default='')
a=a.parse_args(); src,final=a.map.resolve(),a.final.resolve(); name=src.name
assert final.is_dir() and (src/(name+'.ff')).is_file(),(src,final)
import json
report=src.parent/'report.json'
if report.exists():
    r=json.loads(report.read_text()); mb=(r['zone'][0]+(r['patch'][0] if r['patch'] else 0))/2**20
    assert mb<=200,f"{name} needs {mb:.0f} MB: too big for a real console (limit 200)"
    if mb>182: print(f"WARNING {mb:.0f} MB: above what has been proven on a real console (181)")
new=final/('.incoming-'+name)/name
if new.parent.exists(): shutil.rmtree(new.parent)       # left by a run that was stopped
def preview_size():
    """CodXe only shows a preview of exactly the size of the picture in its menu file: 512x256 at first, 512x512 since November 2026."""
    if a.patch_ui:
        from t4.graph import Zone
        zones=Path('.cache/zones'); index={os.path.normcase(k):v for k,v in json.loads((zones/'index.json').read_text()).items()}
        h=index[os.path.normcase(a.patch_ui.resolve())]['zone']
        for i in Zone(zones/(h+'.zone'),zones/(h+'.jsonl')).assets:
            if i.kind==9 and i.name=='codxe_usermap_preview' and not i.external: return struct.unpack('>BB3HII',i.header.child(4).data[:16])[2:4]
    return 512,512
shutil.copytree(src,new,ignore=shutil.ignore_patterns('mod.arena','map.arena','map.json','preview.dds'))
image=a.image
with tempfile.TemporaryDirectory() as t:
    if image and image.suffix=='.iwi':
        from loading import picture
        image=Path(t)/'i.png'; picture(a.image).save(image)
    crop=None
    if a.crop: x,y,w,h=map(int,a.crop.split(',')); crop=(x,y,x+w,y+h)
    if image and image.suffix=='.dds':     # an earlier preview, kept as it is
        dds=image.read_bytes(); assert dds[84:88]==b'DXT1',image
        image=None; (new/'preview.dds').write_bytes(dds)
    listing(new,name,a.title,a.description,a.author,image,crop,a.version,preview_size())
made=sums(new); old=sums(src)
for f,d in old.items():
    assert f in('mod.arena','map.arena','map.json','preview.dds') or made[f]==d,f
dst=final/name
if dst.exists():
    keep=final/'previous'/f'{name}-{int(time.time())}'; keep.parent.mkdir(parents=True,exist_ok=True); shutil.move(dst,keep)
new.rename(dst); new.parent.rmdir(); print(dst,len(made),'files',sum(p.stat().st_size for p in dst.rglob('*') if p.is_file())>>20,'MiB')
