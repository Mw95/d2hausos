/* The statement logic of FieldTblsAllocPair follows redivivus (https://github.com/jaenster/redivivus), MIT License, Copyright (c) 2026 the Redivivus contributors; licence text: LICENSE-redivivus. */
#define D2_THIS_FILE "C:\\projects\\D2\\head\\Diablo2\\Source\\D2Common\\DATATBLS\\FieldTbls.cpp"
#include "../D2Common.h"
#include "Macros.h"
#include "DataTbls.h"

#pragma pack(push, 1)
struct EXPFIELDFILE
{
 	BYTE		unobserved_0[2];
 	int			nHeight;
 	int			nWidth;
 	BYTE		abField[1];
};
#pragma pack(pop)
typedef struct EXPFIELDFILE EXPFIELDFILE;

typedef int FIELDSTEPOFFSETS[9];
static FIELDSTEPOFFSETS sgnFieldStepOffsets = { 0 };
static BYTE *sgpbField = NULL;
static int sgnFieldWidth = 0;
static int sgnFieldHeight = 0;
static int sgnFieldSize = 0;
static int sgnFieldCenterX = 0;
static int sgnFieldCenterY = 0;

static int sgcnFieldStepX[9] =
{
	0, 1, 1, 1, 0, -1, -1, -1, 0,
};
static int sgcnFieldStepY[9] =
{
	-1, -1, 0, 1, 1, 1, 0, -1, 0,
};

void __fastcall FieldTblsLoadFile(HD2ARCHIVE hArchive)
{
	char szPath[MAX_PATH];
	void *pBuffer;
	int nSize;

	wsprintfA(szPath, "%s\\expfield.d2", "DATA\\GLOBAL");
#line 40
	pBuffer = ArchiveAllocBufferAndRead(hArchive, szPath, (DWORD *)&nSize, D2_THIS_FILE, __LINE__);
	FieldTblsLoad(pBuffer, nSize);
}

BOOL __stdcall FieldTblsLoad(void *pBuffer, int nBufferSize)
{
	void *pFile;
	int nHeight;
	int nWidth;
	int nSize;
	BYTE *pbField;
	int i;

	pFile = pBuffer;
	pBuffer = (BYTE *)pBuffer + 2;
	nHeight = *(int *)pBuffer;
	pBuffer = (BYTE *)pBuffer + 4;
	nWidth = *(int *)pBuffer;
	pBuffer = (BYTE *)pBuffer + 4;
	nSize = nWidth * nHeight;
#line 62
	pbField = (BYTE *)D2ALLOCPOOL(NULL, nSize);
#line 64
	D2ASSERT(pbField);
	memcpy(pbField, pBuffer, nSize);
	sgpbField = pbField;
	sgnFieldHeight = nHeight;
	sgnFieldCenterX = nWidth >> 1;
	sgnFieldWidth = nWidth;
	sgnFieldSize = nSize;
	sgnFieldCenterY = nHeight >> 1;
	for (i = 0; i < 9; i++)
		sgnFieldStepOffsets[i] = sgcnFieldStepY[i] * nWidth + sgcnFieldStepX[i];
#line 80
	D2FREE2(pFile);
	return TRUE;
}

BOOL __fastcall FieldTblsFree(void)
{
	if (sgpbField)
	{
#line 91
		D2FREEPOOL(NULL, sgpbField);
	}
	sgpbField = NULL;
	sgnFieldHeight = 0;
	sgnFieldWidth = 0;
	sgnFieldSize = 0;
	sgnFieldCenterX = 0;
	sgnFieldCenterY = 0;
	return TRUE;
}

void __stdcall FieldTblsGetCenter(int *pnX, int *pnY)
{
	*pnX = sgnFieldCenterX;
	*pnY = sgnFieldCenterY;
}

int __fastcall FieldTblsGetWidth(void)
{
	return sgnFieldWidth;
}

int __fastcall FieldTblsGetHeight(void)
{
	return sgnFieldHeight;
}

PTCOLPOINT __fastcall FieldTblsAllocPair(void)
{
	PTCOLPOINT tField;

#line 135
	tField = (PTCOLPOINT)D2ALLOCPOOL(NULL, sizeof(COLPOINT));
#line 136
	D2ASSERT(tField);
	memset(tField, 0, sizeof(COLPOINT));
	return tField;
}

void __stdcall FieldTblsFreePair(PTCOLPOINT tField)
{
#line 147
	D2ASSERT(tField);
#line 148
	D2FREEPOOL(NULL, tField);
}

void __stdcall FieldTblsSetPair(PTCOLPOINT tField, int nX, int nY)
{
#line 161
	D2ASSERT(tField);
	tField->nX = nX;
	tField->nY = nY;
}

int __stdcall FieldTblsGetAt(PTCOLPOINT tField, int nX, int nY)
{
	int nOffset;

#line 176
	D2ASSERT(tField);
	nOffset = ((nY - tField->nY) << 8) - tField->nX + nX;
	return sgpbField[nOffset];
}

BOOL __stdcall FieldTblsStep(PTCOLPOINT tField, int *pnX, int *pnY)
{
	int nFieldOffset;
	int nDir;

#line 191
	D2ASSERT(tField);
	nFieldOffset = ((*pnY - tField->nY + sgnFieldCenterY) << 8) - tField->nX + *pnX + sgnFieldCenterX;
	nDir = sgpbField[nFieldOffset];
	*pnX = sgcnFieldStepX[nDir] + *pnX;
	*pnY = sgcnFieldStepY[nDir] + *pnY;
	nFieldOffset = ((*pnY - tField->nY + sgnFieldCenterY) << 8) - tField->nX + *pnX + sgnFieldCenterX;
	nDir = sgpbField[nFieldOffset];
	if (nDir == 8)
		return FALSE;
	else
		return TRUE;
}

BOOL __stdcall FieldTblsFindCandidate(PTCOLPOINT tField, PTGAMEROOM hRoom, int nX, int nY, DWORD dwPattern)
{
	if (hRoom == NULL)
		return FALSE;
	if (CollisnTestPoint(hRoom, nX, nY, dwPattern) != 0)
		return TRUE;
	while (FieldTblsStep(tField, &nX, &nY))
	{
		if (CollisnTestPoint(hRoom, nX, nY, dwPattern) != 0)
			return TRUE;
	}
	return FALSE;
}
