# Diablo II Hausos

Decompiled source code of Diablo II 1.04c, reconstructed from the original binaries, that builds to modules
byte-for-byte identical to the originals. A module is added
here once its build matches the original; the modules so far (Diablo II.exe is unchanged by patches 1.04b / 1.04c; patch 1.04c changes only Game.exe,
its DLLs and D2VidTst.exe are the 1.04b files):

| file | size | sha256 |
|---|---|---|
| `D2Net.dll` | 49,192 | `bee5d7a98fc298ffa6a6deb44bd198098f544e1732125aec3514d8b00d574f76` |
| `D2Lang.dll` | 73,769 | `05ffab3bce5201702717910a6701e9d447c3c8b098ddb4f840ef52a3ec77e12f` |
| `D2MCPClient.dll` | 49,198 | `07a0fc70165cd5c36966614b8e3a786021a257074034a01beaf888fa7631b2a4` |
| `D2Gdi.dll` | 49,192 | `5f09b0043092891631b6676bfaecf8b33d03de287a355023ac50e2691dfb76b1` |
| `D2DDraw.dll` | 81,962 | `3f5544df2405d6bc0e45072e9e3e55c5a0feb5141b3c1b6a3405c3534358e441` |
| `D2sound.dll` | 86,058 | `b81d8140d78da156bd900c6fcf29cac06f73ba079cdbca5e987e09f432117d40` |
| `D2Launch.dll` | 159,787 | `0dcd371eccbe88d786df4ef85be103b80208d226cbcb1999978cac41bf5ea599` |
| `D2Multi.dll` | 143,402 | `14846d53394914dd8a779ffd0229b75f071d7603b1cb6c71c27927c7e42c3b6e` |
| `D2Glide.dll` | 94,250 | `da28f0b5290d0804b88aaef2df73cf4e73367134e07c0c95b172879b82293d94` |
| `D2Direct3D.dll` | 110,637 | `533b96f9fceb077f300bcdaf9ea08646962eaa45655a420a5486a6d58b9c9c1c` |
| `D2Game.dll` | 827,433 | `6b4bbe026d3e941499a3f2074906017d3084d86295bbdb0e7a983dd68037707d` |
| `D2Common.dll` | 569,387 | `a3feb017b5573924d4d614f0a5b47fa3aaa19e7563a8e3bf06509be8bc1661a7` |
| `Bnclient.dll` | 118,827 | `38fe084db182451ab13c4f02d56bf1c8d1acb89189f8803fbb53ea56f22365a7` |
| `Fog.dll` | 159,782 | `979d660c0fb7316acf036d752a71555671c7a20092e445cc1a4f5eec6d5918cd` |
| `D2gfx.dll` | 81,960 | `45b33543b52451d5c53d19595dc8d350bb28f7557febfa8e4d2480b6e00e0eae` |
| `D2Win.dll` | 143,400 | `ad2270abb74432dce0c1e4396da970a5cb8555557e9e3fbc9919d873668e68d3` |
| `D2CMP.dll` | 159,784 | `2b15ce031bd9c1f674456ca4fe789656fe12090af89cc1f25b0bb66209103b35` |
| `Storm.dll` | 266,280 | `2b6a27f223aac30d2d383f185705be55f43f37a687aa76ebe307a1035b6eea2d` |
| `D2VidTst.exe` | 176,128 | `78d6a6b3a53e99672b36b2ab5ab5d88d012c0fa8d777951b3b166a61abef1df6` |
| `Game.exe` | 49,152 | `d5bed259c982a905128cc665bec403edccd35783b11a0223ff40d1046e400fd4` (see below) |
| `Diablo II.exe` | 32,768 | `02cb5b72f4f7e32b3450c26ca59005a4077ac633adb8898e382abb5a31aa71a2` |
| `D2Client.dll` | 938,027 | `64b3a5fb13f282be593317156bc1698ef878f00cf632a9021e3baeaf57e2549b` |

**Game.exe** is the one module without the original's sha256: the shipped Game.exe (387,107 bytes, sha256 `a00b99dd9fa3e98b38ef0d44988afb4e5781309e2cfcd27e81e438d4f61a2072`) is this program wrapped by the SecuROM 4.07.00 copy protection (1.04b: the same program, version 1.0.4.1 and an earlier link time, wrapped by 4.27.00), which encrypted its code and added its own sections. The build here is the program as Blizzard's linker wrote it, before the wrapper; every byte of it that survives in the shipped file is identical: the headers, `.rdata`, `.data`, `.rsrc`, the head of `.reloc`, and the code, compared after decrypting it from the file on disk (the wrapper encrypts the code with `C[i] = (P[i] ^ P[i+1]) + K[i % 14]`, the same cipher and key as in 1.01 - 1.04b). The 188 API call operands, which the wrapper rewrote, and a 512-byte start-up block, encrypted a second time, cannot be compared on disk.

## Requirements

Linux x86-64 with: `wine` (10.0 tested, with 32-bit support), `faketime`, `python3` (3.8+), `curl`, `7z`, `cabextract`.

Debian/Ubuntu: `sudo apt install wine wine32:i386 faketime python3 curl p7zip-full cabextract`
(for `wine32:i386`, run `sudo dpkg --add-architecture i386 && sudo apt update` first).

## Build

```sh
sh setup.sh     # one time: downloads ~2 GB, unpacks the toolchain into toolchain/
sh build.sh     # builds every module into out/ and checks each sha256
```

`build.sh` ends with one `OK` line per module (`out/D2Net.dll: OK`, ...). Use a path without spaces.

Bnclient.dll, D2CMP.dll, Storm.dll, D2Client.dll, D2VidTst.exe, Game.exe and Diablo II.exe also need data that is not in this repository (Blizzard's data: three tables, Storm's public key and palette, five icons, D2VidTst's eight translations). The build
downloads them on every run from https://github.com/seperaGG/d2hausos-assets (`tools/fetch-assets.sh`, into
out/assets; needs git and network). `PROP=<dir> sh build.sh` uses a local copy of that repository instead.
This copy (branch v1.04c) downloads the assets branch `v1.04b`: the assets repository has one branch per game version, and each branch of this repository builds against its own: main (1.00) uses `v1.00`, v1.01 uses `v1.01`, v1.02 uses `v1.02`, v1.03 uses `v1.03`, v1.04b uses `v1.04b`; v1.04c uses `v1.04b` too, since no asset differs between 1.04b and 1.04c. `D2_ASSETS_BRANCH=<branch> sh build.sh` takes another
assets branch; the line `assets: branch ..., commit ...` in the build output shows which one was used.

## Downloads

`setup.sh` fetches these and checks their sha256. If a download fails (archive.org is sometimes slow or returns
500), download it yourself into `downloads/` under the same file name and run `setup.sh` again.

| what | link | sha256 |
|---|---|---|
| Visual Studio 6.0 Enterprise, disc 1 (cl 12.00.8168, link 6.00.8168) | <https://archive.org/download/X04-62912/1999-02_X04-62912_X04-62912_VSE60I_01.7z> | `7bb1ce5bdd40d3e899371b62b8828d7a400f292346e73d5ecd1c5e9da355a348` |
| Platform SDK, April 2000 (headers, system import libraries, msvcrt.dll) | <https://archive.org/download/x05-74598_0600_Platform_SDK_April2000_Edition.iso.7z/x05-74598_0600_Platform_SDK_April2000_Edition.iso.7z> | `d997b70fac386e46cfde7f509747869f5887cb87b88d09fb3495ee7096b6778f` |
| Platform SDK, September 1999 (MSDN October 1999 disc 6; only its ddraw.lib, for D2VidTst) | <https://archive.org/download/msdn-disc6-october-1999-x05-05207/1_PLATSDK.iso> | `6ebf3a588079468faded09f1877296887e1d18d26a4298caabfb26a0fce1221b` |
| wibo 1.2.0 (runs cl and lib on Linux) | <https://github.com/decompals/wibo/releases/download/1.2.0/wibo-i686> | `2575d3b0a2f408b2c2b0850db56f1af5d005a138394a6774eba77b6708ecc304` |
| Visual C++ 6.0 SP3 back end and cvtres (c2.dll 12.00.8447, cvtres 5.00.1736; decomp.me's msvc6.3 package, for Diablo II.exe) | <https://github.com/OmniBlade/decomp.me/releases/download/msvcwin9x/msvc6.3.tar.gz> | `84f73e718b3671bfd5de3b7764622b07633b572ee826ca3b77602d224c128608` |
| Visual C++ 2.0 (2.00.4244; its LIB.EXE and LINK.EXE, CHKSTK.OBJ and MSVCRT.LIB, for Storm) | <https://dl.winworldpc.com/Abandonware%20Applications/PC/Microsoft%20Visual%20C++%202.0%20(2.00.4244).7z> (item page <https://winworldpc.com/download/47c39fe2-809a-6218-c39a-11c3a4e284a2>) | `adc2260534258ee84fdbccf46609ba587d4126113f4ddbc30e9b56eff80ca761` |
| Visual Studio 6.0 Service Pack 4 (cl 12.00.8804, c1 / c1xx 12.00.8867, c2 12.00.8799, link 6.00.8447, cvtres 5.00.1736 and the SP4 C runtime libraries; every 1.04b / 1.04c module) | <https://archive.org/download/X05-86592/2000-08_X05-86592_X05-78367_vs6sp4.7z> | `09ea2026811f1d29a403aebd9f799528ddbd664c0aedd7b809c1b395f82ba831` |
| PKWARE Data Compression Library for Win32 1.11, `IMPLODE.LIB` (Storm's codec) | <https://raw.githubusercontent.com/seperaGG/d2hausos-tools/45a4e774fd915c280e489db1ea4bbbac18a0e602/pkware-dcl-1.11/IMPLODE.LIB> | `96f062c932474721b0390b4dd5abd4802e93f3393a60be8b14dd2cf9f7df7490` |
| Intel JPEG Library 1.1 import library `ijl11.lib` (1999-08-05, Intel's redistributable; for D2Win) | <https://raw.githubusercontent.com/seperaGG/d2hausos-tools/45a4e774fd915c280e489db1ea4bbbac18a0e602/intel-ijl-1.1/ijl11.lib> | `ba187eb00a12d0d90593cbcd994686a618ab7839f1599f7ab7d16ddc9c3d16b6` |

Item pages: <https://archive.org/details/X04-62912>,
<https://archive.org/details/x05-74598_0600_Platform_SDK_April2000_Edition.iso.7z> (a torrent is offered there too),
<https://archive.org/details/msdn-disc6-october-1999-x05-05207>, <https://archive.org/details/X05-86592>.

## Contents

| path | what |
|---|---|
| `D2Net/`, `D2Lang/`, `D2MCPClient/`, `D2Gdi/`, `D2DDraw/`, `D2sound/`, `D2Launch/`, `D2Multi/`, `D2Glide/`, `D2Direct3D/`, `D2Game/`, `D2Common/`, `Bnclient/`, `Fog/`, `D2gfx/`, `D2Win/`, `D2CMP/`, `Storm/`, `D2VidTst/`, `Game/`, `DiabloII/`, `D2Client/` | one directory per module: the source, export `.def` files, and `lib/*.def` for the import libraries of the game DLLs it calls (D2Gdi, D2DDraw, D2Glide and D2Direct3D also have `lib/mklonglib.py` and `lib/*.exports`, which write their old-format smackw32.lib, binkw32.lib and glide3x.lib; D2Net, D2Common, D2Game and D2Client have `STANDIN/` with empty files their links count (4, 8, 14 and 15); D2Launch has `lib/D2WinSyms.c`, the symbols its D2Win.lib is built from; D2Common has `hell/`, the D2Hell static library's files (D2gfx's is HellDebug.cpp; D2Win's Archive.cpp and HellBits.cpp; D2CMP's Archive.cpp and D2CmpMisc.cpp; D2Game's `D2HELL/CRC.cpp`); D2Win has `lib/D2gfxSyms.c`, the symbols its D2gfx.lib is built from; D2CMP has `D2CMPLinkNames.h`, the linker names it is compiled with, and `lib/ImageFit1.cpp` and `lib/ImageFit2.cpp`, two empty objects its link counts; D2Common and D2Client have `lib/renobj.py` and `lib/selfnames.txt` / `lib/objnames.txt`, which rename symbols in copies of their objects before the link; Bnclient has `Bnclient.rc`, its resource (a dialog); Storm has `Storm.rc` and `Storm.mc`, its resources and message table, `lib/CRTDLL.def` for its old-format CRTDLL.lib and `lib/arextract.py`, which takes one object out of a library; D2VidTst, an exe, has `D2VidTst.rc` and `D2VidTstLang.rc`, its resources and the eight translations, and D2Hell's files under `D2Hell/SRC/`; DiabloII (Diablo II.exe, the launcher) has `DiabloII.rc`, its resources; Game has `Game.rc`; D2Client has its sources in the original's folders (`MISC/`: files whose folder is not known), D2Hell's files `D2Hell/SRC/Archive.cpp`, `D2Hell/SRC/Window.cpp` (not linked in 1.04b), `HellFault.cpp`, `HellReport.cpp` and `HellMem.cpp`, `D2Client.rc`, its resources, and `lib/D2WinSyms.c`, the symbols its D2Win.lib is built from) |
| `include/` | headers shared by the modules |
| `setup.sh` | makes `toolchain/` from the downloads |
| `build.sh` | compiles and links every module |
| `LICENSE` | MIT License |
| `tools/msvc.sh` | runs `cl`/`lib`/`cvtres` (and `cl-sp3`/`cvtres-sp3`, VC6 SP3's back end and cvtres; `lib20`, VC 2.0's lib) under wibo and `link`/`rc`/`mc` under Wine, with the linker on a fixed clock so it writes the original timestamps; `D2_TOOLSET=sp4` / `sp4c2` selects VC6 SP4's compiler (or RTM's front end with SP4's back end), linker and C runtime |
| `tools/bin2inc.py`, `tools/fetch-assets.sh`, `tools/restype.py` | write a downloaded table as a C initializer list; download the assets; join D2VidTst's resource files and give its compiled dialogs their resource type |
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
