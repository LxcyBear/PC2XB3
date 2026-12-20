# Third-party notices

| Component | Use | Licence |
| --- | --- | --- |
| [OpenAssetTools](https://github.com/Laupetin/OpenAssetTools), [Xenon fork](https://github.com/michaeloliverx/OpenAssetTools) at `3beaa7c8` | The World at War structure definitions and generated loaders behind `tools/oat-xenon/schema`. The generated source (`prebuilt/*.cc`) and the compiled `.wasm` are included. `schema/build.py` rebuilds them. | GPL-3.0 |
| [CodXe](https://github.com/michaeloliverx/codxe) | Loads the converted maps on the console. Not included. | MIT |
| [PyAV](https://github.com/PyAV-Org/PyAV) with [FFmpeg](https://ffmpeg.org) | Audio decoding. In the Windows package, or installed with pip. | BSD-3-Clause; FFmpeg LGPL/GPL |
| [Pillow](https://python-pillow.org) | Image handling. In the Windows package, or installed with pip. | MIT-CMU |
| [Python](https://www.python.org) and [PyInstaller](https://pyinstaller.org) | The programs in the Windows package. | PSF; GPL-2.0 with an exception for packaged programs |
| [Node.js](https://nodejs.org) | Runs the structure reader. In the Windows package. | MIT and others |
| [.NET](https://github.com/dotnet/runtime) | Runs the texture and animation encoders. In the Windows package. | MIT |

**Not included:** Xbox 360 SDK files, and any file from Call of Duty: World at War or from a custom map. The XMA encoder's
own code is supplied as source and as compiled objects. It is linked on your computer with your own copy of the SDK.

Call of Duty is a trademark of Activision. This project is not affiliated with or endorsed by Activision or Microsoft.
