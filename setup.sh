#!/bin/sh
# One-time setup: download the twelve files listed in README.md (or use copies already in downloads/) and unpack
# the toolchain into toolchain/. Needs: curl, 7z, cabextract, python3, wine (with 32-bit support).
set -e
cd "$(dirname "$0")"
HERE=$(pwd)
DL=$HERE/downloads
TC=$HERE/toolchain
W=$TC/.work

VS6=1999-02_X04-62912_X04-62912_VSE60I_01.7z
VS6_URL=https://archive.org/download/X04-62912/$VS6
VS6_SHA=7bb1ce5bdd40d3e899371b62b8828d7a400f292346e73d5ecd1c5e9da355a348
SDK=x05-74598_0600_Platform_SDK_April2000_Edition.iso.7z
SDK_URL=https://archive.org/download/$SDK/$SDK
SDK_SHA=d997b70fac386e46cfde7f509747869f5887cb87b88d09fb3495ee7096b6778f
SDK99=1_PLATSDK.iso
SDK99_URL=https://archive.org/download/msdn-disc6-october-1999-x05-05207/$SDK99
SDK99_SHA=6ebf3a588079468faded09f1877296887e1d18d26a4298caabfb26a0fce1221b
SHELL32_SHA=b7f179e3d64e7a04098bd1b0f28ce45d59eb253d6d358b038583afdbf56d9b1e
DDRAW99_SHA=d6eace55370ea0ba59acf6b5abe000a8b5c6d2f0935baa2650bb57949fea9801
SP3=msvc6.3.tar.gz
SP3_URL=https://github.com/OmniBlade/decomp.me/releases/download/msvcwin9x/$SP3
SP3_SHA=84f73e718b3671bfd5de3b7764622b07633b572ee826ca3b77602d224c128608
C2SP3_SHA=a0cc45f83fd0ed009aa4f43df5598105a1049ad9675de0b1089be7cce7d3c153
CVTRESSP3_SHA=83b602ed8e69e979fc9557f482a4a4c6c9a97b4ad67b879aedeacd2b09e5b20b
LINKSP3_SHA=9672e578fdfaa43bdb8e9c16071682988665cb90bba2904bf02f6a5576d8ffbc
IJL11=ijl11.lib
IJL11_URL=https://raw.githubusercontent.com/seperaGG/d2hausos-tools/45a4e774fd915c280e489db1ea4bbbac18a0e602/intel-ijl-1.1/$IJL11
IJL11_SHA=ba187eb00a12d0d90593cbcd994686a618ab7839f1599f7ab7d16ddc9c3d16b6
VC20=msvc20-2.00.4244.7z
VC20_URL='https://dl.winworldpc.com/Abandonware%20Applications/PC/Microsoft%20Visual%20C++%202.0%20(2.00.4244).7z'
VC20_SHA=adc2260534258ee84fdbccf46609ba587d4126113f4ddbc30e9b56eff80ca761
IMPLODE=IMPLODE.LIB
IMPLODE_URL=https://raw.githubusercontent.com/seperaGG/d2hausos-tools/45a4e774fd915c280e489db1ea4bbbac18a0e602/pkware-dcl-1.11/$IMPLODE
IMPLODE_SHA=96f062c932474721b0390b4dd5abd4802e93f3393a60be8b14dd2cf9f7df7490
SP4=2000-08_X05-86592_X05-78367_vs6sp4.7z
SP4_URL=https://archive.org/download/X05-86592/$SP4
SP4_SHA=09ea2026811f1d29a403aebd9f799528ddbd664c0aedd7b809c1b395f82ba831
SP5=vs6sp5.exe
SP5_URL=https://archive.org/download/vcpp5/$SP5
SP5_SHA=10a834041223ad21181c0e87c0a90930d976498556af2e8f959a044101e6a604
PP=vcpp5.exe
PP_URL=https://archive.org/download/vcpp5/$PP
PP_SHA=96817df1bb0cb58e5b1d0fbcc5b993a63548182add1fbff66365401203ecfb6c
DX8=dx8sdk.exe
DX8_URL=https://archive.org/download/dx8sdk/$DX8
DX8_SHA=719f8fe4f02af5f435aac4a90bf9ef958210e6bd1d1e9715f26d13b10a73cb6c
WIBO=wibo-i686
WIBO_URL=https://github.com/decompals/wibo/releases/download/1.2.0/$WIBO
WIBO_SHA=2575d3b0a2f408b2c2b0850db56f1af5d005a138394a6774eba77b6708ecc304
MSVCRT_SHA=2d5670881a6d13a100e37da297f6eeb876f68b63073a28eb5d650625c60f9bf7

fetch() { # file url sha256
	mkdir -p "$DL"
	if [ ! -f "$DL/$1" ]; then
		echo "downloading $1"
		curl -fL --retry 5 --retry-all-errors -C - -o "$DL/$1.part" "$2"
		mv "$DL/$1.part" "$DL/$1"
	fi
	echo "$3  $DL/$1" | sha256sum -c --quiet || { echo "bad sha256: $DL/$1" >&2; exit 1; }
}
fetch $VS6 $VS6_URL $VS6_SHA
fetch $SDK $SDK_URL $SDK_SHA
fetch $SDK99 $SDK99_URL $SDK99_SHA
fetch $WIBO $WIBO_URL $WIBO_SHA
fetch $SP3 $SP3_URL $SP3_SHA
fetch $IJL11 $IJL11_URL $IJL11_SHA
fetch $VC20 "$VC20_URL" $VC20_SHA
fetch $IMPLODE $IMPLODE_URL $IMPLODE_SHA
fetch $SP4 $SP4_URL $SP4_SHA
fetch $SP5 $SP5_URL $SP5_SHA
fetch $PP $PP_URL $PP_SHA
fetch $DX8 $DX8_URL $DX8_SHA

rm -rf "$TC"; mkdir -p "$W"

# wibo: runs cl and lib on Linux.
cp "$DL/$WIBO" "$TC/wibo"; chmod +x "$TC/wibo"

# Visual C++ 6.0 RTM: the archive holds a raw MDF image (2,448-byte sectors); keep the 2,048 data bytes of each
# sector to get an ISO, then take the compiler, linker, CRT headers and CRT libraries from it.
echo "unpacking Visual C++ 6.0"
7z e -y -bd -o"$W" "$DL/$VS6" '*.mdf' -r >/dev/null
python3 -I -c '
import sys
with open(sys.argv[1], "rb") as i, open(sys.argv[2], "wb") as o:
    while s := i.read(2448):
        o.write(s[16:2064])' "$W"/*.mdf "$W/vs6.iso"
rm -f "$W"/*.mdf
7z x -y -bd -o"$W/vs6" "$W/vs6.iso" VC98/BIN/CL.EXE VC98/BIN/C1.DLL VC98/BIN/C1XX.DLL VC98/BIN/C2.DLL VC98/BIN/LIB.EXE \
	VC98/BIN/LINK.EXE VC98/BIN/CVTRES.EXE VC98/BIN/MC.EXE COMMON/MSDEV98/BIN/MSPDB60.DLL COMMON/MSDEV98/BIN/RC.EXE \
	COMMON/MSDEV98/BIN/RCDLL.DLL 'VC98/INCLUDE/*' 'VC98/LIB/*' >/dev/null
rm -f "$W/vs6.iso"
mkdir -p "$TC/bin" "$TC/linkbin"
cp "$W"/vs6/VC98/BIN/* "$W"/vs6/COMMON/MSDEV98/BIN/* "$TC/bin/"
mv "$W/vs6/VC98/INCLUDE" "$TC/include"
mv "$W/vs6/VC98/LIB" "$TC/lib"

# Platform SDK, April 2000: its files sit in cabinets under MSI keys ("Kernel32_Lib.<GUID>").
echo "unpacking Platform SDK"
7z e -y -bd -o"$W" "$DL/$SDK" >/dev/null
7z e -y -bd -o"$W/cab" "$W"/*.iso 'Setup/psdk-common.*.cab' 'Setup/psdk-x86.*.cab' >/dev/null
rm -f "$W"/*.iso
cabextract -q -d "$W/sdk" "$W"/cab/*.cab
python3 -I tools/sdk-include.py "$W/sdk" "$W/sdkinc"
# Its headers, minus the CRT-named ones (Visual C++'s win). The SDK's winbase.h is the one the original saw.
CRT="assert.h conio.h ctype.h direct.h dos.h eh.h errno.h excpt.h fcntl.h float.h fstream.h io.h iomanip.h ios.h
iostream.h istream.h limits.h locale.h malloc.h math.h memory.h new.h ostream.h process.h search.h setjmp.h share.h
signal.h stat.h stdarg.h stddef.h stdio.h stdiostr.h stdlib.h string.h strstrea.h time.h typeinfo.h types.h wchar.h
wctype.h"
mkdir -p "$TC/sdkinclude"
for f in "$W"/sdkinc/*; do
	case " $(echo $CRT) " in *" $(basename "$f") "*) continue ;; esac
	mv "$f" "$TC/sdkinclude/"
done
# winsock.h with every prototype __declspec(dllimport) except __WSAFDIsSet, as the original was compiled.
sed -i -E -e 's/^extern (int PASCAL FAR __WSAFDIsSet)/\1/' \
	-e '/__WSAFDIsSet/!s/^([A-Za-z_][A-Za-z_ *]* PASCAL FAR [A-Za-z_]+ *\()/__declspec(dllimport) \1/' \
	"$TC/sdkinclude/winsock.h"
# The system import libraries the DLLs link with, and Microsoft's msvcrt.dll for the linker.
mkdir -p "$TC/sdklib"
cp "$W"/sdk/Kernel32_Lib.* "$TC/sdklib/kernel32.lib"
cp "$W"/sdk/AdvAPI32_Lib.* "$TC/sdklib/advapi32.lib"
cp "$W"/sdk/WSock32_Lib.* "$TC/sdklib/wsock32.lib"
cp "$W"/sdk/User32_Lib.* "$TC/sdklib/user32.lib"
cp "$W"/sdk/Gdi32_Lib.* "$TC/sdklib/gdi32.lib"
cp "$W"/sdk/Version_Lib.* "$TC/sdklib/version.lib"
cp "$W"/sdk/ComDlg32_Lib.* "$TC/sdklib/comdlg32.lib"
cp "$W"/sdk/ddraw_Lib.* "$TC/sdklib/ddraw.lib"
cp "$W"/sdk/dsound_Lib.* "$TC/sdklib/dsound.lib"
cp "$W"/sdk/dxguid_Lib.* "$TC/sdklib/dxguid.lib"
cp "$W"/sdk/WinMM_Lib.* "$TC/sdklib/winmm.lib"
cp "$W"/sdk/Vfw32_Lib.* "$TC/sdklib/vfw32.lib"
cp "$W"/sdk/Imm32_Lib.* "$TC/sdklib/imm32.lib"
cp "$W"/sdk/Shell32_Lib.* "$TC/sdklib/shell32.lib"
echo "ebd6536d688e45977552a2f7c4c690f05c004f07306200da65319e8425bb0e1f  $TC/sdklib/shell32.lib" | sha256sum -c --quiet
cp "$TC"/bin/LINK.EXE "$TC"/bin/CVTRES.EXE "$TC"/bin/MSPDB60.DLL "$TC"/bin/CL.EXE "$TC"/bin/C1.DLL "$TC"/bin/C1XX.DLL \
	"$TC"/bin/C2.DLL "$TC/linkbin/"
cp "$W"/sdk/Msvcrt_Dll.* "$TC/linkbin/msvcrt.dll"
echo "$MSVCRT_SHA  $TC/linkbin/msvcrt.dll" | sha256sum -c --quiet

# Platform SDK, September 1999: only its shell32 import library (D2gfx; SHAppBarMessage's hint as the original's)
# and its ddraw import library (D2VidTst; the hints as the original's).
echo "unpacking shell32.lib and ddraw.lib of the September 1999 Platform SDK"
7z e -y -bd -o"$W/cab99" "$DL/$SDK99" Setup/psdk-x86.13.cab Setup/psdk-x86.10.cab >/dev/null
cabextract -q -d "$W/sdk99" -F 'Shell32_Lib.*' "$W/cab99/psdk-x86.13.cab"
cabextract -q -d "$W/sdk99" -F 'ddraw_Lib.*' "$W/cab99/psdk-x86.10.cab"
mkdir -p "$TC/sdklib1999"
cp "$W"/sdk99/Shell32_Lib.* "$TC/sdklib1999/shell32.lib"
cp "$W"/sdk99/ddraw_Lib.* "$TC/sdklib1999/ddraw.lib"
echo "$SHELL32_SHA  $TC/sdklib1999/shell32.lib" | sha256sum -c --quiet
echo "$DDRAW99_SHA  $TC/sdklib1999/ddraw.lib" | sha256sum -c --quiet

# Visual C++ 6.0 SP3's back end (c2.dll 12.00.8447), cvtres (5.00.1736) and link (6.00.8447), for Storm, D2VidTst and
# Diablo II.exe: binsp3 is a copy of bin with SP3's C2.DLL (cl and c1xx stay RTM) and SP3's CVTRES.EXE; binsp3c2 (the
# sp3c2 toolset) also has SP3's LINK.EXE; linkbinsp3c2 as linkbin.
echo "unpacking the VC6 SP3 back end, cvtres and link"
mkdir -p "$W/sp3"
tar -xzf "$DL/$SP3" -C "$W/sp3" Bin/c2.dll Bin/CVTRES.EXE Bin/LINK.EXE
echo "$C2SP3_SHA  $W/sp3/Bin/c2.dll" | sha256sum -c --quiet
echo "$CVTRESSP3_SHA  $W/sp3/Bin/CVTRES.EXE" | sha256sum -c --quiet
echo "$LINKSP3_SHA  $W/sp3/Bin/LINK.EXE" | sha256sum -c --quiet
cp -r "$TC/bin" "$TC/binsp3"
rm -f "$TC/binsp3/C2.DLL" "$TC/binsp3/CVTRES.EXE"
cp "$W/sp3/Bin/c2.dll" "$TC/binsp3/C2.DLL"
cp "$W/sp3/Bin/CVTRES.EXE" "$TC/binsp3/CVTRES.EXE"
cp -r "$TC/binsp3" "$TC/binsp3c2"
rm -f "$TC/binsp3c2/LINK.EXE"
cp "$W/sp3/Bin/LINK.EXE" "$TC/binsp3c2/LINK.EXE"
mkdir -p "$TC/linkbinsp3c2"
for f in LINK.EXE CVTRES.EXE MSPDB60.DLL CL.EXE C1.DLL C1XX.DLL C2.DLL; do cp "$TC/binsp3c2/$f" "$TC/linkbinsp3c2/"; done
cp "$TC/linkbin/msvcrt.dll" "$TC/linkbinsp3c2/msvcrt.dll"
rm -rf "$W"

# Intel's IJL 1.1 import library (1999), for D2Win: LINK 6.00-made long-format members, as the original linked.
mkdir -p "$TC/ijl11"
cp "$DL/$IJL11" "$TC/ijl11/ijl11.lib"

# Visual C++ 2.0 (2.00.4244), for Storm: its LIB.EXE (a front end of its LINK.EXE) writes the old long-format
# CRTDLL.lib, with its CHKSTK.OBJ and MSVCRT.LIB. PKWARE's Data Compression Library 1.11, Storm's codec.
echo "unpacking Visual C++ 2.0"
mkdir -p "$W"
7z e -so "$DL/$VC20" "Microsoft Visual C++ 2.0 (2.00.4244)/msvc20.iso" >"$W/msvc20.iso"
7z e -y -bd -o"$TC/vc20" "$W/msvc20.iso" MSVC20/BIN/LIB.EXE MSVC20/BIN/LINK.EXE MSVC20/BIN/LINK.ERR \
	MSVC20/LIB/CHKSTK.OBJ MSVC20/LIB/MSVCRT.LIB >/dev/null
rm -f "$W/msvc20.iso"
mkdir -p "$TC/pkware"
cp "$DL/$IMPLODE" "$TC/pkware/IMPLODE.LIB"
rm -rf "$W"

# Visual C++ 6.0 SP4 (the Visual Studio 6.0 Service Pack 4 disc, a raw MDF image like the VC6 one), for the 1.04
# modules: cl 12.00.8804, c1 / c1xx 12.00.8867, c2 12.00.8799 (os/system/msvcep.dll), link 6.00.8447, cvtres 5.00.1736
# and the SP4 C runtime libraries. binsp4 = bin with all six, binsp4c2 = bin with SP4's c2, link and cvtres only
# (RTM's cl / c1 / c1xx); linkbinsp4 / linkbinsp4c2 as linkbin; libsp4 = LIBC.LIB, LIBCMT.LIB, MSVCRT.LIB.
echo "unpacking Visual C++ 6.0 SP4"
mkdir -p "$W"
7z e -y -bd -o"$W" "$DL/$SP4" '*.mdf' -r >/dev/null
python3 -I -c '
import sys
with open(sys.argv[1], "rb") as i, open(sys.argv[2], "wb") as o:
    while s := i.read(2448):
        o.write(s[16:2064])' "$W"/*.mdf "$W/sp4.iso"
rm -f "$W"/*.mdf
7z e -y -bd -o"$W/sp4" "$W/sp4.iso" enu/vc98/bin/cl.exe enu/vc98/bin/c1.dll enu/vc98/bin/c1xx.dll \
	enu/os/system/msvcep.dll enu/vc98/bin/link.exe enu/vc98/bin/cvtres.exe enu/vc98/lib/libc.lib \
	enu/vc98/lib/libcmt.lib enu/vc98/lib/msvcrt.lib >/dev/null
rm -f "$W/sp4.iso"
(cd "$W/sp4" && sha256sum -c --quiet) <<EOF
1bf99f206271ecdbd13da2829192ea2c02e2a44c740b8d72935d5d9cb753b156  cl.exe
0792033fc3d2fec262ff95478c6a9e70a06e836ed55f0a9710200fa06c204754  c1.dll
71718c2ba17a0e8c030ce4e29c7904661b513e3937dd701de79fc2af50a28a52  c1xx.dll
5649bd68ed833fcf4396c4a0a834e94ab1ec162316b3cbc3d8a9beabdc54e517  msvcep.dll
9672e578fdfaa43bdb8e9c16071682988665cb90bba2904bf02f6a5576d8ffbc  link.exe
83b602ed8e69e979fc9557f482a4a4c6c9a97b4ad67b879aedeacd2b09e5b20b  cvtres.exe
e44cdbccd71e978a03231530f8dcf3404da9b1da7d5c50c3361a05ffe90b9d98  libc.lib
5dc8e4bc5377ca3d385b747e937f1cba4519431776d7c8f28d9cb852d79b0160  libcmt.lib
b9345251e4f308952f4fb592fe28db0f4c2374174208740c01240b0bacc352cf  msvcrt.lib
EOF
mkdir -p "$TC/libsp4"
cp "$W/sp4/libc.lib" "$TC/libsp4/LIBC.LIB"; cp "$W/sp4/libcmt.lib" "$TC/libsp4/LIBCMT.LIB"
cp "$W/sp4/msvcrt.lib" "$TC/libsp4/MSVCRT.LIB"
cp -r "$TC/bin" "$TC/binsp4c2"
cp "$W/sp4/msvcep.dll" "$TC/binsp4c2/C2.DLL"; cp "$W/sp4/link.exe" "$TC/binsp4c2/LINK.EXE"
cp "$W/sp4/cvtres.exe" "$TC/binsp4c2/CVTRES.EXE"
cp -r "$TC/binsp4c2" "$TC/binsp4"
cp "$W/sp4/cl.exe" "$TC/binsp4/CL.EXE"; cp "$W/sp4/c1.dll" "$TC/binsp4/C1.DLL"; cp "$W/sp4/c1xx.dll" "$TC/binsp4/C1XX.DLL"
for s in sp4 sp4c2; do
	mkdir -p "$TC/linkbin$s"
	for f in LINK.EXE CVTRES.EXE MSPDB60.DLL CL.EXE C1.DLL C1XX.DLL C2.DLL; do cp "$TC/bin$s/$f" "$TC/linkbin$s/"; done
	cp "$TC/linkbin/msvcrt.dll" "$TC/linkbin$s/msvcrt.dll"
done

# Visual C++ 6.0 SP5 with the Visual C++ 6.0 Processor Pack, for D2VidTst.exe (the sp5pp toolset): SP5's cl 12.00.8804,
# c1 12.00.8867, c1xx 12.00.8964, link 6.00.8447, cvtres 5.00.1736 and C runtime libraries, and the Processor Pack's
# back end c2.dll 13.00.9044. Both downloads are self-extracting archives; they are read with 7z and cabextract and
# never run. binsp5pp = bin with these six files; linkbinsp5pp as linkbin; libsp5 = LIBC.LIB, LIBCMT.LIB, MSVCRT.LIB.
echo "unpacking Visual C++ 6.0 SP5 and the Processor Pack"
mkdir -p "$W/sp5cab" "$W/sp5" "$W/pp"
7z e -y -bd -o"$W/sp5cab" "$DL/$SP5" 'VS6sp5*.cab' >/dev/null
cabextract -q -d "$W/sp5" -F vc98/bin/cl.exe -F vc98/bin/c1.dll -F vc98/bin/c1xx.dll -F vc98/bin/link.exe \
	-F vc98/bin/cvtres.exe -F vc98/lib/libc.lib -F vc98/lib/libcmt.lib -F vc98/lib/msvcrt.lib "$W/sp5cab/VS6sp51.cab"
7z e -y -bd -o"$W/pp" "$DL/$PP" c2.dll >/dev/null
(cd "$W" && sha256sum -c --quiet) <<EOF
1bf99f206271ecdbd13da2829192ea2c02e2a44c740b8d72935d5d9cb753b156  sp5/vc98/bin/cl.exe
0792033fc3d2fec262ff95478c6a9e70a06e836ed55f0a9710200fa06c204754  sp5/vc98/bin/c1.dll
f014b3bee650224adf6cb44e51f0eeac5abbf5da666fa299d5250b2f3d1937c6  sp5/vc98/bin/c1xx.dll
9672e578fdfaa43bdb8e9c16071682988665cb90bba2904bf02f6a5576d8ffbc  sp5/vc98/bin/link.exe
83b602ed8e69e979fc9557f482a4a4c6c9a97b4ad67b879aedeacd2b09e5b20b  sp5/vc98/bin/cvtres.exe
9bfe3af117de0d676f74448666b3b906cafaba15f21dbc04b88a359426a111e0  sp5/vc98/lib/libc.lib
28b9f04962378ec4668072f37d7fd2835cd6cacc17b40cf22002c57bd8e76714  sp5/vc98/lib/libcmt.lib
3efc3ddf045a459a2b6403f0b821be2cb7c316ffca67dddddb346cea7a9e4f63  sp5/vc98/lib/msvcrt.lib
6c8e3988a5ccd69a9f9829b5c7512848d71c018b8d24be3928d7b00b5f79f231  pp/c2.dll
EOF
mkdir -p "$TC/libsp5"
cp "$W/sp5/vc98/lib/libc.lib" "$TC/libsp5/LIBC.LIB"; cp "$W/sp5/vc98/lib/libcmt.lib" "$TC/libsp5/LIBCMT.LIB"
cp "$W/sp5/vc98/lib/msvcrt.lib" "$TC/libsp5/MSVCRT.LIB"
cp -r "$TC/bin" "$TC/binsp5pp"
cp "$W/sp5/vc98/bin/cl.exe" "$TC/binsp5pp/CL.EXE"; cp "$W/sp5/vc98/bin/c1.dll" "$TC/binsp5pp/C1.DLL"
cp "$W/sp5/vc98/bin/c1xx.dll" "$TC/binsp5pp/C1XX.DLL"; cp "$W/sp5/vc98/bin/link.exe" "$TC/binsp5pp/LINK.EXE"
cp "$W/sp5/vc98/bin/cvtres.exe" "$TC/binsp5pp/CVTRES.EXE"; cp "$W/pp/c2.dll" "$TC/binsp5pp/C2.DLL"
mkdir -p "$TC/linkbinsp5pp"
for f in LINK.EXE CVTRES.EXE MSPDB60.DLL CL.EXE C1.DLL C1XX.DLL C2.DLL; do cp "$TC/binsp5pp/$f" "$TC/linkbinsp5pp/"; done
cp "$TC/linkbin/msvcrt.dll" "$TC/linkbinsp5pp/msvcrt.dll"
rm -rf "$W"

# DirectX 8.0 SDK, for D2DDraw, D2Direct3D and D2sound: only its ddraw, dsound and dxguid libraries. dx8sdk.exe is a
# self-extracting zip; it is read as a zip and never run.
echo "unpacking ddraw.lib, dsound.lib and dxguid.lib of the DirectX 8.0 SDK"
mkdir -p "$TC/dx8sdk"
python3 -I -c '
import sys, zipfile
z = zipfile.ZipFile(sys.argv[1])
for f in ("ddraw.lib", "dsound.lib", "dxguid.lib"):
    with open(sys.argv[2] + "/" + f, "wb") as o:
        o.write(z.read("lib/" + f))' "$DL/$DX8" "$TC/dx8sdk"
(cd "$TC/dx8sdk" && sha256sum -c --quiet) <<EOF
5d09dfd37c308e2b78a213e8ddaf547d1e785d9a56b6843e49cbfc015a8c9149  ddraw.lib
f8b660968270801ecf4b0cf0ff2d00f0687cf1fdbc3936c8e6d82ad09bec085c  dsound.lib
70a74a5e9c195f73db8d6a9bd082611825d07605b67fc7bceb10171d2c194cce  dxguid.lib
EOF

# A Wine prefix for the linker (no Mono/Gecko prompts).
echo "creating Wine prefix"
WINEPREFIX=$TC/wineprefix WINEDEBUG=-all WINEDLLOVERRIDES="mscoree,mshtml=" wineboot -i >/dev/null 2>&1
echo "setup done; now run: sh build.sh"
