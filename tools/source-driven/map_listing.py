"""Generate the CodXe custom map list entry and a single-level BC1 preview."""
from pathlib import Path
import io
import json
import re
from PIL import Image
from t4.writer import store
from t4.graph import require

CREDIT='Converted Using PC2XB3'
OLD=(CREDIT+' made by Lxcy','Converted By Lxcy',CREDIT)      # of earlier conversions, longest first

def listing(folder, name, title, description, author='', capture=None, crop=None, version='', size=(512,512)):
    require(re.fullmatch('[a-zA-Z0-9_]+',name),name)
    require(folder.resolve()==folder.absolute() and folder.name==name,folder)
    # Author's own text first, then the author's version, then the conversion credit.
    for credit in OLD: description=description.replace(credit,'')
    description=description.strip()
    if description and description[-1] not in '.!?': description+='.'
    description=' '.join(x for x in (description,f'Version {version}.' if version else '',CREDIT) if x)
    fields=dict(map=name,longname=title,description=description,gametype='zom',author=author,revision='1')
    lines=['{']
    for k,v in fields.items():
        require('"' not in v and all(32<=ord(ch)<127 for ch in v),k)
        lines.append(f' {k} "{v}"')
    if capture:
        with Image.open(capture) as source:
            frame=source.convert('RGB')
            if crop: frame=frame.crop(crop)
            stream=io.BytesIO()
            frame.resize(size,Image.Resampling.LANCZOS).save(stream,format='DDS',pixel_format='DXT1')
        dds=bytearray(stream.getvalue())
        require(len(dds)==128+size[0]*size[1]//2 and dds[84:88]==b'DXT1','Incorrect BC1 preview')
        dds[8:12]=(0x81007).to_bytes(4,'little')
        dds[20:24]=(size[0]*size[1]//2).to_bytes(4,'little')
        dds[28:32]=(1).to_bytes(4,'little')
        with Image.open(io.BytesIO(dds)) as check: check.load()
        store(folder/'preview.dds',dds)
    # CodXe r351 reads the name from here instead.
    store(folder/'map.json',json.dumps(dict(version=1,name=title,description=description),indent=2).encode('ascii'))
    store(folder/'map.arena','\r\n'.join(lines+['}','']).encode('ascii'))
