# Diablo II Hausos

Decompiled source code of Diablo II 1.03, reconstructed from the original binaries, that builds to modules
byte-for-byte identical to the originals. A module is added
here once its build matches the original; the modules so far (D2MultiLAN.dll, D2Server.dll, D2VidTst.exe and
Diablo II.exe are unchanged by patch 1.03):

| file | size | sha256 |
|---|---|---|
| `D2Net.dll` | 57,344 | `0bda381e0c060733eb34216625acdd2ebb472795f184596d57ceee81df3f1764` |
| `D2Lang.dll` | 114,688 | `7eca66705639a19c6124b72c5cffcffeff4c3872c3198f3eb24f857a462822b0` |
| `D2MCPClient.dll` | 53,248 | `277e59cbe6266cbfff716da8bef8175cb0028e7ad3cf9c731ec29952c670109d` |
| `D2Gdi.dll` | 57,344 | `ea8cf40e193ebf847a860f041f44bd0d0becc69c1df88df5f4cbfd691589fd00` |
| `D2DDraw.dll` | 118,784 | `8ab140cc0e16804a445bf68196b2826d2bd4c0287e1ef413f33730e4c05bb74d` |
| `D2sound.dll` | 143,360 | `0af2c232868f1702014e4caa9f7ec904f1fb0fe927538513380a72677e464045` |
| `D2Launch.dll` | 217,088 | `43754c26cf50a7e22461b9badb7ce5f4b3d639d34bd5385154aeed84856a9321` |
| `D2Multi.dll` | 196,608 | `57cb3c6ccf8d26068ef1573d1294bd366b2e5bbe72fc474b4e77d383a6e79483` |
| `D2Glide.dll` | 139,264 | `bc2c77884200c84de995ea43175d16e14c924caefb0c4379fc725167e0d968b0` |
| `D2Direct3D.dll` | 172,032 | `59046c8410a70da74d1c62439247e51bd3960e6f9d734a7bc49ba445fe5661cb` |
| `D2Game.dll` | 815,104 | `b5ab82ebad21ad08bc2fa549778bd22aae653610630dbf5112af3b0123277cfb` |
| `D2Common.dll` | 741,376 | `bd4e40b21828aec3f89f9d6e9d332eec8a77e2e0683f621046089f640bbd4e1e` |
| `D2MultiLAN.dll` | 119,112 | `45b2a54d4108cba651a0de5fa165cf99e10be110352bff566b4c30d0cf3aa2d6` |
| `Bnclient.dll` | 159,744 | `1e112cb4639076553be377d1364c977727f4f5e7ba35c7822bc4ba9d480d6f79` |
| `Fog.dll` | 221,184 | `073eb5f746e3fa55214284a2e0fa542d69e14a255ecfea0690b5899b3d9a2e20` |
| `D2gfx.dll` | 135,168 | `224e81b35454d11590f0366afa8c16a5eb77fe74f396eea114ea9f14020187f6` |
| `D2Win.dll` | 196,608 | `591d75302a475115a8b62041408f1894728adf103e5979e192f77b31bbd67c41` |
| `D2CMP.dll` | 229,376 | `2939b87f157a68f52cd3bd82629b67b2b319c369e0b0b687d5e2ff6803cc6921` |
| `Storm.dll` | 262,144 | `3dc8ac95e511a5178de6255344af461c901f3b2a63a855545da51820bd87f5e3` |
| `D2Server.dll` | 184,320 | `ccaaeb7800376991482e74f4e0e2c01f16088a197d45d38f39eb16ee50c2513b` |
| `D2VidTst.exe` | 98,304 | `2c3d08db2d9595a4b2f3462e53be571436a70c9d883abdb008b170e8d95ecc26` |
| `Game.exe` | 49,152 | `60d1b46e52ecbc87e148e4ea241e085b9eee1634928c826de5cbd7ca6c34ec91` (see below) |
| `Diablo II.exe` | 32,768 | `02cb5b72f4f7e32b3450c26ca59005a4077ac633adb8898e382abb5a31aa71a2` |
| `D2Client.dll` | 1,261,568 | `b749a4d20ed3c6ab30f12c0474f9a3ae52a079b65b16382fceb6e3bf975d06a4` |

**Game.exe** is the one module without the original's sha256: the shipped Game.exe (346,243 bytes, sha256 `924ffdbdddcc17599b1662bad5d89009ec0d24dd0ceb5347c0bc727c0c56d1f6`) is this program wrapped by the SecuROM 4.07.00 copy protection, which encrypted its code and added its own sections. The build here is the program as Blizzard's linker wrote it, before the wrapper; every byte of it that survives in the shipped file is identical: the headers, `.rdata`, `.data`, `.rsrc`, the head of `.reloc`, and the code, compared after decrypting it from the file on disk (the wrapper encrypts 0x401000-0x404ffe with `C[i] = (P[i] ^ P[i+1]) + K[i % 14]`, the same key in 1.01, 1.02 and 1.03). The 116 API call operands, which the wrapper rewrote, and a 512-byte start-up block, encrypted a second time, cannot be compared on disk.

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
| `D2Net/`, `D2Lang/`, `D2MCPClient/`, `D2Gdi/`, `D2DDraw/`, `D2sound/`, `D2Launch/`, `D2Multi/`, `D2Glide/`, `D2Direct3D/`, `D2Game/`, `D2Common/`, `D2MultiLAN/`, `Bnclient/`, `Fog/`, `D2gfx/`, `D2Win/`, `D2CMP/`, `Storm/`, `D2Server/`, `D2VidTst/`, `Game/`, `DiabloII/`, `D2Client/` | one directory per module: the source, export `.def` files, and `lib/*.def` for the import libraries of the game DLLs it calls (D2Gdi, D2DDraw, D2Glide and D2Direct3D also have `lib/mklonglib.py` and `lib/*.exports`, which write their old-format smackw32.lib, binkw32.lib and glide3x.lib; D2Net has `STANDIN/` with four empty files its link counts; D2Launch has `lib/D2WinSyms.c`, the symbols its D2Win.lib is built from; D2Common and D2Server have `hell/`, the D2Hell static library's files (D2gfx's three are HellReport.cpp, D2gfxMisc.cpp and HellWindow.cpp; D2Win's two HellArchive.cpp and HellBits.cpp; D2CMP's two Archive.cpp and D2CmpMisc.cpp); D2Win has `lib/D2gfxSyms.c`, the symbols its D2gfx.lib is built from; D2CMP has `D2CMPLinkNames.h`, the linker names it is compiled with, and `lib/ImageFit1.cpp` and `lib/ImageFit2.cpp`, two empty objects its link counts; D2Common has `lib/renobj.py` and `lib/selfnames.txt`, which rename symbols in copies of its objects before the link; D2MultiLAN has `lib/coffpad.py`, which pads the debug data of its objects before the link; Bnclient has `Bnclient.rc`, its resource (a dialog); Storm has `Storm.rc` and `Storm.mc`, its resources and message table, `lib/CRTDLL.def` for its old-format CRTDLL.lib and `lib/arextract.py`, which takes one object out of a library; D2Server has `D2Server.rc`, its resources; D2VidTst, an exe, has `D2VidTst.rc` likewise, and D2Hell's three files under `D2Hell/SRC/`: Fault.cpp, Window.cpp (the original's names) and Report.cpp; DiabloII (Diablo II.exe, the launcher) has `DiabloII.rc`, its resources; D2Client has its sources in the original's folders (`MISC/`: files whose folder is not known), `STANDIN/` with seventeen files its link counts (sixteen empty; `Empty01.cpp` holds one linker directive), D2Hell's five files `HellArchive.cpp`, `HellFault.cpp`, `HellReport.cpp`, `HellMem.cpp` and `HellWindow.cpp`, `D2Client.rc`, its resources, `lib/D2WinSyms.c`, the symbols its D2Win.lib is built from, and `lib/renobj.py` and `lib/objnames.txt`, which rename symbols in copies of its objects before the link) |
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
