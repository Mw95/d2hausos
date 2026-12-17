#define D2_THIS_FILE "C:\\Projects\\D2106\\Source\\D2Glide\\Src\\glSmack.cpp"
#include "glCore.h"
#include "StormImports.h"
#include "D2GlideImports.h"
#include "D2Macros.h"

extern "C"
{
	DWORD __stdcall StormOrdinal281(DWORD, DWORD, DWORD, DWORD, DWORD, DWORD, DWORD);
	DWORD __stdcall StormOrdinal321(DWORD, DWORD, DWORD, DWORD, DWORD, DWORD, DWORD, DWORD, DWORD);
}

#define StormSFileLoadFileFrom(hArchive, pszName, ppBuffer, pdwSize, dwExtra, dwFlags, ptOverlapped) \
	((BOOL)StormOrdinal281((DWORD)(hArchive), (DWORD)(pszName), (DWORD)(ppBuffer), (DWORD)(pdwSize), (DWORD)(dwExtra), (DWORD)(dwFlags), (DWORD)(ptOverlapped)))
#define StormSBmpDecodeImage(dwType, pbData, dwSize, pPalette, pbDest, dwDestSize, pdwWidth, pdwHeight, pdwBitDepth) \
	((BOOL)StormOrdinal321((DWORD)(dwType), (DWORD)(pbData), (DWORD)(dwSize), (DWORD)(pPalette), (DWORD)(pbDest), (DWORD)(dwDestSize), (DWORD)(pdwWidth), (DWORD)(pdwHeight), (DWORD)(pdwBitDepth)))

#define GL_PICTURE_WIDTH 468
#define GL_PICTURE_HEIGHT 60

struct SMACK
{
	DWORD unobserved_000;
	int dwWidth;
	int dwHeight;
	DWORD dwNumFrames;
	BYTE unobserved_010[104 - 16];
	DWORD dwNewPalette;
	BYTE abPalette[768];
	BYTE unobserved_36c[884 - 876];
	DWORD dwFrameNum;
};

struct GLSMACKVIDEO
{
	SMACK *ptSmack;
	BYTE bType;
	int nX;
	int nY;
};
static GLTEXINFO sgtSmackTexInfoA = {8, 8, 2, 10, NULL};
static GLTEXINFO sgtSmackTexInfoB = {8, 8, 2, 10, NULL};

static BYTE *sgpbSmackHalfA = 0;
static BYTE *sgpbSmackHalfB = 0;
static GLVERTEX sgatSmackVertex[4] = {0};
static BYTE *sgbSmack8BitBuffer = 0;
static DWORD sgdwSmackAddressA = 0;
static DWORD sgdwSmackAddressB = 0;
static DWORD sgdwSmackTmu = 0;

void __fastcall GlideSmackStartup(void)
{
	sgatSmackVertex[0].dwColor = 0xFFFFFFFF;
	sgatSmackVertex[1].dwColor = 0xFFFFFFFF;
	sgatSmackVertex[2].dwColor = 0xFFFFFFFF;
	sgatSmackVertex[3].dwColor = 0xFFFFFFFF;
#line 71
	sgpbSmackHalfA = (BYTE *)D2ALLOC2(32768);
	sgpbSmackHalfB = (BYTE *)D2ALLOC2(32768);
	sgbSmack8BitBuffer = (BYTE *)D2ALLOC2(32768);
}

void __fastcall GlideSmackShutdown(void)
{
	if (sgpbSmackHalfA)
	{
#line 86
		D2FREE2(sgpbSmackHalfA);
		sgpbSmackHalfA = NULL;
	}
	if (sgpbSmackHalfB)
	{
#line 91
		D2FREE2(sgpbSmackHalfB);
		sgpbSmackHalfB = NULL;
	}
	if (sgbSmack8BitBuffer)
	{
#line 96
		D2FREE2(sgbSmack8BitBuffer);
		sgbSmack8BitBuffer = NULL;
	}
}

DWORD __fastcall GlideSmackCreateBuffer(DWORD dwBase, DWORD dwAlign)
{
	DWORD dwMask;
	DWORD dwStep;

	dwStep = 32768;
	dwMask = dwAlign - 1;
	if (dwMask & 32768)
		dwStep = (dwMask | 32768) + 1;
	if (dwMask & dwBase)
		dwBase = (dwMask | dwBase) + 1;
	sgdwSmackAddressA = dwBase;
	sgdwSmackAddressB = dwStep + dwBase;
	sgtSmackTexInfoA.pbPixels = sgpbSmackHalfA;
	sgtSmackTexInfoB.pbPixels = sgpbSmackHalfB;
	return dwStep * 2;
}

void __fastcall GlideSmackFreeBuffer(void)
{
}

static void __fastcall GlideSmackConvert(const BYTE *pbPalette);
static void __fastcall GlideSmackDraw(GLSMACKVIDEO *ptVideo, int nVideoWidth, int nHeight);
void __fastcall GlideSmackClose(GLSMACKVIDEO *ptVideo);

void __fastcall GlideSmackOpen(const char *pszFileName, GLSMACKVIDEO *ptVideo, BYTE bType)
{
	void *pData;
	DWORD dwSize;
	DWORD dwWidth;
	DWORD dwHeight;
	DWORD dwBitDepth;
	BYTE abPalette[768];
	PALETTEENTRY atPalette[256];
	BOOL fDecoded;
	DWORD *pdwClear;
	int i;
	int y;

#line 142
	D2ASSERT(sgbSmack8BitBuffer);
	pdwClear = (DWORD *)sgbSmack8BitBuffer;
	for (i = 0; i < 8192; i++)
		pdwClear[i] = 0;
	pdwClear = (DWORD *)sgpbSmackHalfA;
	for (i = 0; i < 8192; i++)
		pdwClear[i] = 0;
	pdwClear = (DWORD *)sgpbSmackHalfB;
	for (i = 0; i < 8192; i++)
		pdwClear[i] = 0;
	if (!gfSuspended)
	{
		grTexDownloadMipMap(sgdwSmackTmu, sgdwSmackAddressA, 3, &sgtSmackTexInfoA);
		grTexDownloadMipMap(sgdwSmackTmu, sgdwSmackAddressB, 3, &sgtSmackTexInfoB);
	}
	ptVideo->bType = bType;
	switch (bType)
	{
	case 's':
		if (ptVideo->ptSmack)
			return;
		ptVideo->ptSmack = (SMACK *)SmackOpen((DWORD)pszFileName, 1040384, (DWORD)-1);
		if (ptVideo->ptSmack)
		{
			SmackToBuffer((DWORD)ptVideo->ptSmack, 0, 0, 512, 64, (DWORD)sgbSmack8BitBuffer, 0);
			return;
		}
		break;
	case 'p':
		pData = NULL;
		dwSize = 0;
		if (StormSFileLoadFileFrom(NULL, pszFileName, &pData, &dwSize, 0, 3, NULL) && pData)
		{
			fDecoded = StormSBmpDecodeImage(2, pData, dwSize, atPalette, sgbSmack8BitBuffer, GL_PICTURE_WIDTH * GL_PICTURE_HEIGHT, &dwWidth, &dwHeight, &dwBitDepth);
#line 219
			StormSMemFree(pData, D2_THIS_FILE, __LINE__, 0);
			if (fDecoded && dwWidth == GL_PICTURE_WIDTH && dwHeight == GL_PICTURE_HEIGHT && dwBitDepth == 8)
			{
				for (i = 0; i < 256; i++)
				{
					abPalette[i * 3] = atPalette[i].peRed;
					abPalette[i * 3 + 1] = atPalette[i].peGreen;
					abPalette[i * 3 + 2] = atPalette[i].peBlue;
				}
				for (y = GL_PICTURE_HEIGHT - 1; y > 0; y--)
					memmove(sgbSmack8BitBuffer + y * 512, sgbSmack8BitBuffer + y * dwWidth, dwWidth);
				if (gfSuspended)
					return;
				GlideSmackConvert(abPalette);
				grTexDownloadMipMap(sgdwSmackTmu, sgdwSmackAddressA, 3, &sgtSmackTexInfoA);
				grTexDownloadMipMap(sgdwSmackTmu, sgdwSmackAddressB, 3, &sgtSmackTexInfoB);
				return;
			}
		}
		break;
	default:
		return;
	}
	GlideSmackClose(ptVideo);
}

void __fastcall GlideSmackUpdate(GLSMACKVIDEO *ptVideo)
{
	SMACK *ptSmack;

	switch (ptVideo->bType)
	{
	case 's':
		ptSmack = ptVideo->ptSmack;
		if (!ptSmack)
			return;
		if (!SmackWait((DWORD)ptSmack))
		{
			if (!ghWnd)
				return;
			SmackDoFrame((DWORD)ptSmack);
			if (ptSmack->dwFrameNum == ptSmack->dwNumFrames)
				GlideSmackClose(ptVideo);
			else
				SmackNextFrame((DWORD)ptSmack);
			if (gfSuspended)
				return;
			GlideSmackConvert(ptSmack->abPalette);
			grTexDownloadMipMap(sgdwSmackTmu, sgdwSmackAddressA, 3, &sgtSmackTexInfoA);
			grTexDownloadMipMap(sgdwSmackTmu, sgdwSmackAddressB, 3, &sgtSmackTexInfoB);
		}
		if (gfSuspended)
			return;
		GlideSmackDraw(ptVideo, ptSmack->dwWidth, ptSmack->dwHeight);
	case 'p':
		if (gfSuspended)
			return;
		GlideSmackDraw(ptVideo, GL_PICTURE_WIDTH, GL_PICTURE_HEIGHT);
		break;
	}
}

void __fastcall GlideSmackClose(GLSMACKVIDEO *ptVideo)
{
	if (ptVideo->bType == 's' && ptVideo->ptSmack)
	{
		SmackClose((DWORD)ptVideo->ptSmack);
		ptVideo->ptSmack = NULL;
	}
	ptVideo->bType = 0;
}

static void __fastcall GlideSmackConvert(const BYTE *pbPalette)
{
	const BYTE *pbFrom;
	WORD *pwToA;
	WORD *pwToB;
	BYTE bColor;
	int nRows;
	int x;

	pbFrom = sgbSmack8BitBuffer;
	pwToA = (WORD *)sgpbSmackHalfA;
	pwToB = (WORD *)sgpbSmackHalfB;
	for (nRows = 64; nRows; nRows--)
	{
		for (x = 0; x < 256; x++)
		{
			bColor = pbFrom[x];
			pwToA[x] = (WORD)((((WORD)(pbPalette[bColor * 3] & 248) << 5 | (WORD)(pbPalette[bColor * 3 + 1] & 252)) << 3) | (WORD)(pbPalette[bColor * 3 + 2] >> 3));
			bColor = pbFrom[x + 256];
			pwToB[x] = (WORD)((((WORD)(pbPalette[bColor * 3] & 248) << 5 | (WORD)(pbPalette[bColor * 3 + 1] & 252)) << 3) | (WORD)(pbPalette[bColor * 3 + 2] >> 3));
		}
		pbFrom += 512;
		pwToA += 256;
		pwToB += 256;
	}
}

static void __fastcall GlideSmackDraw(GLSMACKVIDEO *ptVideo, int nVideoWidth, int nHeight)
{
	int nTop;
	int nWidth;
	int nX;
	int nRight;
	int nY;

	GlideSetColorCombine(1);
	GlideSetAlphaMode(1);
	GlideSetFilterMode(2);
	GlideSetTexCombine(sgdwSmackTmu);
	grChromakeyMode(0);
	nTop = ptVideo->nY - nHeight;
	nY = ptVideo->nY;
	grTexSource(sgdwSmackTmu, sgdwSmackAddressA, 3, &sgtSmackTexInfoA);
	nX = ptVideo->nX;
	nRight = nX + 256;
	nWidth = 256;
	if (nVideoWidth <= 256)
		nWidth = nVideoWidth;
	sgatSmackVertex[0].flX = (float)nX;
	sgatSmackVertex[0].flY = (float)nTop;
	sgatSmackVertex[0].field_0c = 1.0f;
	sgatSmackVertex[0].flS = 0.0f;
	sgatSmackVertex[0].flT = 0.0f;
	sgatSmackVertex[1].flX = (float)nX;
	sgatSmackVertex[1].flY = (float)nY;
	sgatSmackVertex[1].field_0c = 1.0f;
	sgatSmackVertex[1].flS = 0.0f;
	sgatSmackVertex[1].flT = (float)nHeight;
	sgatSmackVertex[2].flX = (float)nRight;
	sgatSmackVertex[2].flY = (float)nY;
	sgatSmackVertex[2].field_0c = 1.0f;
	sgatSmackVertex[2].flS = (float)nWidth;
	sgatSmackVertex[2].flT = (float)nHeight;
	sgatSmackVertex[3].flX = (float)nRight;
	sgatSmackVertex[3].flY = (float)nTop;
	sgatSmackVertex[3].field_0c = 1.0f;
	sgatSmackVertex[3].flS = (float)nWidth;
	sgatSmackVertex[3].flT = 0.0f;
	grDrawVertexArrayContiguous(5, 4, sgatSmackVertex, sizeof(GLVERTEX));
	grTexSource(sgdwSmackTmu, sgdwSmackAddressB, 3, &sgtSmackTexInfoB);
	nX += 256;
	nRight = nVideoWidth + nX - 256;
	nWidth = nVideoWidth - 256;
	sgatSmackVertex[0].flX = (float)nX;
	sgatSmackVertex[0].flY = (float)nTop;
	sgatSmackVertex[0].field_0c = 1.0f;
	sgatSmackVertex[0].flS = 0.0f;
	sgatSmackVertex[0].flT = 0.0f;
	sgatSmackVertex[1].flX = (float)nX;
	sgatSmackVertex[1].flY = (float)nY;
	sgatSmackVertex[1].field_0c = 1.0f;
	sgatSmackVertex[1].flS = 0.0f;
	sgatSmackVertex[1].flT = (float)nHeight;
	sgatSmackVertex[2].flX = (float)nRight;
	sgatSmackVertex[2].flY = (float)nY;
	sgatSmackVertex[2].field_0c = 1.0f;
	sgatSmackVertex[2].flS = (float)nWidth;
	sgatSmackVertex[2].flT = (float)nHeight;
	sgatSmackVertex[3].flX = (float)nRight;
	sgatSmackVertex[3].flY = (float)nTop;
	sgatSmackVertex[3].field_0c = 1.0f;
	sgatSmackVertex[3].flS = (float)nWidth;
	sgatSmackVertex[3].flT = 0.0f;
	grDrawVertexArrayContiguous(5, 4, sgatSmackVertex, sizeof(GLVERTEX));
	grChromakeyMode(1);
}
