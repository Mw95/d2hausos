#define D2_THIS_FILE "C:\\Projects\\Diablo2\\Source\\D2Common\\Monsters\\MonsterRegion.cpp"
#include "../D2Common.h"
#include "../D2CommonImports.h"
#include "D2Macros.h"
#include "../DATATBLS/DataTbls.h"
#include "MonsterRegionLocal.h"

PTDIFFICULTYLEVELSTXT __stdcall DataTblsGetDifficultyLevel(int nDifficultyLevel);

void __fastcall MonsterRegionCreatePopulation(void *pPool, PTMONPOPRECORD *ppArray, void *pRandom, DWORD dwParam2, BYTE bDifficulty)
{
	PTMONPOPRECORD *ppSlot;
	int nLevelId;
	PTMONPOPRECORD ptRec;
	PTLEVELDATAREC pLvlEntry;
	int nRemaining;
	int i;
	PTMONPOPSLOT pSlot;
	BYTE abSlotFlag[25];
	PTDIFFICULTYLEVELSTXT pctDifficultyLevel;
	BYTE bExtra;

	D2CommonSeedSet(pRandom, dwParam2);

	ppSlot = ppArray + 1;
	pctDifficultyLevel = DataTblsGetDifficultyLevel(bDifficulty);
#line 77
	D2ASSERT(pctDifficultyLevel);
	bExtra = (BYTE)pctDifficultyLevel->ExtraUniqueMonsters;
	for (nLevelId = 1; nLevelId < 133; nLevelId++)
	{
#line 85
		ptRec = (PTMONPOPRECORD)D2ALLOCPOOL(pPool, sizeof(MONPOPRECORD));
		for (i = 0; i < (int)(sizeof(MONPOPRECORD) / sizeof(DWORD)); i++)
			((DWORD *)ptRec)[i] = 0;

		pLvlEntry = (PTLEVELDATAREC)D2CommonLvlTblsGetLevelData(nLevelId);

		ptRec->bAct = pLvlEntry->Act;
		ptRec->dwLevelSlot = (DWORD)nLevelId;
		ptRec->dwMonDen = pLvlEntry->MonDen;
		ptRec->bMonUMin = pLvlEntry->MonUMin;
		ptRec->bMonUMax = pLvlEntry->MonUMax;
		if (ptRec->bMonUMax)
		{
			ptRec->bMonUMin += bExtra;
			ptRec->bMonUMax += bExtra;
		}
		nRemaining = 3;
		ptRec->bMonWndr = pLvlEntry->MonWndr;
		ptRec->bQuest = pLvlEntry->Quest;
		ptRec->field_134 = 0xFFFFFFFF;
		ptRec->dwRooms = 0xFFFFFFFF;

		if (pLvlEntry->Mtot < 3)
			nRemaining = pLvlEntry->Mtot;

		pSlot = ptRec->tSlots;
		for (i = 0; i < (int)sizeof(abSlotFlag); i++)
			abSlotFlag[i] = 0;

		while (nRemaining > 0)
		{
			int nSlotIndex;
			DWORD dwCols;
			PTMONSTATS ptMonster;

			dwCols = pLvlEntry->Mtot;
			if (dwCols != 0)
				nSlotIndex = (int)D2CommonSeedRand(pRandom, dwCols);
			else
				nSlotIndex = 0;

			ptMonster = (PTMONSTATS)D2CommonMonsterTblsGetStats(pLvlEntry->M[nSlotIndex]);
#line 38
			D2ASSERT(ptMonster);

			if (!ptMonster->Spawned)
			{
				abSlotFlag[nSlotIndex] = 2;
				nRemaining--;
			}
			if (abSlotFlag[nSlotIndex] == 0)
			{
				abSlotFlag[nSlotIndex] = 1;
				pSlot->dwWeight = pLvlEntry->S[nSlotIndex];
				pSlot->nClass = pLvlEntry->M[nSlotIndex];
				pSlot->bRarity = ptMonster->Rarity;
				ptRec->bRarity = (BYTE)(ptRec->bRarity + ptMonster->Rarity);
				ptRec->bNumSlots++;
				ptRec->bNumLevelSlots++;
				pSlot++;
				nRemaining--;
			}
		}

		{
			int nSlot;

			pSlot = ptRec->tSlots;
			for (nSlot = 0; nSlot < ptRec->bNumLevelSlots; pSlot++, nSlot++)
			{
				D2CommonMonsterRandRollVariations(pRandom, pSlot, 3);
			}
		}

		*ppSlot = ptRec;
		ppSlot++;
	}
}

void __fastcall MonsterRegionFreeLevelPopulation(void *pPool, PTMONPOPRECORD *ppArray)
{
	int i;

	ppArray++;
	for (i = 0; i < 132; i++)
	{
		if (*ppArray != NULL)
		{
#line 142
			D2FREEPOOL(pPool, *ppArray);
		}
		ppArray++;
	}
}

DWORD __fastcall MonsterRegionArrayGetDword(DWORD *padwArray, DWORD dwIndex)
{
	return padwArray[dwIndex];
}

PTMONPOPSLOT __fastcall MonsterRegionFindOrAddSlot(PTMONPOPRECORD *ppArray, DWORD dwEdxParam, BYTE *pRecord)
{
	DWORD dwId;
	PTMONPOPRECORD ptRec;
	PTMONPOPSLOT ptSlot;
	struct D2SEED *phRand;
	int i;
	int nCount;
	PTMONSTATS ptMonStats;

	dwId = *(DWORD *)(pRecord + 4);
	if (dwId == 195 || dwId == 196 || dwId == 294 || dwId == 296)
		return NULL;

	i = (int)D2CommonDungeonRoomGetLevelId(dwEdxParam);
	ptRec = ppArray[i];
	if (ptRec == NULL)
		return NULL;

	nCount = ptRec->bNumSlots;
	ptSlot = ptRec->tSlots;
	for (i = 0; i < nCount; ptSlot++, i++)
	{
		if (ptSlot->nClass == (int)dwId)
			return ptSlot;
	}
	if (i >= 13)
		return NULL;

	ptMonStats = (PTMONSTATS)D2CommonMonsterTblsGetStats(dwId);
	if (!(ptMonStats->TotalPieces <= 2)) {

		ptSlot->nClass = dwId;
		ptRec->bNumSlots++;
		phRand = (struct D2SEED *)&((PTUNIT)pRecord)->tSeed;
		D2CommonMonsterRandRollVariations(phRand, ptSlot, 3);
		return ptSlot; }
	return ptSlot;
}
