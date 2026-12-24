/* The statement logic of MonStatsGetBaseClass follows redivivus (https://github.com/jaenster/redivivus), MIT License, Copyright (c) 2026 the Redivivus contributors; licence text: LICENSE-redivivus. */
#ifndef D2RE_D2GAME_D2COMMONINLINE_H
#define D2RE_D2GAME_D2COMMONINLINE_H

__inline DWORD SeedStep(D2SEED *ptSeed)
{
	ULARGE_INTEGER tNext;

	tNext.QuadPart = (unsigned __int64)ptSeed->dwLow * 1791398085;
	tNext.QuadPart += ptSeed->dwHigh;
	ptSeed->dwHigh = tNext.HighPart;
	ptSeed->dwLow = tNext.LowPart;
	return ptSeed->dwLow;
}

#ifdef SEEDROLL_BODY_LATE
__inline int __fastcall SeedRoll(D2SEED *ptSeed, int nRange);
#else
#include "SeedRoll.inl"
#endif

static __inline int GameRoll(D2SEED *ptSeed, int nRange)
{
	return SeedRoll(ptSeed, nRange);
}

__inline int SeedBetween(D2SEED *ptSeed, int nLow, int nHigh)
{
	DWORD nRange;

	if (nHigh <= nLow)
		return nLow;
	nRange = nHigh - nLow;
	if (nRange & (nRange - 1))
		return SeedStep(ptSeed) % nRange + nLow;
	return (SeedStep(ptSeed) & (nRange - 1)) + nLow;
}

struct STATICPATHPOS
{
	DWORD unobserved_00[3];
	DWORD dwX;
	DWORD dwY;
};

__inline int UnitReadX(UNIT *ptUnit)
{
	struct STATICPATHPOS *ptStatic;
	int eType;
	int nX;

	eType = (int)ptUnit->eType;
	if (eType == 2 || (eType > 3 && eType <= 5))
	{
		ptStatic = (struct STATICPATHPOS *)ptUnit->ptPath;
		nX = ptStatic->dwX;
		return nX;
	}
	if (ptUnit->ptPath != NULL)
	{
		nX = PathGetGameX(ptUnit->ptPath);
		return nX;
	}
	nX = 0;
	return nX;
}

__inline int UnitReadY(UNIT *ptUnit)
{
	struct STATICPATHPOS *ptStatic;
	int eType;
	int nY;

	eType = (int)ptUnit->eType;
	if (eType == 2 || (eType > 3 && eType <= 5))
	{
		ptStatic = (struct STATICPATHPOS *)ptUnit->ptPath;
		nY = ptStatic->dwY;
		return nY;
	}
	if (ptUnit->ptPath != NULL)
	{
		nY = PathGetGameY(ptUnit->ptPath);
		return nY;
	}
	nY = 0;
	return nY;
}

__inline MONSTATS *MonStatsGetRec(int nClass)
{
	if (nClass >= 0 && nClass < sgptDataTables->nMonsterStats)
		return sgptDataTables->ptMonsterStats + nClass;
	return NULL;
}

__inline MISSILESTXT *MissilesGetRec(int nClass)
{
	return nClass >= 0 && nClass < sgptDataTables->nNumMissiles ? sgptDataTables->ptMissilesTxt + nClass : NULL;
}

__inline SKILLSTXT *SkillsGetRec(int nSkill)
{
	if (nSkill >= 0 && nSkill < sgptDataTables->nNumSkills)
		return sgptDataTables->ptSkillsTxt + nSkill;
	return NULL;
}

__inline CHARSTATSTXT *CharStatsGetRec(int nClass)
{
	if (nClass >= 0 && nClass < sgptDataTables->nNumCharStats)
		return sgptDataTables->ptCharStatsTxt + nClass;
	return NULL;
}

struct UNITSTATENTRY
{
	WORD wLayer;
	WORD wStat;
	int nValue;
};

__inline STATESTXT *StatesGetRec(int nState)
{
	return nState >= 0 && nState < sgptDataTables->nNumStates ? sgptDataTables->ptStatesTxt + nState : NULL;
}

__inline PETTYPETXT *PetTypesGetRec(int nPetType)
{
	return nPetType >= 0 && nPetType < sgptDataTables->nNumPetTypes ? sgptDataTables->ptPetTypeTxt + nPetType : NULL;
}

__inline MONSTATS2TXT *MonStats2GetRow(int nRow)
{
	if (nRow >= 0 && nRow < sgptDataTables->nNumMonStats2)
		return sgptDataTables->ptMonStats2Txt + nRow;
	return NULL;
}

__inline MONSTATS2TXT *MonStats2GetRec(int nClass)
{
	int nRow;

	nRow = nClass;
	if (nRow >= 0 && nRow < sgptDataTables->nMonsterStats)
	{
		nRow = sgptDataTables->ptMonsterStats[nRow].MonStatsEx;
		return MonStats2GetRow(nRow);
	}
	return NULL;
}

__inline ITEMSTATCOSTTXT *ItemStatCostGetRec(int nStat)
{
	return nStat >= 0 && nStat < sgptDataTables->nNumStats ? sgptDataTables->ptItemStatCostTxt + nStat : NULL;
}

__inline int UnitCalcPercent(int nValue, int nPercent, int nDivisor)
{
	int nResult;

	if (nDivisor == 0)
		return 0;
	if (nValue > 1048576)
	{
		if (nDivisor > nValue >> 4)
		{
			__int64 nValue64 = nValue;
			__int64 nPercent64 = nPercent;
			__int64 nDivisor64 = nDivisor;

			nValue64 *= nPercent64;
			nValue64 /= nDivisor64;
			return (int)nValue64;
		}
		nResult = nValue / nDivisor;
		nResult *= nPercent;
		return nResult;
	}
	if (nPercent > 65536)
	{
		if (nDivisor > nPercent >> 4)
		{
			__int64 nValue64 = nValue;
			__int64 nPercent64 = nPercent;
			__int64 nDivisor64 = nDivisor;

			nValue64 *= nPercent64;
			nValue64 /= nDivisor64;
			return (int)nValue64;
		}
		nResult = nPercent / nDivisor;
		nResult *= nValue;
		return nResult;
	}
	nResult = nValue * nPercent;
	nResult /= nDivisor;
	return nResult;
}

__inline int SkillsReadParamOne(int nSkill)
{
	SKILLSTXT *ptRec;

	ptRec = SkillsGetRec(nSkill);
	if (ptRec == NULL)
		return 0;
	return ptRec->Param[0];
}

__inline int SkillsReadParamTwo(int nSkill)
{
	SKILLSTXT *ptRec;

	ptRec = SkillsGetRec(nSkill);
	if (ptRec == NULL)
		return 0;
	return ptRec->Param[1];
}

__inline int SkillsReadParamThree(int nSkill)
{
	SKILLSTXT *ptRec;

	ptRec = SkillsGetRec(nSkill);
	if (ptRec == NULL)
		return 0;
	return ptRec->Param[2];
}

__inline int SkillsReadParamFour(int nSkill)
{
	SKILLSTXT *ptRec;

	ptRec = SkillsGetRec(nSkill);
	if (ptRec == NULL)
		return 0;
	return ptRec->Param[3];
}

__inline int SkillsReadParamFive(int nSkill)
{
	SKILLSTXT *ptRec;

	ptRec = SkillsGetRec(nSkill);
	if (ptRec == NULL)
		return 0;
	return ptRec->Param[4];
}

__inline int SkillsReadParamSix(int nSkill)
{
	SKILLSTXT *ptRec;

	ptRec = SkillsGetRec(nSkill);
	if (ptRec == NULL)
		return 0;
	return ptRec->Param[5];
}

__inline int SkillsReadParamOneByLevel(int nSkill, int nLevel)
{
	SKILLSTXT *ptRec;

	ptRec = SkillsGetRec(nSkill);
	if (ptRec == NULL)
		return 0;
	if (nLevel <= 0)
		return 0;
	return (nLevel - 1) * ptRec->Param[1] + ptRec->Param[0];
}

__inline int SkillsReadParamThreeByLevel(int nSkill, int nLevel)
{
	SKILLSTXT *ptRec;

	ptRec = SkillsGetRec(nSkill);
	if (ptRec == NULL)
		return 0;
	if (nLevel <= 0)
		return 0;
	return (nLevel - 1) * ptRec->Param[3] + ptRec->Param[2];
}

__inline int SkillsReadParamFiveByLevel(int nSkill, int nLevel)
{
	SKILLSTXT *ptRec;

	ptRec = SkillsGetRec(nSkill);
	if (ptRec == NULL)
		return 0;
	if (nLevel <= 0)
		return 0;
	return (nLevel - 1) * ptRec->Param[5] + ptRec->Param[4];
}

__inline int MonStatsGetBaseClass(int nClass)
{
	MONSTATS *ptRec;

	ptRec = MonStatsGetRec(nClass);
	return ptRec == NULL ? nClass : ptRec->nBaseId;
}

struct MONREGION *__fastcall MonsterRegionGet(struct MONREGION **pptRegions, int nLevelId);

__inline GAMEROOM *__fastcall RoomFindAt(GAMEROOM *hRoom, int nX, int nY)
{
	GAMEROOM **phNear;
	int dwNear;
	DWORD i;

	if (hRoom == NULL)
		return NULL;
	if (nX >= hRoom->tRect.nX && nX < hRoom->tRect.nX + hRoom->tRect.nWidth && nY >= hRoom->tRect.nY && nY < hRoom->tRect.nY + hRoom->tRect.nHeight)
		return hRoom;
	phNear = NULL;
	dwNear = 0;
	DungeonRoomGetNear(hRoom, &phNear, &dwNear);
	for (i = 0; i < dwNear; i++)
	{
		if (phNear[i] != NULL && nX >= phNear[i]->tRect.nX && nX < phNear[i]->tRect.nX + phNear[i]->tRect.nWidth && nY >= phNear[i]->tRect.nY && nY < phNear[i]->tRect.nY + phNear[i]->tRect.nHeight)
			return phNear[i];
	}
	return NULL;
}

#endif
