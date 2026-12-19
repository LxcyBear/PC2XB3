"""Build an isolated ABI observer for the two T4 ZoneCode schemas.

Uses a 32-bit WebAssembly data model on either host. Never runs extraction,
writes to the source tree, or returns asset bytes. Keep the generated loader
in the build cache. It validates traversal, not the full OAT asset registry.
"""
from pathlib import Path
import argparse
import re
import subprocess

HERE = Path(__file__).resolve().parent


def clean(text):
    return re.sub(r'^#(?:include|pragma once).*$', '', text, flags=re.M)


def source(oat, game):
    common = oat / 'src/Common/Game'
    generated = oat / 'build/src/ZoneCode/Game' / game
    body = ['#include "reader.hpp"']
    for family in ('T4','T4Xenon') if game=='T4Xenon' else ('T4',):
        body.append(f'#include "Game/{family}/{family}_Assets.h"')
        body.append(clean((common/family/(family+'.h')).read_text()))
    if game=='T4Xenon':
        body.append(clean((oat/'src/ZoneCommon/Game/T4Xenon/AssetEndianSwapT4Xenon.h').read_text()))
    source = (oat/f'src/ZoneLoading/Game/{game}/ContentLoader{game}.cpp').read_text()
    cases = re.findall(r'LOAD_ASSET\((ASSET_TYPE_\w+), (\w+), (\w+)\)',source)
    for f in sorted(generated.glob('XAssets/*/*_load_db.h')):
        body.append(clean(f.read_text()).replace('Actions_GfxImage m_actions;', ''))
    body.append('using namespace '+game+';')
    for f in sorted(generated.glob('XAssets/*/*_load_db.cpp')):
        s=clean(f.read_text()).replace(', m_actions(zone)','')
        # Post-load copies and registry marking are beyond the byte traversal.
        s=re.sub(r' +m_actions\..*?;',r' ',s)
        s=re.sub(r'    if \(m_asset_info == nullptr && \*pAsset != nullptr\)\s+m_asset_info = .*?;', '',s)
        k=s.index('    AssetInfoCollector assetInfo(')
        tag=re.search(r'AssetMarker<(\w+)> marker',s[k:])[1]
        s=s[:k]+f'    finish<{tag}>(pAsset);\n}}\n'
        s=re.sub(r'(\S+) = m_stream.Alloc<([^>]+)>\(([^;]+)\);',r'\1 = m_stream.Alloc<\2>(\3, &(\1), "\2");',s)
        s=re.sub(r'm_stream\.(Load(?:Partial)?)<([^>]+)>\(([^,;\n]+?)([,\)])',r'm_stream.\1<\2>(\3, "\2"\4',s)
        s=s.replace('    m_asset_info = nullptr;\n    \n    var','    m_asset_info = nullptr;\n    \n    var')
        s=re.sub(r'(XAssetInfo<[^>]+>\* Loader_\w+::Load\(.*?\)\n\{)',r'\1\n    event(6,loc(pAsset),kind,u(*pAsset),idx,0,0);',s)
        body.append(s)
    branches='\n'.join(f'case {kind}: Loader_{cls}(z,stream).Load(&a->header.{field});break;' for kind,cls,field in cases)
    body.append((HERE/'walk.hpp').read_text().replace('//DISPATCH',branches))
    return '\n'.join(body)


def main():
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument('--oat',type=Path,default=Path('.deps/OpenAssetTools-xenon'))
    p.add_argument('--out',type=Path,default=Path('.cache/schema'))
    p.add_argument('--compiler',default='clang++')
    args=p.parse_args()
    args.out.mkdir(parents=True,exist_ok=True)
    for game in ('T4','T4Xenon'):
        cpp=args.out/(game+'.cc')
        cpp.write_text(source(args.oat,game))
        command=[args.compiler,'--target=wasm32','-mbulk-memory','-std=c++20','-fms-extensions',
                 '-D_MSVC_LANG=202002L','-DARCH_x86','-DXENON='+str(int(game=='T4Xenon')),
                 '-fno-exceptions','-fno-rtti','-fno-strict-aliasing','-nostdlib','-O2',
                 '-Wl,--no-entry','-Wl,--allow-undefined','-Wl,--export-memory','-Wl,-z,stack-size=1048576',
                 '-I'+str(HERE),'-I'+str(args.oat/'src/Common'),str(cpp),'-o',str(cpp.with_suffix('.wasm'))]
        subprocess.run(command,check=True)


if __name__=='__main__':
    main()
