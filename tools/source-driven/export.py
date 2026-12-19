"""export.py MAP_DIR FINAL_DIR --title T --image PNG|IWI [--description --author --version V --crop x,y,w,h]
Place a tested map in the final folder with its preview and credited listing. Replaced versions are kept."""
import argparse,hashlib,shutil,sys,tempfile,time
from pathlib import Path
sys.path[:0]=[str(Path(__file__).parent),str(Path(__file__).parents[1]/'oat-xenon')]
from map_listing import listing

def sums(d): return {str(p.relative_to(d)):hashlib.sha256(p.read_bytes()).hexdigest() for p in sorted(d.rglob('*')) if p.is_file()}

a=argparse.ArgumentParser(); a.add_argument('map',type=Path); a.add_argument('final',type=Path)
a.add_argument('--title',required=True); a.add_argument('--image',type=Path)
a.add_argument('--description',default=''); a.add_argument('--author',default=''); a.add_argument('--crop'); a.add_argument('--version',default='')
a=a.parse_args(); src,final=a.map.resolve(),a.final.resolve(); name=src.name
assert final.is_dir() and (src/(name+'.ff')).is_file(),(src,final)
import json
report=src.parent/'report.json'
if report.exists():
    r=json.loads(report.read_text()); mb=(r['zone'][0]+(r['patch'][0] if r['patch'] else 0))/2**20
    assert mb<=200,f"{name} needs {mb:.0f} MB: too big for a real console (limit 200)"
    if mb>182: print(f"WARNING {mb:.0f} MB: above what has been proven on a real console (181)")
new=final/('.incoming-'+name)/name; assert not new.parent.exists(),new
shutil.copytree(src,new,ignore=shutil.ignore_patterns('mod.arena','map.arena','preview.dds'))
image=a.image
with tempfile.TemporaryDirectory() as t:
    if image and image.suffix=='.iwi':
        from t4_iwi import decode_iwi
        from PIL import Image
        raw=image.read_bytes(); w,h,_,_,_,pixels=decode_iwi(raw,2); kind={11:1,12:2,13:3}[raw[4]]
        n=w*h//2 if kind==1 else w*h; out=Image.frombytes('RGBA',(w,h),pixels[:n],'bcn',kind)
        image=Path(t)/'i.png'; out.convert('RGB').save(image)
    crop=None
    if a.crop: x,y,w,h=map(int,a.crop.split(',')); crop=(x,y,x+w,y+h)
    if image and image.suffix=='.dds':     # an earlier preview, kept as it is
        dds=image.read_bytes(); assert len(dds)==131200 and dds[84:88]==b'DXT1',image
        image=None; (new/'preview.dds').write_bytes(dds)
    listing(new,name,a.title,a.description,a.author,image,crop,a.version)
made=sums(new); old=sums(src)
for f,d in old.items():
    assert f in('mod.arena','map.arena','preview.dds') or made[f]==d,f
dst=final/name
if dst.exists():
    keep=final/'previous'/f'{name}-{int(time.time())}'; keep.parent.mkdir(parents=True,exist_ok=True); shutil.move(dst,keep)
new.rename(dst); new.parent.rmdir(); print(dst,len(made),'files',sum(p.stat().st_size for p in dst.rglob('*') if p.is_file())>>20,'MiB')
