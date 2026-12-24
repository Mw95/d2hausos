# Diablo II Hausos

Decompiled source code of Diablo II 1.10 (Lord of Destruction), reconstructed from the original binaries, that builds to modules
byte-for-byte identical to the originals: 21 of 22, and Game.exe except for its copy protection (patch 1.10 rebuilds every DLL, D2VidTst.exe and Game.exe with another
compiler; Diablo II.exe is still 1.07's). For Game.exe see below the table.

| file | size | sha256 |
|---|---|---|
| `D2Net.dll` | 53,310 | `07cf1675c58cec7b62f3ac1ea4a08e21a0517f2b508f9c21cad1d3f3c845c79f` |
| `D2Lang.dll` | 77,887 | `1b6c4d1831fb22ac04caf4fb03d881de619af82c11b8d8c7e91f00a1899bd304` |
| `D2MCPClient.dll` | 49,220 | `ab7611c1dfdf3f1a2274cfbf1a629fa8cbd63859c9c4b2a407fb5ec09a0b83a0` |
| `D2Gdi.dll` | 53,310 | `862c15afdcf61d1f968ef80b3001157e5a3cd3dfe730c9779ee533b63af380cb` |
| `D2DDraw.dll` | 81,984 | `40923c543da57b3c2ed7464763d83a48b3676e462d840d9ddb12264b337738fe` |
| `D2sound.dll` | 86,080 | `be8395e14196941d5771d606966d831459ce0f26277242e486328ac3ba8b1c1d` |
| `D2Multi.dll` | 155,712 | `370a55a2d39b446152eb0639776e1ad5dc8392a609fa736351671f623c0fdfab` |
| `D2Glide.dll` | 94,272 | `6636086be7088d5361235c5fc832c1aac292ff18d91cda364ca84b0cbd147932` |
| `D2Direct3D.dll` | 110,659 | `6ab69b0c3c5d19df185943626bdc3e77a7f5f8d84c7819a5d92fd8a169f852c8` |
| `Bnclient.dll` | 131,137 | `57f16ef1bd5af6c64a181a3b92e29297460479f2c475085fbdf1db8b38c77c55` |
| `Fog.dll` | 188,476 | `c4f377cc056e0a5e465d4118d18f3d98e9e650496cf0b5afea559057793b0dba` |
| `D2gfx.dll` | 81,982 | `b4247efe73169b66fe95c8cc3d085b9646e8fbf171688fee6b69799f791e56b8` |
| `D2Win.dll` | 151,614 | `9d47815916fc7082ef86fc50705331e3f59d1ffe19e46217ac0551f7d9ee6066` |
| `D2CMP.dll` | 155,710 | `e725036e1118d34b98d2b739525ff75a225e6964b425469e4773c93f0c9cf882` |
| `D2Launch.dll` | 200,769 | `af95e308046aa542c684ea3f94438d0117c5b946979e12dfb9e31316b3545ca2` (see "Chosen, not proven") |
| `D2Common.dll` | 725,057 | `b9d1a27c6a35992932c7c47438d02e5269f878e899f6e614d507902cecd1beab` (see "Chosen, not proven") |
| `D2Client.dll` | 1,085,505 | `94466b84c0593ab682f1d3d8dc65ef4f8170f33e430865d802bc752458b2b282` (see "Chosen, not proven") |
| `D2Game.dll` | 1,159,231 | `2bd92fb25e3e4b8269930712620ba9db00cdc1aa44569d87dc4aba76553272b6` (see "Chosen, not proven") |
| `Storm.dll` | 266,302 | `4beb992a188f6e994a66f69a1301a4988d571dacc601b50504278794327e6921` (see "Chosen, not proven") |
| `D2VidTst.exe` | 180,224 | `12c61e61a52f78054437c908a08eeb8b439425b0cb473dc5c487db44ea51d8c2` |
| `Game.exe` | 94,269 | `13bb5d6ecc7390f3f770d98259cc17371477ea0d0596a5006dc5a203876f53c2` (see below) |
| `Diablo II.exe` | 36,864 | `147e33cc5d2dd9520d143847b35c1c8410a432c605155e0d9678b5b9450a7938` |

**Game.exe** is the one module without the original's sha256: the shipped Game.exe (1,198,857 bytes, sha256 `5bfa2d47d8d5521d8e6aafe46fe6d331bf6ee4d1cbdb42d2d39c7fa682ca825f`) is this program (version 1.0.10.39) wrapped by the SecuROM 4.85.07 copy protection, which encrypted part of its code and added its own sections. The build here is the program as Blizzard's linker wrote it, before the wrapper. Every byte of it that can be read in the shipped file is identical (71,526 bytes: the headers, `.rdata`, `.data`, `.rsrc`, the head of `.reloc` and the code from 0x405000 on, without the operands of the calls that the wrapper redirected). The first 16 KB of the code, which hold the program's own functions, are encrypted in the shipped file and were not compared: there only the addresses in `.reloc` confirm the text.

### Chosen, not proven

An unused function leaves no code in the file, because the linker drops it, but it still has a small effect on the link: the order in which
equal functions are folded, the order of the imports, the size of `.reloc`. Five modules need such functions for an identical file, and the file
does not say which ones they were. These are our choice. Many other sets give the same bytes, and nothing shows that 1.10 had just these:

- **D2Common.dll**, seven functions that nothing calls: `DataTblsGetSkill` and `SkillsCalcParamOneByLevel` (text of 1.03 - 1.09d),
  `INVENTORYFreeTrackedList` and `StatsUnitTestFalse` (text of 1.03 - 1.06b), `MissileReadFlags` (a helper of this source that is written out wherever it is used; made external, it leaves a copy that nothing calls),
  `COMPOSITGetWeaponClassCode` and `UnitGetPlayerInvRecordCount` (written for this purpose).
- **D2Launch.dll**, one function that nothing calls: `MainMenusShowFigure`. Its lines are 1.09d's for the guild emblem, which 1.10 no longer
  shows; its name and its place are ours. `MainMenusGetShardDescription` is dropped by the linker, too; its text is taken from 1.14d, where it is still
  in the file. That `CharSelShowWaiting` is external and `CharSelRequestFailed` static is chosen as well.
- **D2Client.dll**, 17 words. No function was written for this purpose; chosen is only the word in front of functions that the source has anyway.
  Ten small helpers that 1.10 writes out wherever they are used are external, so that each leaves a copy that nothing calls: `DLightMapRoom`, `SkillsAmaGetBowMissile`,
  `SkillsAssTestEnemyTarget`, `UICmdTblTestMouseKey`, `HelpCursorOnHint`, `UISkillDescGetNameString`, `UISkillDescGetLongString`, `UISkillDescCalcDamagePercent`,
  `UnitSetExpansionFlag` and `MissileRollFrames`. Seven functions that nothing calls are `__inline`, so that they leave none: `ChatWin2Unicode`, `UIModsWriteGemMods`,
  `UIQuestLogResetActSelections`, `ItemTestSkillUsable`, `MonsterFreeName`, `MonsterGetNameSeed` and `GfxUtilItemPictureMode`. More than a hundred other sets are known that fit as well.
- **D2Game.dll**, 26 functions. Eight that nothing calls were written for this purpose: `EventGetFirstPersistent`, `ITEMSModeCountContents`, `MonsterModeEndRunAi`,
  `ObjectModeGetNumShrines`, `A2Q5GetNpcTable`, `A5Q3GetRewards`, `SUnitNpcGetHealerId` and `AiFreeCommand`. Two helpers are external and not `static` or inline:
  `SuperUniquesGetIndex` and `SUnitMsgQueue`. Sixteen are `static` and not external, so that they leave no copy: six in PlrSave2.cpp, nine in AiThink.cpp and `AiUtilThreat`.
  `MonsterModeEndRunAi` stands where 1.10 needs a function that calls `MonStatsGetRec`; which one it was is not known.
- **Storm.dll**, two functions: `SFileAddRef` and `SFileArchiveAddRef` (1.10 and its first beta ask for two small functions at this place; that it is these two is a guess).
  `SFileGetFileCrc`, dropped by the linker as well, stands on firmer ground: 1.08, 1.09d and 1.10 all ask for a function of its size at its place,
  and it takes just the addresses that 1.10 lacked without it. Its name is from 1.14d, its text is ours.

D2Client and D2Game also have many functions that nothing in 1.10 calls and that the linker drops, but which 1.06b or 1.14d still have in the file at the same place
(marked `STAND-IN: dead function`). That 1.10 had them is likely from the line numbers and the imports; their texts cannot be checked against 1.10.

Smaller choices of this kind are in most modules. The source marks each of them where it stands: `FIT` is a spelling, a name or a place that was chosen because
the bytes come out right with it, `STAND-IN` is something put in for a part of the original that is not known (unread data, a dead function, an empty file).
These marks are nearly the only comments in the source.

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

Bnclient.dll, D2Multi.dll, D2CMP.dll, Storm.dll, D2Client.dll, D2VidTst.exe, Game.exe and Diablo II.exe also need data that is not in this repository (Blizzard's data: three tables, Storm's public key and palette, six icons, D2VidTst's eight translations). The build
downloads them on every run from https://github.com/seperaGG/d2hausos-assets (`tools/fetch-assets.sh`, into
out/assets; needs git and network). `PROP=<dir> sh build.sh` uses a local copy of that repository instead.
This copy (branch v1.10) downloads the assets branch `v1.10`: the assets repository has one branch per game version, and each branch of this repository builds against its own: main (1.00) uses `v1.00`, every other branch the assets branch of the same name (a version whose assets equal an older version's starts as a copy of that branch). `D2_ASSETS_BRANCH=<branch> sh build.sh` takes another
assets branch (`v1.09d` has the same files); the line `assets: branch ..., commit ...` in the build output shows which one was used.

## Downloads

`setup.sh` fetches these and checks their sha256. If a download fails (archive.org is sometimes slow or returns
500), download it yourself into `downloads/` under the same file name and run `setup.sh` again.

| what | link | sha256 |
|---|---|---|
| Visual Studio 6.0 Enterprise, disc 1 (cl 12.00.8168, link 6.00.8168) | <https://archive.org/download/X04-62912/1999-02_X04-62912_X04-62912_VSE60I_01.7z> | `7bb1ce5bdd40d3e899371b62b8828d7a400f292346e73d5ecd1c5e9da355a348` |
| Platform SDK, April 2000 (headers, system import libraries, msvcrt.dll) | <https://archive.org/download/x05-74598_0600_Platform_SDK_April2000_Edition.iso.7z/x05-74598_0600_Platform_SDK_April2000_Edition.iso.7z> | `d997b70fac386e46cfde7f509747869f5887cb87b88d09fb3495ee7096b6778f` |
| wibo 1.2.0 (runs cl and lib on Linux) | <https://github.com/decompals/wibo/releases/download/1.2.0/wibo-i686> | `2575d3b0a2f408b2c2b0850db56f1af5d005a138394a6774eba77b6708ecc304` |
| Visual C++ 6.0 SP3 back end, cvtres and link (c2.dll 12.00.8447, cvtres 5.00.1736, link 6.00.8447; decomp.me's msvc6.3 package, for Diablo II.exe) | <https://github.com/OmniBlade/decomp.me/releases/download/msvcwin9x/msvc6.3.tar.gz> | `84f73e718b3671bfd5de3b7764622b07633b572ee826ca3b77602d224c128608` |
| Visual C++ 2.0 (2.00.4244; its LIB.EXE and LINK.EXE, CHKSTK.OBJ and MSVCRT.LIB, for Storm) | <https://archive.org/download/ms-vc20/MSVC20.ISO> (item page <https://archive.org/details/ms-vc20>) | `a4f7a2b142b285eb874eb357b8642723694b72544555cbe718bb40b2f75ff3f3` |
| Visual Studio 6.0 Service Pack 5 (cl 12.00.8804, c1 12.00.8867, c1xx 12.00.8964, link 6.00.8447, cvtres 5.00.1736 and the C runtime libraries, for every module but Diablo II.exe; a self-extracting archive that `setup.sh` reads with 7z and cabextract and never runs) | <https://archive.org/download/vcpp5/vs6sp5.exe> | `10a834041223ad21181c0e87c0a90930d976498556af2e8f959a044101e6a604` |
| Visual C++ 6.0 Processor Pack (only its back end c2.dll 13.00.9044, for every module but Diablo II.exe; a self-extracting archive that `setup.sh` reads with 7z and never runs) | <https://archive.org/download/vcpp5/vcpp5.exe> | `96817df1bb0cb58e5b1d0fbcc5b993a63548182add1fbff66365401203ecfb6c` |
| DirectX 8.0 SDK (only its ddraw.lib and dxguid.lib, for D2VidTst; a self-extracting zip that `setup.sh` reads and never runs) | <https://archive.org/download/dx8sdk/dx8sdk.exe> | `719f8fe4f02af5f435aac4a90bf9ef958210e6bd1d1e9715f26d13b10a73cb6c` |
| PKWARE Data Compression Library for Win32 1.11, `IMPLODE.LIB` (Storm's codec) | <https://raw.githubusercontent.com/seperaGG/d2hausos-tools/45a4e774fd915c280e489db1ea4bbbac18a0e602/pkware-dcl-1.11/IMPLODE.LIB> | `96f062c932474721b0390b4dd5abd4802e93f3393a60be8b14dd2cf9f7df7490` |
| Intel JPEG Library 1.1 import library `ijl11.lib` (1999-08-05, Intel's redistributable; for D2Win) | <https://raw.githubusercontent.com/seperaGG/d2hausos-tools/45a4e774fd915c280e489db1ea4bbbac18a0e602/intel-ijl-1.1/ijl11.lib> | `ba187eb00a12d0d90593cbcd994686a618ab7839f1599f7ab7d16ddc9c3d16b6` |

Item pages: <https://archive.org/details/X04-62912>,
<https://archive.org/details/x05-74598_0600_Platform_SDK_April2000_Edition.iso.7z> (a torrent is offered there too),
<https://archive.org/details/vcpp5>, <https://archive.org/details/dx8sdk>.

## Contents

| path | what |
|---|---|
| `D2Net/`, `D2Lang/`, `D2MCPClient/`, `D2Gdi/`, `D2DDraw/`, `D2sound/`, `D2Multi/`, `D2Glide/`, `D2Direct3D/`, `Bnclient/`, `Fog/`, `D2gfx/`, `D2Win/`, `D2CMP/`, `D2Launch/`, `D2Common/`, `D2Client/`, `D2Game/`, `Storm/`, `D2VidTst/`, `Game/`, `DiabloII/` | one directory per module: the source, export `.def` files, and `lib/*.def` for the import libraries of the game DLLs it calls (D2Gdi, D2DDraw, D2Glide and D2Direct3D also have `lib/mklonglib.py` and `lib/*.exports`, which write their old-format smackw32.lib, binkw32.lib and glide3x.lib; D2Net, Fog, D2Common, D2Client and D2Game have `STANDIN/` with empty files their links count (4, 4, 1, 10 and 6); D2Launch has `D2LaunchEmpty2.cpp`, one more of these, `D2LaunchLinkNames.h`, names that its variables are compiled with, and `lib/D2WinSyms.c`, the symbols its D2Win.lib is built from; D2Common has `hell/`, D2Client `D2Hell/SRC/` and `HellMem.cpp`, D2Game `D2HELL/`, the D2Hell static library's files; D2Client has `D2Client.rc`, its resources; D2gfx, D2Win, D2CMP, D2Lang and D2sound carry the D2Hell library files they link (D2gfx HellDebug.cpp and D2gfxMisc.cpp; D2Win Archive.cpp and HellBits.cpp; D2CMP Archive.cpp, D2CmpMisc.cpp and HellBits.cpp; D2Lang and D2sound Archive.cpp); D2Win has `lib/D2gfxSyms.c`, the symbols its D2gfx.lib is built from; D2CMP has `lib/ImageFit1.cpp`, an empty object its link counts; Fog has `FogLinkNames.h`, names that its variables are compiled with; Bnclient has `Bnclient.rc`, its resource (a dialog); Storm has `Storm.rc` and `Storm.mc`, its resources and message table, `lib/CRTDLL.def` for its old-format CRTDLL.lib and `lib/arextract.py`, which takes one object out of a library; D2VidTst, an exe, has `D2VidTst.rc` and `D2VidTstLang.rc`, its resources and the eight translations, and D2Hell's files under `D2Hell/SRC/`; DiabloII (Diablo II.exe, the launcher) has `DiabloII.rc`, its resources; Game has `Game.rc`) |
| `include/` | headers shared by the modules |
| `setup.sh` | makes `toolchain/` from the downloads |
| `build.sh` | compiles and links every module |
| `LICENSE` | MIT License |
| `LICENSE-redivivus` | the MIT License of redivivus, whose statement logic functions in 237 files follow, with the list of these files |
| `tools/msvc.sh` | runs `cl`/`lib`/`cvtres` (and `lib20`, VC 2.0's lib) under wibo and `link`/`rc`/`mc` under Wine, with the linker on a fixed clock so it writes the original timestamps; `D2_TOOLSET=sp5pp` selects VC6 SP5's compiler front end, linker and C runtime with the Processor Pack's back end (all modules but Diablo II.exe); `D2_TOOLSET=sp3c2` VC6 SP3's back end, linker and cvtres with the RTM C runtime (Diablo II.exe); without it VC6 RTM (one file of D2sound) |
| `tools/bin2inc.py`, `tools/fetch-assets.sh`, `tools/restype.py` | write a downloaded table as a C initializer list; download the assets; join D2VidTst's resource files and give its compiled dialogs their resource type |
| `tools/sdk-include.py` | rebuilds the SDK's header directory from its cabinet files |

`toolchain/`, `downloads/` and `out/` are created by the scripts and are not part of the repository.

## License and disclaimer

The source code and scripts in this folder are released under the MIT License; see [`LICENSE`](LICENSE). The
license covers only this project's own files. The statement logic of functions in 237 files
follows [redivivus](https://github.com/jaenster/redivivus), MIT License, Copyright (c) 2026 the Redivivus contributors; the files and its license text are in
[`LICENSE-redivivus`](LICENSE-redivivus). The license does not cover the Microsoft tools and SDK, Intel's `ijl11.lib` and PKWARE's `IMPLODE.LIB` that
`setup.sh` downloads, nor any Diablo II game files, which remain the property of their respective owners.

Diablo II Hausos is an unofficial, fan-made project. It is not affiliated with, endorsed, sponsored or approved by
Blizzard Entertainment, Inc. Diablo, Diablo II, Blizzard and Blizzard Entertainment are trademarks or registered
trademarks of Blizzard Entertainment, Inc. in the U.S. and/or other countries. All other trademarks are the property
of their respective owners.
