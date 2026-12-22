# Diablo II Hausos

Decompiled source code of Diablo II 1.09b (Lord of Destruction), reconstructed from the original binaries, that builds to modules
byte-for-byte identical to the originals. A module is added
here once its build matches the original; the modules so far (patch 1.09b rebuilds Bnclient.dll and Game.exe; the other
files are 1.09's, unchanged, and Diablo II.exe is still 1.07's):

| file | size | sha256 |
|---|---|---|
| `D2Net.dll` | 53,302 | `cec791f710c06182937489d8e143fc2b08c1f051486a2f791c46a1de8aa1f195` |
| `D2Lang.dll` | 77,879 | `b5b6ebad9b269d61c84ad941a5228f90f23a56cee743f87e335003b6e2265af0` |
| `D2MCPClient.dll` | 49,212 | `06f5c67bfc9404f9ec70250ad1e07ab250744ae3ecc78ef60fccdc3741f7a4fe` |
| `D2Gdi.dll` | 53,302 | `6cb28f6356930ac8a777c4c66869c816a629e68212b8bfcac5032713dfacd448` |
| `D2DDraw.dll` | 81,976 | `3f52f9fd6933e483ea914ffaef41c80bf44dd573b1275eb0adb49b7dd50d31fd` |
| `D2sound.dll` | 90,168 | `e1035269090cb875ad0b1dd981a635f9b1c39edce2f08d0b792bebb13f15fa70` |
| `D2Launch.dll` | 188,473 | `72747623dffa1133dc15c4e96dd42d8bf7304e2e0997abb68636a35daa7294c7` |
| `D2Multi.dll` | 151,608 | `bf9b2c8ba1e99669b7f15fe3254d08a4acd97ccece2d8034ce0b079f3c7548cc` |
| `D2Glide.dll` | 94,264 | `11edcc24f5369f0c4708971d6208ed905c3ded991d2dca15e665c9b5df15750b` |
| `D2Direct3D.dll` | 114,747 | `2f69a9e02f4a072c2fc1aad62aab375cffdfbc121d872c899116b71ac0951087` |
| `D2Game.dll` | 1,028,151 | `1bc4ea529b02fb18a6b165f8d668155865b4f49577a53dae3daceaf34f711eee` |
| `D2Common.dll` | 692,281 | `517e5e64d9f641df2e9112a9ed0a01e868911ff597ce9c02b28808e62c0091e3` |
| `Bnclient.dll` | 131,140 | `792ba44c6f1e028ca1f12c6c778bc2103999184597b8fe149d056ebffd682395` |
| `Fog.dll` | 180,276 | `6cd7108a415a02bf1f77486669dc3a8002900e5e80559793c187bd1c5c200799` |
| `D2gfx.dll` | 81,974 | `cde80e558ba5ed7c4e80d424eb1fb7ff9e166a635bf95ce6e38b20ae26bd3d9a` |
| `D2Win.dll` | 163,894 | `1683753728c7ab5735fbcefdfd5c38705c4995f526d7f57836a1dc937e0f7b8e` |
| `D2CMP.dll` | 159,798 | `4c53dd7c7b0bb31fda834bc9a0709ad3446979c92e35cb0cb9c652caa2826cf6` |
| `Storm.dll` | 266,294 | `83ec65e93a66ed8f31787d74939d8a38323166081bd3564204b7ab776879f2e2` |
| `D2VidTst.exe` | 176,128 | `bb6b81c02a6438a3c5ecd89fbde5e0e4ab2ae79b2f4ac9a5af60a98e8ed88f5b` |
| `Game.exe` | 94,261 | `2a0a3c4a01997cbbeab34685d45663947db08bdafbf1d714ec522a26af288461` (see below) |
| `Diablo II.exe` | 36,864 | `147e33cc5d2dd9520d143847b35c1c8410a432c605155e0d9678b5b9450a7938` |
| `D2Client.dll` | 1,138,745 | `78dcb842a17b09d798fc41f0d88c9ce335d69c92872fb91996105ade5cabee02` |

**Game.exe** is the one module without the original's sha256: the shipped Game.exe (428,163 bytes, sha256 `add36ecb630a3b7cd73700bc22298f340ce9999ba97bf172e9a034459fb44a88`) is this program (version 1.0.9.20) wrapped by the SecuROM 4.54.00 copy protection, which encrypted its code and added its own sections. The build here is the program as Blizzard's linker wrote it, before the wrapper; every byte of it that survives in the shipped file is identical: the headers, `.rdata`, `.data`, `.rsrc`, the head of `.reloc`, and the code, compared after decrypting it from the file on disk (the wrapper encrypts the code with `C[i] = (P[i] ^ P[i+1]) + K[i % 14]`, the same cipher and key as in 1.01 - 1.09). The 188 API call operands, which the wrapper rewrote, and a 512-byte start-up block, encrypted a second time, cannot be compared on disk.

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

Bnclient.dll, D2CMP.dll, Storm.dll, D2Client.dll, D2VidTst.exe, Game.exe and Diablo II.exe also need data that is not in this repository (Blizzard's data: three tables, Storm's public key and palette, six icons, D2VidTst's eight translations). The build
downloads them on every run from https://github.com/seperaGG/d2hausos-assets (`tools/fetch-assets.sh`, into
out/assets; needs git and network). `PROP=<dir> sh build.sh` uses a local copy of that repository instead.
This copy (branch v1.09b) downloads the assets branch `v1.09b`: the assets repository has one branch per game version, and each branch of this repository builds against its own: main (1.00) uses `v1.00`, every other branch the assets branch of the same name (a version whose assets equal an older version's starts as a copy of that branch). `D2_ASSETS_BRANCH=<branch> sh build.sh` takes another
assets branch (`v1.08` and `v1.09` have the same files); the line `assets: branch ..., commit ...` in the build output shows which one was used.

## Downloads

`setup.sh` fetches these and checks their sha256. If a download fails (archive.org is sometimes slow or returns
500), download it yourself into `downloads/` under the same file name and run `setup.sh` again.

| what | link | sha256 |
|---|---|---|
| Visual Studio 6.0 Enterprise, disc 1 (cl 12.00.8168, link 6.00.8168) | <https://archive.org/download/X04-62912/1999-02_X04-62912_X04-62912_VSE60I_01.7z> | `7bb1ce5bdd40d3e899371b62b8828d7a400f292346e73d5ecd1c5e9da355a348` |
| Platform SDK, April 2000 (headers, system import libraries, msvcrt.dll) | <https://archive.org/download/x05-74598_0600_Platform_SDK_April2000_Edition.iso.7z/x05-74598_0600_Platform_SDK_April2000_Edition.iso.7z> | `d997b70fac386e46cfde7f509747869f5887cb87b88d09fb3495ee7096b6778f` |
| Platform SDK, September 1999 (MSDN October 1999 disc 6; only its ddraw.lib, for D2VidTst) | <https://archive.org/download/msdn-disc6-october-1999-x05-05207/1_PLATSDK.iso> | `6ebf3a588079468faded09f1877296887e1d18d26a4298caabfb26a0fce1221b` |
| wibo 1.2.0 (runs cl and lib on Linux) | <https://github.com/decompals/wibo/releases/download/1.2.0/wibo-i686> | `2575d3b0a2f408b2c2b0850db56f1af5d005a138394a6774eba77b6708ecc304` |
| Visual C++ 6.0 SP3 back end, cvtres and link (c2.dll 12.00.8447, cvtres 5.00.1736, link 6.00.8447; decomp.me's msvc6.3 package, for Diablo II.exe) | <https://github.com/OmniBlade/decomp.me/releases/download/msvcwin9x/msvc6.3.tar.gz> | `84f73e718b3671bfd5de3b7764622b07633b572ee826ca3b77602d224c128608` |
| Visual C++ 2.0 (2.00.4244; its LIB.EXE and LINK.EXE, CHKSTK.OBJ and MSVCRT.LIB, for Storm) | <https://dl.winworldpc.com/Abandonware%20Applications/PC/Microsoft%20Visual%20C++%202.0%20(2.00.4244).7z> (item page <https://winworldpc.com/download/47c39fe2-809a-6218-c39a-11c3a4e284a2>) | `adc2260534258ee84fdbccf46609ba587d4126113f4ddbc30e9b56eff80ca761` |
| Visual Studio 6.0 Service Pack 4 (cl 12.00.8804, c1 / c1xx 12.00.8867, c2 12.00.8799, link 6.00.8447, cvtres 5.00.1736 and the SP4 C runtime libraries; for the DLLs and Game.exe) | <https://archive.org/download/X05-86592/2000-08_X05-86592_X05-78367_vs6sp4.7z> | `09ea2026811f1d29a403aebd9f799528ddbd664c0aedd7b809c1b395f82ba831` |
| Visual Studio 6.0 Service Pack 5 (cl 12.00.8804, c1 12.00.8867, c1xx 12.00.8964, link 6.00.8447, cvtres 5.00.1736 and the SP5 C runtime libraries, for D2VidTst; a self-extracting archive that `setup.sh` reads with 7z and cabextract and never runs) | <https://archive.org/download/vcpp5/vs6sp5.exe> | `10a834041223ad21181c0e87c0a90930d976498556af2e8f959a044101e6a604` |
| Visual C++ 6.0 Processor Pack (only its back end c2.dll 13.00.9044, for D2VidTst; a self-extracting archive that `setup.sh` reads with 7z and never runs) | <https://archive.org/download/vcpp5/vcpp5.exe> | `96817df1bb0cb58e5b1d0fbcc5b993a63548182add1fbff66365401203ecfb6c` |
| DirectX 8.0 SDK (only its ddraw.lib, dsound.lib and dxguid.lib, for D2DDraw, D2Direct3D and D2sound; a self-extracting zip that `setup.sh` reads as a zip and never runs) | <https://archive.org/download/dx8sdk/dx8sdk.exe> | `719f8fe4f02af5f435aac4a90bf9ef958210e6bd1d1e9715f26d13b10a73cb6c` |
| PKWARE Data Compression Library for Win32 1.11, `IMPLODE.LIB` (Storm's codec) | <https://raw.githubusercontent.com/seperaGG/d2hausos-tools/45a4e774fd915c280e489db1ea4bbbac18a0e602/pkware-dcl-1.11/IMPLODE.LIB> | `96f062c932474721b0390b4dd5abd4802e93f3393a60be8b14dd2cf9f7df7490` |
| Intel JPEG Library 1.1 import library `ijl11.lib` (1999-08-05, Intel's redistributable; for D2Win) | <https://raw.githubusercontent.com/seperaGG/d2hausos-tools/45a4e774fd915c280e489db1ea4bbbac18a0e602/intel-ijl-1.1/ijl11.lib> | `ba187eb00a12d0d90593cbcd994686a618ab7839f1599f7ab7d16ddc9c3d16b6` |

Item pages: <https://archive.org/details/X04-62912>,
<https://archive.org/details/x05-74598_0600_Platform_SDK_April2000_Edition.iso.7z> (a torrent is offered there too),
<https://archive.org/details/msdn-disc6-october-1999-x05-05207>, <https://archive.org/details/X05-86592>, <https://archive.org/details/vcpp5>, <https://archive.org/details/dx8sdk>.

## Contents

| path | what |
|---|---|
| `D2Net/`, `D2Lang/`, `D2MCPClient/`, `D2Gdi/`, `D2DDraw/`, `D2sound/`, `D2Launch/`, `D2Multi/`, `D2Glide/`, `D2Direct3D/`, `D2Game/`, `D2Common/`, `Bnclient/`, `Fog/`, `D2gfx/`, `D2Win/`, `D2CMP/`, `Storm/`, `D2VidTst/`, `Game/`, `DiabloII/`, `D2Client/` | one directory per module: the source, export `.def` files, and `lib/*.def` for the import libraries of the game DLLs it calls (D2Gdi, D2DDraw, D2Glide and D2Direct3D also have `lib/mklonglib.py` and `lib/*.exports`, which write their old-format smackw32.lib, binkw32.lib and glide3x.lib; D2Net, Fog, D2Common, D2Game and D2Client have `STANDIN/` with empty files their links count (4, 1, 5, 9 and 11); D2Client has `lib/renobj.py` and `lib/objnames.txt`, which rename symbols in copies of its objects before the link; D2Launch has `lib/D2WinSyms.c`, the symbols its D2Win.lib is built from; D2gfx, D2Win and D2CMP carry the D2Hell library files they link (D2gfx HellDebug.cpp; D2Win Archive.cpp and HellBits.cpp; D2CMP Archive.cpp and D2CmpMisc.cpp; D2Game `D2HELL/CRC.cpp`); D2Common has `hell/`, the D2Hell static library's files; D2Common has `lib/renobj.py` and `lib/selfnames.txt`, which rename symbols in copies of its objects before the link; D2Win has `lib/D2gfxSyms.c`, the symbols its D2gfx.lib is built from; D2CMP has `D2CMPLinkNames.h`, the linker names it is compiled with, and `lib/ImageFit1.cpp` and `lib/ImageFit2.cpp`, two empty objects its link counts; Bnclient has `Bnclient.rc`, its resource (a dialog); Storm has `Storm.rc` and `Storm.mc`, its resources and message table, `lib/CRTDLL.def` for its old-format CRTDLL.lib and `lib/arextract.py`, which takes one object out of a library; D2VidTst, an exe, has `D2VidTst.rc` and `D2VidTstLang.rc`, its resources and the eight translations, and D2Hell's files under `D2Hell/SRC/`; DiabloII (Diablo II.exe, the launcher) has `DiabloII.rc`, its resources; Game has `Game.rc`) |
| `include/` | headers shared by the modules |
| `setup.sh` | makes `toolchain/` from the downloads |
| `build.sh` | compiles and links every module |
| `LICENSE` | MIT License |
| `Bnclient/SRP/LICENSE-redivivus` | the MIT License of redivivus, whose statement logic 16 functions of `Bnclient/SRP/` follow |
| `tools/msvc.sh` | runs `cl`/`lib`/`cvtres` (and `cl-sp3`/`cvtres-sp3`, VC6 SP3's back end and cvtres; `lib20`, VC 2.0's lib) under wibo and `link`/`rc`/`mc` under Wine, with the linker on a fixed clock so it writes the original timestamps; `D2_TOOLSET=sp4` / `sp4c2` selects VC6 SP4's compiler (or RTM's front end with SP4's back end), linker and C runtime; `D2_TOOLSET=sp3c2` VC6 SP3's back end, linker and cvtres with the RTM C runtime; `D2_TOOLSET=sp5pp` VC6 SP5's compiler front end, linker and C runtime with the Processor Pack's back end (D2VidTst); `D2_DXSDK=1` / `D2_VCLIB=1` link with the DirectX 8.0 SDK's / Visual C++'s own import libraries first; `D2_DDRIVE=1` gives Wine a D: drive (1.07's Storm PDB path; not used by 1.09b); `pdbdir <root>` prints the PDB directory under another source root (Bnclient, Game) |
| `tools/bin2inc.py`, `tools/fetch-assets.sh`, `tools/restype.py` | write a downloaded table as a C initializer list; download the assets; join D2VidTst's resource files and give its compiled dialogs their resource type |
| `tools/sdk-include.py` | rebuilds the SDK's header directory from its cabinet files |

`toolchain/`, `downloads/` and `out/` are created by the scripts and are not part of the repository.

## License and disclaimer

The source code and scripts in this folder are released under the MIT License; see [`LICENSE`](LICENSE). The
license covers only this project's own files. The statement logic of 16 functions in `Bnclient/SRP/SRP.cpp` and `Bnclient/SRP/SRPBig.cpp`
follows [redivivus](https://github.com/jaenster/redivivus), MIT License, Copyright (c) 2026 the Redivivus contributors; its license text is in
[`Bnclient/SRP/LICENSE-redivivus`](Bnclient/SRP/LICENSE-redivivus). The license does not cover the Microsoft tools and SDK, Intel's `ijl11.lib` and PKWARE's `IMPLODE.LIB` that
`setup.sh` downloads, nor any Diablo II game files, which remain the property of their respective owners.

Diablo II Hausos is an unofficial, fan-made project. It is not affiliated with, endorsed, sponsored or approved by
Blizzard Entertainment, Inc. Diablo, Diablo II, Blizzard and Blizzard Entertainment are trademarks or registered
trademarks of Blizzard Entertainment, Inc. in the U.S. and/or other countries. All other trademarks are the property
of their respective owners.
