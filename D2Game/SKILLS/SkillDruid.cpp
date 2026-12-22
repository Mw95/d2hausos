#define D2_THIS_FILE "C:\\Projects\\Diablo2\\Source\\D2Game\\SKILLS\\SkillDruid.cpp"
#include "../D2game.h"
#include "D2Macros.h"
#include "../GAME/Event.h"
#include "../GAME/SCmd.h"
#include "../MISSILES/Missiles.h"
#include "../UNIT/SUnit.h"
#include "../UNIT/SUnitDmg.h"
#include "Skills.h"
#include "SkillDruid.h"
#include "../GAME/Targets.h"
#include "../PLAYER/PlayerPets.h"
#include "SkillSor.h"
#include "SkillBar.h"
#include "SkillAma.h"
#include "SkilPal.h"

#define SKILL_DRUID_START		221
#define NUM_DRUID_SKILLS		30
#define UNIT_STATE_WOLF			139
#define UNIT_STATE_BEAR			140
#define StatsGetState(hUnit, nState) \
	D2CommonStatsGetStateRaw((DWORD)(hUnit), (DWORD)(nState))
#define UnitGetType(hUnit)		((hUnit)->eType)
#define UnitGetClass(hUnit)		((hUnit)->dwClassId)
#define MONSTERCLASS_DRUID_SPIRITWOLF	420
#define MONSTERCLASS_DRUID_FENRIS		421
#define MONSTERCLASS_DRUID_BEAR			428
typedef void (__fastcall *PFNDRUIDCHARGE)(void *hList, int nLevel, int nCount);
#define D2ASSERTEXPR(expr)	((expr) ? (void)0 : (FogAssert(#expr, D2_THIS_FILE, __LINE__), exit(-1)))

static __inline BOOL SkillsDruidEndShape(UNIT *hUnit)
{
	BOOL fEnded;

	fEnded = FALSE;
	if (D2CommonStatsGetState(hUnit, UNIT_STATE_WOLF))
	{
		D2CommonSkillsEndWolfForm(hUnit);
#line 158
		D2ASSERT(!StatsGetState (hUnit, UNIT_STATE_BEAR));
		fEnded = TRUE;
	}
	if (!fEnded && D2CommonStatsGetState(hUnit, UNIT_STATE_BEAR))
	{
		D2CommonSkillsEndBearForm(hUnit);
#line 165
		D2ASSERT(!StatsGetState (hUnit, UNIT_STATE_WOLF));
		fEnded = TRUE;
	}
	return fEnded;
}

static __inline BOOL SkillsDruidLeaveShape(GAME *ptGame, UNIT *hUnit, int nSkill)
{
	if (SkillsDruidEndShape(hUnit))
	{
		SkillsStartSkillDelay(ptGame, hUnit, nSkill);
		return TRUE;
	}
	return FALSE;
}

void __fastcall SkillsDruidWolfEnd(UNIT *hUnit, DWORD dwState);

BOOL __fastcall SkillsDruidWerewolf(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	void *hList;
	int nLength;

	hUnit->dwFlags0 |= 64;
	if (SkillsDruidLeaveShape(ptGame, hUnit, 223))
		return FALSE;
	nLength = D2CommonSkillsGetFormLength(hUnit);
	hList = (void *)D2CommonStatsAllocList(ptGame->pMemPool, 2, nLength + ptGame->nFrame, hUnit->eType, hUnit->dwId);
	D2CommonStatsSetListRemoveCallback(hList, SkillsDruidWolfEnd);
	EventAdd(ptGame, hUnit, 12, ptGame->nFrame + nLength);
#line 209
	D2ASSERT(!StatsGetState (hUnit, UNIT_STATE_WOLF));
	D2CommonSkillsSetWolfForm(hUnit, hList, nLevel);
	return TRUE;
}

void __fastcall SkillsDruidWolfEnd(UNIT *hUnit, DWORD dwState)
{
	void *hList;

	hList = (void *)D2CommonStatsFindListByState(hUnit, 120);
	if (hList)
	{
		D2CommonStatsUnitUnlinkList(hUnit, hList);
		D2CommonStatsListFree(hList);
	}
	if (D2CommonStatsGetState(hUnit, UNIT_STATE_WOLF))
		D2CommonSkillsEndWolfForm(hUnit);
}

BOOL __fastcall SkillsWerewolfAttackStart(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	DAMAGE tDamage;
	void *hSkill;
	UNIT *hTarget;
	int i;

	hSkill = (void *)D2CommonUnitGetSkillThirdCached(hUnit);
	hTarget = SUnitGetTarget(ptGame, hUnit);
	if (!hTarget)
		return FALSE;
	D2CommonSkillsSetNodeFlags(hSkill, 8);
	for (i = 0; i < (int)(sizeof(DAMAGE) / sizeof(DWORD)); i++)
		((DWORD *)&tDamage)[i] = 0;
	tDamage.wFlags = SUnitDmgHit(ptGame, hUnit, hTarget, D2CommonSkillsCalcToHitByLevel(223, nLevel));
	tDamage.dwHitClass = 1;
	SUnitDmgHold(ptGame, hUnit, hTarget, &tDamage);
	return TRUE;
}

void __fastcall SkillsDruidBearEnd(UNIT *hUnit, DWORD dwState);

BOOL __fastcall SkillsDruidWerebear(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	void *hList;
	int nLength;

	hUnit->dwFlags0 |= 64;
	if (SkillsDruidEndShape(hUnit))
	{
		SkillsStartSkillDelay(ptGame, hUnit, 228);
		return FALSE;
	}
	nLength = D2CommonSkillsGetFormLength(hUnit);
	hList = (void *)D2CommonStatsAllocList(ptGame->pMemPool, 2, ptGame->nFrame + nLength, hUnit->eType, hUnit->dwId);
	D2CommonStatsSetListRemoveCallback(hList, SkillsDruidBearEnd);
	EventAdd(ptGame, hUnit, 12, ptGame->nFrame + nLength);
#line 303
	D2ASSERT(!StatsGetState (hUnit, UNIT_STATE_BEAR));
	D2CommonSkillsSetBearForm(hUnit, hList, nLevel);
	return TRUE;
}

void __fastcall SkillsDruidBearEnd(UNIT *hUnit, DWORD dwState)
{
	void *hList;

	hList = (void *)D2CommonStatsFindListByState(hUnit, 117);
	if (hList)
	{
		D2CommonStatsUnitUnlinkList(hUnit, hList);
		D2CommonStatsListFree(hList);
	}
	if (D2CommonStatsGetState(hUnit, UNIT_STATE_BEAR))
		D2CommonSkillsEndBearForm(hUnit);
}

BOOL __fastcall SkillsWerebearAttackStart(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	DAMAGE tDamage;
	UNIT *hTarget;
	void *hSkill;
	int i;

	hTarget = SUnitGetTarget(ptGame, hUnit);
	if (!hTarget)
		return FALSE;
	hSkill = (void *)D2CommonUnitGetSkillThirdCached(hUnit);
	D2CommonSkillsSetNodeFlags(hSkill, 8);
	for (i = 0; i < (int)(sizeof(DAMAGE) / sizeof(DWORD)); i++)
		((DWORD *)&tDamage)[i] = 0;
	tDamage.wFlags = SUnitDmgHit(ptGame, hUnit, hTarget, D2CommonSkillsCalcToHitByLevel(228, nLevel));
	tDamage.dwHitClass = 1;
	SUnitDmgHold(ptGame, hUnit, hTarget, &tDamage);
	return TRUE;
}

BOOL __fastcall SkillsDruidRaven(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	SKILLSUMMON tSummon;
	UNIT *hPet;
	int nPetLevel;
	int i;

	hUnit->dwFlags0 |= 64;
	for (i = 0; i < (int)(sizeof(SKILLSUMMON) / sizeof(DWORD)); i++)
		((DWORD *)&tSummon)[i] = 0;
	tSummon.dwFlags = 0;
	tSummon.hOwner = hUnit;
	tSummon.dwClassId = 419;
	tSummon.dwAiKind = 0;
	tSummon.dwMode = 8;
	tSummon.dwPetType = 10;
	hPet = SkillsSummon(ptGame, &tSummon);
	if (!hPet)
		return FALSE;
	hPet->dwFlags0 &= ~4;
	nPetLevel = nLevel + D2CommonStatsUnitGetValue(hUnit, 12) + D2CommonSkillsGetTypeParamOne(221);
	if (nPetLevel <= 0)
		nPetLevel = 1;
	D2CommonStatsUnitSetValue(hPet, 12, nPetLevel);
	D2CommonStatsUnitSetValue(hPet, 74, 0);
	return TRUE;
}

static __inline void SkillsDruidRemovePets(GAME *ptGame, UNIT *hUnit, int nPetType)
{
	UNIT *hPet;

	if (hUnit->eType != UNIT_PLAYER)
		return;
	for (hPet = PlayerPetsFind(ptGame, hUnit, nPetType, 1); hPet; hPet = PlayerPetsFind(ptGame, hUnit, nPetType, 1))
		PlayerPetsRemove(ptGame, hUnit, hPet->dwId, TRUE);
}

void __fastcall SkillsDruidPetBonus(UNIT *hUnit, UNIT *hPet);
BOOL __fastcall SkillsDruidSpiritWolf(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	SKILLSUMMON tSummon;
	UNIT *hPet;
	int nValue;
	int i;

	hUnit->dwFlags0 |= 64;
	for (i = 0; i < (int)(sizeof(SKILLSUMMON) / sizeof(DWORD)); i++)
		((DWORD *)&tSummon)[i] = 0;
	tSummon.hOwner = hUnit;
	tSummon.dwClassId = 420;
	tSummon.dwAiKind = 0;
	tSummon.dwMode = 8;
	tSummon.dwPetType = 11;
	hPet = SkillsSummon(ptGame, &tSummon);
	if (!hPet)
		return FALSE;
	SkillsDruidPetBonus(hUnit, hPet);
	if (nLevel)
	{
		nValue = D2CommonStatsUnitGetValue(hPet, 16);
		nValue += D2CommonSkillsGetTypeParamFour(227) * nLevel;
		D2CommonStatsUnitSetValue(hPet, 16, nValue);
	}
	TargetsAddToList(ptGame, hPet, 0, hUnit->nTargetListNo);
	SkillsDruidRemovePets(ptGame, hUnit, 15);
	SkillsDruidRemovePets(ptGame, hUnit, 12);
	return TRUE;
}

void __fastcall SkillsDruidPetBonus(UNIT *hUnit, UNIT *hPet)
{
	int nWolfLevel;
	int nDireLevel;
	int nBearLevel;
	void *hWolf;
	void *hDire;
	void *hBear;
	int nPercent;
	int nLife;
	int nValue;
	int nBonus;

	hWolf = (void *)D2CommonSkillsFindByKeyAnyItem(hUnit, 227);
	hDire = (void *)D2CommonSkillsFindByKeyAnyItem(hUnit, 237);
	hBear = (void *)D2CommonSkillsFindByKeyAnyItem(hUnit, 247);
	nWolfLevel = D2CommonSkillsCalcNodeLevel(hUnit, hWolf, 1);
	nDireLevel = D2CommonSkillsCalcNodeLevel(hUnit, hDire, 1);
	nBearLevel = D2CommonSkillsCalcNodeLevel(hUnit, hBear, 1);
#line 393
	D2ASSERT(UnitGetType (hPet) == UNIT_MONSTER);
#line 396
	D2ASSERT(UnitGetClass (hPet) == MONSTERCLASS_DRUID_SPIRITWOLF || UnitGetClass (hPet) == MONSTERCLASS_DRUID_FENRIS || UnitGetClass (hPet) == MONSTERCLASS_DRUID_BEAR);
	if (nWolfLevel)
	{
		nBonus = D2CommonSkillsCalcParamOneByLevel(227, nWolfLevel);
		nValue = D2CommonStatsUnitGetBaseValue(hPet, 19) + nBonus;
		D2CommonStatsUnitSetValue(hPet, 19, nValue);
		nBonus = D2CommonSkillsCalcParamFiveByLevel(227, nWolfLevel);
		nValue = D2CommonStatsUnitGetBaseValue(hPet, 16) + nBonus;
		D2CommonStatsUnitSetValue(hPet, 16, nValue);
	}
	if (nDireLevel)
	{
		nPercent = D2CommonSkillsCalcParamOneByLevel(237, nDireLevel);
		nLife = D2CommonStatsUnitCalcMaxHp(hPet);
		nBonus = nLife * nPercent / 100;
		nLife += nBonus;
		D2CommonStatsUnitSetValue(hPet, 7, nLife);
		D2CommonStatsUnitSetValue(hPet, 6, nLife);
	}
	if (nBearLevel)
	{
		nBonus = D2CommonSkillsCalcParamOneByLevel(247, nBearLevel);
		nValue = D2CommonStatsUnitGetBaseValue(hPet, 25) + nBonus;
		D2CommonStatsUnitSetValue(hPet, 25, nValue);
	}
	nValue = D2CommonStatsUnitGetValue(hUnit, 12);
	D2CommonStatsUnitSetValue(hPet, 12, nValue);
}

BOOL __fastcall SkillsDruidDireWolf(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	SKILLSUMMON tSummon;
	UNIT *hPet;
	int nValue;
	int i;

	hUnit->dwFlags0 |= 64;
	for (i = 0; i < (int)(sizeof(SKILLSUMMON) / sizeof(DWORD)); i++)
		((DWORD *)&tSummon)[i] = 0;
	tSummon.hOwner = hUnit;
	tSummon.dwClassId = 421;
	tSummon.dwAiKind = 0;
	tSummon.dwMode = 8;
	tSummon.dwPetType = 12;
	hPet = SkillsSummon(ptGame, &tSummon);
	if (!hPet)
		return FALSE;
	SkillsDruidPetBonus(hUnit, hPet);
	if (nLevel)
	{
		nValue = D2CommonStatsUnitGetValue(hPet, 16);
		nValue += D2CommonSkillsGetTypeParamSix(237) * nLevel;
		D2CommonStatsUnitSetValue(hPet, 16, nValue);
	}
	TargetsAddToList(ptGame, hPet, 0, hUnit->nTargetListNo);
	SkillsDruidRemovePets(ptGame, hUnit, 15);
	SkillsDruidRemovePets(ptGame, hUnit, 11);
	return TRUE;
}

BOOL __fastcall SkillsDruidGrizzly(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	SKILLSUMMON tSummon;
	UNIT *hPet;
	int i;

	hUnit->dwFlags0 |= 64;
	for (i = 0; i < (int)(sizeof(SKILLSUMMON) / sizeof(DWORD)); i++)
		((DWORD *)&tSummon)[i] = 0;
	tSummon.hOwner = hUnit;
	tSummon.dwClassId = 428;
	tSummon.dwAiKind = 0;
	tSummon.dwMode = 8;
	tSummon.dwPetType = 15;
	hPet = SkillsSummon(ptGame, &tSummon);
	if (!hPet)
		return FALSE;
	SkillsDruidPetBonus(hUnit, hPet);
	TargetsAddToList(ptGame, hPet, 0, hUnit->nTargetListNo);
	SkillsDruidRemovePets(ptGame, hUnit, 11);
	SkillsDruidRemovePets(ptGame, hUnit, 12);
	return TRUE;
}

BOOL __fastcall SkillsDruidMissileFan(GAME *ptGame, UNIT *hUnit, int nMissile, int nCount, int nLevel, BOOL fFirstAtAim);
BOOL __fastcall SkillsFirestorm(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	int nCount;

	nCount = D2CommonSkillsCalcParamOneByLevel(225, nLevel);
	return SkillsDruidMissileFan(ptGame, hUnit, 458, nCount, nLevel, TRUE);
}

void __fastcall SkillsDruidModifyPath(UNIT *hMissile, DWORD dwIndex);

BOOL __fastcall SkillsDruidMissileFan(GAME *ptGame, UNIT *hUnit, int nMissile, int nCount, int nLevel, BOOL fFirstAtAim)
{
	MISSILECREATE tCreateMissile;
	int i;

	hUnit->dwFlags0 |= 64;
	if (fFirstAtAim)
	{
		SkillsCreateMissile(ptGame, nMissile, hUnit, nLevel, 0, 0, 0, 0, FALSE);
		nCount--;
	}
	for (i = 0; i < (int)(sizeof(MISSILECREATE) / sizeof(DWORD)); i++)
		((DWORD *)&tCreateMissile)[i] = 0;
	tCreateMissile.dwFlags = 33;
	tCreateMissile.hSource = hUnit;
	tCreateMissile.nX = D2CommonUnitGetX(hUnit);
	tCreateMissile.nY = D2CommonUnitGetY(hUnit);
	tCreateMissile.pfnModify = SkillsDruidModifyPath;
	tCreateMissile.nLevel = nLevel;
	tCreateMissile.eMissile = nMissile;
	if (!SkillsGetTargetSpot(ptGame, hUnit, &tCreateMissile.nDX, &tCreateMissile.nDY))
		return FALSE;
#line 89
	D2ASSERTEXPR(tCreateMissile.nDX && tCreateMissile.nDY);
	for (i = 0; i < nCount; i++)
	{
		tCreateMissile.dwModifyArg = i;
		MissilesCreate(ptGame, &tCreateMissile);
	}
	return TRUE;
}
void __fastcall SkillsDruidModifyPath(UNIT *hMissile, DWORD dwIndex)
{
	void *hPath;
	D2SEED *ptSeed;
	int nRange;
	int nDist;

	if (!hMissile)
		return;
	hPath = hMissile->ptPath;
	ptSeed = &hMissile->tSeed;
	D2CommonSeedSet(ptSeed, D2CommonPathGetTargetXRaw((DWORD)hPath) + dwIndex);
	nRange = D2CommonMissileGetRange(hMissile);
	nRange += D2CommonSeedRand(ptSeed, nRange);
	nDist = nRange;
	if (nRange >= 78)
		nDist = 77;
	D2CommonMissileSetRange(hMissile, nRange);
	D2CommonMissileSetRangeLeft(hMissile, nRange);
	D2CommonMissileSetActivateAt(hMissile, nRange);
	D2CommonPathSetType(hPath, 10);
	D2CommonPathSetDistMax(hPath, nDist);
	D2CommonPathCompute(hPath, hMissile, 0);
}

BOOL __fastcall SkillsTwister(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	int nCount;

	nCount = D2CommonSkillsGetTypeParamOne(240);
	return SkillsDruidMissileFan(ptGame, hUnit, 477, nCount, nLevel, FALSE);
}

BOOL __fastcall SkillsTornado(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	return SkillsDruidMissileFan(ptGame, hUnit, 478, 1, nLevel, FALSE);
}

UNIT *__fastcall SkillsDruidSummonSpirit(GAME *ptGame, UNIT *hUnit, int nLevel, int nSkill, int nClass, int nPetSkill);
BOOL __fastcall SkillsDruidSpiritOfBarbs(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	return SkillsDruidSummonSpirit(ptGame, hUnit, nLevel, 246, 422, 296) != NULL;
}

UNIT *__fastcall SkillsDruidSummonSpirit(GAME *ptGame, UNIT *hUnit, int nLevel, int nSkill, int nClass, int nPetSkill)
{
	SKILLSUMMON tSummon;
	UNIT *hPet;
	int nX;
	int nY;
	int nPetLevel;
	int nSkillLevel;
	int nLife;
	int i;

	hUnit->dwFlags0 |= 64;
	for (i = 0; i < (int)(sizeof(SKILLSUMMON) / sizeof(DWORD)); i++)
		((DWORD *)&tSummon)[i] = 0;
	tSummon.dwFlags = 0;
	tSummon.hOwner = hUnit;
	tSummon.dwClassId = nClass;
	tSummon.dwAiKind = 0;
	tSummon.dwMode = 1;
	tSummon.dwPetType = 13;
	if (!SkillsGetTargetSpot(ptGame, hUnit, &nX, &nY))
		return NULL;
	hPet = SkillsSummon(ptGame, &tSummon);
	if (!hPet)
		return NULL;
	nPetLevel = D2CommonStatsUnitGetValue(hUnit, 12);
	if (nPetLevel <= 0)
		nPetLevel = 1;
	D2CommonStatsUnitSetValue(hPet, 12, nPetLevel);
	D2CommonStatsUnitSetValue(hPet, 45, 100);
	D2CommonStatsUnitSetValue(hPet, 46, 100);
	nSkillLevel = nLevel;
	if (nSkillLevel > 20)
		nSkillLevel = 20;
	if (nPetSkill)
	{
		SkillsSetLevel(hPet, nPetSkill, nSkillLevel, 0);
		SkillsSetCurrent(hPet, FALSE, nPetSkill, -1);
	}
	TargetsAddToList(ptGame, hPet, 0, hUnit->nTargetListNo);
	if (nSkillLevel > 1)
	{
		nLife = D2CommonStatsUnitCalcMaxHp(hPet);
		nLife += (int)D2CommonSkillsGetTypeParamOne(nSkill) * (nPetLevel - 1) * nLife / 100;
		D2CommonStatsUnitSetValue(hPet, 6, nLife);
		D2CommonStatsUnitSetValue(hPet, 7, nLife);
	}
	return hPet;
}

BOOL __fastcall SkillsDruidWolverine(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	return SkillsDruidSummonSpirit(ptGame, hUnit, nLevel, 236, 423, 297) != NULL;
}

static __inline BOOL SkillsDruidAddBiteState(GAME *ptGame, UNIT *hOwner, UNIT *hTarget, int nFrames, int nLevel)
{
	MISSILECREATE tCreate;
	void *hList;
	UNIT *hMissile;
	int nEnd;
	int i;

#line 795
	D2ASSERT(nLevel);
	nEnd = ptGame->nFrame + nFrames;
	if (!D2CommonStatsFindListByState(hTarget, 112))
	{
		hList = (void *)D2CommonStatsAllocList(ptGame->pMemPool, 2, nEnd, hTarget->eType, hTarget->dwId);
		if (hList)
		{
			D2CommonStatsSetListState(hList, 112);
			D2CommonStatsSetListRemoveCallback(hList, SkillsStateRemove);
			D2CommonStatsUnitLinkList(hTarget, hList);
			D2CommonStatsUnitSetActiveStateBit(hTarget, 112, 1);
			EventAdd(ptGame, hTarget, 12, nEnd);
			for (i = 0; i < (int)(sizeof(MISSILECREATE) / sizeof(DWORD)); i++)
				((DWORD *)&tCreate)[i] = 0;
			tCreate.dwFlags = 32768;
			tCreate.eMissile = 515;
			tCreate.hSource = hTarget;
			tCreate.hSpawnLocation = hTarget;
			tCreate.nLevel = nLevel;
			tCreate.nRange = nFrames;
			hMissile = MissilesCreate(ptGame, &tCreate);
			if (hMissile)
			{
				D2CommonMissileSetScratchFirst(hMissile, hOwner->eType);
				D2CommonMissileSetScratchSecond(hMissile, hOwner->dwId);
			}
		}
	}
	return TRUE;
}

BOOL __fastcall SkillsDruidMissileHit(GAME *ptGame, UNIT *hOwner, UNIT *hTarget, int nFrames, int nLevel)
{
	return SkillsDruidAddBiteState(ptGame, hOwner, hTarget, nFrames, nLevel);
}

static __inline void SkillsDruidHit(GAME *ptGame, UNIT *hUnit, UNIT *hTarget, DAMAGE *ptDamage)
{
	ptDamage->wFlags = SUnitDmgHit(ptGame, hUnit, hTarget, 0);
}

BOOL __fastcall SkillsDruidRabiesStart(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	DAMAGE tDamage;
	void *hSkill;
	UNIT *hTarget;

	hSkill = (void *)D2CommonUnitGetSkillThirdCached(hUnit);
	if (!hSkill || !D2CommonStatsGetState(hUnit, UNIT_STATE_WOLF))
		return FALSE;
	hTarget = SUnitGetTarget(ptGame, hUnit);
	if (!hTarget || D2CommonStatsGetState(hTarget, 112))
		return FALSE;
	D2CommonSkillsSetNodeScratchC(hSkill, 0);
	SkillsDruidHit(ptGame, hUnit, hTarget, &tDamage);
	if (!(tDamage.wFlags & 1))
		return FALSE;
	D2CommonSkillsSetNodeScratchC(hSkill, 1);
	return TRUE;
}

BOOL __fastcall SkillsDruidRabies(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	void *hSkill;
	void *hList;
	UNIT *hTarget;
	int nLength;
	int nPoisonLength;

	hSkill = (void *)D2CommonUnitGetSkillThirdCached(hUnit);
	hTarget = SUnitGetTarget(ptGame, hUnit);
	if (!hSkill)
		return FALSE;
	if (!D2CommonSkillsGetNodeScratchC(hSkill))
		return FALSE;
	D2CommonSkillsSetNodeScratchC(hSkill, 0);
	if (!hTarget)
		return FALSE;
	if (D2CommonStatsGetState(hTarget, 112))
	{
		hList = (void *)D2CommonStatsFindListByState(hTarget, 112);
		if (hList)
		{
			D2CommonStatsUnitUnlinkList(hTarget, hList);
			D2CommonStatsListFree(hList);
		}
		D2CommonStatsUnitSetActiveStateBit(hTarget, 112, 0);
	}
	nLength = D2CommonSkillsCalcELenByLevel(238, nLevel);
	SkillsDruidAddBiteState(ptGame, hUnit, hTarget, nLength, nLevel);
	{
		DAMAGE tDamage;
		int i;

		nPoisonLength = nLength;
		if (nPoisonLength < 10)
			nPoisonLength = 10;
		for (i = 0; i < (int)(sizeof(DAMAGE) / sizeof(DWORD)); i++)
			((DWORD *)&tDamage)[i] = 0;
		SkillsElemDamage(hUnit, &tDamage, 238, nLevel);
		tDamage.dwFlags0 = 2;
		tDamage.wFlags = 1;
		tDamage.nPoisonLength = nPoisonLength;
		SUnitDmgHold(ptGame, hUnit, hTarget, &tDamage);
		SUnitDmgDeliver(ptGame, hUnit, hTarget, 0);
		return TRUE;
	}
}

void __fastcall SkillsDruidLifeStateEnd(UNIT *hUnit, DWORD dwState);

void __fastcall SkillsDruidOakSageAffect(GAME *ptGame, UNIT *hTarget, int nLevel)
{
	MONSTATSTXT *ptStats;
	void *hList;
	int nDuration;
	int nPercent;

	hList = (void *)D2CommonStatsFindListByState(hTarget, 149);
	nDuration = D2CommonSkillsGetTypeParamThree(226);
	nPercent = D2CommonSkillsCalcParamOneByLevel(226, nLevel);
	if (hTarget->eType == UNIT_MONSTER && hTarget->dwClassId == 424)
		return;
	if (hTarget->eType == UNIT_MONSTER)
	{
		ptStats = (MONSTATSTXT *)D2CommonMonsterTblsGetStats(hTarget->dwClassId);
		if (ptStats && (ptStats->bIsNPC || !ptStats->bIsAtt))
			return;
	}
	if (!hList)
	{
		hList = (void *)D2CommonStatsAllocList(ptGame->pMemPool, 2, ptGame->nFrame + nDuration, hTarget->eType, hTarget->dwId);
#line 987
		D2ASSERT(hList);
		D2CommonStatsSetListState(hList, 149);
		D2CommonStatsSetListRemoveCallback(hList, SkillsDruidLifeStateEnd);
		D2CommonSkillsSetLifeState(hTarget, hList, nPercent);
	}
	D2CommonStatsSetListEndFrame(hList, nDuration + ptGame->nFrame);
	EventAdd(ptGame, hTarget, 12, nDuration + ptGame->nFrame);
}

void __fastcall SkillsDruidLifeStateEnd(UNIT *hUnit, DWORD dwState)
{
	D2CommonSkillsEndLifeState(hUnit);
}

BOOL __fastcall SkillsDruidOakSage(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	return SkillsDruidSummonSpirit(ptGame, hUnit, nLevel, 226, 424, 298) != NULL;
}

UNIT *__fastcall SkillsDruidSummonVine(GAME *ptGame, UNIT *hUnit, int nLevel, int nSkill, int nClass);

BOOL __fastcall SkillsDruidPoppy(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	return (BOOL)SkillsDruidSummonVine(ptGame, hUnit, nLevel, 222, 425);
}

UNIT *__fastcall SkillsDruidSummonVine(GAME *ptGame, UNIT *hUnit, int nLevel, int nSkill, int nClass)
{
	SKILLSUMMON tSummon;
	UNIT *hPet;
	int nLife;
	int i;

	hUnit->dwFlags0 |= 64;
	for (i = 0; i < (int)(sizeof(SKILLSUMMON) / sizeof(DWORD)); i++)
		((DWORD *)&tSummon)[i] = 0;
	tSummon.dwFlags = 0;
	tSummon.hOwner = hUnit;
	tSummon.dwClassId = nClass;
	tSummon.dwAiKind = 0;
	tSummon.dwMode = 8;
	tSummon.dwPetType = 14;
	hPet = SkillsSummon(ptGame, &tSummon);
	if (hPet)
	{
		if (nLevel > 1)
		{
			nLife = D2CommonStatsUnitCalcMaxHp(hPet);
			nLife += (int)D2CommonSkillsGetTypeParamThree(nSkill) * (nLevel - 1) * nLife / 100;
			D2CommonStatsUnitSetValue(hPet, 7, nLife);
			D2CommonStatsUnitSetValue(hPet, 6, nLife);
		}
		TargetsAddToList(ptGame, hPet, 0, hUnit->nTargetListNo);
		D2CommonStatsUnitSetActiveStateBit(hPet, 150, 1);
		D2CommonSkillsSetSkillLevel(hPet, 294, nLevel, 0);
		if (nClass >= 426 && nClass <= 427)
			D2CommonSkillsSetSkillLevel(hPet, 307, nLevel, 0);
	}
	return hPet;
}

BOOL __fastcall SkillsDruidCarrionVine(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	return (BOOL)SkillsDruidSummonVine(ptGame, hUnit, nLevel, 231, 426);
}

BOOL __fastcall SkillsDruidSolarCreeper(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	return (BOOL)SkillsDruidSummonVine(ptGame, hUnit, nLevel, 241, 427);
}

BOOL __fastcall SkillsDruidHunger(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	DAMAGE tDamage;
	UNIT *hTarget;
	int nLifeDrain;
	int nManaDrain;
	int nPercent;
	int nToHit;
	int i;

	hTarget = SUnitGetTarget(ptGame, hUnit);
	nLifeDrain = D2CommonSkillsCalcCurveParamOne(nLevel, 242);
	nManaDrain = D2CommonSkillsCalcCurveParamThree(nLevel, 242);
	nPercent = D2CommonSkillsGetTypeParamFive(242);
	nToHit = D2CommonSkillsCalcToHitByLevel(242, nLevel);
	hUnit->dwFlags0 |= 64;
	if (!hTarget)
		return FALSE;
	for (i = 0; i < (int)(sizeof(DAMAGE) / sizeof(DWORD)); i++)
		((DWORD *)&tDamage)[i] = 0;
	tDamage.wFlags = SUnitDmgHit(ptGame, hUnit, hTarget, nToHit);
	if (tDamage.wFlags & 1)
	{
		tDamage.nPhysicalDamage = SUnitDmgRollDamage(hUnit, TRUE, 0, 0, 0, 0);
		tDamage.nPhysicalDamage += tDamage.nPhysicalDamage * nPercent / 100;
		tDamage.dwFlags0 |= 1;
		tDamage.nLifeDrain += nLifeDrain;
		tDamage.nManaDrain += nManaDrain;
		SUnitDmgHold(ptGame, hUnit, hTarget, &tDamage);
		SUnitDmgDeliver(ptGame, hUnit, hTarget, 0);
	}
	return TRUE;
}

BOOL __fastcall SkillsDruidShockWave(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	MISSILECREATE tCreate;
	int nX;
	int nY;
	int nDX;
	int nDY;
	int i;

	hUnit->dwFlags0 |= 64;
	if (!SkillsGetTargetSpot(ptGame, hUnit, &nX, &nY))
		return FALSE;
	nDX = nX - D2CommonUnitGetX(hUnit);
	nDY = nY - D2CommonUnitGetY(hUnit);
	SkillsStepLengthen(&nDX, &nDY);
	SkillsStepTurn(&nDX, &nDY);
	nX -= 2 * nDX;
	nY -= 2 * nDY;
	for (i = 0; i < (int)(sizeof(MISSILECREATE) / sizeof(DWORD)); i++)
		((DWORD *)&tCreate)[i] = 0;
	tCreate.hSource = hUnit;
	tCreate.hSpawnLocation = hUnit;
	tCreate.dwFlags = 32;
	tCreate.nLevel = nLevel;
	tCreate.eMissile = 511;
	for (i = 5; i; i--)
	{
		tCreate.nDX = nX;
		tCreate.nDY = nY;
		MissilesCreate(ptGame, &tCreate);
		nX += nDX;
		nY += nDY;
	}
	return TRUE;
}

extern int SkillsDruidArcticMissile(UNIT *hUnit); __inline int SkillsDruidArcticMissile(UNIT *hUnit)
{
	if (hUnit->eType == UNIT_PLAYER)
		return 459;
	if (hUnit->eType == UNIT_MONSTER)
	{
		switch (D2CommonMonsterUnitGetTypeLocalIndex(hUnit))
		{
		case 501:
		case 526:
			return 493;
		}
	}
	return 459;
}

BOOL __fastcall SkillsDruidArcticBlastStart(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	if (!D2CommonStatsGetState(hUnit, 12) && !SkillsSpendMana(hUnit, D2CommonSkillsGetTypeParamThree(230) << 8))
		return FALSE;
	return SkillsSorInfernoStart(ptGame, hUnit, 230, nLevel, SkillsDruidArcticMissile(hUnit));
}

BOOL __fastcall SkillsDruidArcticBlast(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	return SkillsInferno(ptGame, hUnit, 230, nLevel, SkillsDruidArcticMissile(hUnit));
}

void __fastcall SUnitDmgSkillDamage(UNIT *hUnit, int nSkill, int nLevel, DAMAGE *ptDamage, int nPercent, int nAdd);

BOOL __fastcall SkillsDruidFireClawsStart(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	DAMAGE tDamage;
	void *hSkill;
	UNIT *hTarget;
	int nToHit;
	int i;

	hSkill = (void *)D2CommonUnitGetSkillThirdCached(hUnit);
	hTarget = SUnitGetTarget(ptGame, hUnit);
	if (!hTarget || !hSkill || !D2CommonSkillsGetNodeTypeRecord(hSkill))
		return FALSE;
	D2CommonSkillsSetNodeFlags(hSkill, 8);
	nToHit = D2CommonSkillsCalcToHitByLevel(239, nLevel);
	for (i = 0; i < (int)(sizeof(DAMAGE) / sizeof(DWORD)); i++)
		((DWORD *)&tDamage)[i] = 0;
	tDamage.wFlags = SUnitDmgHit(ptGame, hUnit, hTarget, nToHit);
	if (tDamage.wFlags & 1)
		SUnitDmgSkillDamage(hUnit, 239, nLevel, &tDamage, 0, 0);
	SUnitDmgHold(ptGame, hUnit, hTarget, &tDamage);
	return TRUE;
}

BOOL __fastcall SkillsEruption(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	SkillsCreateMissileAt(ptGame, hUnit, nLevel, 461, 0, 0);
	hUnit->dwFlags0 |= 64;
	return TRUE;
}

BOOL __fastcall SkillsDruidCycloneArmor(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	void *hList;
	int nAbsorb;

	nAbsorb = D2CommonSkillsCalcParamOneByLevel(235, nLevel) << 8;
	hUnit->dwFlags0 |= 64;
	D2CommonUnitRoomAddToChangedList(hUnit);
	hList = (void *)D2CommonStatsFindListByState(hUnit, 151);
	if (!hList)
	{
		hList = (void *)D2CommonStatsAllocList(ptGame->pMemPool, 0, 0, hUnit->eType, hUnit->dwId);
		D2CommonStatsSetListState(hList, 151);
		D2CommonStatsUnitLinkList(hUnit, hList);
		D2CommonStatsUnitSetActiveStateBit(hUnit, 151, 1);
	}
	else
		D2CommonStatsUnitSetActiveStateValue(hUnit, 151, 1);
	D2CommonStatsListSetValueB(hList, 132, nAbsorb);
	D2CommonStatsListSetValueB(hList, 133, nAbsorb);
	return TRUE;
}

void __fastcall SkillsCycloneArmorAbsorb(UNIT *hUnit, DAMAGE *ptDamage)
{
	void *hList;
	int nAbsorb;

	hList = (void *)D2CommonStatsFindListByState(hUnit, 151);
#line 1493
	D2WARN(hList);
	nAbsorb = D2CommonStatsListGetValueA(hList, 132);
	if (nAbsorb)
	{
		if (ptDamage->nFireDamage)
		{
			if (nAbsorb <= ptDamage->nFireDamage)
			{
				ptDamage->nFireDamage -= nAbsorb;
				nAbsorb = 0;
			}
			else
			{
				nAbsorb -= ptDamage->nFireDamage;
				ptDamage->nFireDamage = 0;
			}
		}
		if (ptDamage->nColdDamage)
		{
			if (nAbsorb <= ptDamage->nColdDamage)
			{
				ptDamage->nColdDamage -= nAbsorb;
				nAbsorb = 0;
			}
			else
			{
				nAbsorb -= ptDamage->nColdDamage;
				ptDamage->nColdDamage = 0;
			}
		}
		if (ptDamage->nLightningDamage)
		{
			if (nAbsorb <= ptDamage->nLightningDamage)
			{
				ptDamage->nLightningDamage -= nAbsorb;
				nAbsorb = 0;
			}
			else
			{
				nAbsorb -= ptDamage->nLightningDamage;
				ptDamage->nLightningDamage = 0;
			}
		}
		D2CommonStatsListSetValueB(hList, 132, nAbsorb);
		if (nAbsorb)
		{
			D2CommonStatsUnitSetActiveStateValue(hUnit, 151, 1);
			return;
		}
	}
	D2CommonStatsUnitSetActiveStateBit(hUnit, 151, 0);
	D2CommonStatsUnitUnlinkList(hUnit, hList);
	D2CommonStatsListFree(hList);
}

BOOL __fastcall SkillsDruidFeralRageStart(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	DAMAGE tDamage;
	void *hSkill;
	UNIT *hTarget;
	int nPercent;
	int i;

	nPercent = D2CommonSkillsCalcParamFiveByLevel(232, nLevel);
	hTarget = SUnitGetTarget(ptGame, hUnit);
	if (!hTarget)
		return FALSE;
	hSkill = (void *)D2CommonUnitGetSkillThirdCached(hUnit);
	for (i = 0; i < (int)(sizeof(DAMAGE) / sizeof(DWORD)); i++)
		((DWORD *)&tDamage)[i] = 0;
	tDamage.wFlags = SUnitDmgHit(ptGame, hUnit, hTarget, D2CommonSkillsCalcToHitByLevel(232, nLevel));
	tDamage.dwDamagePercent = nPercent;
	SUnitDmgHold(ptGame, hUnit, hTarget, &tDamage);
	if (hSkill)
	{
		if (tDamage.wFlags & 1)
		{
			D2CommonSkillsSetNodeScratchC(hSkill, 1);
			return TRUE;
		}
		D2CommonSkillsSetNodeScratchC(hSkill, 0);
	}
	return TRUE;
}

void __fastcall SkillsDruidCharge(GAME *ptGame, UNIT *hUnit, int nSkill, int nState, int nDuration, int nLevel, PFNDRUIDCHARGE pfnApply);
void __fastcall SkillsDruidFeralRageApply(void *hList, int nLevel, int nCount);
BOOL __fastcall SkillsDruidFeralRage(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	UNIT *hTarget;
	int nDuration;

	hTarget = SUnitGetTarget(ptGame, hUnit);
	nDuration = D2CommonSkillsGetTypeParamOne(232);
	hUnit->dwFlags0 |= 64;
	if (hTarget)
		SUnitDmgDeliver(ptGame, hUnit, hTarget, 0);
	SkillsDruidCharge(ptGame, hUnit, 232, 120, nDuration, nLevel, SkillsDruidFeralRageApply);
	return TRUE;
}

void __fastcall SkillsDruidCharge(GAME *ptGame, UNIT *hUnit, int nSkill, int nState, int nDuration, int nLevel, PFNDRUIDCHARGE pfnApply)
{
	void *hSkill;
	void *hList;
	int nEnd;
	int nMax;
	int nCount;

	hSkill = (void *)D2CommonUnitGetSkillThirdCached(hUnit);
	if (!hSkill || (int)D2CommonSkillsGetNodeType(hSkill) != nSkill || !D2CommonSkillsGetNodeScratchC(hSkill))
		return;
	hList = (void *)D2CommonStatsFindListByState(hUnit, nState);
	nEnd = ptGame->nFrame + nDuration;
	if (!hList)
	{
		hList = (void *)D2CommonStatsAllocList(ptGame->pMemPool, 2, nEnd, hUnit->eType, hUnit->dwId);
		if (!hList)
			return;
		D2CommonStatsSetListState(hList, nState);
		D2CommonStatsSetListRemoveCallback(hList, SkillsFrenzyStateEnd);
		D2CommonStatsUnitLinkList(hUnit, hList);
		D2CommonStatsUnitSetActiveStateBit(hUnit, nState, 1);
	}
	D2CommonStatsSetListEndFrame(hList, nEnd);
	EventAdd(ptGame, hUnit, 12, nEnd);
	D2CommonStatsUnitSetActiveStateValue(hUnit, nState, 1);
	nMax = D2CommonSkillsCalcMaulValue(nLevel);
	nCount = D2CommonStatsListGetValueA(hList, 169) + 1;
	if (nMax >= nCount)
		nMax = nCount;
	D2CommonStatsListSetValueB(hList, 169, nMax);
	if (pfnApply)
		pfnApply(hList, nLevel, nMax);
	D2CommonUnitUpdateAnimRate(hUnit);
}

void __fastcall SkillsDruidFeralRageApply(void *hList, int nLevel, int nCount)
{
	int nValue;

	nValue = D2CommonSkillsGetTypeParamTwo(232) * nCount;
	D2CommonStatsListSetValueB(hList, 67, D2CommonSkillsCalcCurveParamThree(nCount, 232));
	D2CommonStatsListSetValueB(hList, 60, nValue);
	D2CommonStatsListSetValueB(hList, 61, nValue);
}

BOOL __fastcall SkillsDruidMaulStart(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	DAMAGE tDamage;
	void *hSkill;
	UNIT *hTarget;
	int i;

	hTarget = SUnitGetTarget(ptGame, hUnit);
	if (!hTarget)
		return FALSE;
	hSkill = (void *)D2CommonUnitGetSkillThirdCached(hUnit);
	for (i = 0; i < (int)(sizeof(DAMAGE) / sizeof(DWORD)); i++)
		((DWORD *)&tDamage)[i] = 0;
	tDamage.wFlags = SUnitDmgHit(ptGame, hUnit, hTarget, D2CommonSkillsCalcToHitByLevel(233, nLevel));
	tDamage.dwDamagePercent = 0;
	SUnitDmgHold(ptGame, hUnit, hTarget, &tDamage);
	if (hSkill)
	{
		if (tDamage.wFlags & 1)
		{
			D2CommonSkillsSetNodeScratchC(hSkill, 1);
			return TRUE;
		}
		D2CommonSkillsSetNodeScratchC(hSkill, 0);
	}
	return TRUE;
}

void __fastcall SkillsDruidMaulApply(void *hList, int nLevel, int nCount);
BOOL __fastcall SkillsDruidMaul(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	UNIT *hTarget;
	int nDuration;

	hUnit->dwFlags0 |= 64;
	hTarget = SUnitGetTarget(ptGame, hUnit);
	if (hTarget)
		SUnitDmgDeliver(ptGame, hUnit, hTarget, 0);
	nDuration = D2CommonSkillsGetTypeParamFour(233);
#line 1719
	D2ASSERT(nDuration);
	SkillsDruidCharge(ptGame, hUnit, 233, 117, nDuration, nLevel, SkillsDruidMaulApply);
	return TRUE;
}

void __fastcall SkillsDruidMaulApply(void *hList, int nLevel, int nCount)
{
	D2CommonStatsListSetValueB(hList, 25, D2CommonSkillsGetTypeParamThree(233) * nCount);
	D2CommonStatsListSetValueB(hList, 66, D2CommonSkillsCalcCurveParamFive(nCount, 233));
}

void __fastcall SUnitMsgSkillEvent(UNIT *hUnit, UNIT *hTarget, WORD wSkill, WORD wLevel, DWORD dwSeed, DWORD dwArg4, BYTE bCharges);
BOOL __fastcall SkillsVolcano(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	MISSILECREATE tCreate;
	UNIT *hMissile;
	BYTE bSeed;
	int nX;
	int nY;
	int i;

	if (!SkillsTargetSpotIsFree(ptGame, hUnit, 479))
		return FALSE;
	SkillsGetTargetSpot(ptGame, hUnit, &nX, &nY);
	bSeed = (BYTE)D2CommonSeedRand(&hUnit->tSeed, 256);
	for (i = 0; i < (int)(sizeof(MISSILECREATE) / sizeof(DWORD)); i++)
		((DWORD *)&tCreate)[i] = 0;
	tCreate.dwFlags = 1;
	tCreate.hSource = hUnit;
	tCreate.nX = nX;
	tCreate.nY = nY;
	tCreate.nLevel = nLevel;
	tCreate.eMissile = 479;
	hMissile = MissilesCreate(ptGame, &tCreate);
	if (hMissile)
	{
		D2CommonMissileSetScratchFirst(hMissile, bSeed);
		SUnitMsgSkillEvent(hUnit, NULL, 244, nLevel, nX, nY, bSeed);
	}
	hUnit->dwFlags0 |= 64;
	return TRUE;
}

BOOL __fastcall SkillsDruidArmageddon(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	void *hList;
	void *hSkill;
	DWORD dwSeed;
	int nEnd;

	hList = (void *)D2CommonStatsFindListByState(hUnit, 145);
	hSkill = (void *)D2CommonSkillsFindByKeyAnyItem(hUnit, 249);
	dwSeed = D2CommonSeedRand(&hUnit->tSeed, 1000000);
	nEnd = ptGame->nFrame;
#line 1789
	D2ASSERT(hSkill);
	hUnit->dwFlags0 |= 64;
	nEnd += D2CommonSkillsCalcParamOneByLevel(249, nLevel);
	if (!hList)
	{
		hList = (void *)D2CommonStatsAllocList(ptGame->pMemPool, 2, nEnd, hUnit->eType, hUnit->dwId);
		if (!hList)
			return FALSE;
		D2CommonStatsSetListState(hList, 145);
		D2CommonStatsSetListRemoveCallback(hList, SkillsStateRemove);
		D2CommonStatsUnitLinkList(hUnit, hList);
		D2CommonStatsUnitSetActiveStateBit(hUnit, 145, 1);
	}
	D2CommonStatsSetListEndFrame(hList, nEnd);
	EventAdd(ptGame, hUnit, 12, nEnd);
	EventRemoveByType(ptGame, hUnit, 5);
	EventAddPersistent(ptGame, hUnit, 5);
	D2CommonSkillsSetNodeScratchC(hSkill, dwSeed);
	SUnitMsgSkillEvent(hUnit, NULL, 249, nLevel, dwSeed, 0, 0);
	return TRUE;
}
BOOL __fastcall SkillsDruidHurricane(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	void *hList;
	int nEnd;

	hList = (void *)D2CommonStatsFindListByState(hUnit, 144);
	nEnd = ptGame->nFrame;
	hUnit->dwFlags0 |= 64;
	nEnd += D2CommonSkillsCalcParamOneByLevel(250, nLevel);
	if (!hList)
	{
		hList = (void *)D2CommonStatsAllocList(ptGame->pMemPool, 2, nEnd, hUnit->eType, hUnit->dwId);
		if (!hList)
			return FALSE;
		D2CommonStatsSetListState(hList, 144);
		D2CommonStatsSetListRemoveCallback(hList, SkillsStateRemove);
		D2CommonStatsUnitLinkList(hUnit, hList);
		D2CommonStatsUnitSetActiveStateBit(hUnit, 144, 1);
	}
	D2CommonStatsSetListEndFrame(hList, nEnd);
	EventAdd(ptGame, hUnit, 12, nEnd);
	EventRemoveByType(ptGame, hUnit, 5);
	EventAddPersistent(ptGame, hUnit, 5);
	return TRUE;
}

void __fastcall SkillsHurricaneStep(GAME *ptGame, UNIT *hUnit)
{
	UNITFINDARGS tArgs;
	UNITFINDDATA tFind;
	DAMAGE tDamage;
	DAMAGE tCopy;
	void *hRoom;
	int nRadius;
	int nLevel;
	int nX;
	int nY;
	int i;

	nRadius = D2CommonSkillsGetTypeParamThree(250);
	if (ptGame->nFrame % (int)D2CommonSkillsGetTypeParamFour(250))
		return;
	nLevel = D2CommonSkillsCalcNodeLevel(hUnit, D2CommonSkillsFindByKeyAnyItem(hUnit, 250), 1);
	nX = D2CommonUnitGetX(hUnit);
	nY = D2CommonUnitGetY(hUnit);
	hRoom = (void *)D2CommonUnitGetPathRoom(hUnit);
	for (i = 0; i < (int)(sizeof(UNITFINDARGS) / sizeof(DWORD)); i++)
		((DWORD *)&tArgs)[i] = 0;
	tArgs.dwFlags = 1923;
	tArgs.nX = nX;
	tArgs.nY = nY;
	tArgs.nDistance = nRadius;
	tArgs.pFieldPair = (void *)D2CommonFieldTblsAllocPair();
	D2CommonFieldTblsSetPair(tArgs.pFieldPair, nX, nY);
	D2CommonUnitFindsInit(ptGame->pMemPool, &tFind, hRoom, nX, nY, nRadius, 0, &tArgs);
	D2CommonUnitFindsFindUnits(&tFind);
	D2CommonFieldTblsFreePair(tArgs.pFieldPair);
	for (i = 0; i < (int)(sizeof(DAMAGE) / sizeof(DWORD)); i++)
		((DWORD *)&tDamage)[i] = 0;
	SkillsPhysDamage(hUnit, &tDamage, 250, nLevel);
	SkillsElemDamage(hUnit, &tDamage, 250, nLevel);
	tDamage.wFlags = 1;
	for (i = 0; i < tFind.nNumUnits; i++)
	{
		if (SUnitIsHostile(ptGame, hUnit, tFind.phUnitsArray[i]))
		{
			tCopy = tDamage;
			SUnitDmgApply(ptGame, hUnit, tFind.phUnitsArray[i], TRUE, &tCopy);
			SUnitDmgReact(ptGame, hUnit, tFind.phUnitsArray[i], &tCopy);
		}
	}
	D2CommonUnitFindsFreeArray(&tFind);
}

void __fastcall SkillsArmageddonStep(GAME *ptGame, UNIT *hUnit)
{
	D2SEED *ptSeed;
	void *hSkill;
	void *hRoom;
	void *hDest;
	int nRadius;
	int nLevel;
	int nX;
	int nY;

	ptSeed = &hUnit->tSeed;
	hSkill = (void *)D2CommonSkillsFindByKeyAnyItem(hUnit, 249);
	hRoom = (void *)D2CommonUnitGetPathRoom(hUnit);
	nRadius = D2CommonSkillsGetTypeParamThree(249);
	nLevel = D2CommonSkillsCalcNodeLevel(hUnit, hSkill, 1);
	if (D2CommonDungeonRoomIsTown(hRoom) || !hSkill || !ptSeed)
		return;
	if (ptGame->nFrame % (int)D2CommonSkillsGetTypeParamFour(249))
		return;
	D2CommonSeedSet(ptSeed, D2CommonSkillsGetNodeScratchC(hSkill));
	D2CommonSkillsSetNodeScratchC(hSkill, D2CommonSeedRand(ptSeed, 1000000));
	nX = nRadius - D2CommonSeedRand(ptSeed, nRadius * 2) + D2CommonUnitGetX(hUnit);
	nY = nRadius - D2CommonSeedRand(ptSeed, nRadius * 2) + D2CommonUnitGetY(hUnit);
	if (!D2CommonSkillsAddFieldB(nX, nY, hUnit, 2053))
		return;
	hDest = D2CommonDungeonFindRoomGame(hRoom, nX, nY);
	if (!hDest || D2CommonCollisnTestPoint(hDest, nX, nY, 1))
		return;
	SkillsCreateMissileAt(ptGame, hUnit, nLevel, 577, nX, nY);
}

static SKILLCHART sgptSkillChart[NUM_DRUID_SKILLS] =
{
	{ NULL, SkillsDruidRaven, SKILLCHART_NOMISSILE },
	{ NULL, SkillsDruidPoppy, SKILLCHART_NOMISSILE },
	{ NULL, SkillsDruidWerewolf, SKILLCHART_NOMISSILE },
	{ NULL, NULL, SKILLCHART_NOMISSILE },
	{ NULL, SkillsFirestorm, SKILLCHART_NOMISSILE },
	{ NULL, SkillsDruidOakSage, SKILLCHART_NOMISSILE },
	{ NULL, SkillsDruidSpiritWolf, SKILLCHART_NOMISSILE },
	{ NULL, SkillsDruidWerebear, SKILLCHART_NOMISSILE },
	{ NULL, NULL, 453 },
	{ SkillsDruidArcticBlastStart, SkillsDruidArcticBlast, SKILLCHART_NOMISSILE },
	{ NULL, SkillsDruidCarrionVine, SKILLCHART_NOMISSILE },
	{ SkillsDruidFeralRageStart, SkillsDruidFeralRage, SKILLCHART_NOMISSILE },
	{ SkillsDruidMaulStart, SkillsDruidMaul, SKILLCHART_NOMISSILE },
	{ NULL, SkillsEruption, SKILLCHART_NOMISSILE },
	{ NULL, SkillsDruidCycloneArmor, SKILLCHART_NOMISSILE },
	{ NULL, SkillsDruidWolverine, SKILLCHART_NOMISSILE },
	{ NULL, SkillsDruidDireWolf, SKILLCHART_NOMISSILE },
	{ SkillsDruidRabiesStart, SkillsDruidRabies, SKILLCHART_NOMISSILE },
	{ SkillsDruidFireClawsStart, SkillsUseHit, SKILLCHART_NOMISSILE },
	{ NULL, SkillsTwister, SKILLCHART_NOMISSILE },
	{ NULL, SkillsDruidSolarCreeper, SKILLCHART_NOMISSILE },
	{ NULL, SkillsDruidHunger, SKILLCHART_NOMISSILE },
	{ NULL, SkillsDruidShockWave, SKILLCHART_NOMISSILE },
	{ NULL, SkillsVolcano, SKILLCHART_NOMISSILE },
	{ NULL, SkillsTornado, SKILLCHART_NOMISSILE },
	{ NULL, SkillsDruidSpiritOfBarbs, SKILLCHART_NOMISSILE },
	{ NULL, SkillsDruidGrizzly, SKILLCHART_NOMISSILE },
	{ SkillsZealStart, SkillsZeal, SKILLCHART_NOMISSILE },
	{ NULL, SkillsDruidArmageddon, SKILLCHART_NOMISSILE },
	{ NULL, SkillsDruidHurricane, SKILLCHART_NOMISSILE },
};
BOOL __fastcall SkillsDruidStart(GAME *ptGame, UNIT *hUnit, int nSkillId, int nLevel)
{
#line 2066
	D2ASSERT(nSkillId >= SKILL_DRUID_START);
#line 2067
	D2ASSERT(nSkillId - SKILL_DRUID_START < NUM_DRUID_SKILLS);
	if (!SkillsHasMana(hUnit))
		return FALSE;
	if (sgptSkillChart[nSkillId - SKILL_DRUID_START].pfnStart)
	{
		if (sgptSkillChart[nSkillId - SKILL_DRUID_START].pfnStart(ptGame, hUnit, nLevel))
			SkillsUseMana(ptGame, hUnit);
		else
			return FALSE;
	}
	return TRUE;
}

BOOL __fastcall SkillsDruidUse(GAME *ptGame, UNIT *hUnit, int nSkillId, int nLevel)
{
	MISSILESTXT *ptMissilesTxt;
	int nDruidSkillId;

	nDruidSkillId = nSkillId - SKILL_DRUID_START;
#line 2094
	D2ASSERT(nDruidSkillId >= 0);
#line 2095
	D2ASSERT(nDruidSkillId < NUM_DRUID_SKILLS);
	if (sgptSkillChart[nDruidSkillId].pfnUse)
	{
		if (sgptSkillChart[nDruidSkillId].pfnUse(ptGame, hUnit, nLevel))
		{
			if (!sgptSkillChart[nDruidSkillId].pfnStart)
				SkillsUseMana(ptGame, hUnit);
		}
		else
			return FALSE;
	}
	if (sgptSkillChart[nDruidSkillId].nMissile != SKILLCHART_NOMISSILE)
	{
		ptMissilesTxt = (MISSILESTXT *)D2CommonMissileTblsGetMissile(sgptSkillChart[nDruidSkillId].nMissile);
		hUnit->dwFlags0 |= 64;
		SkillsCreateMissile(ptGame, sgptSkillChart[nDruidSkillId].nMissile, hUnit, nLevel, 0, 0, 0, 0, ptMissilesTxt->Qty);
		if (!sgptSkillChart[nDruidSkillId].pfnStart)
			SkillsUseMana(ptGame, hUnit);
	}
	return TRUE;
}
