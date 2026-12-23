# The window and the command line tool, sharing one set of libraries. tools/ is copied beside them by build.py.
import ast
from pathlib import Path
from PyInstaller.utils.hooks import collect_submodules
ROOT = Path(SPECPATH).parent
used = set()      # the scripts in tools/ and t5/ are run from disk, so PyInstaller can't see what they import
scripts = [p for d in ('tools', 't5') for p in (ROOT/d).rglob('*.py')]
own = {p.stem for p in scripts} | {'t4', 'bo1'}
for p in scripts:
    for node in ast.walk(ast.parse(p.read_text('utf8'))):
        if isinstance(node, ast.Import): used |= {n.name for n in node.names}
        elif isinstance(node, ast.ImportFrom) and not node.level: used.add(node.module)
used = [u for u in used if u.split('.')[0] not in own]
common = dict(pathex=[str(ROOT)], hiddenimports=used + collect_submodules('av') + ['PIL.DdsImagePlugin', 'PIL.PngImagePlugin', 'PIL.JpegImagePlugin', 'PIL.BmpImagePlugin', 'PIL.TgaImagePlugin', 'PIL.WebPImagePlugin'],
              excludes=['numpy', 'pytest', 'setuptools'])
cli = Analysis([str(ROOT/'pc2xb3.py')], **common)
gui = Analysis([str(ROOT/'gui.py')], **common)
utf8 = [('X utf8', None, 'OPTION')]
exes = [EXE(PYZ(a.pure), a.scripts, utf8, exclude_binaries=True, name=name, console=console, upx=False)
        for a, name, console in ((cli, 'pc2xb3-cli', True), (gui, 'PC2XB3', False))]
COLLECT(*exes, cli.binaries, cli.datas, gui.binaries, gui.datas, name='PC2XB3', upx=False)
