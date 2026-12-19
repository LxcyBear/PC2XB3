# Third-party notices

| Component | Use | Licence |
| --- | --- | --- |
| [OpenAssetTools](https://github.com/Laupetin/OpenAssetTools), [Xenon fork](https://github.com/michaeloliverx/OpenAssetTools) at `3beaa7c8` | The World at War structure definitions and generated loaders behind `tools/oat-xenon/schema`. The generated source (`prebuilt/*.cc`) and the compiled `.wasm` are included. `schema/build.py` rebuilds them. | GPL-3.0 |
| [CodXe](https://github.com/michaeloliverx/codxe) | Loads the converted maps on the console. Not included. | MIT |
| [FFmpeg](https://ffmpeg.org) | Audio decoding. Linked when setup builds the decoder on your computer. Not included. | LGPL/GPL |
| [Pillow](https://python-pillow.org) | Image handling. Installed with pip. | MIT-CMU |

**Not included:** Xbox 360 SDK files, and any file from Call of Duty: World at War or from a custom map. The XMA encoder is
supplied as source and is built on your computer with your own copy of the SDK.

Call of Duty is a trademark of Activision. This project is not affiliated with or endorsed by Activision or Microsoft.
