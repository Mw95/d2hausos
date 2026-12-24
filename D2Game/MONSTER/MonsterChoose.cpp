/* The statement logic of MonsterChooseComponents follows redivivus (https://github.com/jaenster/redivivus), MIT License, Copyright (c) 2026 the Redivivus contributors; licence text: LICENSE-redivivus. */
#define D2_THIS_FILE "C:\\projects\\D2\\head\\Diablo2\\Source\\D2Game\\MONSTER\\MonsterChoose.cpp"
#include "../D2game.h"
#include "D2Macros.h"
#include "MinMax.h"
#include "MonsterChoose.h"
#include "MonsterRead.h"

#define NUM_COMPONENTS	16
#define NUM_SETS	3

struct MONCOMPONENTSET
{
	BYTE ab[NUM_COMPONENTS];
};

static FORMATIONPOINT sgatFormation0[5] =
{
	{ 4, 0, 0 }, { 1, 0, 0 }, { 0, 1, 0 }, { 2, 1, 0 }, { 1, 2, 0 },
};
static const FORMATIONPOINT *sgaptFormations[1] =
{
	sgatFormation0,
};

static DWORD sgadwLooksHead[7] = { 0x2074696c, 0x2074696c, 0x20736564, 0x20736564, 0x20797668, 0x20797668, 0x20797668 };
static DWORD sgadwLooksArmor[3] = { 0x2074696c, 0x20736564, 0x20797668 };
static DWORD sgadwLooksWeapon[10] = { 0x20657861, 0x20657861, 0x20616c66, 0x20616c66, 0x20786168, 0x20786168, 0x2063616d, 0x2063616d, 0x206d6373, 0x206d6373 };
static DWORD sgadwLooksShield[5] = { 0, 0x20637562, 0x2067726c, 0x2074696b, 0x206c6d73 };
static DWORD sgadwLooksSpecial[12] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x2074696c, 0x20736564, 0x20797668 };
static DWORD sgadwLooksTorso[3] = { 0x2074696c, 0x2064656d, 0x20797668 };
static DWORD *sgapdwFighterLooks[NUM_COMPONENTS] = { sgadwLooksHead, sgadwLooksTorso, sgadwLooksArmor, sgadwLooksArmor, sgadwLooksArmor, sgadwLooksWeapon, NULL, sgadwLooksShield, sgadwLooksSpecial, sgadwLooksSpecial };
static DWORD sgadwArcherArmor[3] = { 0x2074696c, 0x20736564, 0x20797668 };
static DWORD sgadwArcherSpecial[11] = { 0, 0, 0, 0, 0, 0, 0, 0, 0x2074696c, 0x20736564, 0x20797668 };
static DWORD sgadwArcherBow[2] = { 0x20776273, 0 };
static DWORD *sgapdwArcherLooks[NUM_COMPONENTS] = { sgadwArcherArmor, sgadwLooksTorso, sgadwArcherArmor, sgadwArcherArmor, sgadwArcherArmor, NULL, sgadwArcherBow, NULL, sgadwArcherSpecial, sgadwArcherSpecial };

void __stdcall MonsterChooseComponents(D2SEED *hRand, MONPOPSLOT *ptMonsterNode, int nSets)
{
	struct MONCOMPONENTSET *ptSet;
	struct MONCOMPONENTSET *ptFirst;
	BYTE *pbCounts;
	MONSTATS2TXT *ptStats2;
	BYTE abChoice[NUM_COMPONENTS];
	BYTE bFirst;
	BYTE bSecond;
	BYTE b;
	BOOL fSame;
	int nChoices;
	int nTries;
	int nPick;
	int nFree;
	int i;

#line 160
	D2ASSERT(hRand);
#line 161
	D2ASSERT(ptMonsterNode);
	ptStats2 = MonStats2GetRec(ptMonsterNode->nClass);
	if (ptStats2 == NULL)
		return;
	nFree = (1 << ptStats2->bNumPieces) - ptMonsterNode->bNumSets;
	if (nSets > nFree)
		nSets = nFree;
	if (nSets <= 0)
		return;
	if (ptMonsterNode->bNumSets + nSets > NUM_SETS)
		nSets = NUM_SETS - ptMonsterNode->bNumSets;
	if (nSets <= 0)
		return;
	pbCounts = ptStats2->abNumVariants;
	ptSet = (struct MONCOMPONENTSET *)ptMonsterNode->abVariations[ptMonsterNode->bNumSets];
	ptFirst = (struct MONCOMPONENTSET *)ptMonsterNode->abVariations[0];
	if (ptMonsterNode->bNumSets == 0)
	{
		for (i = 0; i < NUM_COMPONENTS; i++)
		{
			if (pbCounts[i] <= 1)
				ptFirst->ab[i] = 0;
			else
				ptFirst->ab[i] = (BYTE)SeedRoll(hRand, pbCounts[i]);
		}
		ptMonsterNode->bNumSets++;
		nSets--;
		ptSet++;
	}
	if (nSets == 0)
		return;
	nChoices = 0;
	for (b = 0; b < NUM_COMPONENTS; b++)
	{
		if (pbCounts[b] > 1)
			abChoice[nChoices++] = b;
	}
	if (nChoices == 1)
	{
		bFirst = abChoice[0];
		bSecond = abChoice[0];
	}
	else if (nChoices <= 1)
		return;
	else
	{
		nPick = SeedRoll(hRand, nChoices);
		bFirst = abChoice[nPick];
		nChoices--;
		abChoice[nPick] = abChoice[nChoices];
		bSecond = abChoice[SeedRoll(hRand, nChoices)];
	}
	for (; nSets > 0; nSets--)
	{
		*ptSet = *ptFirst;
		nTries = 3;
		do
		{
			ptSet->ab[bFirst] = (BYTE)SeedRoll(hRand, pbCounts[bFirst]);
			if (bFirst != bSecond)
				ptSet->ab[bSecond] = (BYTE)SeedRoll(hRand, pbCounts[bSecond]);
			fSame = FALSE;
			for (i = 0; i < ptMonsterNode->bNumSets; i++)
			{
				if (memcmp(ptSet, ptMonsterNode->abVariations[i], sizeof(*ptSet)) == 0)
				{
					fSame = TRUE;
					nTries--;
				}
			}
		} while (fSame && nTries != 0);
		ptMonsterNode->bNumSets++;
		ptSet++;
	}
}

__inline int LevelReadUMon(LEVELDATAREC *ptLevel, int nIndex)
{
	return ptLevel->umon[nIndex];
}

int __fastcall MonsterRegionPickClass(GAME *ptGame, MONREGION *ptRegion, GAMEROOM *hRoom, MONSTATS **pptStats, BYTE bPercent, BOOL fUnique)
{
	LEVELDATAREC *ptLevel;
	MONPOPSLOT *ptSlot;
	MONSTATS *ptStats;
	D2SEED *ptSeed;
	short nClass;
	int nUnique;
	int nRoll;
	int i;

	ptSeed = RoomReadSeed(hRoom);
	if (fUnique && ptGame->bDifficultyLevel == 0)
	{
		ptLevel = LvlTblsGetLevelData(ptRegion->nLevelId);
		if (ptLevel->bNumUMon)
		{
			nUnique = LevelReadUMon(ptLevel, SeedRoll(ptSeed, ptLevel->bNumUMon));
			*pptStats = MonStatsGetRec(nUnique);
			return nUnique;
		}
		*pptStats = NULL;
		return 0;
	}
	if (ptRegion->bNumLevelSlots == 0)
	{
		*pptStats = NULL;
		return 0;
	}
	nRoll = SeedRoll(ptSeed, ptRegion->bRarity) + 1;
	ptSlot = ptRegion->atSlots;
	for (i = 0; i < ptRegion->bNumLevelSlots; i++)
	{
		nRoll -= ptSlot->bRarity;
		if (nRoll <= 0)
			break;
		ptSlot++;
	}
	nClass = ptSlot->nClass;
	ptStats = MonStatsGetRec(nClass);
	if (ptStats != NULL && ptStats->spawn >= 0 && MonStatsTestFlag(ptStats, MONSTATS_FLAG_placespawn) && SeedRoll(ptSeed, 100) > bPercent)
		nClass = ptStats->spawn;
	*pptStats = MonStatsGetRec(nClass);
	return nClass;
}

FORMATIONPOINT * __fastcall MonsterPickFormation(GAMEROOM *hRoom)
{
	D2SEED *ptSeed;
	if (hRoom)
		ptSeed = &hRoom->tSeed;
	else
		ptSeed = 0;
	return (FORMATIONPOINT *)sgaptFormations[SeedRoll(ptSeed, 1)];
}

/* STAND-IN: dead function: no caller in 1.10, dropped by the link. Evidence: the tables above are those of D2Common's MonsterRandGetComponentCode (11069), and 1.10 imports two D2Common functions that no live
   function names; 11255 (the code of a row of compcode.txt), which this function needs, is exported for no other module. The body is D2Common's, the place in the file and the name are ours */

DWORD __stdcall MonsterChooseGetLook(UNIT *hUnit, DWORD nComponent, DWORD nVariation)
{
	MONSTATS2TXT *ptStats2;
	DWORD dwCode;
	GAMEROOM *hRoom;

	if (UnitGetType(hUnit) == UNIT_MONSTER)
	{
		if (nComponent >= NUM_COMPONENTS)
			return 0;
		ptStats2 = MonStats2GetRec(UnitGetClass(hUnit));
		if (ptStats2 == NULL)
			return 0;
		if (ptStats2->abNumVariants[nComponent] <= nVariation)
			return 0;
		dwCode = DataTblsGetCompCode(ptStats2->abVariants[nComponent][nVariation]);
		hRoom = UnitGetPathRoom(hUnit);
		if (hRoom != NULL && DrlgGetActNum(DungeonRoomGetLevelId(hRoom)) == 1)
		{
			switch (MonStatsCheckClass(MonsterGetClassBase(hUnit)))
			{
			case 0:
				if (sgapdwFighterLooks[nComponent] != NULL)
					dwCode = sgapdwFighterLooks[nComponent][nVariation];
				break;
			case 170:
				if (sgapdwArcherLooks[nComponent] != NULL)
					dwCode = sgapdwArcherLooks[nComponent][nVariation];
				break;
			}
		}
		return dwCode;
	}
	return 0;
}

int __fastcall MonsterRegionGetKind(MONREGION *ptRegion, GAMEROOM *hRoom)
{
	BYTE bCount;
	BYTE bMax2;
	int nRooms;
	int nPop;

	bMax2 = ptRegion->bMonUMax;
	bCount = (BYTE)ptRegion->nUniques;
	if (bCount < ptRegion->bMonUMin && (nRooms = ptRegion->nRooms) != 0)
	{
		nPop = ptRegion->dwRoomsPopulated;
		if (SeedRoll(hRoom ? &hRoom->tSeed : 0, 100) < (nPop * 100) / nRooms)
			return 0;
	}
	if (bCount < bMax2)
	{
		if (SeedRoll(hRoom ? &hRoom->tSeed : 0, 100) <= 5)
			return 0;
	}
	return (SeedRoll(hRoom ? &hRoom->tSeed : 0, 100) > 35) + 1;
}
