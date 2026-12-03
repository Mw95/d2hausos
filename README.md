# Diablo II Hausos

Decompiled source code of Diablo II 1.01, reconstructed from the original binaries, that builds to modules
byte-for-byte identical to the originals. A module is added
here once its build matches the original; the modules so far (D2Server.dll and D2MultiLAN.dll are not in the 1.01
patch: theirs are the 1.00 files):

| file | size | sha256 |
|---|---|---|
| `D2Net.dll` | 49,152 | `33cd7570450dd582ea5a7077b63572d82df44f368828a5e19650b9e66d81b8c5` |
| `D2Lang.dll` | 110,592 | `cca0cf7fc6778bfc6caa7e3a17fcf0ba3ae6b1bc9fd9245b767790c79dce460d` |
| `D2MCPClient.dll` | 53,248 | `2aa6c3b2989f21f9c3de212b375b21202eb90ddf90a3d9301353b0c7058ab9be` |
| `D2Gdi.dll` | 57,344 | `0441a736de48082ac1c74152fe6e11c84d4b32e72bdbca21a4fb175eed70f93c` |
| `D2DDraw.dll` | 118,784 | `ca0ad615a4338676c8298e4d206dc53cf07b7938b723d3cbed7c25e7f6b80e0f` |
| `D2sound.dll` | 143,360 | `d434fda568b8338cc0bd1db3a2558337d2f4d2b56cd05ba172187efdf0e2667d` |
| `D2Launch.dll` | 212,992 | `5ae6fe91f5cca58d681d8ced1484c9478477c8f2ba152a64a6ff4f220ae62b90` |
| `D2Multi.dll` | 192,512 | `ae8cfbb255e64c8e9e41c4bf54cd975e716bf98bbba5af2cb7f50dfc149bad0c` |
| `D2Glide.dll` | 139,264 | `4833747db51971e3d6858f97360410b601e18ef6e52322f899a24373bacb22ee` |
| `D2Direct3D.dll` | 172,032 | `3169adb5acd09a55420784aa63d939e383ccf9ccf8558b05472a285ab66dba9f` |
| `D2Game.dll` | 802,816 | `ba2a573c7e802f1b5ba8209b701f7dee0d956a16fe0c9e6f7282df18bbac8756` |
| `D2Common.dll` | 724,992 | `ee2c05c8b0671881f36903be3d553d94e0799b613220af2c5f1b161f824c83fd` |
| `D2MultiLAN.dll` | 119,112 | `45b2a54d4108cba651a0de5fa165cf99e10be110352bff566b4c30d0cf3aa2d6` |
| `Bnclient.dll` | 159,744 | `bc229f5e65c570d7b1562e65da03efbba9a45e027300ba8c2c6caa809607f5c8` |
| `Fog.dll` | 212,992 | `e3de583cdfe7a62983df8b7db14fb95be68fe5b36c7e995b485368feab626566` |
| `D2gfx.dll` | 135,168 | `36a23269e1885f253aff64a8abf0e54d3262844f643e155944d37fc8819d216f` |
| `D2Win.dll` | 196,608 | `b6a928e4a529d55d3778a0cdcd8096f1ab24c1f3c603f1cbbf240415a997790d` |
| `D2CMP.dll` | 229,376 | `476c2867012fcff08bf897fa23a017682d1947bed2f104ab930ef29ae88ceadc` |
| `Storm.dll` | 262,144 | `21808816911373cf128fc50bb2a53e1635af12807b3caf603b1c38206fdf735d` |
| `D2Server.dll` | 184,320 | `ccaaeb7800376991482e74f4e0e2c01f16088a197d45d38f39eb16ee50c2513b` |
| `D2VidTst.exe` | 98,304 | `2c3d08db2d9595a4b2f3462e53be571436a70c9d883abdb008b170e8d95ecc26` |
| `Game.exe` | 49,152 | `4ce3f201983df014e01887d0a60553a627ab07a510a198f7eb5631d7e299c6cd` (see below) |
| `Diablo II.exe` | 32,768 | `02cb5b72f4f7e32b3450c26ca59005a4077ac633adb8898e382abb5a31aa71a2` |
| `D2Client.dll` | 1,265,664 | `1f7799a04e15c2c7b2028ef79b0ecf81640d075cb745bb5a03f9261ebbf67a68` |

**Game.exe** is the one module without the original's sha256: the shipped Game.exe 1.01 (sha256 `b115fa675290eab1e664bbb7aa469d5701ee75e86765210a2c030c4251a01f22`) is this program wrapped by the SecuROM 4.07.00 copy protection, which encrypted its code and added its own sections. The build here is the program as Blizzard's linker wrote it, before the wrapper; every byte of it that survives on disk in the shipped file is identical, except 443 bytes inside the 116 API calls the wrapper rewrote, which cannot be compared on disk.

## Requirements

Linux x86-64 with: `wine` (10.0 tested, with 32-bit support), `faketime`, `python3` (3.8+), `curl`, `7z`, `cabextract`.

Debian/Ubuntu: `sudo apt install wine wine32:i386 faketime python3 curl p7zip-full cabextract`
(for `wine32:i386`, run `sudo dpkg --add-architecture i386 && sudo apt update` first).

## Build

```sh
sh setup.sh     # one time: downloads ~1.6 GB, unpacks the toolchain into toolchain/
sh build.sh     # builds every module into out/ and checks each sha256
```

`build.sh` ends with one `OK` line per module (`out/D2Net.dll: OK`, ...). Use a path without spaces.

Bnclient.dll, D2CMP.dll, Storm.dll, D2Server.dll, D2Client.dll, D2VidTst.exe, Game.exe and Diablo II.exe also need data that is not in this repository (Blizzard's data: three tables, Storm's public key and palette, six icons). The build
downloads them on every run from https://github.com/seperaGG/d2hausos-assets (`tools/fetch-assets.sh`, into
out/assets; needs git and network). `PROP=<dir> sh build.sh` uses a local copy of that repository instead.

## Downloads

`setup.sh` fetches these and checks their sha256. If a download fails (archive.org is sometimes slow or returns
500), download it yourself into `downloads/` under the same file name and run `setup.sh` again.

| what | link | sha256 |
|---|---|---|
| Visual Studio 6.0 Enterprise, disc 1 (cl 12.00.8168, link 6.00.8168) | <https://archive.org/download/X04-62912/1999-02_X04-62912_X04-62912_VSE60I_01.7z> | `7bb1ce5bdd40d3e899371b62b8828d7a400f292346e73d5ecd1c5e9da355a348` |
| Platform SDK, April 2000 (headers, system import libraries, msvcrt.dll) | <https://archive.org/download/x05-74598_0600_Platform_SDK_April2000_Edition.iso.7z/x05-74598_0600_Platform_SDK_April2000_Edition.iso.7z> | `d997b70fac386e46cfde7f509747869f5887cb87b88d09fb3495ee7096b6778f` |
| Platform SDK, September 1999 (MSDN October 1999 disc 6; only its shell32.lib, for D2gfx, and ddraw.lib, for D2VidTst) | <https://archive.org/download/msdn-disc6-october-1999-x05-05207/1_PLATSDK.iso> | `6ebf3a588079468faded09f1877296887e1d18d26a4298caabfb26a0fce1221b` |
| wibo 1.2.0 (runs cl and lib on Linux) | <https://github.com/decompals/wibo/releases/download/1.2.0/wibo-i686> | `2575d3b0a2f408b2c2b0850db56f1af5d005a138394a6774eba77b6708ecc304` |
| Visual C++ 6.0 SP3 back end and cvtres (c2.dll 12.00.8447, cvtres 5.00.1736; decomp.me's msvc6.3 package, for D2VidTst and Diablo II.exe) | <https://github.com/OmniBlade/decomp.me/releases/download/msvcwin9x/msvc6.3.tar.gz> | `84f73e718b3671bfd5de3b7764622b07633b572ee826ca3b77602d224c128608` |
| Visual C++ 2.0 (2.00.4244; its LIB.EXE and LINK.EXE, CHKSTK.OBJ and MSVCRT.LIB, for Storm) | <https://dl.winworldpc.com/Abandonware%20Applications/PC/Microsoft%20Visual%20C++%202.0%20(2.00.4244).7z> (item page <https://winworldpc.com/download/47c39fe2-809a-6218-c39a-11c3a4e284a2>) | `adc2260534258ee84fdbccf46609ba587d4126113f4ddbc30e9b56eff80ca761` |
| PKWARE Data Compression Library for Win32 1.11, `IMPLODE.LIB` (Storm's codec) | <https://raw.githubusercontent.com/seperaGG/d2hausos-tools/45a4e774fd915c280e489db1ea4bbbac18a0e602/pkware-dcl-1.11/IMPLODE.LIB> | `96f062c932474721b0390b4dd5abd4802e93f3393a60be8b14dd2cf9f7df7490` |
| Intel JPEG Library 1.1 import library `ijl11.lib` (1999-08-05, Intel's redistributable; for D2Win) | <https://raw.githubusercontent.com/seperaGG/d2hausos-tools/45a4e774fd915c280e489db1ea4bbbac18a0e602/intel-ijl-1.1/ijl11.lib> | `ba187eb00a12d0d90593cbcd994686a618ab7839f1599f7ab7d16ddc9c3d16b6` |

Item pages: <https://archive.org/details/X04-62912>,
<https://archive.org/details/x05-74598_0600_Platform_SDK_April2000_Edition.iso.7z> (a torrent is offered there too),
<https://archive.org/details/msdn-disc6-october-1999-x05-05207>.

## Contents

| path | what |
|---|---|
| `D2Net/`, `D2Lang/`, `D2MCPClient/`, `D2Gdi/`, `D2DDraw/`, `D2sound/`, `D2Launch/`, `D2Multi/`, `D2Glide/`, `D2Direct3D/`, `D2Game/`, `D2Common/`, `D2MultiLAN/`, `Bnclient/`, `Fog/`, `D2gfx/`, `D2Win/`, `D2CMP/`, `Storm/`, `D2Server/`, `D2VidTst/`, `Game/`, `DiabloII/`, `D2Client/` | one directory per module: the source, export `.def` files, and `lib/*.def` for the import libraries of the game DLLs it calls (D2Gdi, D2DDraw, D2Glide and D2Direct3D also have `lib/mklonglib.py` and `lib/*.exports`, which write their old-format smackw32.lib, binkw32.lib and glide3x.lib; D2Launch has `lib/D2WinSyms.c`, the symbols its D2Win.lib is built from; D2Common and D2Server have `hell/`, the D2Hell static library's files (D2gfx's three are HellReport.cpp, D2gfxMisc.cpp and HellWindow.cpp; D2Win's two HellArchive.cpp and HellBits.cpp; D2CMP's two Archive.cpp and D2CmpMisc.cpp); D2Win has `lib/D2gfxSyms.c`, the symbols its D2gfx.lib is built from; D2CMP has `D2CMPLinkNames.h`, the linker names it is compiled with, and `lib/ImageFit1.cpp` and `lib/ImageFit2.cpp`, two empty objects its link counts; D2Common has `lib/renobj.py` and `lib/selfnames.txt`, which rename symbols in copies of its objects before the link; D2MultiLAN has `lib/coffpad.py`, which pads the debug data of its objects before the link; Bnclient has `Bnclient.rc`, its resource (a dialog); Storm has `Storm.rc` and `Storm.mc`, its resources and message table, `lib/CRTDLL.def` for its old-format CRTDLL.lib and `lib/arextract.py`, which takes one object out of a library; D2Server has `D2Server.rc`, its resources; D2VidTst, an exe, has `D2VidTst.rc` likewise, and D2Hell's three files under `D2Hell/SRC/`: Fault.cpp, Window.cpp (the original's names) and Report.cpp; DiabloII (Diablo II.exe, the launcher) has `DiabloII.rc`, its resources; D2Client has its sources in the original's folders (`MISC/`: files whose folder is not known), `STANDIN/` with nineteen empty files its link counts, D2Hell's five files `HellArchive.cpp`, `HellFault.cpp`, `HellReport.cpp`, `HellMem.cpp` and `HellWindow.cpp`, `D2Client.rc`, its resources, `lib/D2WinSyms.c`, the symbols its D2Win.lib is built from, and `lib/renobj.py` and `lib/objnames.txt`, which rename symbols in copies of its objects before the link) |
| `include/` | headers shared by the modules |
| `setup.sh` | makes `toolchain/` from the downloads |
| `build.sh` | compiles and links every module |
| `LICENSE` | MIT License |
| `tools/msvc.sh` | runs `cl`/`lib` (and `cl-sp3`/`cvtres-sp3`, VC6 SP3's back end and cvtres; `lib20`, VC 2.0's lib) under wibo and `link`/`rc`/`mc` under Wine, with the linker on a fixed clock so it writes the original timestamps |
| `tools/sdk-include.py` | rebuilds the SDK's header directory from its cabinet files |

`toolchain/`, `downloads/` and `out/` are created by the scripts and are not part of the repository.

## License and disclaimer

The source code and scripts in this folder are released under the MIT License; see [`LICENSE`](LICENSE). The
license covers only this project's own files. It does not cover the Microsoft tools and SDK, Intel's `ijl11.lib` and PKWARE's `IMPLODE.LIB` that
`setup.sh` downloads, nor any Diablo II game files, which remain the property of their respective owners.

Diablo II Hausos is an unofficial, fan-made project. It is not affiliated with, endorsed, sponsored or approved by
Blizzard Entertainment, Inc. Diablo, Diablo II, Blizzard and Blizzard Entertainment are trademarks or registered
trademarks of Blizzard Entertainment, Inc. in the U.S. and/or other countries. All other trademarks are the property
of their respective owners.
