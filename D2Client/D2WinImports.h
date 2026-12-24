#ifndef MATCHC_D2WIN_IMPORTS_WRAPPERS_H
#define MATCHC_D2WIN_IMPORTS_WRAPPERS_H

#include "D2Win.imports.h"

#ifndef D2WinPaletteLoad
#define D2WinPaletteLoad(pszDat, pszPl2) \
	((BOOL)D2WinOrdinal10028((DWORD)(pszDat), (DWORD)(pszPl2)))
#endif

#ifndef D2WinSetInputChild
#define D2WinSetInputChild(ptChild) \
	(D2WinSetInputChild((ptChild)))
#endif

#ifndef D2WinPaletteGetColor
#define D2WinPaletteGetColor(dwRed, dwGreen, dwBlue) \
	D2WinOrdinal10034((DWORD)(dwRed), (DWORD)(dwGreen), (DWORD)(dwBlue))
#endif

#ifndef D2WinScrollbarDestroy
#define D2WinScrollbarDestroy(ptScrollbarData) \
	D2WinOrdinal10060Old106((DWORD)(ptScrollbarData))
#endif

#ifndef D2WinScrollbarSetTextBox
#define D2WinScrollbarSetTextBox(ptScrollbarData, ptTextBox) \
	((BOOL)D2WinOrdinal10064Old106((DWORD)(ptScrollbarData), (DWORD)(ptTextBox)))
#endif

#ifndef D2WinImageDestroy
#define D2WinImageDestroy(ptImageData) \
	D2WinOrdinal10078Old106((DWORD)(ptImageData))
#endif

#ifndef D2WinProgressBarDestroy
#define D2WinProgressBarDestroy(ptData) \
	D2WinOrdinal10085Old106((DWORD)(ptData))
#endif

#ifndef D2WinSmackOpen
#define D2WinSmackOpen(ptData, pszFile) \
	(D2WinSmackOpen((ptData), (pszFile)))
#endif

#ifndef D2WinAnimImageDestroy
#define D2WinAnimImageDestroy(ptAnim) \
	D2WinOrdinal10096Old106((DWORD)(ptAnim))
#endif

#ifndef D2WinFontDestroy
#define D2WinFontDestroy() \
	D2WinOrdinal10116()
#endif

#ifndef D2WinFontDrawText
#define D2WinFontDrawText(pwszText, nX, nY, dwColor, fCenter) \
	D2WinOrdinal10117((const WORD *)(pwszText), (DWORD)(nX), (DWORD)(nY), (DWORD)(dwColor), (DWORD)(fCenter))
#endif

#ifndef D2WinFontGetTextWidth
#define D2WinFontGetTextWidth(pwszText) \
	((int)D2WinOrdinal10121((const WORD *)(pwszText)))
#endif

#ifndef D2WinFontGetTextWidthNoCodes
#define D2WinFontGetTextWidthNoCodes(pwszText, nCount) \
	((int)D2WinOrdinal10123((const WORD *)(pwszText), (DWORD)(nCount)))
#endif

#ifndef D2WinFontDrawHoverText
#define D2WinFontDrawHoverText() \
	D2WinOrdinal10124()
#endif

#ifndef D2WinFontGetHeight
#define D2WinFontGetHeight() \
	D2WinOrdinal10125()
#endif

#ifndef D2WinFontSet
#define D2WinFontSet(eFont) \
	D2WinOrdinal10127((DWORD)(eFont))
#endif

#ifndef D2WinFontSetHoverText
#define D2WinFontSetHoverText(pwszText, nX, nY, dwColor, nAlign) \
	D2WinOrdinal10129((const WORD *)(pwszText), (DWORD)(nX), (DWORD)(nY), (DWORD)(dwColor), (DWORD)(nAlign))
#endif

#ifndef D2WinFontSetHoverTextBar
#define D2WinFontSetHoverTextBar(pwszText, nX, nY, dwColor, nAlign, nPercent)                                \
	D2WinOrdinal10130((const WORD *)(pwszText), (DWORD)(nX), (DWORD)(nY), (DWORD)(dwColor), (DWORD)(nAlign), \
		(DWORD)(nPercent))
#endif

#ifndef D2WinFontGetTextSize
#define D2WinFontGetTextSize(pwszText, pnWidth, pnHeight) \
	D2WinOrdinal10131((const WORD *)(pwszText), (DWORD)(pnWidth), (DWORD)(pnHeight))
#endif

#ifndef D2WinFontDrawBoxedText
#define D2WinFontDrawBoxedText(pwszText, nX, nY, dwRectColor, dwRectMode, dwColor)              \
	D2WinOrdinal10132((const WORD *)(pwszText), (DWORD)(nX), (DWORD)(nY), (DWORD)(dwRectColor), \
		(DWORD)(dwRectMode), (DWORD)(dwColor))
#endif

#ifndef D2WinFontDrawCelFile
#define D2WinFontDrawCelFile(hCelFile, nX, nY, eAlign, dwDrawMode, dwColor)                              \
	D2WinOrdinal10134((DWORD)(hCelFile), (DWORD)(nX), (DWORD)(nY), (DWORD)(eAlign), (DWORD)(dwDrawMode), \
		(DWORD)(dwColor))
#endif

#ifndef D2WinD2CompGetTitle
#define D2WinD2CompGetTitle(eClass, nRank) \
	((const char *)((DWORD(__stdcall *)(DWORD, DWORD))D2CompGetTitle)((DWORD)(eClass), (DWORD)(nRank)))
#endif

#ifndef D2WinArchiveOpenPlayDisc
#define D2WinArchiveOpenPlayDisc(pfnRetry, pfnRetryExpansion, fCdRom, ptConfig) \
	((BOOL)D2WinOrdinal10171((DWORD)(pfnRetry), (DWORD)(pfnRetryExpansion), (DWORD)(fCdRom), (DWORD)(ptConfig)))
#endif

#ifndef D2WinPaletteGetHueRamp
#define D2WinPaletteGetHueRamp(dwRow) \
	((BYTE *)D2WinOrdinal10175((DWORD)(dwRow)))
#endif

#ifndef D2WinPaletteSetAct
#define D2WinPaletteSetAct(bAct) \
	((BOOL)((DWORD(__fastcall *)(BYTE))D2WinOrdinal10177)((BYTE)(bAct)))
#endif

#ifndef D2WinPaletteCopyPL2Tables
#define D2WinPaletteCopyPL2Tables(pbBuffer) \
	D2WinOrdinal10178((DWORD)(pbBuffer))
#endif

#ifndef D2WinPaletteUpdate
#define D2WinPaletteUpdate() \
	D2WinOrdinal10179()
#endif

#ifndef D2WinTimerDestroy
#define D2WinTimerDestroy(ptTimerData) \
	D2WinOrdinal10174Old106((DWORD)(ptTimerData))
#endif

#ifndef D2WinEditBoxDeselect
#define D2WinEditBoxDeselect(hChild) \
	D2WinButtonSetTextUnicode((hChild))
#endif

#ifndef D2WinEditBoxSelectAll
#define D2WinEditBoxSelectAll(hChild) \
	D2WinTextBoxSetVisible((hChild))
#endif

#ifndef D2WinScrollbarGetMaxValue
#define D2WinScrollbarGetMaxValue(ptScrollbarData) \
	((int)D2WinOrdinal10181Old106((DWORD)(ptScrollbarData)))
#endif

#ifndef D2WinCutsceneCloseWindow
#define D2WinCutsceneCloseWindow(nResolution) \
	(D2WinCutsceneCloseWindow)((DWORD)(nResolution))
#endif

#ifndef D2WinCutsceneCreateWindow
#define D2WinCutsceneCreateWindow() \
	(D2WinCutsceneCreateWindow)()
#endif

#ifndef D2WinNukeCaches
#define D2WinNukeCaches() \
	(D2WinNukeCaches)()
#endif

#ifndef D2WinPaletteLoadRaw
#define D2WinPaletteLoadRaw D2WinOrdinal10028
#endif
#ifndef D2WinPaletteGetColorRaw
#define D2WinPaletteGetColorRaw D2WinOrdinal10034
#endif
#ifndef D2WinScrollbarDestroyRaw
#define D2WinScrollbarDestroyRaw D2WinOrdinal10060Old106
#endif
#ifndef D2WinScrollbarSetTextBoxRaw
#define D2WinScrollbarSetTextBoxRaw D2WinOrdinal10064Old106
#endif
#ifndef D2WinImageDestroyRaw
#define D2WinImageDestroyRaw D2WinOrdinal10078Old106
#endif
#ifndef D2WinProgressBarDestroyRaw
#define D2WinProgressBarDestroyRaw D2WinOrdinal10085Old106
#endif
#ifndef D2WinProgressBarSetRaw
#define D2WinProgressBarSetRaw D2WinOrdinal10086Old106
#endif
#ifndef D2WinAnimImageDestroyRaw
#define D2WinAnimImageDestroyRaw D2WinOrdinal10096Old106
#endif
#ifndef D2WinFontDestroyRaw
#define D2WinFontDestroyRaw D2WinOrdinal10116
#endif
#ifndef D2WinFontDrawTextRaw
#define D2WinFontDrawTextRaw D2WinOrdinal10117
#endif
#ifndef D2WinFontGetTextWidthRaw
#define D2WinFontGetTextWidthRaw D2WinOrdinal10121
#endif
#ifndef D2WinFontGetTextWidthNoCodesRaw
#define D2WinFontGetTextWidthNoCodesRaw D2WinOrdinal10123
#endif
#ifndef D2WinFontDrawHoverTextRaw
#define D2WinFontDrawHoverTextRaw D2WinOrdinal10124
#endif
#ifndef D2WinFontGetHeightRaw
#define D2WinFontGetHeightRaw D2WinOrdinal10125
#endif
#ifndef D2WinFontSetRaw
#define D2WinFontSetRaw D2WinOrdinal10127
#endif
#ifndef D2WinFontSetHoverTextRaw
#define D2WinFontSetHoverTextRaw D2WinOrdinal10129
#endif
#ifndef D2WinFontSetHoverTextBarRaw
#define D2WinFontSetHoverTextBarRaw D2WinOrdinal10130
#endif
#ifndef D2WinFontGetTextSizeRaw
#define D2WinFontGetTextSizeRaw D2WinOrdinal10131
#endif
#ifndef D2WinFontDrawBoxedTextRaw
#define D2WinFontDrawBoxedTextRaw D2WinOrdinal10132
#endif
#ifndef D2WinFontDrawCelFileRaw
#define D2WinFontDrawCelFileRaw D2WinOrdinal10134
#endif
#ifndef D2WinArchiveOpenPlayDiscRaw
#define D2WinArchiveOpenPlayDiscRaw D2WinOrdinal10171
#endif
#ifndef D2WinPaletteGetHueRampRaw
#define D2WinPaletteGetHueRampRaw D2WinOrdinal10175
#endif
#ifndef D2WinPaletteSetActRaw
#define D2WinPaletteSetActRaw D2WinOrdinal10177
#endif
#ifndef D2WinPaletteCopyPL2TablesRaw
#define D2WinPaletteCopyPL2TablesRaw D2WinOrdinal10178
#endif
#ifndef D2WinPaletteUpdateRaw
#define D2WinPaletteUpdateRaw D2WinOrdinal10179
#endif
#ifndef D2WinTimerDestroyRaw
#define D2WinTimerDestroyRaw D2WinOrdinal10174Old106
#endif
#ifndef D2WinScrollbarGetMaxValueRaw
#define D2WinScrollbarGetMaxValueRaw D2WinOrdinal10181Old106
#endif
#ifndef D2WinCutsceneCloseWindowRaw
#define D2WinCutsceneCloseWindowRaw (D2WinCutsceneCloseWindow)
#endif
#ifndef D2WinCutsceneCreateWindowRaw
#define D2WinCutsceneCreateWindowRaw (D2WinCutsceneCreateWindow)
#endif
#ifndef D2WinNukeCachesRaw
#define D2WinNukeCachesRaw (D2WinNukeCaches)
#endif
#define D2WinFontBreakText(pwszText, pnLines, nWidth) \
	((D2WINFONTLINE *)D2WinOrdinal10199((DWORD)(pwszText), (DWORD)(pnLines), (DWORD)(nWidth)))
#define D2WinFontFreeLines(ptLines) \
	D2WinOrdinal10200((DWORD)(ptLines))

#endif
