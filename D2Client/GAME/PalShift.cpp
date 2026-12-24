/* The statement logic of all functions that load, find and roll the shifts, PalShiftInit, PalShiftShutdown and PalShiftMakeGreenBlood follows redivivus (https://github.com/jaenster/redivivus), MIT License, Copyright (c) 2026 the Redivivus contributors; licence text: LICENSE-redivivus. */
#define D2_THIS_FILE "C:\\projects\\D2\\head\\Diablo2\\Source\\D2Client\\GAME\\PalShift.cpp"
#include "D2Client.h"
#include "DataTbls.h"
#include "TblInlines.h"
#include "D2Macros.h"

#define NUM_RANDTABLES 30

static PALSHIFTCLASS *sgptShiftClass = NULL;
static PALSHIFT *sgptShifts = NULL;
static BYTE sgaabRandTransform[NUM_RANDTABLES][256] = {0};
static BOOL sgfRandTransform = FALSE;
static BYTE *sgptBlood = NULL;

static inline int PalShiftGetClass(UNIT *ptUnit)
{
	return UnitGetClass(ptUnit);
}

template <class T> __inline int PalShiftCountClasses(void)
{
	return sgptDataTables->nMonsterStats;
}

static inline PTMONSTATS2TXT PalShiftGetMonStats2(int nClass)
{
	int nRow;

	if (nClass < 0 || nClass >= sgptDataTables->nMonsterStats)
		return NULL;
	nRow = sgptDataTables->ptMonsterStats[nClass].MonStatsEx;
	if (nRow < 0 || nRow >= sgptDataTables->nNumMonStats2)
		return NULL;
	return &sgptDataTables->ptMonStats2Txt[nRow];
}

static void PalShiftLoadBlood(void)
{
	HANDLE hFile;

	if (ArchiveOpenFile(NULL, "Data\\Global\\Monsters\\GreenBlood.dat", &hFile, TRUE))
	{
#line 82
		sgptBlood = (BYTE *)D2ALLOC2(256);
		memset(sgptBlood, 0, 256);
		ArchiveReadFile(NULL, hFile, sgptBlood, 256);
		ArchiveCloseFile(NULL, hFile);
	}
}

void __fastcall PalShiftInit(void)
{
	HANDLE hFile;
	int nSize;
	int nClasses;
	int i;

	nSize = sgptDataTables->nMonsterStats * sizeof(PALSHIFTCLASS);
#line 99
	sgptShiftClass = (PALSHIFTCLASS *)D2ALLOC2(nSize);
	memset(sgptShiftClass, 0, nSize);
	nClasses = sgptDataTables->nMonsterStats;
	for (i = 0; i < nClasses; i++)
		sgptShiftClass[i].nCode = i;
	sgptShifts = NULL;
	if (ArchiveOpenFile(NULL, "Data\\Global\\Monsters\\RandTransforms.dat", &hFile, TRUE))
	{
		ArchiveReadFile(NULL, hFile, sgaabRandTransform, sizeof(sgaabRandTransform));
		ArchiveCloseFile(NULL, hFile);
		sgfRandTransform = TRUE;
	}
	PalShiftLoadBlood();
}

void __fastcall PalShiftShutdown(void)
{
	PALSHIFT *ptNext;

	while (sgptShifts)
	{
		ptNext = sgptShifts->ptNext;
#line 132
		D2FREE2(sgptShifts);
		sgptShifts = ptNext;
	}
	if (sgptShiftClass)
	{
#line 138
		D2FREE2(sgptShiftClass);
		sgptShiftClass = NULL;
	}
	if (sgptBlood)
	{
#line 144
		D2FREE2(sgptBlood);
		sgptBlood = NULL;
	}
}

static PALSHIFT *PalShiftFind(int nClass)
{
	PALSHIFT *ptShift;

	for (ptShift = sgptShifts; ptShift; ptShift = ptShift->ptNext)
	{
		if (ptShift->nCode == nClass)
			return ptShift;
	}
	return NULL;
}

static void PalShiftMakeGreenBlood(int nClass, PALSHIFT *ptShift)
{
	PTMONSTATS2TXT ptStats2;
	BYTE *ptBlood;
	BYTE *pbShift;
	BYTE *pbAlt;
	BYTE bShift;
	int i, k;

	ptStats2 = PalShiftGetMonStats2(nClass);
	if (ptStats2 && ptStats2->localBlood == 2)
	{
		memcpy(ptShift->aabShiftAlt, ptShift->aabShift, sizeof(ptShift->aabShift));
		ptBlood = sgptBlood;
		for (k = 0; k < 8; k++)
		{
			pbShift = ptShift->aabShift[k];
			pbAlt = ptShift->aabShiftAlt[k];
			for (i = 0; i < 256; i++)
			{
				bShift = pbShift[i];
				if (ptBlood[bShift])
					pbAlt[i] = ptBlood[bShift];
			}
		}
	}
}

#pragma optimize("", off)
void __fastcall PalShiftLoadClass(int nClass)
{
	int eClass;
	MONSTATS *ptStats;

	ptStats = DataTblsGetMonStats(nClass);
	if (!ptStats)
		return;
	if (PalShiftFind(nClass))
		return;
	{
		char szPath[256];
		char szCode[4];
		PALSHIFT *ptShift;
		HANDLE hFile;

		szCode[0] = ((char *)&ptStats->Code)[0] != ' ' ? ((char *)&ptStats->Code)[0] : 0;
		szCode[1] = ((char *)&ptStats->Code)[1] != ' ' ? ((char *)&ptStats->Code)[1] : 0;
		szCode[2] = ((char *)&ptStats->Code)[2] != ' ' ? ((char *)&ptStats->Code)[2] : 0;
		szCode[3] = 0;
		szCode[2] = 0;
		strcpy(szPath, "Data\\Global\\Monsters\\");
		strcat(szPath, szCode);
		strcat(szPath, "\\Cof\\palshift.dat");
		if (!ArchiveOpenFile(NULL, szPath, &hFile, TRUE))
			return;
#line 244
		ptShift = (PALSHIFT *)D2ALLOC2(sizeof(PALSHIFT));
		memset(ptShift, 0, sizeof(PALSHIFT));
		ArchiveReadFile(NULL, hFile, ptShift->aabShift, 2048);
		ArchiveCloseFile(NULL, hFile);
		PalShiftMakeGreenBlood(nClass, ptShift);
		ptShift->nCode = nClass;
		ptShift->ptNext = sgptShifts;
		sgptShifts = ptShift;
		for (eClass = 0; eClass < PalShiftCountClasses<int>(); eClass++)
		{
			if (ptShift->nCode == eClass)
				sgptShiftClass[eClass].ptShift = ptShift;
		}
	}
}
#pragma optimize("", on)

void __fastcall PalShiftReload(void)
{
	PALSHIFT *ptNext;
	int nSize;
	int nClasses;
	int i;

	while (sgptShifts)
	{
		ptNext = sgptShifts->ptNext;
#line 279
		D2FREE2(sgptShifts);
		sgptShifts = ptNext;
	}
	nClasses = sgptDataTables->nMonsterStats;
	nSize = nClasses * sizeof(PALSHIFTCLASS);
	if (!sgptShiftClass)
#line 287
		sgptShiftClass = (PALSHIFTCLASS *)D2ALLOC2(nSize);
	memset(sgptShiftClass, 0, nSize);
	for (i = 0; i < nClasses; i++)
		sgptShiftClass[i].nCode = i;
	PalShiftLoadClass(363);
	PalShiftLoadClass(364);
	PalShiftLoadClass(420);
	PalShiftLoadClass(421);
}

BYTE *__fastcall PalShiftFindTable(UNIT *ptUnit)
{
	PALSHIFT *ptShift;
	PTMONSTATS2TXT ptStats2;
	int eTransform;

	if (!ptUnit || ptUnit->eType != UNIT_MONSTER)
		return NULL;
	ptShift = sgptShiftClass[ptUnit->dwClassId].ptShift;
	if (!ptShift)
		return NULL;
	eTransform = UnitGetShift(ptUnit);
	switch (eTransform)
	{
	case 0:
	case 1:
		if (ptUnit->dwClassId < 363 || ptUnit->dwClassId > 364)
			return NULL;
		return ptShift->aabShift[eTransform];
	case 2:
	case 3:
	case 4:
	case 5:
	case 6:
	case 7:
		break;
	default:
		if (sgfRandTransform)
		{
			eTransform -= 8;
#line 352
			D2ASSERT(eTransform >= 0 && eTransform < NUM_RANDTABLES);
			return sgaabRandTransform[eTransform];
		}
		break;
	}
	if (GameGetColor())
	{
		ptStats2 = PalShiftGetMonStats2(ptUnit->dwClassId);
		if (ptStats2 && ptStats2->localBlood == 2)
			return ptShift->aabShiftAlt[eTransform];
	}
	return ptShift->aabShift[eTransform];
}

DWORD __fastcall PalShiftRollUnique(UNIT *ptUnit, WORD wNameNumber)
{
	D2SEED *ptSeed;
	int nClass;

	if (!ptUnit)
		return 9;
	ptSeed = &ptUnit->tSeed;
	nClass = PalShiftGetClass(ptUnit);
	SeedSet(ptSeed, wNameNumber + nClass);
	return ClientSeedRand(ptSeed, 30) + 9;
}

DWORD __fastcall PalShiftGetGreenBlood(void)
{
	return (DWORD)sgptBlood;
}
