#ifndef D2RE_STORM_H
#define D2RE_STORM_H

#include <windows.h>
#include <stdarg.h>

extern "C"
{
int __cdecl strncmp(const char *psz1, const char *psz2, unsigned int nCount);
int __cdecl _strnicmp(const char *psz1, const char *psz2, unsigned int nCount);
int __cdecl _stricmp(const char *psz1, const char *psz2);
int __cdecl vsprintf(char *pszDest, const char *pszFormat, va_list pArgs);
char *__cdecl strpbrk(const char *pszString, const char *pszCharSet);
int __cdecl _vsnprintf(char *pszDest, unsigned int nCount, const char *pszFormat, va_list pArgs);
char *__cdecl _strupr(char *pszString);
char *__cdecl _strlwr(char *pszString);
int __cdecl _purecall(void);
void *__cdecl memmove(void *pDest, const void *pSource, unsigned int nCount);
char *__cdecl strstr(const char *pszString, const char *pszFind);
long __cdecl strtol(const char *pszString, char **ppszEnd, int nBase);
unsigned long __cdecl strtoul(const char *pszString, char **ppszEnd, int nBase);
char *__cdecl setlocale(int nCategory, const char *pszLocale);
void __cdecl qsort(void *pBase, unsigned int nCount, unsigned int nWidth, int (__cdecl *pfnCompare)(const void *p1, const void *p2));
double __cdecl pow(double dX, double dY);
void __cdecl _CIpow(void);
void __cdecl _ftol(void);
}

#define VALIDATEBEGIN		do { int __nValid = -1; int *__pnValid = &__nValid   /* 1.10: a do .. while (0) wrapper; STAND-IN: validate flag via its address */
#define VALIDATE(x)		(*__pnValid &= (x) ? -1 : 0)
#define VALIDATEENDVAL(r)	if (!__nValid) { SErrSetLastError(ERROR_INVALID_PARAMETER); return (r); } } while (0)
#define VALIDATEEND		VALIDATEENDVAL(0)
#define VALIDATEENDVOID		if (!__nValid) { SErrSetLastError(ERROR_INVALID_PARAMETER); return; } } while (0)

#define STORMLINE_TYPE		(-2)

typedef BOOL (__stdcall *PFNERRHANDLER)(DWORD dwErrCode, const char *pszError, const char *pszName, int nLine, const char *pszText);

void __cdecl SErrFatalFmt(const char *pszFormat, ...);
BOOL __stdcall SErrDisplayError(DWORD dwErrCode, const char *pszName, int nLine, const char *pszText, BOOL fAllowContinue, DWORD dwExitCode);
BOOL __fastcall SErrDecodeTypeName(const char *pszName, char *pszOut, DWORD dwOutSize);
BOOL __cdecl SErrDisplayErrorFmt(DWORD dwErrCode, const char *pszName, int nLine, BOOL fAllowContinue, DWORD dwExitCode, const char *pszFormat, ...);
BOOL __stdcall SErrGetErrorStr(DWORD dwErrCode, char *pszBuffer, DWORD dwBufferChars);
DWORD __stdcall SErrGetLastError(void);
BOOL __stdcall SErrIsDisplayingError(void);
void __stdcall SErrSetAssertLocation(const char *pszFile, int nLine);
void __stdcall SErrRegisterHandler(PFNERRHANDLER pfnHandler);
BOOL __stdcall SErrAddMessageSource(WORD wFacility, HMODULE hModule, DWORD dwUnused);
void __stdcall SErrReportUnreleasedHandle(const char *pszName);
void __stdcall SErrReportUnreleased(const char *pszName, const char *pszExtra);
void __stdcall SErrReportUnreleased(const char *pszName, const char *pszExtra);
void __stdcall SErrSetLastError(DWORD dwError);
void __stdcall SErrSetFatalGuard(BOOL fGuard);
void __stdcall SErrUnregisterHandler(PFNERRHANDLER pfnHandler);

void __stdcall SLogClose(DWORD dwLog);
BOOL __stdcall SLogCreate(const char *pszFile, DWORD dwUnused, DWORD *pdwLog);
void __stdcall SLogDump(DWORD dwLog, const BYTE *pbBuffer, DWORD dwBytes);
void __stdcall SLogFlush(DWORD dwLog);
void __stdcall SLogFlushAll(void);
void __cdecl SLogPend(DWORD dwLog, const char *pszFormat, ...);
int __stdcall SLogSetIndent(DWORD dwLog, int nIndent);
int __stdcall SLogAddIndent(DWORD dwLog, int nDelta);
void __stdcall SLogSetTimeStamps(DWORD dwLog, BOOL fTime);
void __cdecl SLogWrite(DWORD dwLog, const char *pszFormat, ...);

struct MEMHEAPINFO
{
	DWORD	dwInfoSize;
	DWORD	dwHeapId;
	char	szFileName[260];
	int		nLine;
	DWORD	field_110;
	DWORD	dwBytesCommitted;
	DWORD	dwBytesReserved;
	DWORD	field_11C;
	DWORD	dwBlocksInUse;
	DWORD	dwBytesRequested;
};

struct MEMBLOCKINFO
{
	DWORD	dwInfoSize;
	void	*pMemory;
	BOOL	fInUse;
	BOOL	fValid;
	DWORD	dwSize;
	DWORD	dwOverhead;
	DWORD	field_18;
};

typedef void (__stdcall *PFNMEMDUMP)(void *pParam, const char *pszLine);

void *__stdcall SMemAlloc(DWORD dwBytes, const char *pszFile, int nLine, DWORD dwFlags);
BOOL __stdcall SMemDumpState(PFNMEMDUMP pfnCallback, void *pParam);
BOOL __stdcall SMemFindNextBlock(DWORD dwHeap, void *pPrev, void **ppNext, MEMBLOCKINFO *ptInfo);
BOOL __stdcall SMemFindNextHeap(DWORD dwPrev, DWORD *pdwNext, MEMHEAPINFO *ptInfo);
BOOL __stdcall SMemFree(void *pMemory, const char *pszFile, int nLine, DWORD dwFlags);
DWORD __stdcall SMemGetHeapByCaller(const char *pszFile, int nLine);
DWORD __stdcall SMemGetHeapByPtr(void *pMemory);
DWORD __stdcall SMemGetSize(void *pMemory, const char *pszFile, int nLine);
void *__stdcall SMemHeapAlloc(DWORD dwHeap, DWORD dwFlags, DWORD dwBytes);
DWORD __stdcall SMemHeapCreate(DWORD dwOptions, DWORD dwInitialSize, DWORD dwMaximumSize);
BOOL __stdcall SMemHeapDestroy(DWORD dwHeap);
BOOL __stdcall SMemHeapFree(DWORD dwHeap, DWORD dwFlags, void *pMemory);
void *__stdcall SMemHeapReAlloc(DWORD dwHeap, DWORD dwFlags, void *pMemory, DWORD dwBytes);
DWORD __stdcall SMemHeapSize(DWORD dwHeap, DWORD dwFlags, void *pMemory);
void *__stdcall SMemReAlloc(void *pMemory, DWORD dwBytes, const char *pszFile, int nLine, DWORD dwFlags);
void __stdcall SMemSetDebugFlags(DWORD dwFlags, BYTE bMask);
int __stdcall SMemCmp(const void *p1, const void *p2, DWORD dwBytes);

void __stdcall SMemCopy(void *pDest, const void *pSource, DWORD dwBytes);
void __stdcall SMemFill(void *pDest, DWORD dwBytes, BYTE bValue);
void *__stdcall SMemMove(void *pDest, const void *pSource, DWORD dwBytes);
void __stdcall SMemZero(void *pDest, DWORD dwBytes);

typedef DWORD (__cdecl *PFNCODECREAD)(BYTE *pBuffer, DWORD *pdwSize, void *pParam);
typedef void (__cdecl *PFNCODECWRITE)(BYTE *pBuffer, DWORD *pdwSize, void *pParam);

struct CODECCMP
{
	DWORD	dwDistance;
	DWORD	dwOutBytes;
	DWORD	dwOutBits;
	DWORD	dwDistLowBits;
	DWORD	dwDistMask;
	DWORD	dwType;
	DWORD	dwWindowSize;
	BYTE	abDistCodeBits[64];
	BYTE	abDistCodes[64];
	BYTE	abChBits[774];
	WORD	awChCodes[774];
	WORD	field_9AE;
	void	*pParam;
	PFNCODECREAD pfnRead;
	PFNCODECWRITE pfnWrite;
	WORD	awPrefixTable[516];
	DWORD	field_DC4;
	WORD	awHashStarts[2304];
	WORD	field_1FC8;
	BYTE	abOutBuffer[2050];
	BYTE	abWindow[8708];
	WORD	awSortedOffsets[8708];
};

struct CODECDCMP
{
	DWORD	field_00;
	DWORD	dwType;
	DWORD	dwOutPos;
	DWORD	dwDistLowBits;
	DWORD	dwDistMask;
	DWORD	dwBitBuff;
	DWORD	dwBitCount;
	DWORD	dwInPos;
	DWORD	dwInBytes;
	void	*pParam;
	PFNCODECREAD pfnRead;
	PFNCODECWRITE pfnWrite;
	BYTE	abOutWindow[8708];
	BYTE	abInBuffer[2048];
	BYTE	abDistDecode[256];
	BYTE	abLenDecode[256];
	BYTE	abChDecode[256];
	BYTE	abChDecode4[256];
	BYTE	abChDecode6[128];
	BYTE	abChDecode8[256];
	BYTE	abChBits[256];
	BYTE	abDistCodeBits[64];
	BYTE	abLenBits[16];
	BYTE	abExLenBits[16];
	WORD	awLenBase[16];
};

extern "C" {
DWORD __cdecl implode(PFNCODECREAD pfnRead, PFNCODECWRITE pfnWrite, CODECCMP *ptWork, void *pParam, DWORD *pdwType, DWORD *pdwWindow);
DWORD __cdecl explode(PFNCODECREAD pfnRead, PFNCODECWRITE pfnWrite, CODECDCMP *ptWork, void *pParam);
}
#define CodecCompress	implode
#define CodecDecompress	explode

struct STORMLINK
{
	STORMLINK	*ptPrevLink;
	INT_PTR		nNext;
	void StormLinkUnlink();
	STORMLINK *StormLinkNextLink(int nLinkOffset);
	struct RGN *SRgnLinkNext();
};

struct STORMLIST
{
	int			nLinkOffset;
	STORMLINK	tTerminator;
	void SRgnListDestroy();
	void SRgnListLinkNode(void *pElement, int nWhere, void *pRelative);
	void SRgnListDeleteAll();
	void SRgnListUnlinkAll();
	STORMLIST *SRgnListDelete(DWORD dwFlags);
	STORMLIST *SRgnListConstruct();
	void SRgnListSetLinkOffset(int nLinkOffset);
	STORMLIST *SRgnChunkListConstruct();
	STORMLINK *SRgnListLink(void *pElement);
};

BOOL __stdcall SCompDecompress(BYTE *pbDest, DWORD *pdwDestSize, BYTE *pbSource, DWORD dwSize);

struct HUFFLINK
{
	HUFFLINK	*ptPrevLink;
	INT_PTR		nNext;
};

struct HUFFLIST
{
	DWORD		dwLinkOffset;
	HUFFLINK	tTerminator;
};

typedef void (__stdcall *PFNEVTHANDLER)(void *pData);

BOOL __stdcall SEvtDispatch(DWORD dwType, DWORD dwSubtype, DWORD dwId, void *pData);
BOOL __stdcall SEvtRegisterHandler(DWORD dwType, DWORD dwSubtype, DWORD dwId, DWORD dwFlags, PFNEVTHANDLER pfnHandler);
BOOL __stdcall SEvtUnregisterHandler(DWORD dwType, DWORD dwSubtype, DWORD dwId, PFNEVTHANDLER pfnHandler);
BOOL __stdcall SEvtUnregisterType(DWORD dwType, DWORD dwSubtype);
BOOL __stdcall SEvtPopState(DWORD dwType, DWORD dwSubtype);
BOOL __stdcall SEvtPushState(DWORD dwType, DWORD dwSubtype);
BOOL __stdcall SEvtBreakHandlerChain(void *pData);
BOOL __fastcall SEvtDestroy(void);

struct MSGPARAMS
{
	HWND		window;
	UINT		dwMessage;
	WPARAM		dwWParam;
	LPARAM		dwLParam;
	DWORD		field_10;
	DWORD		field_14;
	BOOL		fHandled;
	LRESULT		dwResult;
};
typedef BOOL (__stdcall *PFNMSGIDLE)(DWORD dwCount);

BOOL __stdcall SMsgDispatchMessage(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL *pfHandled, LRESULT *plResult);
HWND __stdcall SDrawGetWindow(void);
BOOL __fastcall SMsgDestroyWindows(void);
WNDPROC __stdcall SMsgGetDefWindowProc(DWORD dwReserved);
BOOL __stdcall SMsgRegisterKeyUp(HWND hWnd, DWORD dwId, PFNEVTHANDLER pfnHandler);
BOOL __stdcall SMsgRegisterMessage(HWND hWnd, DWORD dwId, PFNEVTHANDLER pfnHandler);
BOOL __stdcall SMsgPushRegisterState(HWND hWnd);
BOOL __stdcall SDrawSetWindow(HWND hWnd);

BOOL __stdcall SRegLoadData(const char *pszKey, const char *pszValue, DWORD dwFlags, void *pData, DWORD dwBufferSize, DWORD *pdwDataSize);
BOOL __stdcall SRegLoadString(const char *pszKey, const char *pszValue, DWORD dwFlags, char *pszBuffer, DWORD dwBufferChars);
BOOL __stdcall SRegLoadValue(const char *pszKey, const char *pszValue, DWORD dwFlags, DWORD *pdwValue);
BOOL __stdcall SRegSaveData(const char *pszKey, const char *pszValue, DWORD dwFlags, const void *pData, DWORD dwDataSize);
BOOL __stdcall SRegSaveString(const char *pszKey, const char *pszValue, DWORD dwFlags, const char *pszString);
BOOL __stdcall SRegSaveValue(const char *pszKey, const char *pszValue, DWORD dwFlags, DWORD dwValue);
BOOL __stdcall SRegGetBaseKey(DWORD dwFlags, char *pszBuffer, DWORD dwBufferChars);
BOOL __stdcall SRegDeleteValue(const char *pszKey, const char *pszValue, DWORD dwFlags);

struct RGNCHUNK
{
	DWORD SRgnChunkChunk(DWORD dwCount);
};

BOOL __cdecl SNetDestroy(void);

STORMLIST *__fastcall StormListInit(STORMLIST *ptList);

static __inline STORMLINK *StormListLink(STORMLIST *ptList, void *pElement)
{
	if (pElement)
		return (STORMLINK *)pElement;
	return &ptList->tTerminator;
}

static __inline int StormMax(int a, int b)
{
	return a > b ? a : b;
}

static __inline void StormLinkCtorInline(STORMLINK *ptLink)
{
	ptLink->ptPrevLink = NULL;
	ptLink->nNext = 0;
}

static __inline void StormListCtorInline(STORMLIST *ptList)
{
	ptList->tTerminator.ptPrevLink = NULL;
	ptList->tTerminator.nNext = 0;
	ptList->nLinkOffset = 0;
	ptList->tTerminator.ptPrevLink = &ptList->tTerminator;
	ptList->tTerminator.nNext = ~(INT_PTR)&ptList->tTerminator;
}

static __inline void StormListDtor(STORMLIST *ptList)
{
	void *pElement;
	STORMLINK *ptLink;
	STORMLINK *ptNext;
	int nLinkOffset;

	while ((pElement = ptList->tTerminator.nNext > 0 ? (void *)ptList->tTerminator.nNext : NULL) != NULL)
	{
		ptLink = StormListLink(ptList, pElement);
		if (ptLink->ptPrevLink)
		{
			nLinkOffset = -1;
			if (ptLink->nNext < 0)
				ptNext = (STORMLINK *)~ptLink->nNext;
			else
			{
				if (nLinkOffset < 0)
					nLinkOffset = (INT_PTR)ptLink - ptLink->ptPrevLink->nNext;
				ptNext = (STORMLINK *)(ptLink->nNext + nLinkOffset);
			}
			ptNext->ptPrevLink = ptLink->ptPrevLink;
			ptLink->ptPrevLink->nNext = ptLink->nNext;
			ptLink->ptPrevLink = NULL;
			ptLink->nNext = 0;
		}
	}
	ptLink = &ptList->tTerminator;
	if (ptLink->ptPrevLink)
	{
		nLinkOffset = -1;
		if (ptLink->nNext < 0)
			ptNext = (STORMLINK *)~ptLink->nNext;
		else
		{
			if (nLinkOffset < 0)
				nLinkOffset = (INT_PTR)ptLink - ptLink->ptPrevLink->nNext;
			ptNext = (STORMLINK *)(ptLink->nNext + nLinkOffset);
		}
		ptNext->ptPrevLink = ptLink->ptPrevLink;
		ptLink->ptPrevLink->nNext = ptLink->nNext;
		ptLink->ptPrevLink = NULL;
		ptLink->nNext = 0;
	}
}

BOOL __stdcall SFileCloseFile(HANDLE hFile);
DWORD __stdcall SFileGetFileSize(HANDLE hFile, DWORD *pdwFileSizeHigh);
BOOL __stdcall SFileOpenFile(const char *pszName, HANDLE *phFile);
BOOL __stdcall SFileReadFile(HANDLE hFile, void *pBuffer, DWORD dwBytes, DWORD *pdwRead, LPOVERLAPPED ptOverlapped);
DWORD __stdcall SFileSetFilePointer(HANDLE hFile, LONG lDistance, LONG *plDistanceHigh, DWORD dwMethod);

BOOL __stdcall SBmpDecodeImage(DWORD dwType, const BYTE *pbData, DWORD dwSize, PALETTEENTRY *pPalette, BYTE *pbDest, DWORD dwDestSize, DWORD *pdwWidth, DWORD *pdwHeight, DWORD *pdwBitDepth);
BOOL __stdcall SBmpLoadImage(const char *pszName, PALETTEENTRY *pPalette, BYTE *pbDest, DWORD dwDestSize, DWORD *pdwWidth, DWORD *pdwHeight, DWORD *pdwBitDepth);
BOOL __stdcall SBmpSaveImage(const char *pszName, const PALETTEENTRY *pPalette, const BYTE *pbBuffer, int nWidth, int nHeight, DWORD dwBitDepth);
BOOL __stdcall SBmpSaveImageStride(const char *pszName, const PALETTEENTRY *pPalette, const BYTE *pbBuffer, int nWidth, int nHeight, DWORD dwBitDepth, DWORD dwStride);

BOOL __cdecl SGdiDestroy(void);
BOOL __stdcall SGdiRectangle(BYTE *pbDest, int nLeft, int nTop, int nRight, int nBottom, DWORD dwColor);
BOOL __stdcall SGdiSetPitch(int nPitch);

BOOL __fastcall SDlgDestroy(void);
BOOL __stdcall SDrawCaptureScreen(const char *pszName);
HWND __stdcall SDrawGetFrameWindow(HWND *phWnd);
BOOL __stdcall SDrawGetScreenSize(int *pnWidth, int *pnHeight, int *pnBitDepth);
BOOL __stdcall SDrawLockSurface(int nSurface, RECT *prc, BYTE **ppbBits, int *pnPitch, DWORD dwFlags);
BOOL __stdcall SDrawUnlockSurface(int nSurface, BYTE *pbBits, DWORD dwRects, RECT *prcRects);
BOOL __stdcall SDrawClearSurface(int nSurface);
BOOL __cdecl SDrawDestroy(void);
BOOL __stdcall SDrawUpdatePalette(DWORD dwFirst, DWORD dwCount, PALETTEENTRY *ptEntries, BOOL fAll);
BOOL __cdecl SDrawWaitVerticalBlank(void);
INT_PTR __stdcall SDlgDefDialogProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);
INT_PTR __stdcall SDlgDialogBoxParam(HINSTANCE hInstance, const char *pszName, HWND hParent, DLGPROC pfnDialog, LPARAM lParam);
BOOL __stdcall SDlgEndDialog(HWND hDlg, INT_PTR nResult);
BOOL __stdcall SDlgSetControlBitmaps(HWND hDlg, int *pnIds, const DWORD *pdwStates, BYTE *pbBits, SIZE *ptSize, int nLayout, int nReserved);
BOOL __stdcall SDlgSetBitmap(HWND hWnd, HWND hParent, const char *pszClass, DWORD dwStyle, DWORD dwMask, BYTE *pbBits, RECT *prc, int nWidth, int nHeight, int nReserved);

BOOL __cdecl SVidDestroy(void);
BOOL __cdecl StormDestroy(void);
HINSTANCE __fastcall StormGetInstance(void);
BOOL __stdcall SFileOpenFileEx(HANDLE hArchive, const char *pszName, DWORD dwFlags, HANDLE *phFile);
BOOL __stdcall SFileDestroy(void);
BOOL __stdcall SFileAuthenticateArchive(HANDLE hArchive, DWORD *pdwResult);
BOOL __stdcall SFileCloseArchive(HANDLE hArchive);
BOOL __stdcall SFileOpenArchive(const char *pszName, int nPriority, DWORD dwFlags, HANDLE *phArchive);
void __fastcall SStrDestroy(void);
BOOL __fastcall STransDestroy(void);
void __fastcall SRgnTableDestroy(void);
void __stdcall SRgnClear(HANDLE hRgn);
void __stdcall SRgnCombineRect(HANDLE hRgn, const RECT *prc, DWORD dwParam, int nMode);
void __stdcall SRgnCreate(HANDLE *phRgn, DWORD dwReserved);
void __stdcall SRgnDelete(HANDLE hRgn);
void __stdcall SRgnDuplicate(HANDLE hRgn, HANDLE *phNew, DWORD dwReserved);
void __stdcall SRgnGetRects(HANDLE hRgn, DWORD *pdwCount, RECT *prcRects);

BOOL __stdcall SCmdGetBool(DWORD dwId);
DWORD __stdcall SCmdGetNum(DWORD dwId);
BOOL __stdcall SCmdGetString(DWORD dwId, char *pszBuffer, DWORD dwBufferChars);
BOOL __stdcall SCmdIsArgumentSet(DWORD dwId);
BOOL __fastcall SCmdDestroy(void);

void __stdcall SStrTokenize(const char **ppszString, char *pszBuffer, DWORD dwBufferChars, const char *pszWhitespace, BOOL *pfQuoted);
extern DWORD sgdwStormMemoryLeaks;
extern DWORD sgdwStormOption1;
extern DWORD sgdwStormOption2;
extern DWORD sgdwStormOption4;
extern DWORD sgdwStormOptionLog;

char *__stdcall SStrChr(const char *pszString, char chFind);
char *__stdcall SStrChrR(const char *pszString, char chFind);
DWORD __stdcall SStrCopy(char *pszDest, const char *pszSource, DWORD dwMaxLength);
DWORD __stdcall SStrLen(const char *pszString);
DWORD __stdcall SStrHash(const char *pszString, DWORD dwFlags, DWORD dwSeed);
DWORD __stdcall SStrAppend(char *pszDest, const char *pszSource, DWORD dwMaxLength);
int __cdecl SStrPrintf(char *pszDest, DWORD dwMaxLength, const char *pszFormat, ...);
void __stdcall SStrUpper(char *pszString);
void __stdcall SStrLower(char *pszString);
DWORD __stdcall SStrHashPath(const char *pszString);
char *__stdcall SStrChrAnyDirection(const char *pszString, char chFind, BOOL fReverse);
int __stdcall SStrCmp(const char *pszString1, const char *pszString2, DWORD dwMaxLength);
int __stdcall SStrCmpI(const char *pszString1, const char *pszString2, DWORD dwMaxLength);
char *__stdcall SStrDup(const char *pszString);
long double __stdcall SStrToDouble(const char *pszString);
float __stdcall SStrToFloat(const char *pszString);
DWORD __stdcall SStrToInt(const char *pszString);
__int64 __stdcall SStrToInt64(const char *pszString);
DWORD __stdcall SStrToUnsigned(const char *pszString);
unsigned __int64 __stdcall SStrHash64(const char *pszString, DWORD dwFlags, unsigned __int64 qwSeed);

int __stdcall SUniUtf16ToUtf8Length(const WCHAR *pwszSource, DWORD dwMaxLength, DWORD *pdwRead);
int __stdcall SUniUtf16ToUtf8(char *pszDest, DWORD dwDestLength, const WCHAR *pwszSource, DWORD dwMaxLength, DWORD *pdwWritten, DWORD *pdwRead);
int __stdcall SUniUtf8ToUtf16Length(const char *pszSource, DWORD dwMaxLength, DWORD *pdwRead);
int __stdcall SUniUtf8ToUtf16(WCHAR *pwszDest, DWORD dwDestLength, const BYTE *pbSource, DWORD dwMaxLength, DWORD *pdwWritten, DWORD *pdwRead);
DWORD __stdcall SUniGetUtf8Char(const BYTE *pbString, int *pnBytes);
char *__stdcall SUniPutUtf8Char(DWORD dwChar, char *pszDest);
int __stdcall SUniUtf8CharStart(const char *pszString, int nPos);
int __stdcall SUniUtf8CharNext(const char *pszString, int nPos);
int __stdcall SUniToWindows1252(char *pszDest, const WCHAR *pwszSource, DWORD dwMaxLength);
int __stdcall SUniToMacRoman(char *pszDest, const WCHAR *pwszSource, DWORD dwMaxLength);
int __stdcall SUniToOem437(char *pszDest, const WCHAR *pwszSource, DWORD dwMaxLength);
int __stdcall SUniFromWindows1252(WCHAR *pwszDest, const char *pszSource, DWORD dwMaxLength);
int __stdcall SUniFromMacRoman(WCHAR *pwszDest, const char *pszSource, DWORD dwMaxLength);
int __stdcall SUniFromOem437(WCHAR *pwszDest, const char *pszSource, DWORD dwMaxLength);

#define SCODE_PREFIX		262144
#define SCODE_ALTERNATE		67108864
struct SCODEPARAM
{
	DWORD		field_00;
	DWORD		field_04;
	int			nColumns;
	int			nRows;
	int			nDestStep;
	int			nSourceStep;
	BYTE		*pbDest;
	BYTE		*pbSource;
	BYTE		*pbTable;
	DWORD		dwRegA;
	DWORD		dwRegB;
	DWORD		dwRegC;
	int			nAltDestStep;
	int			nAltSourceStep;
	DWORD		unobserved_38[2];
};

BOOL __stdcall SCodeCompile(const char *pszPrologue, const char *pszCode, const char **ppszError, DWORD dwMaxIterations, DWORD dwFlags, HANDLE *phCode);
BOOL __stdcall SCodeDelete(HANDLE hCode);
BOOL __stdcall SCodeExecute(HANDLE hCode, SCODEPARAM *ptParam);
BOOL __stdcall SCodeGetJumps(HANDLE hCode, BYTE ***pppbEntries, DWORD **ppdwPrologueJump, DWORD **ppdwBodyJump, DWORD **ppdwTailJump);
BOOL __fastcall SCodeDestroy(void);

BOOL __stdcall SBltROP3Block(BYTE *pbDest, BYTE *pbSource, int nWidth, int nHeight, int nDestPitch, int nSourcePitch, DWORD dwPattern, DWORD dwRop);
BOOL __stdcall SBltROP3Clipped(BYTE *pbDest, RECT *prcDest, SIZE *ptDestSize, int nDestPitch, BYTE *pbSource, RECT *prcSource, SIZE *ptSourceSize, int nSourcePitch, DWORD dwPattern, DWORD dwRop);
BOOL __stdcall SBltROP3Tiled(BYTE *pbDest, RECT *prcDest, int nDestPitch, BYTE *pbSource, RECT *prcSource, int nSourcePitch, int nX, int nY, DWORD dwPattern, DWORD dwRop);
void __fastcall SBltInit(void);
BOOL __fastcall SBltDestroy(void);

typedef void (__cdecl *PFNSTORMINIT)(void);

extern "C" int __cdecl atexit(PFNSTORMINIT pfnExit);
void __fastcall SBltCritInit(void);
void __fastcall SCmdArgsInit(void);
void __fastcall SCmdOptionsInit(void);
void __fastcall SCodeCritInit(void);
void __fastcall SCodeListInit(void);
void __fastcall SDlgBitmapsInit(void);
void __fastcall SDlgTimersInit(void);
void __fastcall SEvtBreaksInit(void);
void __fastcall SEvtCritInit(void);
void __fastcall SFileArchivesInit(void);
void __fastcall SFileRequestsInit(void);
void __fastcall SFileCritInit(void);
void __fastcall SFileFilesInit(void);
void __fastcall SFileEventsInit(void);
void __fastcall SFileStreamsInit(void);
void __fastcall SGdiObjectsInit(void);
void __fastcall SNetCritInit(void);
void __fastcall SNetProvidersInit(void);
void __fastcall SNetConnsInit(void);
void __fastcall SNetLocalInit(void);
void __fastcall SNetPlayerNamesInit(void);
void __fastcall SNetUserEventsInit(void);
void __fastcall STransListInit(void);
void __fastcall SVidListInit(void);
void __fastcall SFileInitCryptTable(void);
void __fastcall SStrInitPowers(void);
void __fastcall SStrInit(void);
extern "C" BOOL __stdcall StormDllEntry(HINSTANCE hInstance, DWORD dwReason, LPVOID lpReserved);

BOOL __fastcall SMemDestroy(void);
void __fastcall SMemInitialize(void);
BOOL __fastcall SErrDestroy(void);
void __fastcall SLogDestroy(void);
void __fastcall SLogInitialize(void);
BOOL __stdcall StormDllMain(HINSTANCE hInstance, DWORD dwReason, LPVOID lpReserved);

#endif
