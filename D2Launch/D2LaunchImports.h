#ifndef MATCH_D2LAUNCH_IMPORTS_H
#define MATCH_D2LAUNCH_IMPORTS_H
#include <windows.h>
#include "FogImports.h"
#include "StormImports.h"

extern "C" __declspec(dllimport) DWORD gdwInvBitMasks[];

extern "C"
{
	DWORD __stdcall D2WinOrdinal10001(DWORD, DWORD);
	DWORD __fastcall D2WinOrdinal10002(void);
	DWORD __stdcall D2WinOrdinal10005(DWORD);
	DWORD __stdcall D2WinOrdinal10007(DWORD);
	DWORD __stdcall D2WinOrdinal10008(DWORD);
	DWORD __fastcall D2WinOrdinal10009(void);
	DWORD __stdcall D2WinOrdinal10011(DWORD);
	DWORD __stdcall D2WinOrdinal10012(DWORD);
	DWORD __stdcall D2WinOrdinal10014(DWORD);
	DWORD __cdecl D2WinOrdinal10015(...);
	DWORD __fastcall D2WinOrdinal10016(void);
	DWORD __stdcall D2WinOrdinal10017(DWORD);
	DWORD __stdcall D2WinOrdinal10018(DWORD);
	DWORD __fastcall D2WinOrdinal10022(DWORD, DWORD, DWORD);
	DWORD __fastcall D2WinOrdinal10024(DWORD);
	DWORD __fastcall D2WinOrdinal10025(struct D2WINCONTROL *, BOOL);
	DWORD __fastcall D2WinOrdinal10027(struct D2WINCONTROL *, BOOL);
	DWORD __stdcall D2WinOrdinal10028(DWORD, DWORD);
	DWORD __stdcall D2WinOrdinal10029(DWORD);
	DWORD __stdcall D2WinOrdinal10030(DWORD, DWORD);
	DWORD __stdcall D2WinOrdinal10031(struct D2WINCONTROL *);
	DWORD __stdcall D2WinOrdinal10033(DWORD, DWORD);
	DWORD __stdcall D2WinOrdinal10035(DWORD);
	DWORD __fastcall D2WinOrdinal10038(void);
	DWORD __fastcall D2WinOrdinal10039(DWORD, DWORD);
	DWORD __fastcall D2WinOrdinal10041(DWORD);
	DWORD __fastcall D2WinOrdinal10042(DWORD, DWORD, DWORD, DWORD, DWORD, DWORD, DWORD, DWORD, DWORD, DWORD, DWORD);
	DWORD __fastcall D2WinOrdinal10044(DWORD, DWORD);
	DWORD __fastcall D2WinOrdinal10045(DWORD, DWORD);
	DWORD __fastcall D2WinOrdinal10048(DWORD);
	DWORD __fastcall D2WinOrdinal10110(DWORD, DWORD);
	DWORD __fastcall D2WinOrdinal10189(DWORD, DWORD);
	DWORD __fastcall D2WinOrdinal10191(DWORD, DWORD);
	DWORD __fastcall D2WinOrdinal10192(DWORD);
	DWORD __fastcall D2WinOrdinal10193(DWORD, DWORD);
	DWORD __fastcall D2WinOrdinal10194(DWORD, DWORD);
	DWORD __fastcall D2WinOrdinal10195(DWORD, DWORD);
	DWORD __fastcall D2WinOrdinal10188(DWORD, DWORD, DWORD);
	DWORD __fastcall D2WinOrdinal10186(DWORD, DWORD, DWORD, DWORD);
	DWORD __fastcall D2WinOrdinal10046(DWORD, DWORD, DWORD);
	DWORD __fastcall D2WinOrdinal10047(DWORD);
	DWORD __fastcall D2WinOrdinal10049(DWORD);
	DWORD __fastcall D2WinOrdinal10050(DWORD, DWORD);
	DWORD __fastcall D2WinOrdinal10051(struct D2WINCONTROL *, const void *, DWORD, BYTE);
	DWORD __fastcall D2WinOrdinal10053(DWORD, DWORD);
	DWORD __fastcall D2WinOrdinal10054(DWORD);
	DWORD __fastcall D2WinOrdinal10055(DWORD);
	DWORD __fastcall D2WinOrdinal10059(DWORD, DWORD, DWORD);
	DWORD __fastcall D2WinOrdinal10062(struct D2WINCONTROL *, int, int);
	DWORD __fastcall D2WinOrdinal10072(struct D2WINCONTROL *, BOOL(__stdcall *)(struct D2WINEDITBOX *, int, char *));
	DWORD __fastcall D2WinOrdinal10073(struct D2WINCONTROL *, BOOL(__stdcall *)(DWORD));
	DWORD __fastcall D2WinOrdinal10076(DWORD, DWORD);
	DWORD __fastcall D2WinOrdinal10077(DWORD);
	DWORD __stdcall D2WinOrdinal10078(DWORD, DWORD, DWORD);
	DWORD __stdcall D2WinOrdinal10079(DWORD, DWORD, DWORD);
	DWORD __fastcall D2WinOrdinal10080(DWORD, DWORD);
	DWORD __fastcall D2WinOrdinal10081(struct D2WINCONTROL *, int);
	DWORD __stdcall D2WinOrdinal10087(DWORD, DWORD, DWORD);
	DWORD __stdcall D2WinOrdinal10088(DWORD, DWORD);
	DWORD __stdcall D2WinOrdinal10089(DWORD, DWORD);
	DWORD __stdcall D2WinOrdinal10090(DWORD);
	DWORD __stdcall D2WinOrdinal10096(DWORD);
	DWORD __fastcall D2WinOrdinal10104(DWORD);
	DWORD __stdcall D2WinOrdinal10105(DWORD, DWORD);
	DWORD __fastcall D2WinOrdinal10106(DWORD);
	DWORD __fastcall D2WinOrdinal10112(DWORD, DWORD, DWORD, DWORD, DWORD);
	DWORD __fastcall D2WinOrdinal10113(DWORD, DWORD);
	DWORD __fastcall D2WinOrdinal10121(const WORD *);
	DWORD __fastcall D2WinOrdinal10125(void);
	DWORD __fastcall D2WinOrdinal10127(DWORD);
	DWORD __fastcall D2WinOrdinal10135(DWORD, DWORD, DWORD, DWORD, DWORD, DWORD);
	DWORD __stdcall D2WinOrdinal10142(DWORD, DWORD);
	DWORD __fastcall D2WinOrdinal10143(DWORD, DWORD);
	DWORD __stdcall D2WinOrdinal10144(DWORD, DWORD, DWORD, DWORD);
	DWORD __stdcall D2WinOrdinal10149(DWORD, BYTE);
	DWORD __stdcall D2WinOrdinal10151(DWORD, DWORD);
	DWORD __stdcall D2WinOrdinal10152(DWORD, DWORD);
	DWORD __stdcall D2WinOrdinal10153(DWORD, DWORD);
	DWORD __stdcall D2WinOrdinal10156(DWORD, DWORD);
	DWORD __stdcall D2WinOrdinal10158(DWORD, BYTE, BYTE, BYTE);
	DWORD __stdcall D2WinOrdinal10161(DWORD, DWORD, DWORD, DWORD);
	DWORD __fastcall D2WinOrdinal10171(DWORD, DWORD, DWORD, DWORD);
	DWORD __fastcall D2WinOrdinal10172(DWORD, DWORD, DWORD);
	DWORD __fastcall D2WinOrdinal10173(void);
	DWORD __fastcall D2WinOrdinal10180(DWORD);
	DWORD __fastcall D2WinOrdinal10182(DWORD);
	DWORD __fastcall D2WinOrdinal10185(void);
	DWORD __stdcall D2WinCutsceneCloseWindow(DWORD);
	DWORD __fastcall D2WinCutsceneCreateWindow(void);
	DWORD __stdcall D2WinSetQuitCallback(DWORD);
}

extern "C"
{
	DWORD __fastcall D2LangOrdinal10000(DWORD, DWORD, DWORD);
	DWORD __fastcall D2LangOrdinal10001(void);
	void *__fastcall D2LangOrdinal10004(WORD);
	DWORD __fastcall D2LangOrdinal10007(void);
	DWORD __stdcall D2LangOrdinal10006(DWORD, DWORD);
	__declspec(dllimport) DWORD __fastcall D2LangOrdinal10017(DWORD);
	__declspec(dllimport) DWORD __fastcall D2LangOrdinal10033(DWORD, DWORD);
	__declspec(dllimport) DWORD __fastcall D2LangOrdinal10035(DWORD, DWORD);
	__declspec(dllimport) DWORD __fastcall D2LangOrdinal10037(DWORD, DWORD);
	__declspec(dllimport) DWORD __fastcall D2LangOrdinal10039(DWORD);
	__declspec(dllimport) DWORD __fastcall D2LangOrdinal10042(DWORD, DWORD, DWORD);
	__declspec(dllimport) DWORD __fastcall D2LangOrdinal10043(DWORD, DWORD, DWORD);
	__declspec(dllimport) DWORD __fastcall D2LangOrdinal10044(DWORD, DWORD);
	__declspec(dllimport) DWORD __fastcall D2LangOrdinal10049(DWORD, DWORD, DWORD);
	__declspec(dllimport) DWORD __fastcall D2LangOrdinal10051(DWORD, DWORD, DWORD);
	__declspec(dllimport) DWORD __fastcall D2LangOrdinal10053(DWORD, DWORD, DWORD);
	__declspec(dllimport) DWORD __fastcall D2LangOrdinal10055(DWORD, DWORD);
	__declspec(dllimport) DWORD __fastcall D2LangOrdinal10059(DWORD, DWORD, DWORD);
}

extern "C"
{
	DWORD __fastcall D2gfxOrdinal10027(void);
	DWORD __stdcall D2gfxOrdinal10034(DWORD, DWORD, DWORD);
	DWORD __stdcall D2gfxOrdinal10036(DWORD, DWORD);
	DWORD __stdcall D2gfxOrdinal10037(DWORD);
	DWORD __stdcall D2gfxOrdinal10038(DWORD);
	DWORD __stdcall D2gfxOrdinal10072(DWORD, DWORD, DWORD, DWORD, DWORD, DWORD);
}

extern "C"
{
	DWORD __fastcall D2soundOrdinal10027(DWORD);
	DWORD __fastcall D2soundOrdinal10029(DWORD);
	DWORD __fastcall D2soundOrdinal10031(void);
	DWORD __fastcall D2soundOrdinal10034(DWORD);
	DWORD __fastcall D2soundOrdinal10036(void);
	DWORD __fastcall D2soundOrdinal10037(void);
	DWORD __fastcall D2soundOrdinal10038(DWORD);
	DWORD __fastcall D2soundOrdinal10039(DWORD);
	DWORD __fastcall D2soundOrdinal10040(void);
	DWORD __fastcall D2soundOrdinal10042(void);
	DWORD __fastcall D2soundOrdinal10069(void);
}

extern "C"
{
	DWORD __stdcall D2MCPClientOrdinal10000(DWORD);
	DWORD __stdcall D2MCPClientOrdinal10001(void);
	DWORD __cdecl D2MCPClientOrdinal10002(...);
	DWORD __cdecl D2MCPClientOrdinal10003(...);
	DWORD __stdcall D2MCPClientOrdinal10008(DWORD, DWORD, WORD);
	DWORD __stdcall D2MCPClientOrdinal10009(DWORD);
	DWORD __fastcall D2MCPClientOrdinal10021(DWORD, WORD);
	DWORD __stdcall D2MCPClientOrdinal10028(DWORD);
	DWORD __cdecl D2MCPClientOrdinal10029(...);
	DWORD __stdcall D2MCPClientOrdinal10030(DWORD);
	DWORD __cdecl D2MCPClientOrdinal10031(...);
	DWORD __cdecl D2MCPClientOrdinal10055(...);
	DWORD __cdecl D2MCPClientOrdinal10056(...);
	DWORD __cdecl D2MCPClientOrdinal10057(...);
	DWORD __stdcall D2MCPClientOrdinal10058(DWORD, DWORD);
	DWORD __stdcall D2MCPClientOrdinal10032(DWORD);
	DWORD __cdecl D2MCPClientOrdinal10033(...);
	DWORD __stdcall D2MCPClientOrdinal10060(DWORD);
	DWORD __cdecl D2MCPClientOrdinal10061(...);
	DWORD __fastcall D2MCPClientOrdinal10062(DWORD);
	DWORD __cdecl D2MCPClientOrdinal10046(...);
}

extern "C"
{
	DWORD __stdcall D2NetOrdinal10000(DWORD, DWORD);
	DWORD __cdecl D2NetOrdinal10001(...);
	DWORD __stdcall D2NetOrdinal10008(DWORD, DWORD);
	DWORD __cdecl D2NetOrdinal10025(...);
}

extern "C"
{
	DWORD __fastcall FogOrdinal10013(void);
	DWORD __stdcall FogOrdinal10085(DWORD);
	BYTE __stdcall FogOrdinal10086(DWORD, DWORD);
	DWORD __fastcall FogOrdinal10107(DWORD, DWORD, DWORD, DWORD, DWORD, DWORD, DWORD);
	DWORD __fastcall FogOrdinal10108(DWORD);
	DWORD __fastcall FogOrdinal10109(DWORD);
	DWORD __fastcall FogOrdinal10110(DWORD, DWORD, DWORD, DWORD, DWORD);
	DWORD __fastcall FogOrdinal10111(DWORD, DWORD, DWORD, DWORD, DWORD);
	DWORD __fastcall FogOrdinal10115(DWORD, DWORD);
	DWORD __fastcall FogOrdinal10191(DWORD);
	DWORD __fastcall FogOrdinal10114(DWORD);
}

extern "C"
{
	DWORD __stdcall StormOrdinal412(DWORD, DWORD, DWORD, DWORD, DWORD, DWORD);
	DWORD __stdcall StormOrdinal422(DWORD, DWORD, DWORD, DWORD, DWORD);
	DWORD __stdcall StormOrdinal425(DWORD, DWORD, DWORD, DWORD);
	DWORD __stdcall StormOrdinal426(DWORD, DWORD, DWORD, DWORD);
	DWORD __stdcall StormOrdinal491(DWORD, DWORD, DWORD);
	DWORD __stdcall StormOrdinal508(const char *, const char *, DWORD);
	DWORD __cdecl StormOrdinal578(...);
	int __stdcall StormOrdinal509(DWORD, DWORD, DWORD);
	DWORD __stdcall StormOrdinal253(DWORD);
	DWORD __stdcall StormOrdinal268(DWORD, DWORD, DWORD, DWORD);
}

#define D2WinInitGraphics(dwWindowed, nResolution) \
	((BOOL)D2WinOrdinal10001((DWORD)(dwWindowed), (DWORD)(nResolution)))

#define D2WinCloseGraphics() \
	((BOOL)D2WinOrdinal10002())

#define D2WinResizeWindow(nResolution) \
	((BOOL)D2WinOrdinal10005((DWORD)(nResolution)))

#define D2WinSetBackground(hCelFile) \
	D2WinOrdinal10007((DWORD)(hCelFile))

#define D2WinLoop(pfnPass) \
	D2WinOrdinal10008((DWORD)(pfnPass))

#define D2WinQuitLoop() \
	((BOOL)D2WinOrdinal10009())

#define D2WinSetCursor(hCelFile) \
	((BOOL)D2WinOrdinal10011((DWORD)(hCelFile)))

#define D2WinSetKeyFocus(ptChild) \
	((BOOL)D2WinOrdinal10012((DWORD)(ptChild)))

#define D2WinSetWindowProc(pfnWindowProc) \
	((BOOL)D2WinOrdinal10014((DWORD)(pfnWindowProc)))

#define D2WinCreateParent() \
	((BOOL)D2WinOrdinal10015())

#define D2WinCloseParent() \
	((BOOL)D2WinOrdinal10016())

#define D2WinCreateChild(ptWindow) \
	((void *)D2WinOrdinal10017((DWORD)(ptWindow)))

#define D2WinDestroyChild(pptChild) \
	D2WinOrdinal10018((DWORD)(pptChild))

#define D2WinRegisterMessages(hWnd, ptTable, dwCount) \
	D2WinOrdinal10022((DWORD)(hWnd), (DWORD)(ptTable), (DWORD)(dwCount))

#define D2WinChildGetEnabled(ptChild) \
	D2WinOrdinal10024((DWORD)(ptChild))

#define D2WinChildSetEnabled(ptChild, fEnabled) \
	D2WinOrdinal10025((ptChild), (fEnabled))

#define D2WinChildSetVisible(ptChild, fVisible) \
	D2WinOrdinal10027((ptChild), (fVisible))

#define D2WinPaletteLoad(pszDat, pszPl2) \
	((BOOL)D2WinOrdinal10028((DWORD)(pszDat), (DWORD)(pszPl2)))

#define D2WinShowCursor(fShow) \
	D2WinOrdinal10029((DWORD)(fShow))

#define D2WinChildSetOnTop(ptChild, fOnTop) \
	D2WinOrdinal10030((DWORD)(ptChild), (DWORD)(fOnTop))

#define D2WinSetEscapeButton(ptChild) \
	D2WinOrdinal10031(ptChild)

#define D2WinSetInputChild(ptChild, fDarken) \
	((BOOL)D2WinOrdinal10033((DWORD)(ptChild), (DWORD)(fDarken)))

#define D2WinDereference(ppValue) \
	((void *)D2WinOrdinal10035((DWORD)(ppValue)))

#define D2WinArchiveGetArchive() \
	D2WinOrdinal10038()

#define D2WinArchiveLoadCel(pszName, eType) \
	D2WinOrdinal10039((DWORD)(pszName), (DWORD)(eType))

#define D2WinArchiveFreeCel(hCelFile) \
	D2WinOrdinal10041((DWORD)(hCelFile))

#define D2WinTextBoxCreate(nX, nY, nWidth, nHeight, nMarginX, nMarginY, hCelFile, pfnCallback, dwTextFlags,  \
	ptFont, ptBar)                                                                                           \
	((void *)D2WinOrdinal10042((DWORD)(nX), (DWORD)(nY), (DWORD)(nWidth), (DWORD)(nHeight),                  \
		(DWORD)(nMarginX), (DWORD)(nMarginY), (DWORD)(hCelFile), (DWORD)(pfnCallback), (DWORD)(dwTextFlags), \
		(DWORD)(ptFont), (DWORD)(ptBar)))

#define D2WinTextBoxAddLineUnicode(hChild, pwszText) \
	((BOOL)((DWORD(__fastcall *)(DWORD, DWORD))D2WinOrdinal10044)((DWORD)(hChild), (DWORD)(pwszText)))

#define D2WinTextBoxAddLineUTF(hChild, pszText) \
	((BOOL)D2WinOrdinal10045((DWORD)(hChild), (DWORD)(pszText)))

#define D2WinTextBoxAddColorLineUTF(hChild, pszText, dwColor) \
	((BOOL)D2WinOrdinal10046((DWORD)(hChild), (DWORD)(pszText), (DWORD)(dwColor)))

#define D2WinTextBoxGetSelectedLine(hChild) \
	((const WORD *)D2WinOrdinal10048((DWORD)(hChild)))

#define D2WinTextBoxSetLineColor(hChild, nLine, dwColor) \
	D2WinOrdinal10188((DWORD)(hChild), (DWORD)(nLine), (DWORD)(dwColor))

#define D2WinButtonSetTextUnicode(hButton, eFont, pwszText, dwColor) \
	D2WinOrdinal10186((DWORD)(hButton), (DWORD)(eFont), (DWORD)(pwszText), (DWORD)(dwColor))

extern "C" void __cdecl D2WinEditBoxSelectAll(void);

#define D2WinEditBoxSelectAll(hChild) \
	((void(__fastcall *)(DWORD))D2WinEditBoxSelectAll)((DWORD)(hChild))

#define D2WinClearTextBox(hChild) \
	((BOOL)D2WinOrdinal10047((DWORD)(hChild)))

#define D2WinTextBoxGetSelectedNum(hChild) \
	((int)D2WinOrdinal10049((DWORD)(hChild)))

#define D2WinTextBoxSetSelectedNum(hChild, nLine) \
	((int)D2WinOrdinal10050((DWORD)(hChild), (DWORD)(nLine)))

#define D2WinTextBoxAddColorLineUnicode(hChild, pwszText, dwColor, bBroken) \
	((BOOL)D2WinOrdinal10051((hChild), (pwszText), (dwColor), (bBroken)))

#define D2WinTextBoxSetTop(hChild, nLine) \
	((BOOL)D2WinOrdinal10053((DWORD)(hChild), (DWORD)(nLine)))

#define D2WinTextBoxGetTop(hChild) \
	((int)D2WinOrdinal10054((DWORD)(hChild)))

#define D2WinTextBoxGetVisibleLines(hChild) \
	((int)D2WinOrdinal10055((DWORD)(hChild)))

#define D2WinTextBoxSetColumnX(hChild, nColumn, nX) \
	D2WinOrdinal10059((DWORD)(hChild), (DWORD)(nColumn), (DWORD)(nX))

#define D2WinTextBoxSetLineSpacing(hChild, nBrokenSpacing, nSpacing) \
	((BOOL)D2WinOrdinal10062((hChild), (nBrokenSpacing), (nSpacing)))

#define D2WinEditBoxSetKeyProc(hChild, pfnKeyProc) \
	D2WinOrdinal10072((hChild), (pfnKeyProc))

#define D2WinEditBoxSetKeyPostProc(hChild, pfnKeyPostProc) \
	D2WinOrdinal10073((hChild), (pfnKeyPostProc))

#define D2WinEditBoxSetStringUTF(hChild, pszText) \
	((BOOL)D2WinOrdinal10076((DWORD)(hChild), (DWORD)(pszText)))

#define D2WinEditBoxGetString(hChild) \
	((WORD *)D2WinOrdinal10077((DWORD)(hChild)))

#define D2WinEditBoxNumericCallback(ptEditData, nPos, pchKey) \
	((BOOL)D2WinOrdinal10078((DWORD)(ptEditData), (DWORD)(nPos), (DWORD)(pchKey)))

#define D2WinEditBoxAlphaCallback(ptEditData, nPos, pchKey) \
	((BOOL)D2WinOrdinal10079((DWORD)(ptEditData), (DWORD)(nPos), (DWORD)(pchKey)))

#define D2WinEditBoxSetTabNext(hChild, hNext) \
	D2WinOrdinal10080((DWORD)(hChild), (DWORD)(hNext))

#define D2WinEditBoxSetMaxLength(hChild, nMaxLength) \
	D2WinOrdinal10081((hChild), (nMaxLength))

#define D2WinButtonSetRect(ptBtnData, nX, nY, nWidth, nHeight) \
	D2WinOrdinal10112((DWORD)(ptBtnData), (DWORD)(nX), (DWORD)(nY), (DWORD)(nWidth), (DWORD)(nHeight))

#define D2WinImageSetPosition(ptImageData, nX, nY) \
	((BOOL)D2WinOrdinal10087((DWORD)(ptImageData), (DWORD)(nX), (DWORD)(nY)))

#define D2WinImageSetCel(ptImageData, nCel) \
	((BOOL)D2WinOrdinal10088((DWORD)(ptImageData), (DWORD)(nCel)))

#define D2WinImageSetDrawMode(ptImageData, dwDrawMode) \
	((BOOL)D2WinOrdinal10089((DWORD)(ptImageData), (DWORD)(dwDrawMode)))

#define D2WinImageGetCels(ptImageData) \
	((int)D2WinOrdinal10090((DWORD)(ptImageData)))

#define D2WinPopupAddEntry(ptEntry) \
	((BOOL)D2WinOrdinal10096((DWORD)(ptEntry)))

#define D2WinAnimImageDeselect(ptAnim) \
	((BOOL)D2WinOrdinal10104((DWORD)(ptAnim)))

#define D2WinAnimImageSetAnimate(ptAnim, fAnimate) \
	((BOOL)D2WinOrdinal10105((DWORD)(ptAnim), (DWORD)(fAnimate)))

#define D2WinAnimImageGetState(ptAnim) \
	((int)D2WinOrdinal10106((DWORD)(ptAnim)))

#define D2WinButtonClick(ptMsg) \
	((DWORD(__fastcall *)(void *))D2WinOrdinal10113)((void *)(ptMsg))

#define D2WinFontSet(eFont) \
	D2WinOrdinal10127((DWORD)(eFont))

#define D2WinFontGetTextWidth(pwszText) \
	((int)D2WinOrdinal10121((const WORD *)(pwszText)))

#define D2WinFontGetHeight() \
	((int)D2WinOrdinal10125())

#define D2WinListCreate(nX, nY, nWidth, nHeight, ptEntries, ptFont)                         \
	((void *)D2WinOrdinal10135((DWORD)(nX), (DWORD)(nY), (DWORD)(nWidth), (DWORD)(nHeight), \
		(DWORD)(ptEntries), (DWORD)(ptFont)))

#define D2WinD2CompFree(hCompositeUnit, fFreeUnit) \
	D2WinOrdinal10142((DWORD)(hCompositeUnit), (DWORD)(fFreeUnit))

#define D2WinD2CompSetMode(hCompositeUnit, eMode) \
	((BOOL)D2WinOrdinal10143((DWORD)(hCompositeUnit), (DWORD)(eMode)))

#define D2WinD2CompCreate(eClass, eMode, pbCodes, pbColors) \
	((void *)D2WinOrdinal10144((DWORD)(eClass), (DWORD)(eMode), (DWORD)(pbCodes), (DWORD)(pbColors)))

#define D2WinD2CompSetDirection(ptUnit, bDirection) \
	D2WinOrdinal10149((DWORD)(ptUnit), (DWORD)(bDirection))

#define D2WinD2CompSetFrame(ptUnit, nFrame) \
	D2WinOrdinal10151((DWORD)(ptUnit), (DWORD)(nFrame))

#define D2WinD2CompSetX(ptUnit, nX) \
	D2WinOrdinal10152((DWORD)(ptUnit), (DWORD)(nX))

#define D2WinD2CompSetY(ptUnit, nY) \
	D2WinOrdinal10153((DWORD)(ptUnit), (DWORD)(nY))

#define D2WinD2CompSetFlags(hCompositeUnit, dwFlags) \
	D2WinOrdinal10156((DWORD)(hCompositeUnit), (DWORD)(dwFlags))

#define D2WinD2CompSetEmblem(hCompositeUnit, bIcon, bColorA, bColorB) \
	D2WinOrdinal10158((DWORD)(hCompositeUnit), (DWORD)(bIcon), (DWORD)(bColorA), (DWORD)(bColorB))

#define D2WinD2CompGetTitleOf(eClass, nNumber, fHigher) \
	((const char *)D2WinOrdinal10161((DWORD)(eClass), (DWORD)(nNumber), (DWORD)(fHigher)))

#define D2WinArchiveOpenPlayDisc(pfnRetry, pfnRetryExpansion, fCdRom, ptConfig) \
	((BOOL)D2WinOrdinal10171((DWORD)(pfnRetry), (DWORD)(pfnRetryExpansion), (DWORD)(fCdRom), (DWORD)(ptConfig)))

#define D2WinArchiveOpenCinematicsDisc(pfnRetry, fCdRom, dwArg) \
	((BOOL)D2WinOrdinal10172((DWORD)(pfnRetry), (DWORD)(fCdRom), (DWORD)(dwArg)))

#define D2WinArchiveCloseDiscs() \
	D2WinOrdinal10173()

#define D2WinTimerDisableKey(ptTimerData) \
	D2WinOrdinal10180((DWORD)(ptTimerData))

#define D2WinTimerSetPeriodic(ptTimerData) \
	D2WinOrdinal10182((DWORD)(ptTimerData))

#define D2WinArchiveNeedPlayDisc() \
	((BOOL)D2WinOrdinal10185())

#define D2WinCutsceneCloseWindow(nResolution) \
	D2WinCutsceneCloseWindow((DWORD)(nResolution))

#define D2WinCutsceneCreateWindow() \
	D2WinCutsceneCreateWindow()

#define D2WinSetQuitCallback(pfnQuit) \
	D2WinSetQuitCallback((DWORD)(pfnQuit))

#define D2WinD2CompGetTitleOfRaw D2WinOrdinal10161

#define D2WinArchiveOpenPlayDiscRaw D2WinOrdinal10171

#define D2WinArchiveOpenCinematicsDiscRaw D2WinOrdinal10172

#define D2LangStrNewTable() \
	((BOOL)D2LangOrdinal10000())

#define D2LangStrDeleteTable() \
	D2LangOrdinal10001()

#define D2LangStrGetUseLanguage() \
	((int)D2LangOrdinal10007())

#define D2LangStrGetStringByIndex(wStringId) \
	D2LangOrdinal10004(wStringId)

#define D2LangStrGetLanguageName(pszDst, eField) \
	D2LangOrdinal10006((DWORD)(pszDst), (DWORD)(eField))

#define D2LangUnicodeDefaultConstructorClosure(ptThis) \
	D2LangOrdinal10017((DWORD)(ptThis))

#define D2LangUnicodestrcat(pszDst, pszSrc) \
	((void *)Unicode::strcat((Unicode *)(DWORD)(pszDst), (const Unicode *)(DWORD)(pszSrc)))

#define D2LangUnicodestrcmp(pszStr1, pszStr2) \
	((int)Unicode::strcmp((const Unicode *)(DWORD)(pszStr1), (const Unicode *)(DWORD)(pszStr2)))

#define D2LangUnicodestrcpy(pszDst, pszSrc) \
	((void *)Unicode::strcpy((Unicode *)(DWORD)(pszDst), (const Unicode *)(DWORD)(pszSrc)))

#define D2LangUnicodestrlen(pszStr) \
	((int)Unicode::strlen((const Unicode *)(DWORD)(pszStr)))

#define D2LangUnicodestrncpy(pszDst, pszSrc, nCount) \
	((void *)Unicode::strncpy((Unicode *)(DWORD)(pszDst), (const Unicode *)(DWORD)(pszSrc), (int)(nCount)))

#define D2LangUnicodestrnicmp(pszStr1, pszStr2, nCount) \
	((int)D2LangOrdinal10043((DWORD)(pszStr1), (DWORD)(pszStr2), (DWORD)(nCount)))

#define D2LangUnicodestrstr(pszStr, pszSub) \
	((void *)D2LangOrdinal10044((DWORD)(pszStr), (DWORD)(pszSub)))

#define D2LangUnicodetoUnicode(pszDst, pszSrc, nCount) \
	((void *)Unicode::toUnicode((Unicode *)(DWORD)(pszDst), (const char *)(DWORD)(pszSrc), (int)(nCount)))

#define D2LangUnicodetoUtf(pszDst, pszSrc, nCount) \
	((char *)Unicode::toUtf((char *)(DWORD)(pszDst), (const Unicode *)(DWORD)(pszSrc), (int)(nCount)))

#define D2LangUnicodeunicode2Win(pszDst, pszSrc, nCount) \
	((char *)Unicode::unicode2Win((char *)(DWORD)(pszDst), (const Unicode *)(DWORD)(pszSrc), (int)(nCount)))

#define D2LangUnicodeunicodenwidth(pszSrc, nBytes) \
	((unsigned int)D2LangOrdinal10055((DWORD)(pszSrc), (DWORD)(nBytes)))

#define D2LangUnicodewin2Unicode(pszDst, pszSrc, nCount) \
	((void *)Unicode::win2Unicode((Unicode *)(DWORD)(pszDst), (const char *)(DWORD)(pszSrc), (int)(nCount)))

#define D2LangStrNewTableRaw D2LangOrdinal10000

#define D2gfxWindowGetHandle() \
	((HWND)D2gfxOrdinal10027())

#define D2gfxWindowPlayCutscene(dwFileName, dwMode, dwTickProc) \
	D2gfxOrdinal10034((DWORD)(dwFileName), (DWORD)(dwMode), (DWORD)(dwTickProc))

#define D2gfxWindowOpenSmack(dwFileName, dwVideo) \
	D2gfxOrdinal10036((DWORD)(dwFileName), (DWORD)(dwVideo))

#define D2gfxWindowDrawSmackFrame(dwArg) \
	D2gfxOrdinal10037((DWORD)(dwArg))

#define D2gfxWindowCloseSmack(dwArg) \
	D2gfxOrdinal10038((DWORD)(dwArg))

#define D2gfxScaleDrawCel(dwCelContext, dwX, dwY, dwColor, dwMode, dwPreMap)                                \
	D2gfxOrdinal10072((DWORD)(dwCelContext), (DWORD)(dwX), (DWORD)(dwY), (DWORD)(dwColor), (DWORD)(dwMode), \
		(DWORD)(dwPreMap))

#define D2SoundSmpSetMasterVolume(nVolume) \
	D2soundOrdinal10027((DWORD)(nVolume))

#define D2SoundSmpMusicStop() \
	((DWORD(__fastcall *)(void))D2soundOrdinal10031)()

#define D2SoundSmpMusicSetState(dwState) \
	D2soundOrdinal10034((DWORD)(dwState))

#define D2SoundFastInit() \
	((DWORD(__fastcall *)(void))D2soundOrdinal10036)()

#define D2SoundFastShutdown() \
	((DWORD(__fastcall *)(void))D2soundOrdinal10037)()

#define D2SoundFastLoad(pszFile) \
	D2soundOrdinal10038((DWORD)(pszFile))

#define D2SoundFastPlay(pszFile) \
	D2soundOrdinal10039((DWORD)(pszFile))

#define D2SoundFastIsPlaying() \
	((BOOL)((DWORD(__fastcall *)(void))D2soundOrdinal10040)())

#define D2SoundFastFadeAll() \
	((DWORD(__fastcall *)(void))D2soundOrdinal10042)()

#define D2SoundGetOptionsMusic() \
	((DWORD(__fastcall *)(void))D2soundOrdinal10069)()

#define D2SoundSmpFadeOutMasterRaw D2soundOrdinal10029

#define D2MCPClientD2MCPConnect(ptConnect) \
	((HANDLE)D2MCPClientOrdinal10000((DWORD)(ptConnect)))

#define D2MCPClientD2MCPClose() \
	D2MCPClientOrdinal10001()

#define D2MCPClientD2MCPIsConnected() \
	((BOOL)D2MCPClientOrdinal10002())

#define D2MCPClientD2MCPPoll() \
	((BOOL)D2MCPClientOrdinal10003())

#define D2MCPClientD2MCPGetThread() \
	((HANDLE)D2MCPClientOrdinal10055())

#define D2MCPClientToMCPSendCharacterDataRequest() \
	((BOOL)D2MCPClientOrdinal10056())

#define D2MCPClientD2MCPGetLastCharacterData() \
	((BYTE *)D2MCPClientOrdinal10057())

#define D2MCPClientD2MCPSetLastCharacterData(pbMsg, dwLength) \
	D2MCPClientOrdinal10058((DWORD)(pbMsg), (DWORD)(dwLength))

#define D2MCPClientToMCPCreateCharacter(pszName, dwClass, dwFlags) \
	((BOOL)D2MCPClientOrdinal10008((DWORD)(pszName), (DWORD)(dwClass), (WORD)(dwFlags)))

#define D2MCPClientToMCPSelectCharacter(pszName) \
	((BOOL)D2MCPClientOrdinal10009((DWORD)(pszName)))

#define D2MCPClientToMCPSendDeleteCharacter(pszName, wToken) \
	((BOOL)D2MCPClientOrdinal10021((DWORD)(pszName), (WORD)(wToken)))

#define D2MCPClientD2MCPSetCreateCharacterReply(f) \
	D2MCPClientOrdinal10028((DWORD)(f))

#define D2MCPClientD2MCPGetCreateCharacterReply() \
	((BOOL)D2MCPClientOrdinal10029())

#define D2MCPClientD2MCPSetSelectCharacterReply(f) \
	D2MCPClientOrdinal10030((DWORD)(f))

#define D2MCPClientD2MCPGetSelectCharacterReply() \
	((BOOL)D2MCPClientOrdinal10031())

#define D2MCPClientD2MCPSetDeleteCharacterReply(f) \
	D2MCPClientOrdinal10032((DWORD)(f))

#define D2MCPClientD2MCPGetDeleteCharacterReply() \
	((BOOL)D2MCPClientOrdinal10033())

#define D2MCPClientD2MCPGetStatus() \
	D2MCPClientOrdinal10046()

#define D2NetClientInit(nMode, pszHost) \
	D2NetOrdinal10000((DWORD)(nMode), (DWORD)(pszHost))

#define D2NetClientClose() \
	((int)D2NetOrdinal10001())

#define D2NetGetCltSysMsg(pbBuffer, dwSize) \
	((int)D2NetOrdinal10008((DWORD)(pbBuffer), (DWORD)(dwSize)))

#define D2NetClientPollConnect() \
	((int)D2NetOrdinal10025())

#define FogSafesockGetLocalAddress() \
	((const char *)FogOrdinal10013())

#define FogD2QSSocketReadSevenBitPair(pbData) \
	((int)FogOrdinal10085((DWORD)(pbData)))

#define FogD2QSSocketWriteSevenBitPair(pbData, dwValue) \
	FogOrdinal10086((DWORD)(pbData), (DWORD)(dwValue))

#define FogSafesockCreateFile(pszFileName, dwDesiredAccess, dwShareMode, lpSecurityAttributes,        \
	dwCreationDisposition, dwFlagsAndAttributes, hTemplateFile)                                       \
	((HANDLE)FogOrdinal10107((DWORD)(pszFileName), (DWORD)(dwDesiredAccess), (DWORD)(dwShareMode),    \
		(DWORD)(lpSecurityAttributes), (DWORD)(dwCreationDisposition), (DWORD)(dwFlagsAndAttributes), \
		(DWORD)(hTemplateFile)))

#define FogSafesockDeleteFile(pszFileName) \
	((BOOL)FogOrdinal10108((DWORD)(pszFileName)))

#define FogSafesockCloseHandle(hObject) \
	((BOOL)FogOrdinal10109((DWORD)(hObject)))

#define FogSafesockReadFile(hFile, lpBuffer, dwToRead, lpdwRead, lpOverlapped)                      \
	((BOOL)FogOrdinal10110((DWORD)(hFile), (DWORD)(lpBuffer), (DWORD)(dwToRead), (DWORD)(lpdwRead), \
		(DWORD)(lpOverlapped)))

#define FogSafesockWriteFile(hFile, lpBuffer, dwToWrite, lpdwWritten, lpOverlapped)                     \
	((BOOL)FogOrdinal10111((DWORD)(hFile), (DWORD)(lpBuffer), (DWORD)(dwToWrite), (DWORD)(lpdwWritten), \
		(DWORD)(lpOverlapped)))

#define FogSafesockCreateDirectories(pszPath) \
	((BOOL)FogOrdinal10114((DWORD)(pszPath)))
#define FogSafesockGetSavePath(pszPath, dwSize) \
	((BOOL)FogOrdinal10115((DWORD)(pszPath), (DWORD)(dwSize)))

#define FogCpuIsSlow() \
	((BOOL)((DWORD(__fastcall *)(void))FogOrdinal10191)())

#define StormSMsgDispatchMessage(hWnd, uMsg, wParam, lParam, pfHandled, plResult)          \
	((BOOL)StormOrdinal412((DWORD)(hWnd), (DWORD)(uMsg), (DWORD)(wParam), (DWORD)(lParam), \
		(DWORD)(pfHandled), (DWORD)(plResult)))

#define StormSRegLoadString(pszKey, pszValue, dwFlags, pszBuffer, dwBufferChars)                     \
	((BOOL)StormOrdinal422((DWORD)(pszKey), (DWORD)(pszValue), (DWORD)(dwFlags), (DWORD)(pszBuffer), \
		(DWORD)(dwBufferChars)))

#define StormSFileCloseFile(hFile) \
	((BOOL)StormOrdinal253((DWORD)(hFile)))

#define StormSFileOpenFileEx(hArchive, pszName, dwFlags, phFile) \
	((BOOL)StormOrdinal268((DWORD)(hArchive), (DWORD)(pszName), (DWORD)(dwFlags), (DWORD)(phFile)))

#define StormSStrCmpI(pszString1, pszString2, dwMaxLength) \
	StormOrdinal509((DWORD)(pszString1), (DWORD)(pszString2), (DWORD)(dwMaxLength))

#define StormSRegSaveString(pszKey, pszValue, dwFlags, pszString) \
	((BOOL)StormOrdinal425((DWORD)(pszKey), (DWORD)(pszValue), (DWORD)(dwFlags), (DWORD)(pszString)))

#define StormSRegSaveValue(pszKey, pszValue, dwFlags, dwValue) \
	((BOOL)StormOrdinal426((DWORD)(pszKey), (DWORD)(pszValue), (DWORD)(dwFlags), (DWORD)(dwValue)))

#define StormSMemCopy(pDest, pSource, dwBytes) \
	StormOrdinal491((DWORD)(pDest), (DWORD)(pSource), (DWORD)(dwBytes))

#define StormSStrCmp(pszString1, pszString2, dwMaxLength) \
	((int)StormOrdinal508((const char *)(pszString1), (const char *)(pszString2), (DWORD)(dwMaxLength)))

#define StormSStrPrintf \
	StormOrdinal578

#define D2WinButtonSetPressed(hButton, fPressed) \
	D2WinOrdinal10110((DWORD)(hButton), (DWORD)(fPressed))

#define D2WinButtonSetSecondText(hButton, dwStringId) \
	D2WinOrdinal10189((DWORD)(hButton), (DWORD)(dwStringId))

#define D2WinTextBoxScrollbarSetMaxValue(hChild, nMax) \
	D2WinOrdinal10191((DWORD)(hChild), (DWORD)(nMax))

#define D2WinTextBoxScrollbarGetValue(hChild) \
	((int)D2WinOrdinal10192((DWORD)(hChild)))

#define D2WinTextBoxScrollbarSetValue(hChild, nValue) \
	D2WinOrdinal10193((DWORD)(hChild), (DWORD)(nValue))

#define D2WinTextBoxScrollbarSetTextBox(hChild, ptTextBox) \
	D2WinOrdinal10194((DWORD)(hChild), (DWORD)(ptTextBox))

#define D2WinTextBoxScrollbarSetScrollProc(hChild, pfnScroll) \
	D2WinOrdinal10195((DWORD)(hChild), (DWORD)(pfnScroll))

#define D2MCPClientD2MCPSetUpgradeCharacterReply(f) \
	D2MCPClientOrdinal10060((DWORD)(f))

#define D2MCPClientD2MCPGetUpgradeCharacterReply() \
	((BOOL)D2MCPClientOrdinal10061())

#define D2MCPClientToMCPSendUpgradeCharacter(pszName) \
	D2MCPClientOrdinal10062((DWORD)(pszName))

extern "C" DWORD __fastcall FogOrdinal10227(void);
extern "C" DWORD __stdcall FogOrdinal10229(DWORD, DWORD);
extern "C" DWORD __fastcall FogOrdinal10112(DWORD, DWORD, DWORD, DWORD);

#define FogIsExpansion() \
	((BOOL)FogOrdinal10227())

#define FogSaveChecksum(pbData, nSize) \
	FogOrdinal10229((DWORD)(pbData), (DWORD)(nSize))

#define FogSafesockSetFilePointer(hFile, lDistance, plHigh, dwMethod) \
	FogOrdinal10112((DWORD)(hFile), (DWORD)(lDistance), (DWORD)(plHigh), (DWORD)(dwMethod))

#endif
