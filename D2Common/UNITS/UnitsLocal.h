/* The statement logic of the percent helper and the inline record getters follows redivivus (https://github.com/jaenster/redivivus), MIT License, Copyright (c) 2026 the Redivivus contributors; licence text: LICENSE-redivivus. */
#ifndef LEVEL_ACT_1_TOWN
#define LEVEL_ACT_1_TOWN 1
#endif
#ifndef SKILL_HOLY_SHIELD
#define SKILL_HOLY_SHIELD 117
#endif
#ifndef MATCH_UNITS110
#define MATCH_UNITS110
#include "../DATATBLS/DataTbls.h"
#include "../RANDOM/SeedLocal.h"

template <class T> struct UNITTBLS
{
	static PTMONSTATS __fastcall GetRec(int nClass)
	{
		if (nClass >= 0 && nClass < sgptDataTables->nMonsterStats)
			return sgptDataTables->ptMonsterStats + nClass;
		return NULL;
	}

	static int __fastcall GetBase(int nClass)
	{
		PTMONSTATS ptRec;

		ptRec = GetRec(nClass);
		if (ptRec == NULL)
			return nClass;
		return ptRec->nBaseId;
	}

	static int __fastcall GetInFamily(int nClass, int nIndex)
	{
		PTMONSTATS ptRec;
		int i;

		ptRec = GetRec(nClass);
		if (ptRec == NULL)
			return -1;
		nClass = ptRec->nBaseId;
		for (i = 0; i < nIndex; i++)
		{
			nClass = ptRec->NextInClass;
			ptRec = GetRec(nClass);
			if (ptRec == NULL)
				return nClass;
		}
		return nClass;
	}

	static int __fastcall Check(int nClass)
	{
		if (nClass >= 0 && nClass < sgptDataTables->nMonsterStats)
			return nClass;
		else
			return -1;
	}

	static PTMISSILESTXT __fastcall GetMissile(int nClass)
	{
		if (nClass < 0 || nClass >= sgptDataTables->nNumMissiles)
			return NULL;
		return sgptDataTables->ptMissilesTxt + nClass;
	}

	static PTCHARSTATSTXT __fastcall GetCharStats(int nClass)
	{
		if (nClass >= 0 && nClass < sgptDataTables->nNumCharStats)
			return sgptDataTables->ptCharStatsTxt + nClass;
		return NULL;
	}
};

/* FIT: the cast in GetMissile: each one counts as a name, and the six of Skills.cpp decide SkillsTestUsable's numbering tie */
#define MonStatsGetRec(nClass) UNITTBLS<int>::GetRec(nClass)
#define MonStatsGetBaseClass(nClass) UNITTBLS<int>::GetBase(nClass)
#define MonStatsGetClassInFamily(nClass, nIndex) UNITTBLS<int>::GetInFamily(nClass, nIndex)
#define MonStatsCheckClass(nClass) UNITTBLS<int>::Check(nClass)
#define MissilesGetRec(nClass) UNITTBLS<int>::GetMissile((int)(nClass))
#define CharStatsGetRec(nClass) UNITTBLS<int>::GetCharStats(nClass)

#ifdef MONSTATS2_GETTERS_IN_FILE
__inline PTMONSTATS2TXT __fastcall MonStats2GetRow(int nRow);
#else
#define MonStats2GetRow(nRow) MonStats2GetRowT<int>(nRow)
template <class T> __inline PTMONSTATS2TXT __fastcall MonStats2GetRowT(T nRow)
{
	if (nRow < 0 || nRow >= sgptDataTables->nNumMonStats2)
		return NULL;
	return sgptDataTables->ptMonStats2Txt + nRow;
}
#endif

#ifdef MONSTATS2_GETTERS_IN_FILE
__inline PTMONSTATS2TXT __fastcall MonStats2GetRec(int nClass);
#else
#define MonStats2GetRec(nClass) MonStats2GetRecT<int>(nClass)
template <class T> __inline PTMONSTATS2TXT __fastcall MonStats2GetRecT(T nClass)
{
	if (nClass < 0 || nClass >= sgptDataTables->nMonsterStats)
		return NULL;
	return MonStats2GetRow(sgptDataTables->ptMonsterStats[nClass].MonStatsEx);
}
#endif

#ifdef SKILLS_GETTER_IN_FILE
__inline PTSKILLSTXT __fastcall SkillsGetRec(int nSkill);
#else
__inline PTSKILLSTXT __fastcall SkillsGetRec(int nSkill)
{
	if (nSkill >= 0 && nSkill < sgptDataTables->nNumSkills)
		return sgptDataTables->ptSkillsTxt + nSkill;
	else
		return NULL;
}
#endif

#ifdef ITEMTYPES_GETTER_IN_FILE
extern PTITEMTYPESTXT __fastcall ItemTypesGetRec(DWORD eType);
#else
/* the same text stands in MonsterTbls.cpp; FIT: a signed local and one result (inline size 63) */
__inline PTITEMTYPESTXT __fastcall ItemTypesGetRec(DWORD eType)
{
	PTITEMTYPESTXT ptItemType;
	int nType;

	nType = eType;
	if (nType < 0 || nType >= sgptDataTables->nNumItemTypes)
		ptItemType = NULL;
	else
		ptItemType = sgptDataTables->ptItemTypesTxt + nType;
	return ptItemType;
}
#endif

__inline PTUNIQUEITEMSTXT __fastcall UniqueItemsGetRec(int nRow)
{
	if (nRow >= 0 && nRow < sgptDataTables->nNumUniqueItems)
		return sgptDataTables->ptUniqueItemsTxt + nRow;
	return NULL;
}

#ifdef SETITEMS_GETTER_IN_FILE
__inline PTSETITEMSTXT __fastcall SetItemsGetRec(int nRow);
#else
__inline PTSETITEMSTXT __fastcall SetItemsGetRec(int nRow)
{
	if (nRow >= 0 && nRow < sgptDataTables->nNumSetItems)
		return sgptDataTables->ptSetItemsTxt + nRow;
	return NULL;
}
#endif

__inline PTSETSTXT __fastcall SetsGetRec(int nRow)
{
	return nRow >= 0 && nRow < sgptDataTables->nNumSets ? sgptDataTables->ptSetsTxt + nRow : NULL;
}

__inline PTPROPERTIESTXT __fastcall PropertiesGetRec(int nRow)
{
	return nRow >= 0 && nRow < sgptDataTables->nNumProperties ? sgptDataTables->ptPropertiesTxt + nRow : NULL;
}

__inline PTITEMSTATCOSTTXT __fastcall ItemStatCostGetRec(int nStat)
{
	if (nStat >= 0 && nStat < sgptDataTables->nNumStats)
		return &sgptDataTables->ptItemStatCostTxt[nStat];
	return NULL;
}

static __inline DWORD MonStatsTestFlag(PTMONSTATS ptRec, int nFlag)
{
	if (ptRec == NULL)
		return 0;
	return ptRec->abFlags[nFlag >> 3] & gdwBitMasks[nFlag & 7];
}

static __inline DWORD MonStats2TestFlag(PTMONSTATS2TXT ptRec, int nFlag)
{
	if (ptRec == NULL)
		return 0;
	return ptRec->abFlags[nFlag >> 3] & gdwBitMasks[nFlag & 7];
}

static __inline DWORD MonStats2TestMode(PTMONSTATS2TXT ptRec, int nMode)
{
	if (ptRec == NULL)
		return 0;
	return ptRec->abModes[nMode >> 3] & gdwBitMasks[nMode & 7];
}

static __inline DWORD SkillsTestFlag(PTSKILLSTXT ptRec, int nFlag)
{
	return ptRec->abFlags[nFlag >> 3] & gdwBitMasks[nFlag & 7];
}

#include "UnitRead.h"

static __inline int UnitGetMode(PTUNIT ptUnit)
{
	if (ptUnit == NULL)
		return 0;
	return ptUnit->dwMode;
}

static __inline struct D2POOLSYSTEM *UnitReadPool(PTUNIT ptUnit)
{
	if (ptUnit == NULL)
		return NULL;
	return ptUnit->pMemPool;
}

static __inline BOOL UnitReadFlag(PTUNIT ptUnit, DWORD dwFlag)
{
	if (ptUnit == NULL)
		return FALSE;
	return (ptUnit->dwFlags & dwFlag) != 0;
}

#include "UnitPosLocal.h"

static __inline int UnitCalcPercent(int nValue, int nPercent, int nDivisor)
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
			nResult = (int)nValue64;
			return nResult;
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
			nResult = (int)nValue64;
			return nResult;
		}
		nResult = nPercent / nDivisor;
		nResult *= nValue;
		return nResult;
	}
	nResult = nValue * nPercent;
	nResult /= nDivisor;
	return nResult;
}

#endif
