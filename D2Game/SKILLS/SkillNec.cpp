/* The statement logic of all functions follows redivivus (https://github.com/jaenster/redivivus), MIT License, Copyright (c) 2026 the Redivivus contributors; licence text: LICENSE-redivivus. */
#define D2_THIS_FILE "C:\\projects\\D2\\head\\Diablo2\\Source\\D2Game\\SKILLS\\SkillNec.cpp"
#include "../D2game.h"
#include "D2Macros.h"
#include "MinMax.h"
#include "../AI/AiGeneral.h"
#include "../AI/AiThink.h"
#include "../GAME/Event.h"
#include "../GAME/SCmd.h"
#include "../GAME/Targets.h"
#include "../ITEMS/ItemMode.h"
#include "../MISSILES/Missiles.h"
#include "../MISSILES/MissMode.h"
#include "../MONSTER/MonsterAI.h"
#include "../MONSTER/MonsterMode.h"
#include "../MONSTER/MonsterUnique.h"
#include "../PLAYER/PlayerPets.h"
#include "../UNIT/SUnit.h"
#include "../UNIT/SUnitDmg.h"
#include "../UNIT/SUnitEvent.h"
#include "SkillAss.h"
#include "SkillNec.h"
#include "Skills.h"
#include "../AI/AiUtil.h"
#include "../MONSTER/Monster.h"

#define NUM_NECROMANCER_SKILLS	30
#define StatsGetState(hUnit, nState) \
	StatsGetState((hUnit), (nState))
#define NUM_SKELETON_LOOKS		11

#define PetsAdd(ptGame, hOwner, hPet, nType, nMax) ((void(__fastcall *)(GAME *, UNIT *, UNIT *, int, int))PlayerPetsAdd)(ptGame, hOwner, hPet, nType, nMax)

struct MONLEVELVALUES
{
	int nMinLife;
	int nMaxLife;
	int anOther[12];
};
typedef struct MONLEVELVALUES MONLEVELVALUES;

static __inline BOOL SkillsNecIsRealm(GAME *ptGame)
{
	return ptGame->bGameType != 0 || ptGame->fLadder != 0;
}

void SkillsNecPaladinPenalty(GAME *ptGame, UNIT *hUnit)
{
	DAMAGE tDamage;
	int nMax;

	if (UnitGetType(hUnit) == UNIT_PLAYER && UnitGetClass(hUnit) == PLRCLASS_PALADIN)
	{
		nMax = StatsUnitCalcMaxHp(hUnit);
		memset(&tDamage, 0, sizeof(tDamage));
		tDamage.dwFlags0 |= 4096;
		tDamage.wFlags |= 4;
		tDamage.nPhysicalDamage = nMax / 8;
		tDamage.nTotalDamage = nMax / 8;
		SUnitDmgApply(ptGame, hUnit, hUnit, FALSE, &tDamage);
		SUnitDmgReact(ptGame, hUnit, hUnit, &tDamage);
	}
}

static __inline int SkillsNecCurseLength(BYTE bDifficulty, int nLength)
{
	DIFFICULTYLEVELSTXT *ptLevel;

	ptLevel = DataTblsGetDifficultyLevel(bDifficulty);
	if (ptLevel && ptLevel->AiCurseDivisor)
		return nLength / ptLevel->AiCurseDivisor;
	return nLength;
}

static __inline DWORD SkillsNecReadMonFlag(int nClass, int nFlag)
{
	MONSTATS2TXT *ptStats2;

	ptStats2 = MonStats2GetRec(nClass);
	if (ptStats2 == NULL)
		return 0;
	return ptStats2->abFlags[nFlag >> 3] & gdwBitMasks[nFlag & 7];
}

static __inline DWORD SkillsNecReadMonMode(int nClass, int nMode)
{
	MONSTATS2TXT *ptStats2;

	ptStats2 = MonStats2GetRec(nClass);
	if (ptStats2 == NULL)
		return 0;
	return ptStats2->abModes[nMode >> 3] & gdwBitMasks[nMode & 7];
}

BOOL __fastcall SkillsRaiseStart(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel)
{
	UNIT *hCorpse;

	hCorpse = SUnitGetTarget(ptGame, hUnit);
	if (hCorpse == NULL)
		return FALSE;
	if (DungeonRoomIsTown(UnitGetPathRoom(hCorpse)))
		return FALSE;
	return SkillsUnitTestGuardF(hCorpse, 0);
}

BOOL __fastcall SkillsPoisonDaggerStart(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel)
{
	DAMAGE tDamage;
	SKILLSTXT *ptSkill;
	UNIT *hTarget;
	BYTE bScale;

	hTarget = SUnitGetTarget(ptGame, hUnit);
	if (hTarget == NULL)
		return FALSE;
	if (DungeonRoomIsTown(UnitGetPathRoom(hTarget)))
		return FALSE;
	ptSkill = SkillsGetRec(nSkill);
	if (ptSkill == NULL)
		return FALSE;
	memset(&tDamage, 0, sizeof(tDamage));
	tDamage.wFlags = SUnitDmgHit(ptGame, hUnit, hTarget, SkillsCalcToHitByLevel(hUnit, nSkill, nLevel), 0);
	if (tDamage.wFlags & 1)
	{
		tDamage.dwDamagePercent = SkillsCalcSkillsFormula(hUnit, ptSkill->calc[0], nSkill, nLevel);
		if (ptSkill->EType > 0)
		{
			tDamage.nConvPercent = SkillsCalcSkillsFormula(hUnit, ptSkill->calc[3], nSkill, nLevel);
			if (tDamage.nConvPercent > 0)
				tDamage.bConvType = ptSkill->EType;
			SkillsElemDamage(hUnit, &tDamage, nSkill, nLevel);
		}
	}
	bScale = ptSkill->SrcDam;
	if (!bScale)
		bScale = 128;
	SUnitDmgHold(ptGame, hUnit, hTarget, &tDamage, bScale);
	return TRUE;
}

BOOL __fastcall SkillsCorpseExplosionStart(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel)
{
	UNIT *hCorpse;

	hCorpse = SUnitGetTarget(ptGame, hUnit);
	if (hCorpse == NULL)
		return FALSE;
	if (DungeonRoomIsTown(UnitGetPathRoom(hCorpse)))
		return FALSE;
	return SkillsUnitTestGuardB(hCorpse);
}

BOOL SkillsAttractTest(GAME *ptGame, UNIT *hUnit, UNIT *hTarget)
{
	if (hTarget == NULL)
		return FALSE;
	if (StatsUnitGetAlignment(hTarget))
		return FALSE;
	if (!SkillsCanBeAffected(hTarget, 19))
		return FALSE;
	if (SUnitIsDead(hTarget))
		return FALSE;
	if (DungeonRoomIsTown(UnitGetPathRoom(hTarget)))
		return FALSE;
	if (!SUnitIsHostile(ptGame, hUnit, hTarget))
		return FALSE;
	return TRUE;
}

BOOL __fastcall SkillsNecAllowStart(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel)
{
	return TRUE;
}

BOOL __fastcall SkillsBonePrisonStart(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel)
{
	UNIT *hTarget;

	hTarget = SUnitGetTarget(ptGame, hUnit);
	if (hTarget == NULL)
		return FALSE;
	return !DungeonRoomIsTown(UnitGetPathRoom(hTarget));
}

BOOL __fastcall SkillsIronGolemStart(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel)
{
	UNIT *hItem;

	hItem = SUnitGetTarget(ptGame, hUnit);
	if (hItem == NULL)
		return FALSE;
	if (UnitGetType(hItem) != UNIT_ITEM)
		return FALSE;
	if (UnitGetMode(hItem) != ITEMMODE_ONGROUND)
		return FALSE;
	if (!ITEMSTestTypeBitfieldSecondBit(UnitGetClass(hItem)))
		return FALSE;
#line 256
	if (!ITEMSDataTestFlagsDebug(hItem, ITEMFLAG_IDENTIFIED, __LINE__, D2_THIS_FILE))
		return FALSE;
	return !StatsTestModifying(hItem, 0);
}

BOOL __fastcall SkillsReviveStart(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel)
{
	UNIT *hCorpse;

	hCorpse = SUnitGetTarget(ptGame, hUnit);
	if (hCorpse == NULL)
		return FALSE;
	if (UnitGetType(hCorpse) != UNIT_MONSTER)
		return FALSE;
	if (!SkillsNecReadMonFlag(UnitGetClass(hCorpse), 8))
		return FALSE;
	if (!SUnitIsDead(hCorpse))
		return FALSE;
	if (!SkillsUnitTestGuardF(hCorpse, 0))
		return FALSE;
	return SkillsCanBeAffected(hCorpse, 7) != 0;
}

void __fastcall SkillsDimVisionEnd(UNIT *hUnit, DWORD dwState, STATLIST *ptList)
{
	if (hUnit == NULL)
		return;
	SUnitEventRemove(SUnitGetGame(hUnit), hUnit, 1, dwState);
	if (UnitGetType(hUnit) == UNIT_MONSTER)
		AiThinkSet(SUnitGetGame(hUnit), hUnit, MonsterReadAi(hUnit), 0);
	SkillsStateRemove(hUnit, dwState, ptList);
}

BOOL SkillsCurseIsAiState(int nState)
{
	if (nState != STATE_DIMVISION)
		return nState == STATE_TERROR;
	return TRUE;
}

int __fastcall SkillsCurseGetStateAi(int nState)
{
	switch (nState)
	{
	case STATE_DIMVISION:
		return 10;
	case STATE_TAUNT:
		return 12;
	default:
		return nState == STATE_TERROR ? 11 : 0;
	}
}

BOOL __fastcall SkillsMonstValidTarget(GAME *ptGame, UNIT *hUnit, UNIT *hTarget)
{
	int nClass;

	if (hTarget == NULL)
		return FALSE;
	if (UnitGetType(hTarget) == UNIT_MONSTER)
	{
		nClass = UnitGetClass(hTarget);
		if (SkillsNecReadMonMode(nClass, 2) == 0)
			return FALSE;
		if (MonsterUniqueTestFlags(hTarget, 32))
			return FALSE;
	}
	if (!UnitReadFlag0(hTarget, UNITFLAG0_TARGET))
		return FALSE;
	if (!UnitReadFlag0(hTarget, 8))
		return FALSE;
	if (!UnitReadFlag0(hTarget, 2))
		return FALSE;
	if (SUnitIsDead(hTarget))
		return FALSE;
	if (!SUnitIsHostile(ptGame, hUnit, hTarget))
		return FALSE;
	return TRUE;
}

int __fastcall SkillsCurseResist(UNIT *hUnit, int nStat, int nValue)
{
	switch (nStat)
	{
	case 36:
	case 37:
	case 39:
	case 41:
	case 43:
	case 45:
		if (nValue <= 0 && UnitGetType(hUnit) != UNIT_PLAYER && !MonsterGetHirelingKind(hUnit) && StatsUnitGetBaseValue(hUnit, nStat, 0) >= 100)
			return nValue / 5;
		break;
	}
	return nValue;
}

static __inline void SkillsCurseSetAi(GAME *ptGame, UNIT *hUnit, int nSkill)
{
	SKILLSTXT *ptSkill;

	ptSkill = SkillsGetRec(nSkill);
	if (ptSkill == NULL)
		return;
	AiThinkSet(ptGame, hUnit, MonsterReadAi(hUnit), SkillsCurseGetStateAi(ptSkill->auratargetstate));
}

/* the first event of the curse, -1 if it has none or no function for it. FIT: 1.10's bytes ask for this value in a variable that is set in two ways */
static __inline int SkillsCurseGetEvent(SKILLCURSE *ptCurse)
{
	int nEvent;

	nEvent = ptCurse->anEvents[0];
	if (nEvent >= 0 && ptCurse->anFunctions[0] <= 0)
		return -1;
	return nEvent;
}

BOOL __fastcall SkillsCurseUnit(UNIT *hUnit, SKILLCURSE *ptCurse)
{
	SKILLSTATE tState;
	void *hList;
	int nValue;
	int i;

	if (ptCurse->fChangeAi)
	{
		if (UnitGetType(hUnit) != UNIT_MONSTER)
			return FALSE;
		if (StatsUnitGetAlignment(hUnit) == 1)
			return FALSE;
		if (!SkillsCanBeAffected(hUnit, SkillsCurseGetStateAi(ptCurse->nState)))
			return FALSE;
	}
	nValue = 0;
	if (ptCurse->anStats[0] >= 0)
	{
		nValue = SkillsCurseResist(hUnit, ptCurse->anStats[0], ptCurse->anValues[0]);
		if (!nValue)
			return FALSE;
	}
	if (!SkillsMonstValidTarget(ptCurse->ptGame, ptCurse->hUnit, hUnit))
		return FALSE;
	memset(&tState, 0, sizeof(tState));
	tState.hSource = ptCurse->hUnit;
	tState.hTarget = hUnit;
	tState.nSkill = ptCurse->nSkill;
	tState.nLevel = ptCurse->nLevel;
	tState.nDuration = ptCurse->nDuration;
	tState.dwStatId = ptCurse->anStats[0];
	tState.nStatValue = nValue;
	tState.dwState = ptCurse->nState;
	tState.pfnRemove = ptCurse->fChangeAi ? SkillsDimVisionEnd : NULL;
	hList = SkillsSetState(&tState);
	if (hList == NULL)
		return FALSE;
	if (ptCurse->fChangeAi)
		SkillsCurseSetAi(ptCurse->ptGame, hUnit, ptCurse->nSkill);
	for (i = 1; i < 6; i++)
	{
		if (ptCurse->anStats[i] >= 0 && ptCurse->anStats[i] < sgptDataTables->nNumStats)
		{
			nValue = SkillsCurseResist(hUnit, ptCurse->anStats[i], ptCurse->anValues[i]);
			if (nValue)
				StatsListSetValueB(hList, ptCurse->anStats[i], nValue, 0);
		}
	}
	if (ptCurse->fAnimRate)
		UnitUpdateAnimRate(hUnit, D2_THIS_FILE, 582);
	if (SkillsCurseGetEvent(ptCurse) >= 0)
	{
		SUnitEventRemove(ptCurse->ptGame, hUnit, 1, ptCurse->nState);
		for (i = 0; i < 3; i++)
		{
			if (SkillsCurseGetEvent(ptCurse) >= 0)
				SkillsAddEvent(ptCurse->ptGame, hUnit, ptCurse->anEvents[i], ptCurse->nSkill, ptCurse->nLevel, ptCurse->anFunctions[i], 1, ptCurse->nState);
		}
	}
	return TRUE;
}

BOOL __fastcall SkillsCurse(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel)
{
	SKILLCURSE tCurse;
	SKILLSTXT *ptSkill;
	ITEMSTATCOSTTXT *ptStat;
	BOOL fChangeAi;
	int nRange;
	int nDuration;
	int i;

	ptSkill = SkillsGetRec(nSkill);
	if (ptSkill == NULL)
		return FALSE;
	if (ptSkill->aurastat[0] < -1 || ptSkill->aurastat[0] >= sgptDataTables->nNumStats)
		return FALSE;
	if (ptSkill->auratargetstate < 0 || ptSkill->auratargetstate >= sgptDataTables->nNumStates)
		return FALSE;
	SkillsSetDone(hUnit);
	fChangeAi = SkillsCurseIsAiState(ptSkill->auratargetstate);
	nRange = SkillsCalcSkillsFormula(hUnit, ptSkill->aurarangecalc, nSkill, nLevel);
	nDuration = SkillsCalcSkillsFormula(hUnit, ptSkill->auralencalc, nSkill, nLevel);
	if (fChangeAi)
		nDuration = SkillsNecCurseLength(ptGame->bDifficultyLevel, nDuration);
	memset(&tCurse, 0, sizeof(tCurse));
	tCurse.ptGame = ptGame;
	tCurse.hUnit = hUnit;
	tCurse.fChangeAi = fChangeAi;
	tCurse.nSkill = nSkill;
	tCurse.nLevel = nLevel;
	tCurse.nDuration = nDuration;
	tCurse.fAnimRate = FALSE;
	for (i = 0; i < 6; i++)
	{
		if (ptSkill->aurastat[i] < 0 || ptSkill->aurastat[i] >= sgptDataTables->nNumStats)
		{
			tCurse.anStats[i] = -1;
			break;
		}
		ptStat = ItemStatCostGetRec(ptSkill->aurastat[i]);
		if (ptStat == NULL)
			break;
		if (ptStat->abFlags[1] & gdwBitMasks[1])
			tCurse.fAnimRate = TRUE;
		tCurse.anStats[i] = ptSkill->aurastat[i];
		tCurse.anValues[i] = SkillsCalcSkillsFormula(hUnit, ptSkill->aurastatcalc[i], nSkill, nLevel);
	}
	tCurse.nState = ptSkill->auratargetstate;
	for (i = 0; i < 3; i++)
	{
		tCurse.anEvents[i] = ptSkill->auraevent[i];
		tCurse.anFunctions[i] = ptSkill->auraeventfunc[i];
	}
	return SkillsForTargetArea(ptGame, ptSkill->aurafilter, hUnit, nRange, (PFNSKILLRANGE)SkillsCurseUnit, &tCurse);
}

void __fastcall SkillsDimVisionCurse(GAME *ptGame, UNIT *hUnit, UNIT *hTarget, int nLevel)
{
	SKILLCURSE tCurse;
	SKILLSTXT *ptSkill;
	ITEMSTATCOSTTXT *ptStat;
	int nDuration;
	int nStat;
	int i;

	ptSkill = SkillsGetRec(SKILL_DIM_VISION);
	if (ptSkill == NULL)
		return;
	nDuration = SkillsCalcSkillsFormula(hUnit, ptSkill->auralencalc, SKILL_DIM_VISION, nLevel);
	nDuration = SkillsNecCurseLength(ptGame->bDifficultyLevel, nDuration);
	memset(&tCurse, 0, sizeof(tCurse));
	tCurse.nDuration = nDuration;
	tCurse.ptGame = ptGame;
	tCurse.hUnit = hUnit;
	tCurse.fChangeAi = TRUE;
	tCurse.nSkill = SKILL_DIM_VISION;
	tCurse.nLevel = nLevel;
	tCurse.fAnimRate = FALSE;
	for (i = 0; i < 6; i++)
	{
		if (ptSkill->aurastat[i] < 0 || ptSkill->aurastat[i] >= sgptDataTables->nNumStats)
		{
			tCurse.anStats[i] = -1;
			break;
		}
		nStat = ptSkill->aurastat[i];
		ptStat = ItemStatCostGetRec(nStat);
		if (ptStat == NULL)
			break;
		if (ptStat->abFlags[1] & gdwBitMasks[1])
			tCurse.fAnimRate = TRUE;
		tCurse.anStats[i] = nStat;
		tCurse.anValues[i] = SkillsCalcSkillsFormula(hUnit, ptSkill->aurastatcalc[i], SKILL_DIM_VISION, nLevel);
	}
	tCurse.nState = ptSkill->auratargetstate;
	SkillsCurseUnit(hTarget, &tCurse);
}

struct NECATTRACT
{
	GAME *ptGame;
	UNIT *hUnit;
	int nSkill;
	int nLevel;
	BYTE bTargetType;
	DWORD dwTargetId;
	int nDuration;
};

BOOL __fastcall SkillsAttractUnit(UNIT *hUnit, void *pArg);
void __fastcall SkillsAttractEnd(UNIT *hUnit, DWORD dwState, STATLIST *ptList);

BOOL __fastcall SkillsAttract(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel)
{
	SKILLSTATE tState;
	struct NECATTRACT tAttract;
	SKILLSTXT *ptSkill;
	UNIT *hTarget;
	int nRange;
	int nDuration;

	ptSkill = SkillsGetRec(nSkill);
	if (ptSkill == NULL)
		return FALSE;
	hTarget = SUnitGetTarget(ptGame, hUnit);
	if (!SkillsAttractTest(ptGame, hUnit, hTarget))
		return FALSE;
	if (ptSkill->aurastat[0] < -1 || ptSkill->aurastat[0] >= sgptDataTables->nNumStats)
		return FALSE;
	if (ptSkill->auratargetstate < 0 || ptSkill->auratargetstate >= sgptDataTables->nNumStates)
		return FALSE;
	SkillsSetDone(hUnit);
	SUnitSetAlignment(hTarget, 1, TRUE);
	TargetsAddToFurtherList(ptGame, hTarget, 0, 9);
	SkillsFreeMinions(hTarget);
	nRange = SkillsCalcSkillsFormula(hUnit, ptSkill->aurarangecalc, nSkill, nLevel);
	nDuration = SkillsCalcSkillsFormula(hUnit, ptSkill->auralencalc, nSkill, nLevel);
	nDuration = SkillsNecCurseLength(ptGame->bDifficultyLevel, nDuration);
	tAttract.ptGame = ptGame;
	tAttract.hUnit = hUnit;
	tAttract.nSkill = nSkill;
	tAttract.nLevel = nLevel;
	tAttract.nDuration = nDuration;
	tAttract.bTargetType = (BYTE)UnitGetType(hTarget);
	tAttract.dwTargetId = UnitGetId(hTarget);
	SkillsForTargetArea(ptGame, ptSkill->aurafilter, hUnit, nRange, SkillsAttractUnit, &tAttract);
	memset(&tState, 0, sizeof(tState));
	tState.hSource = hUnit;
	tState.hTarget = hTarget;
	tState.nSkill = nSkill;
	tState.nLevel = nLevel;
	tState.nDuration = nDuration;
	tState.dwStatId = -1;
	tState.dwState = ptSkill->auratargetstate;
	tState.pfnRemove = SkillsAttractEnd;
	SkillsSetState(&tState);
	return TRUE;
}

BOOL __fastcall SkillsAttractUnit(UNIT *hUnit, void *pArg)
{
	struct NECATTRACT *ptAttract;

	ptAttract = (struct NECATTRACT *)pArg;
	if (!SkillsAttractTest(ptAttract->ptGame, ptAttract->hUnit, hUnit))
		return FALSE;
	if (ptAttract->bTargetType == UNIT_PLAYER)
		MonsterAISetTargetCmd(hUnit, 1, ptAttract->dwTargetId);
	else
		MonsterAISetTargetCmd(hUnit, 2, ptAttract->dwTargetId);
	EventAdd(ptAttract->ptGame, hUnit, 10, ptAttract->ptGame->nFrame + ptAttract->nDuration, 0, 0);
	return TRUE;
}

void __fastcall SkillsAttractEnd(UNIT *hUnit, DWORD dwState, STATLIST *ptList)
{
	SUnitSetAlignment(hUnit, 0, TRUE);
	StatsUnitSetActiveStateBit(hUnit, dwState, 0);
	TargetsRemove(SUnitGetGame(hUnit), hUnit);
}

BOOL __fastcall SkillsConfuseUnit(UNIT *hUnit, SKILLCURSE *ptCurse);
void __fastcall SkillsConfuseEnd(UNIT *hUnit, DWORD dwState, STATLIST *ptList);

BOOL __fastcall SkillsConfuse(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel)
{
	SKILLCURSE tCurse;
	SKILLSTXT *ptSkill;
	ITEMSTATCOSTTXT *ptStat;
	int nRange;
	int nDuration;
	int i;

	ptSkill = SkillsGetRec(nSkill);
	if (ptSkill == NULL)
		return FALSE;
	if (ptSkill->aurastat[0] < -1 || ptSkill->aurastat[0] >= sgptDataTables->nNumStats)
		return FALSE;
	if (ptSkill->auratargetstate < 0 || ptSkill->auratargetstate >= sgptDataTables->nNumStates)
		return FALSE;
	SkillsSetDone(hUnit);
	nRange = SkillsCalcSkillsFormula(hUnit, ptSkill->aurarangecalc, nSkill, nLevel);
	nDuration = SkillsCalcSkillsFormula(hUnit, ptSkill->auralencalc, nSkill, nLevel);
	nDuration = SkillsNecCurseLength(ptGame->bDifficultyLevel, nDuration);
	memset(&tCurse, 0, sizeof(tCurse));
	tCurse.ptGame = ptGame;
	tCurse.hUnit = hUnit;
	tCurse.nSkill = nSkill;
	tCurse.nLevel = nLevel;
	tCurse.nDuration = nDuration;
	tCurse.fAnimRate = FALSE;
	for (i = 1; i < 6; i++)
	{
		if (ptSkill->aurastat[i] < 0 || ptSkill->aurastat[i] >= sgptDataTables->nNumStats)
		{
			tCurse.anStats[i] = -1;
			break;
		}
		ptStat = ItemStatCostGetRec(ptSkill->aurastat[i]);
		if (ptStat == NULL)
			break;
		if (ptStat->abFlags[1] & gdwBitMasks[1])
			tCurse.fAnimRate = TRUE;
		tCurse.anStats[i] = ptSkill->aurastat[i];
		tCurse.anValues[i] = SkillsCalcSkillsFormula(hUnit, ptSkill->aurastatcalc[i], nSkill, nLevel);
	}
	tCurse.nState = ptSkill->auratargetstate;
	return SkillsForTargetArea(ptGame, ptSkill->aurafilter, hUnit, nRange, (PFNSKILLRANGE)SkillsConfuseUnit, &tCurse);
}

BOOL SkillsConfuseTest(GAME *ptGame, UNIT *hUnit, UNIT *hTarget)
{
	if (UnitGetType(hTarget) != UNIT_MONSTER)
		return FALSE;
	if (StatsUnitGetAlignment(hTarget))
		return FALSE;
	if (!SUnitIsHostile(ptGame, hUnit, hTarget))
		return FALSE;
	if (SUnitIsDead(hTarget))
		return FALSE;
	if (!SkillsCanBeAffected(hTarget, 11))
		return FALSE;
	return TRUE;
}

/* 0x6fd0c060: the monster changes sides and attacks whom it meets (command 3) until the event 10. FIT: `nValue = 0;` leaves no instruction; 1.10's bytes ask for a reference to the value in the block of `nStat = -1` */
BOOL __fastcall SkillsConfuseUnit(UNIT *hUnit, SKILLCURSE *ptCurse)
{
	SKILLSTATE tState;
	void *hList;
	int nStat;
	int nValue;
	int i;

	if (!SkillsConfuseTest(ptCurse->ptGame, ptCurse->hUnit, hUnit))
		return FALSE;
	nStat = ptCurse->anStats[0];
	nValue = ptCurse->anValues[0];
	nValue = SkillsCurseResist(hUnit, nStat, nValue);
	if (!nValue)
	{
		nStat = -1;
		nValue = 0;
	}
	memset(&tState, 0, sizeof(tState));
	tState.hSource = ptCurse->hUnit;
	tState.hTarget = hUnit;
	tState.nSkill = ptCurse->nSkill;
	tState.nLevel = ptCurse->nLevel;
	tState.nDuration = ptCurse->nDuration;
	tState.dwStatId = nStat;
	tState.nStatValue = nValue;
	tState.dwState = ptCurse->nState;
	tState.pfnRemove = SkillsConfuseEnd;
	hList = SkillsSetState(&tState);
	if (hList == NULL)
		return FALSE;
	for (i = 1; i < 6; i++)
	{
		if (ptCurse->anStats[i] >= 0 && ptCurse->anStats[i] < sgptDataTables->nNumStats)
		{
			nValue = SkillsCurseResist(hUnit, ptCurse->anStats[i], ptCurse->anValues[i]);
			if (nValue)
				StatsListSetValueB(hList, ptCurse->anStats[i], nValue, 0);
		}
	}
	if (ptCurse->fAnimRate)
		UnitUpdateAnimRate(hUnit, D2_THIS_FILE, 983);
	SUnitSetAlignment(hUnit, 1, TRUE);
	TargetsAddToFurtherList(ptCurse->ptGame, hUnit, 0, 9);
	MonsterAISetTargetCmd(hUnit, 3, 0);
	EventAdd(ptCurse->ptGame, hUnit, 10, ptCurse->ptGame->nFrame + ptCurse->nDuration, 0, 0);
	return TRUE;
}

void __fastcall SkillsConfuseEnd(UNIT *hUnit, DWORD dwState, STATLIST *ptList)
{
	SUnitSetAlignment(hUnit, 0, TRUE);
	StatsUnitSetActiveStateBit(hUnit, dwState, 0);
	TargetsRemove(SUnitGetGame(hUnit), hUnit);
}

#define NecFormula(hUnit, nCalc, nSkill, nLevel)	(SkillsCalcSkillsFormula((hUnit), (nCalc), (nSkill), (nLevel)))

void __fastcall SkillsNecAddResist(UNIT *hUnit, UNIT *hPet)
{
	void *hList;
	int nValue;

	nValue = StatsUnitGetValue(hUnit, STATS_PASSIVE_SUMMON_RESIST, 0);
	if (!nValue)
		return;
	hList = StatsAllocList(UnitReadMemPool(hPet), 0, 0, UnitGetType(hPet), UnitGetId(hPet));
	if (hList == NULL)
		return;
	StatsUnitLinkList(hPet, hList, TRUE);
	if (StatsUnitGetValue(hPet, STATS_ITEM_ABSORBFIRE_PERCENT, 0) <= 0)
		StatsListSetValueB(hList, STATS_FIRERESIST, nValue, 0);
	if (StatsUnitGetValue(hPet, STATS_ITEM_ABSORBLIGHT_PERCENT, 0) <= 0)
		StatsListSetValueB(hList, STATS_LIGHTRESIST, nValue, 0);
	if (StatsUnitGetValue(hPet, STATS_ITEM_ABSORBCOLD_PERCENT, 0) <= 0)
		StatsListSetValueB(hList, STATS_COLDRESIST, nValue, 0);
	StatsListSetValueB(hList, STATS_POISONRESIST, nValue, 0);
}

static BYTE sgabSkeletonLooks[NUM_SKELETON_LOOKS][9] =
{
	{ 0, 0, 0, 0, 0, 0, 0, 0, 0 },
	{ 0, 0, 0, 0, 0, 0, 0, 0, 0 },
	{ 0, 1, 0, 0, 0, 0, 0, 0, 1 },
	{ 0, 1, 0, 0, 0, 0, 0, 1, 1 },
	{ 1, 1, 0, 0, 0, 0, 1, 1, 2 },
	{ 1, 1, 0, 0, 0, 0, 1, 1, 2 },
	{ 1, 1, 1, 0, 0, 1, 1, 1, 3 },
	{ 2, 2, 1, 0, 0, 1, 1, 1, 3 },
	{ 2, 2, 1, 0, 0, 1, 1, 2, 4 },
	{ 2, 3, 1, 0, 0, 1, 2, 2, 4 },
	{ 2, 3, 1, 0, 0, 1, 2, 2, 4 },
};

__inline void __fastcall SkillsNecSetComponent(UNIT *hUnit, BYTE bPart, BYTE bLook)
{
	MONSTERDATA *ptMonster;

	if (UnitGetType(hUnit) == UNIT_MONSTER)
	{
		if (bPart < 16)
		{
			ptMonster = hUnit->uTypeData.ptMonsterData;
			if (ptMonster)
				ptMonster->abComponentVariations[bPart] = bLook;
		}
	}
}

void __fastcall SkillsNecSkeletonLook(UNIT *hOwner, UNIT *hPet, int nMastery, BOOL bShield, BOOL bMage)
{
	int nLook;

	if (nMastery > 10)
		nMastery = 10;
	SkillsNecSetComponent(hPet, 0, sgabSkeletonLooks[nMastery][0]);
	SkillsNecSetComponent(hPet, 1, sgabSkeletonLooks[nMastery][2]);
	SkillsNecSetComponent(hPet, 8, sgabSkeletonLooks[nMastery][3]);
	SkillsNecSetComponent(hPet, 9, sgabSkeletonLooks[nMastery][4]);
	SkillsNecSetComponent(hPet, 2, sgabSkeletonLooks[nMastery][5]);
	SkillsNecSetComponent(hPet, 3, sgabSkeletonLooks[nMastery][6]);
	SkillsNecSetComponent(hPet, 4, sgabSkeletonLooks[nMastery][7]);
	if (bShield)
		SkillsNecSetComponent(hPet, 7, sgabSkeletonLooks[nMastery][1]);
	if (bMage)
	{
		nLook = SeedRoll(&hOwner->tSeed, 4);
		SkillsNecSetComponent(hPet, 11, (BYTE)nLook);
		SkillsNecSetComponent(hPet, 12, (BYTE)nLook);
		AiSetParams(MonsterReadAi(hPet), 1, 0, -666);
	}
	else
		SkillsNecSetComponent(hPet, 5, sgabSkeletonLooks[nMastery][8]);
}

static __inline void SkillsNecAddStatEvents(GAME *ptGame, UNIT *hPet, int nStat, ITEMSTATCOSTTXT *ptStat)
{
	if (ptStat->itemevent[0] <= 0 || SUnitEventFind(ptGame, hPet, 2, UnitGetId(hPet), nStat) != NULL)
		return;
	SkillsAddEvent(ptGame, hPet, ptStat->itemevent[0], nStat << 16, 0, ptStat->itemeventfunc[0], 2, UnitGetId(hPet));
	if (ptStat->itemevent[1] > 0)
		SkillsAddEvent(ptGame, hPet, ptStat->itemevent[1], nStat << 16, 0, ptStat->itemeventfunc[1], 2, UnitGetId(hPet));
}

BOOL __fastcall SkillsNecSetUpPet(GAME *ptGame, UNIT *hUnit, UNIT *hPet, int nSkill, int nLevel, int nItemLevel)
{
	SKILLSTXT *ptSkill;
	SKILLSTXT *ptPetSkill;
	ITEMSTATCOSTTXT *ptStat;
	void *hList;
	int nStat;
	int nValue;
	int nLife;
	int nUnitLevel;
	int i;

	ptSkill = SkillsGetRec(nSkill);
	if (nSkill == 0)
		return FALSE;
	for (i = 0; i < 5; i++)
	{
		if (ptSkill->passivestat[i] < 0 || ptSkill->passivestat[i] >= sgptDataTables->nNumStats)
			continue;
		nStat = ptSkill->passivestat[i];
		ptStat = ItemStatCostGetRec(nStat);
		if (ptStat == NULL)
			continue;
		nValue = NecFormula(hUnit, ptSkill->passivecalc[i], nSkill, nLevel);
		StatsUnitAddValue(hPet, nStat, nValue, 0);
		SkillsNecAddStatEvents(ptGame, hPet, nStat, ptStat);
	}
	hList = 0;
	for (i = 0; i < 6; i++)
	{
		if (ptSkill->aurastat[i] < 0 || ptSkill->aurastat[i] >= sgptDataTables->nNumStats)
			continue;
		nStat = ptSkill->aurastat[i];
		ptStat = ItemStatCostGetRec(nStat);
		if (ptStat == NULL)
			continue;
		nValue = NecFormula(hUnit, ptSkill->aurastatcalc[i], nSkill, nLevel);
		if (!nValue)
			continue;
		if (hList == NULL)
		{
			hList = StatsAllocList(ptGame->pMemPool, 0, 0, UnitGetType(hPet), UnitGetId(hPet));
			if (hList == NULL)
				return FALSE;
			StatsUnitLinkList(hPet, hList, TRUE);
		}
		StatsListSetValueB(hList, nStat, nValue, 0);
		SkillsNecAddStatEvents(ptGame, hPet, nStat, ptStat);
	}
	if (ptSkill->aurastate > 0 && ptSkill->aurastate <= sgptDataTables->nNumStates)
	{
		StatsUnitSetActiveStateBit(hPet, ptSkill->aurastate, TRUE);
		if (hList)
			StatsSetListState(hList, ptSkill->aurastate);
	}
	nValue = NecFormula(hUnit, ptSkill->calc[0], nSkill, nLevel);
	nLife = StatsUnitCalcMaxHp(hPet);
	nLife += UnitCalcPercent(nLife, nValue, 100);
	StatsUnitSetValue(hPet, STATS_MAXHP, nLife, 0);
	StatsUnitSetValue(hPet, STATS_HITPOINTS, nLife, 0);
	for (i = 0; i < 5; i++)
	{
		if (ptSkill->sumskill[i] <= 0 || ptSkill->sumskill[i] >= sgptDataTables->nNumSkills)
			continue;
		nValue = NecFormula(hUnit, (&ptSkill->sumsk1calc)[i], nSkill, nLevel);
		if (nValue <= 0)
			continue;
		ptPetSkill = SkillsGetRec(ptSkill->sumskill[i]);
		if (ptPetSkill == NULL)
			continue;
		SkillsSetLevel(hPet, ptSkill->sumskill[i], nValue, 0);
		if (ptPetSkill->abFlags[0] & gdwBitMasks[5])
			SkillsSetCurrent(hPet, FALSE, ptSkill->sumskill[i], -1);
	}
	if (ptSkill->auraevent[0] >= 0)
	{
		SUnitEventRemove(ptGame, hPet, 1, ptSkill->aurastate);
		for (i = 0; i < 3 && ptSkill->auraevent[i] >= 0; i++)
			SkillsAddEvent(ptGame, hPet, ptSkill->auraevent[i], nSkill, nLevel, ptSkill->auraeventfunc[i], 1, ptSkill->aurastate);
	}
	if ((short)ptSkill->sumumod > 0 && (short)ptSkill->sumumod < 43)
		MonsterUniqueAddMod(ptGame, hPet, (short)ptSkill->sumumod, 1);
	if (ptSkill->sumoverlay > 0 && ptSkill->sumoverlay < sgptDataTables->nNumOverlays)
		UnitAddAnimOverlay(hPet, ptSkill->sumoverlay, 0);
	if (!nItemLevel)
	{
		nUnitLevel = StatsUnitGetValue(hUnit, STATS_LEVEL, 0);
		nItemLevel = D2Min(D2Max(nLevel * 3, 1), nUnitLevel);
	}
	SkillsAssEquipPet(ptGame, hUnit, hPet, nSkill, nLevel, nItemLevel, FALSE);
	return TRUE;
}

BOOL __fastcall SkillsNecSetPetLevel(GAME *ptGame, UNIT *hUnit, UNIT *hPet, int nPetLevel, int nAdd)
{
	MONLVLTXT *ptLevel;
	int nUnitLevel;
	int nMax;
	int nDifficulty;
	int nRealm;

	if (nPetLevel <= 0)
	{
		nUnitLevel = StatsUnitGetValue(hUnit, STATS_LEVEL, 0);
		nPetLevel = nUnitLevel * 3 / 4 + nAdd;
		nPetLevel = D2Min(D2Max(nPetLevel, 1), nUnitLevel);
	}
	if (nPetLevel)
		StatsUnitSetValue(hPet, STATS_LEVEL, nPetLevel, 0);
	nMax = MonLvlGetCount() - 1;
	if (nPetLevel >= nMax)
		nPetLevel = nMax;
	ptLevel = MonLvlGetRec(nPetLevel);
	if (ptLevel == NULL)
		return FALSE;
	nDifficulty = D2Min(D2Max(ptGame->bDifficultyLevel, 0), 2);
	nRealm = SkillsNecIsRealm(ptGame);
	StatsUnitAddValue(hPet, STATS_ARMORCLASS, ptLevel->AC[nDifficulty + nRealm * 3], 0);
	StatsUnitAddValue(hPet, STATS_TOHIT, ptLevel->TH[nDifficulty + nRealm * 3], 0);
	return TRUE;
}

static __inline int SkillsNecGetMastery(UNIT *hUnit)
{
	void *hList;
	int nMastery;

	nMastery = 1;
	if (StatsGetState(hUnit, STATE_SKEL_MASTERY))
	{
		hList = StatsFindListByState(hUnit, STATE_SKEL_MASTERY);
		if (hList)
		{
			StatsListGetValueA(hList, STATS_MODIFIERLIST_SKILL, 0);
			nMastery = StatsListGetValueA(hList, STATS_MODIFIERLIST_LEVEL, 0);
		}
	}
	return nMastery;
}

static __inline void SkillsNecDressSkeleton(UNIT *hUnit, UNIT *hPet, int nSkill, int nLevel)
{
	BOOL bShield;
	int nMastery;
	int nChance;

	nMastery = SkillsNecGetMastery(hUnit);
	bShield = FALSE;
	if (nLevel > 2)
	{
		nChance = SkillsReadParamOne(nSkill);
		if ((int)(SeedStep(&hUnit->tSeed) % 100) < nChance)
			bShield = TRUE;
	}
	SkillsNecSkeletonLook(hUnit, hPet, nMastery, bShield, FALSE);
}

void SkillsNecDress(UNIT *hUnit, UNIT *hPet, int nSkill, int nLevel)
{
	switch (UnitGetClass(hPet))
	{
	case MONSTER_NECROSKELETON:
		SkillsNecDressSkeleton(hUnit, hPet, nSkill, nLevel);
		break;
	case MONSTER_NECROMAGE:
		SkillsNecSkeletonLook(hUnit, hPet, SkillsNecGetMastery(hUnit), FALSE, TRUE);
		break;
	}
}

BOOL __fastcall SkillsRaise(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel)
{
	SKILLSUMMON tSummon;
	SKILLSTXT *ptSkill;
	UNIT *hCorpse;
	UNIT *hPet;
	int nClass;
	int nMode;
	int nPetType;
	int nX;
	int nY;

	hCorpse = SUnitGetTarget(ptGame, hUnit);
	if (hCorpse == NULL || !SkillsUnitTestGuardF(hCorpse, 0))
		return FALSE;
	SkillsNecPaladinPenalty(ptGame, hUnit);
	ptSkill = SkillsGetRec(nSkill);
	if (ptSkill == NULL)
		return FALSE;
	nClass = SkillsGetSummonClass(hUnit, 0, nSkill, nLevel, &nMode, NULL, NULL);
	if (nClass < 0)
		return FALSE;
	nPetType = ptSkill->pettype;
	if (nPetType < 0 || nPetType >= sgptDataTables->nNumPetTypes)
		return FALSE;
	nX = UnitReadX(hCorpse);
	nY = UnitReadY(hCorpse);
	DungeonRoomAddNode(UnitGetPathRoom(hCorpse), UnitGetType(hCorpse), UnitGetId(hCorpse));
	SUnitFree(ptGame, hCorpse);
	memset(&tSummon, 0, sizeof(tSummon));
	tSummon.dwClassId = nClass;
	tSummon.dwMode = nMode;
	tSummon.dwFlags = 1;
	tSummon.hOwner = hUnit;
	tSummon.dwAiKind = 0;
	tSummon.nX = nX;
	tSummon.nY = nY;
	tSummon.dwPetType = nPetType;
	tSummon.nMaxPets = SkillsCalcSkillsFormula(hUnit, ptSkill->petmax, nSkill, nLevel);
	hPet = SkillsSummon(ptGame, &tSummon);
	if (hPet == NULL)
		return FALSE;
	SkillsNecSetPetLevel(ptGame, hUnit, hPet, 0, nLevel);
	SkillsNecDress(hUnit, hPet, nSkill, nLevel);
	SkillsNecSetUpPet(ptGame, hUnit, hPet, nSkill, nLevel, 0);
	SkillsNecAddResist(hUnit, hPet);
	TargetsAddToList(ptGame, hPet, 0, hUnit->nTargetListNo);
	return TRUE;
}

BOOL __fastcall SkillsNecHit(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel)
{
	return SkillsUseHit(ptGame, hUnit, nLevel);
}

struct CORPSEBLAST
{
	DAMAGE *ptDamage;
	int nX;
	int nY;
	int nRangeSquared;
};

BOOL __fastcall SkillsNecBlastUnit(struct SKILLAREA *ptArea, UNIT *hUnit)
{
	DAMAGE tDamage;
	struct CORPSEBLAST *ptBlast;

	ptBlast = (struct CORPSEBLAST *)ptArea->pArg;
	if (ptBlast == NULL)
		return FALSE;
	tDamage = *ptBlast->ptDamage;
	if (ptBlast->nRangeSquared < PathDistanceSquared(ptBlast->nX, ptBlast->nY, UnitReadX(hUnit), UnitReadY(hUnit)))
		tDamage.nPhysicalDamage = 0;
	SUnitDmgApply(ptArea->ptGame, ptArea->hUnit, hUnit, TRUE, &tDamage);
	SUnitDmgReact(ptArea->ptGame, ptArea->hUnit, hUnit, &tDamage);
	return TRUE;
}

BOOL __fastcall SkillsCorpseExplosion(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel)
{
	SKILLSTXT *ptSkill;
	DAMAGE tDamage;
	struct CORPSEBLAST tBlast;
	UNIT *hTarget;
	int nLife;
	int fRealm;
	int nClass;
	int nX;
	int nY;
	int nRange;
	int nInner;
	int nOuter;
	int nMin;
	int nMax;
	int nDamage;
	int nTargetLevel;
	int nUnitLevel;
	int nPercent;
	int nLength;
	int nElem;

	hTarget = SUnitGetTarget(ptGame, hUnit);
	if (hTarget == NULL || !SkillsUnitTestGuardB(hTarget))
		return FALSE;
	StatsUnitSetActiveStateBit(hTarget, STATE_CORPSE_NODRAW, TRUE);
	UnitRoomAddToChangedList(hTarget);
	ptSkill = SkillsGetRec(nSkill);
	if (nSkill == 0)
		return FALSE;
	nLife = StatsUnitGetBaseValue(hTarget, STATS_MAXHP, 0);
	if (UnitGetType(hTarget) == UNIT_MONSTER)
	{
		MONLEVELVALUES tStats;

		if (!SkillsNecIsRealm(ptGame))
			fRealm = 0;
		else
			fRealm = 1;
		memset(&tStats, 0, sizeof(tStats));
		nClass = UnitGetClass(hTarget);
		MonsterTblsCalcLevelStats(nClass, fRealm, ptGame->bDifficultyLevel, StatsUnitGetValue(hTarget, STATS_LEVEL, 0), 1, &tStats);
		nLife = (tStats.nMinLife + tStats.nMaxLife) << 7;
	}
	nX = UnitReadX(hTarget);
	nY = UnitReadY(hTarget);
	nRange = NecFormula(hUnit, ptSkill->aurarangecalc, nSkill, nLevel);
	nInner = nRange / 2;
	nOuter = (nRange + 1) / 2;
	nMin = UnitCalcPercent(NecFormula(hUnit, ptSkill->calc[0], nSkill, nLevel), nLife, 100);
	nMax = UnitCalcPercent(NecFormula(hUnit, ptSkill->calc[1], nSkill, nLevel), nLife, 100);
	nDamage = nMin + GameRoll(&hTarget->tSeed, nMax - nMin);
	nTargetLevel = StatsUnitGetValue(hTarget, STATS_LEVEL, 0);
	nUnitLevel = StatsUnitGetValue(hUnit, STATS_LEVEL, 0);
	if (nTargetLevel && nUnitLevel < nTargetLevel)
		nDamage = UnitCalcPercent(nDamage, nUnitLevel, nTargetLevel);
	memset(&tDamage, 0, sizeof(tDamage));
	nPercent = NecFormula(hUnit, ptSkill->calc[2], nSkill, nLevel);
	nPercent = D2Clamp(nPercent, 0, 100);
	if (nPercent > 0 && ptSkill->EType)
	{
		nElem = UnitCalcPercent(nDamage, nPercent, 100);
		nLength = SkillsCalcELenByLevel(hUnit, nSkill, nLevel, 1);
		SkillsAddElemDamage(hUnit, &tDamage, ptSkill->EType, nElem, nLength, NULL, NULL);
		nDamage = UnitCalcPercent(nDamage, 100 - nPercent, 100);
	}
	tDamage.nPhysicalDamage = nDamage;
	tBlast.ptDamage = &tDamage;
	tBlast.nRangeSquared = nInner * nInner;
	tBlast.nX = nX;
	tBlast.nY = nY;
#line 1694
	SkillsForArea(ptGame, hUnit, nX, nY, nOuter, ptSkill->aurafilter, SkillsNecBlastUnit, &tBlast, FALSE, D2_THIS_FILE, __LINE__);
	return TRUE;
}

BOOL __fastcall SkillsCorpseExplosionJump(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel)
{
	return SkillsCorpseExplosion(ptGame, hUnit, nSkill, nLevel);
}

void SkillsNecInitPet(GAME *ptGame, UNIT *hUnit, UNIT *hPet, int nSkill, int nLevel)
{
	SkillsNecSetPetLevel(ptGame, hUnit, hPet, 0, nLevel);
	SkillsNecSetUpPet(ptGame, hUnit, hPet, nSkill, nLevel, 0);
	SkillsNecAddResist(hUnit, hPet);
}

static __inline BYTE SkillsNecGetPetType(SKILLSTXT *ptSkill)
{
	BYTE bType;

	bType = ptSkill->pettype;
	if (bType >= sgptDataTables->nNumPetTypes)
		bType = 0;
	return bType;
}

BOOL __fastcall SkillsNecGolem(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel)
{
	SKILLSUMMON tSummon;
	SKILLSTXT *ptSkill;
	UNIT *hPet;
	BYTE bType;
	BYTE bMode;

	SkillsSetDone(hUnit);
	ptSkill = SkillsGetRec(nSkill);
	if (nSkill == 0)
		return FALSE;
	if (ptSkill->summon < 0 || ptSkill->summon >= sgptDataTables->nMonsterStats)
		return FALSE;
	bType = SkillsNecGetPetType(ptSkill);
	bMode = ptSkill->summode;
	if (bMode >= 16)
		bMode = 1;
	memset(&tSummon, 0, sizeof(tSummon));
	tSummon.dwFlags = 0;
	tSummon.hOwner = hUnit;
	tSummon.dwClassId = ptSkill->summon;
	tSummon.dwAiKind = 0;
	tSummon.dwMode = bMode;
	tSummon.dwPetType = bType;
	tSummon.nMaxPets = NecFormula(hUnit, ptSkill->petmax, nSkill, nLevel);
	hPet = SkillsSummon(ptGame, &tSummon);
	if (hPet == NULL)
		return FALSE;
	SkillsNecInitPet(ptGame, hUnit, hPet, nSkill, nLevel);
#line 1787
	SCmdSendLife(SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__), hPet);
	TargetsAddToList(ptGame, hPet, 0, hUnit->nTargetListNo);
	return TRUE;
}

static __inline BOOL SkillsNecTestIron(GAME *ptGame, UNIT *hUnit)
{
	UNIT *hItem;

	hItem = SUnitGetTarget(ptGame, hUnit);
	if (UnitGetType(hItem) != UNIT_ITEM || UnitGetMode(hItem) != ITEMMODE_ONGROUND)
		return FALSE;
	if (!ITEMSTestTypeBitfieldSecondBit(UnitGetClass(hItem)))
		return FALSE;
#line 256
	if (!ITEMSDataTestFlagsDebug(hItem, ITEMFLAG_IDENTIFIED, __LINE__, D2_THIS_FILE))
		return FALSE;
	if (StatsTestModifying(hItem, 0))
		return FALSE;
	return TRUE;
}

BOOL __fastcall SkillsIronGolem(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel)
{
	SKILLSUMMON tSummon;
	SKILLSTXT *ptSkill;
	UNIT *hItem;
	UNIT *hPet;
	int nClass;
	int nMode;
	BYTE bType;

	if (!SkillsNecTestIron(ptGame, hUnit))
		return FALSE;
	SkillsSetDone(hUnit);
	ptSkill = SkillsGetRec(nSkill);
	if (nSkill == 0)
		return FALSE;
	nClass = SkillsGetSummonClass(hUnit, 0, nSkill, nLevel, &nMode, NULL, NULL);
	if (nClass < 0)
		return FALSE;
	bType = SkillsNecGetPetType(ptSkill);
	memset(&tSummon, 0, sizeof(tSummon));
	tSummon.dwAiKind = 0;
	tSummon.hOwner = hUnit;
	tSummon.dwClassId = nClass;
	tSummon.dwMode = nMode;
	tSummon.dwPetType = bType;
	tSummon.dwFlags = 1;
	tSummon.nX = UnitReadX(hUnit);
	tSummon.nY = UnitReadY(hUnit);
	tSummon.nMaxPets = NecFormula(hUnit, ptSkill->petmax, nSkill, nLevel);
	hItem = SUnitGetTarget(ptGame, hUnit);
	if (hItem != NULL)
	{
		tSummon.nX = UnitReadX(hItem);
		tSummon.nY = UnitReadY(hItem);
	}
	hPet = SkillsSummon(ptGame, &tSummon);
	if (hPet == NULL)
		return FALSE;
	if (hItem != NULL)
	{
		BYTE bLoc1;
		BYTE bLoc2;

		DungeonRoomAddNode(UnitGetPathRoom(hItem), UnitGetType(hItem), UnitGetId(hItem));
		UnitClearCollision(hItem);
		UnitRoomRemoveUnit(hItem);
		ITEMSGetTypeBodyLocs(hItem, &bLoc1, &bLoc2);
		UnitSetMode(hItem, ITEMMODE_CURSOR);
		ITEMSModeEquipCursorItem(ptGame, hPet, UnitGetId(hItem), bLoc1, TRUE, NULL);
	}
	SkillsNecInitPet(ptGame, hUnit, hPet, nSkill, nLevel);
#line 1871
	SCmdSendLife(SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__), hPet);
	TargetsAddToList(ptGame, hPet, 0, hUnit->nTargetListNo);
	return TRUE;
}

static __inline BOOL SkillsNecReadStatsFlag(int nClass, int nFlag)
{
	MONSTATS2TXT *ptStats2;

	ptStats2 = MonStats2GetRec(nClass);
	if (ptStats2 == NULL)
		return FALSE;
	return ptStats2->abFlags[nFlag >> 3] & gdwBitMasks[nFlag & 7];
}

static __inline BOOL SkillsNecCanRise(UNIT *hUnit)
{
	BOOL fRise;

	if (UnitGetType(hUnit) != UNIT_MONSTER)
		return FALSE;
	fRise = SkillsNecReadStatsFlag(UnitGetClass(hUnit), 8);
	if (!fRise)
		return FALSE;
	fRise = SUnitIsDead(hUnit);
	if (!fRise)
		return FALSE;
	fRise = SkillsUnitTestGuardF(hUnit, 0);
	if (!fRise)
		return FALSE;
	return SkillsCanBeAffected(hUnit, 7);
}

static __inline void SkillsNecStandUp(GAME *ptGame, UNIT *hUnit)
{
	MONMODECHANGE tChange;
	COLPOINT tSpot;
	GAMEROOM *hRoom;

	CollisnClearPattern(UnitGetPathRoom(hUnit), UnitReadX(hUnit), UnitReadY(hUnit), PathGetCollisionPatternByUnit(hUnit), 32768);
	tSpot.nX = UnitReadX(hUnit);
	tSpot.nY = UnitReadY(hUnit);
	hRoom = CollisnFindSpawnPointNear(UnitGetPathRoom(hUnit), &tSpot, UnitGetSizeX(hUnit), 15361, 1);
	if (hRoom == NULL)
		return;
	MonsterSetUnitFlags(hUnit, 4, TRUE);
	MonsterSetUnitFlags(hUnit, 8, TRUE);
	MonsterSetUnitFlags(hUnit, 2, TRUE);
	MonsterSetUnitFlags(hUnit, 67108864, TRUE);
	MonsterSetUnitFlags(hUnit, 131072, TRUE);
	MonsterRestartAi(ptGame, hUnit);
	memset(&tChange, 0, sizeof(tChange));
	MonsterModeInit(hUnit, MONMODE_NEUTRAL, &tChange);
	MonsterModeSet(ptGame, &tChange, 1);
	SkillsFreeMinions(hUnit);
	EventRemoveByType(ptGame, hUnit, EVENT_PERIODIC, 0);
	if (UnitGetRightSkill(hUnit))
		SkillsCacheRightSkill(hUnit, 0, -1);
	SUnitMoveToRoom(ptGame, hUnit, hRoom, tSpot.nX, tSpot.nY, 0, 0);
}

static void __fastcall SkillsNecTakeOver(GAME *ptGame, UNIT *hUnit, UNIT *hPet, int nSkill, int nLevel)
{
	SKILLSTXT *ptSkill;
	int nFrames;

	ptSkill = SkillsGetRec(nSkill);
	if (nSkill == 0)
		return;
	AiSetOwner(ptGame, hPet, UnitGetId(hUnit), UnitGetType(hUnit), 0, 0);
	AiSetUnitRef(hPet, hUnit);
	EventRemoveByType(ptGame, hPet, EVENT_RUN_AI, 0);
	EventAdd(ptGame, hPet, EVENT_RUN_AI, ptGame->nFrame + 15, 0, 0);
	SUnitSetAlignment(hPet, 2, 0);
	MonsterAIClearTargetCmd(hPet);
	UnitSetFlag0(hPet, 0x80000000);
	StatsUnitSetActiveStateBit(hPet, STATE_REVIVE, TRUE);
	nFrames = NecFormula(hUnit, ptSkill->calc[1], nSkill, nLevel);
	if (nFrames > 0)
	{
		MonsterUniqueAddMod(ptGame, hPet, 21, 0);
		EventAdd(ptGame, hPet, 7, ptGame->nFrame + nFrames, 0, 0);
	}
}

BOOL __fastcall SkillsRevive(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel)
{
	SKILLSTXT *ptSkill;
	MONLEVELVALUES tStats;
	UNIT *hTarget;
	int nLife;
	int fRealm;
	int nClass;
	int nUnitLevel;
	int nTargetLevel;
	BYTE bType;

	ptSkill = SkillsGetRec(nSkill);
	if (nSkill == 0)
		return FALSE;
	bType = SkillsNecGetPetType(ptSkill);
	hTarget = SUnitGetTarget(ptGame, hUnit);
	if (hTarget == NULL)
		return FALSE;
	if (!SkillsNecCanRise(hTarget))
		return FALSE;
	SkillsNecPaladinPenalty(ptGame, hUnit);
	SkillsNecStandUp(ptGame, hTarget);
	if (!SkillsNecIsRealm(ptGame))
		fRealm = 0;
	else
		fRealm = 1;
	memset(&tStats, 0, sizeof(tStats));
	nClass = UnitGetClass(hTarget);
	MonsterTblsCalcLevelStats(nClass, fRealm, ptGame->bDifficultyLevel, StatsUnitGetValue(hTarget, STATS_LEVEL, 0), 1, &tStats);
	nLife = (GameRoll(&hTarget->tSeed, tStats.nMaxLife - tStats.nMinLife + 1) + tStats.nMinLife) << 8;
	StatsUnitSetValue(hTarget, STATS_MAXHP, nLife, 0);
	StatsUnitSetValue(hTarget, STATS_HITPOINTS, nLife, 0);
	nUnitLevel = StatsUnitGetValue(hUnit, STATS_LEVEL, 0);
	nTargetLevel = StatsUnitGetValue(hTarget, STATS_LEVEL, 0);
	if (nTargetLevel && nUnitLevel < nTargetLevel)
	{
		nLife = UnitCalcPercent(nLife, nUnitLevel, nTargetLevel);
		nLife = D2Max(1, nLife);
		StatsUnitSetValue(hTarget, STATS_MAXHP, nLife, 0);
		StatsUnitSetValue(hTarget, STATS_HITPOINTS, nLife, 0);
		StatsUnitSetValue(hTarget, STATS_LEVEL, nUnitLevel, 0);
	}
	SkillsNecSetUpPet(ptGame, hUnit, hTarget, nSkill, nLevel, 0);
	SkillsNecTakeOver(ptGame, hUnit, hTarget, nSkill, nLevel);
	PetsAdd(ptGame, hUnit, hTarget, bType, NecFormula(hUnit, ptSkill->petmax, nSkill, nLevel));
	TargetsAddToList(ptGame, hTarget, 0, hUnit->nTargetListNo);
	PathResetCollisionPattern(hTarget);
	return TRUE;
}

BOOL __fastcall SkillsBoneWall(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel)
{
	MISSILECREATE tCreate;
	SKILLSUMMON tSummon;
	SKILLSTXT *ptSkill;
	GAMEROOM *hRoom;
	UNIT *hWall;
	UNIT *hMissile;
	int nX;
	int nY;
	int nClass;
	int nMode;
	int nLength;
	int nDX;
	int nDY;
	BYTE bType;

	if (!SkillsGetTargetSpot(ptGame, hUnit, &nX, &nY))
		return FALSE;
	hRoom = RoomFindAt(UnitGetPathRoom(hUnit), nX, nY);
	if (hRoom == NULL || DungeonRoomIsTown(hRoom))
		return FALSE;
	SkillsSetDone(hUnit);
	ptSkill = SkillsGetRec(nSkill);
	if (nSkill == 0)
		return FALSE;
	nClass = SkillsGetSummonClass(hUnit, 0, nSkill, nLevel, &nMode, NULL, NULL);
	if (nClass < 0)
		return FALSE;
	bType = SkillsNecGetPetType(ptSkill);
	memset(&tSummon, 0, sizeof(tSummon));
	tSummon.dwFlags = 9;
	tSummon.hOwner = hUnit;
	tSummon.dwClassId = nClass;
	tSummon.dwAiKind = 0;
	tSummon.dwMode = nMode;
	tSummon.nX = nX;
	tSummon.nY = nY;
	tSummon.dwPetType = bType;
	tSummon.nMaxPets = NecFormula(hUnit, ptSkill->petmax, nSkill, nLevel);
	hWall = SkillsSummon(ptGame, &tSummon);
	if (hWall == NULL)
		return FALSE;
	AiSetOwner(ptGame, hWall, UnitGetId(hUnit), UnitGetType(hUnit), 0, 1);
	MonsterUniqueAddMod(ptGame, hWall, 15, 0);
	SkillsNecSetUpPet(ptGame, hUnit, hWall, nSkill, nLevel, 0);
	TargetsAddToFurtherList(ptGame, hWall, 0, 9);
	nX = UnitReadX(hWall);
	nY = UnitReadY(hWall);
	if (DungeonRoomIsTown(hRoom))
		return FALSE;
	nLength = NecFormula(hUnit, ptSkill->calc[1], nSkill, nLevel) / 2;
	if (nLength <= 1)
		return TRUE;
	if (ptSkill->srvmissilea >= 0 && ptSkill->srvmissilea < sgptDataTables->nNumMissiles)
	{
		memset(&tCreate, 0, sizeof(tCreate));
		tCreate.dwFlags = 33;
		tCreate.hSource = hUnit;
		tCreate.nX = nX;
		tCreate.nY = nY;
		tCreate.nSkill = nSkill;
		tCreate.nLevel = nLevel;
		tCreate.eMissile = ptSkill->srvmissilea;
		nDX = UnitReadX(hUnit) - nX;
		nDY = UnitReadY(hUnit) - nY;
		if (!nDX && !nDY)
			nDX = 1;
		tCreate.nDX = nX - nDY;
		tCreate.nDY = nY + nDX;
		hMissile = MissilesCreate(ptGame, &tCreate);
		if (hMissile != NULL)
		{
			MissileSetScratchFirst(hMissile, UnitGetId(hWall));
			MissileSetScratchSecond(hMissile, nLength);
		}
		tCreate.nDX = nX + nDY;
		tCreate.nDY = nY - nDX;
		hMissile = MissilesCreate(ptGame, &tCreate);
		if (hMissile != NULL)
		{
			MissileSetScratchFirst(hMissile, UnitGetId(hWall));
			MissileSetScratchSecond(hMissile, nLength);
		}
	}
	return TRUE;
}

static __inline UNIT *SkillsNecCreateBone(GAME *ptGame, UNIT *hUnit, int nX, int nY, int nSkill, int nLevel)
{
	SKILLSUMMON tSummon;
	SKILLSTXT *ptSkill;
	UNIT *hBone;
	int nClass;
	int nMode;
	BYTE bType;

	ptSkill = SkillsGetRec(nSkill);
	if (nSkill == 0)
		return NULL;
	nClass = SkillsGetSummonClass(hUnit, 0, nSkill, nLevel, &nMode, NULL, NULL);
	if (nClass < 0)
		return NULL;
	bType = SkillsNecGetPetType(ptSkill);
	if (DungeonRoomIsTown(RoomFindAt(UnitGetPathRoom(hUnit), nX, nY)))
		return NULL;
	memset(&tSummon, 0, sizeof(tSummon));
	tSummon.dwFlags = 9;
	tSummon.hOwner = hUnit;
	tSummon.dwClassId = nClass;
	tSummon.dwAiKind = 0;
	tSummon.dwMode = nMode;
	tSummon.dwPetType = bType;
	tSummon.nX = nX;
	tSummon.nY = nY;
	tSummon.nMaxPets = NecFormula(hUnit, ptSkill->petmax, nSkill, nLevel);
	hBone = SkillsSummon(ptGame, &tSummon);
	if (hBone == NULL)
		return NULL;
	SkillsNecSetUpPet(ptGame, hUnit, hBone, nSkill, nLevel, 0);
	MonsterUniqueAddMod(ptGame, hBone, 15, 0);
	TargetsAddToFurtherList(ptGame, hBone, 0, 9);
	return hBone;
}

static const int sganPrisonX[12] = { -1, 1, 3, 4, 4, 3, -1, 1, -3, -4, -4, -3 };
static const int sganPrisonY[12] = { -4, -4, -3, -1, 1, 3, 4, 4, 3, -1, 1, -3 };
extern const int gnPrisonBones = sizeof(sganPrisonX) / sizeof(sganPrisonX[0]);

BOOL __fastcall SkillsBonePrison(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel)
{
	UNIT *hFirst;
	UNIT *hBone;
	int nX;
	int nY;
	int i;

	if (!SkillsGetTargetSpot(ptGame, hUnit, &nX, &nY))
		return FALSE;
	SkillsSetDone(hUnit);
	hFirst = NULL;
	for (i = 0; i < 12; i++)
	{
		hBone = SkillsNecCreateBone(ptGame, hUnit, nX + sganPrisonX[i], nY + sganPrisonY[i], nSkill, nLevel);
		if (hBone == NULL)
			continue;
		if (hFirst == NULL)
		{
			hFirst = hBone;
			AiSetOwner(ptGame, hBone, UnitGetId(hUnit), UnitGetType(hUnit), 0, 1);
		}
		else
		{
			AiSetOwner(ptGame, hBone, UnitGetId(hFirst), UnitGetType(hFirst), 0, 0);
			AiAddMinion(ptGame, hFirst, hBone);
		}
		UnitSetLinkedUnit(hBone, hUnit);
		PathSetFacingImmediate(hBone->ptPath, StepGetSquareDirection(UnitReadX(hBone), UnitReadY(hBone), nX, nY));
	}
	return TRUE;
}

BOOL __fastcall SkillsPoisonExplosion(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel)
{
	SKILLSTXT *ptSkill;
	UNIT *hTarget;

	ptSkill = SkillsGetRec(nSkill);
	if (nSkill == 0)
		return FALSE;
	if (ptSkill->srvmissilea >= 0 && ptSkill->srvmissilea < sgptDataTables->nNumMissiles)
	{
		hTarget = SUnitGetTarget(ptGame, hUnit);
		if (hTarget == NULL || !SkillsUnitTestGuardB(hTarget))
			return FALSE;
		StatsUnitSetActiveStateBit(hTarget, STATE_CORPSE_NOSELECT, TRUE);
		UnitRoomAddToChangedList(hTarget);
		MissModeCreateRing(ptGame, hUnit, hTarget, ptSkill->srvmissilea, nSkill, nLevel, 0, 2, 0);
	}
	return TRUE;
}

static __inline int SkillsNecAddLife(UNIT *hUnit, int nAmount)
{
	int nLife;
	int nMax;

	if (nAmount <= 0)
		return 0;
	nLife = StatsUnitGetValue(hUnit, STATS_HITPOINTS, 0);
	nMax = StatsUnitCalcMaxHp(hUnit);
	nLife = nLife + nAmount;	/* FIT: both sums written out for the inline size (106 or more: SkillsBloodGolemLife calls the function at its third place); `+=` in both or in one gives 100 - 103 */
	if (nLife > nMax)
	{
		nAmount = nAmount + nMax - nLife;
		nLife = nMax;
	}
	StatsUnitSetValue(hUnit, STATS_HITPOINTS, nLife, 0);
	return nAmount;
}

static __inline MONSTATS *MonsterReadStats(UNIT *hUnit)
{
	MONSTERDATA *ptMonster;

	ptMonster = hUnit->uTypeData.ptMonsterData;
	return ptMonster != NULL ? ptMonster->ptMonStats : NULL;
}

BOOL __fastcall SkillsIronMaidenHit(GAME *ptGame, DWORD eEvent, UNIT *hUnit, UNIT *hTarget, DAMAGE *ptDamage, int nSkill, int nLevel)
{
	DAMAGE tDamage;
	SKILLSTXT *ptSkill;
	int nLvl;
	MONSTATS *ptStats;
	void *hList;
	UNIT *hSource;
	UNIT *hOwner;
	int nPercent;
	int nLife;
	BYTE bDrain;

	if (hTarget == NULL || hUnit == NULL)
		return FALSE;
	if (UnitGetType(hUnit) != UNIT_PLAYER && UnitGetType(hUnit) != UNIT_MONSTER)
		return FALSE;
	if (SUnitIsDead(hUnit))
		return FALSE;
	if (ptDamage == NULL)
		return FALSE;
	if (ptDamage->nPhysicalDamage <= 0)
		return FALSE;
	nLvl = nLevel;
	ptSkill = SkillsGetRec(nSkill);
	if (ptSkill == NULL)
		return FALSE;
	if (nLvl < 0)
		nLvl = 1;
	if (ptSkill->auratargetstate < 0 || ptSkill->auratargetstate >= sgptDataTables->nNumStates || !StatsGetState(hUnit, ptSkill->auratargetstate))
		return FALSE;
	hList = StatsFindListByState(hUnit, ptSkill->auratargetstate);
	if (hList == NULL)
		return FALSE;
	hSource = SUnitFind(ptGame, StatsGetListSourceType(hList), StatsGetListSourceId(hList));
	if (UnitGetType(hUnit) == UNIT_PLAYER || MonsterGetHirelingKind(hUnit))
	{
		if (UnitGetType(hTarget) == UNIT_PLAYER)
			nPercent = NecFormula(hSource, ptSkill->calc[1], nSkill, nLvl);
		else
			nPercent = NecFormula(hSource, ptSkill->calc[2], nSkill, nLvl);
	}
	else
		nPercent = NecFormula(hSource, ptSkill->calc[0], nSkill, nLvl);
	memset(&tDamage, 0, sizeof(tDamage));
	tDamage.nPhysicalDamage = UnitCalcPercent(ptDamage->nPhysicalDamage, nPercent, 100);
	tDamage.wFlags |= ptSkill->ResultFlags | 32;
	tDamage.dwFlags0 |= ptSkill->HitFlags;
	tDamage.dwHitClass = ptSkill->HitClass;
	SUnitDmgApply(ptGame, hTarget, hUnit, TRUE, &tDamage);
	SUnitDmgReact(ptGame, hTarget, hUnit, &tDamage);
	if (UnitGetType(hTarget) != UNIT_MONSTER || UnitGetClass(hTarget) != MONSTER_BLOODGOLEM)
		return TRUE;
	bDrain = 100;
	if (UnitGetType(hTarget) == UNIT_MONSTER)
	{
		ptStats = MonsterReadStats(hTarget);
		if (ptStats == NULL)
			return TRUE;
		bDrain = ptStats->Drain[ptGame->bDifficultyLevel];
		if (bDrain <= 0)
			return TRUE;
	}
	if (StatsUnitGetAlignment(hTarget))
		return TRUE;
	nLife = tDamage.nPhysicalDamage;
	if (bDrain != 100)
		nLife = UnitCalcPercent(nLife, bDrain, 100);
	hOwner = AiGetOwner(hUnit);
	if (hOwner != NULL && SUnitIsDead(hOwner))
		return TRUE;
	if (SUnitIsDead(hUnit))
		return TRUE;
	nLife = UnitCalcPercent(nLife, 20, 100);
	if (nLife <= 0)
		return TRUE;
	if (hOwner != NULL)
		nLife -= SkillsNecAddLife(hOwner, UnitCalcPercent(nLife, 50, 100));
	nLife -= SkillsNecAddLife(hUnit, nLife);
	if (hOwner != NULL && nLife > 0)
		SkillsNecAddLife(hOwner, nLife);
	UnitAddAnimOverlay(hUnit, OVERLAY_STEALLIFE, 0);
	if (hOwner != NULL)
		UnitAddAnimOverlay(hOwner, OVERLAY_STEALLIFE, 0);
	return TRUE;
}

BOOL __fastcall SkillsLifeTapHit(GAME *ptGame, DWORD eEvent, UNIT *hUnit, UNIT *hTarget, DAMAGE *ptDamage, int nSkill, int nLevel)
{
	SKILLSTXT *ptSkill;
	int nLvl;
	void *hList;
	UNIT *hSource;
	int nLife;
	int nMax;
	int nAdd;

	if (hUnit == NULL || hTarget == NULL)
		return FALSE;
	if (UnitGetType(hUnit) != UNIT_PLAYER && UnitGetType(hUnit) != UNIT_MONSTER)
		return FALSE;
	if (UnitGetType(hTarget) != UNIT_PLAYER && UnitGetType(hTarget) != UNIT_MONSTER)
		return FALSE;
	if (SUnitIsDead(hTarget) || ptDamage == NULL || ptDamage->nPhysicalDamage <= 0)
		return FALSE;
	nLvl = nLevel;
	ptSkill = SkillsGetRec(nSkill);
	if (ptSkill == NULL)
		return FALSE;
	if (nLvl < 0)
		nLvl = 1;
	if (ptSkill->auratargetstate < 0 || ptSkill->auratargetstate >= sgptDataTables->nNumStates || !StatsGetState(hUnit, ptSkill->auratargetstate))
		return FALSE;
	hList = StatsFindListByState(hUnit, ptSkill->auratargetstate);
	if (hList == NULL)
		return FALSE;
	hSource = SUnitFind(ptGame, StatsGetListSourceType(hList), StatsGetListSourceId(hList));
	nAdd = UnitCalcPercent(ptDamage->nPhysicalDamage, NecFormula(hSource, ptSkill->calc[0], nSkill, nLvl), 100);
	nLife = StatsUnitGetValue(hTarget, STATS_HITPOINTS, 0);
	nMax = StatsUnitCalcMaxHp(hTarget);
	if (nLife <= 0 || nMax <= 0)
		return FALSE;
	nLife += nAdd;
	nLife = D2Min(D2Max(1, nLife), nMax);
	StatsUnitSetValue(hTarget, STATS_HITPOINTS, nLife, 0);
	if (ptSkill->prgoverlay > 0 && ptSkill->prgoverlay < sgptDataTables->nNumOverlays)
		UnitAddAnimOverlay(hTarget, ptSkill->prgoverlay, 0);
	return TRUE;
}

BOOL __fastcall SkillsBoneArmorAbsorb(GAME *ptGame, DWORD eEvent, UNIT *hUnit, UNIT *hTarget, DAMAGE *ptDamage, int nSkill, int nLevel)
{
	SKILLSTXT *ptSkill;
	void *hList;
	int nStat;
	int nFull;
	int nLeft;
	int nPercent;
	int nChange;

	if (hUnit == NULL || ptDamage == NULL)
		return FALSE;
	ptSkill = SkillsGetRec(nSkill);
	if (ptSkill == NULL || ptSkill->aurastate < 0 || ptSkill->aurastate >= sgptDataTables->nNumStates)
		return FALSE;
	hList = StatsFindListByState(hUnit, ptSkill->aurastate);
	if (hList == NULL)
		return FALSE;
	nStat = ptSkill->aurastat[1];
	if (nStat < 0 || nStat >= sgptDataTables->nNumStats)
		return FALSE;
	nFull = StatsListGetValueA(hList, nStat, 0);
	if (nFull <= 0)
		return FALSE;
	nStat = ptSkill->aurastat[0];
	if (nStat < 0 || nStat >= sgptDataTables->nNumStats)
		return FALSE;
	nLeft = StatsListGetValueA(hList, nStat, 0);
	if (nLeft > 0)
	{
		if (nLeft <= ptDamage->nPhysicalDamage)
		{
			ptDamage->nPhysicalDamage -= nLeft;
			nLeft = 0;
		}
		else
		{
			nLeft -= ptDamage->nPhysicalDamage;
			ptDamage->nPhysicalDamage = 0;
		}
		StatsListSetValueB(hList, nStat, nLeft, 0);
	}
	if (nLeft)
	{
		nChange = StatsListGetValueA(hList, STATS_UNSENTPARAM1, 0);
		nPercent = UnitCalcPercent(nLeft, 100, nFull);
		nChange = nPercent - nChange;
		if (nChange < 0)
			nChange = -nChange;
		if (nChange >= 5)
		{
			StatsUnitSetActiveStateValue(hUnit, ptSkill->aurastate, TRUE);
			StatsListSetValueB(hList, STATS_UNSENTPARAM1, nPercent, 0);
		}
	}
	else
	{
		StatsUnitSetActiveStateBit(hUnit, ptSkill->aurastate, FALSE);
		StatsUnitUnlinkList(hUnit, hList);
		StatsListFree(hList);
	}
	return TRUE;
}

BOOL __fastcall SkillsBloodGolemLife(GAME *ptGame, DWORD eEvent, UNIT *hUnit, UNIT *hTarget, DAMAGE *ptDamage, int nSkill, int nLevel)
{
	MONSTATS *ptStats;
	UNIT *hOwner;
	int nLife;
	int nPercent;
	BYTE bDrain;
	int nHeal;

	if (hUnit == NULL || hTarget == NULL || ptDamage == NULL)
		return FALSE;
	if (UnitGetType(hTarget) != UNIT_PLAYER && UnitGetType(hTarget) != UNIT_MONSTER)
		return FALSE;
	bDrain = 100;
	if (UnitGetType(hTarget) == UNIT_MONSTER)
	{
		ptStats = MonsterReadStats(hTarget);
		if (ptStats == NULL)
			return FALSE;
		bDrain = ptStats->Drain[ptGame->bDifficultyLevel];
		if (bDrain <= 0)
			return FALSE;
	}
	if (StatsUnitGetAlignment(hTarget))
		return FALSE;
	nLife = ptDamage->nPhysicalDamage;
	if (bDrain != 100)
		nLife = UnitCalcPercent(nLife, bDrain, 100);
	nPercent = StatsUnitGetValue(hTarget, STATS_HITPOINTS, 0);
	nLife = D2Min(nLife, nPercent);
	hOwner = AiGetOwner(hUnit);
	if (hOwner != NULL && SUnitIsDead(hOwner))
		return FALSE;
	if (SUnitIsDead(hUnit))
		return FALSE;
	nPercent = SkillsCalcCurveParamOne(nLevel, nSkill);
	if (nPercent <= 0)
		return FALSE;
	nHeal = UnitCalcPercent(nLife, nPercent, 100);
	if (nHeal <= 0)
		return FALSE;
	nPercent = SkillsReadParamThree(nSkill);
	if (hOwner != NULL && nPercent > 0)
		nHeal -= SkillsNecAddLife(hOwner, UnitCalcPercent(nHeal, nPercent, 100));
	nHeal -= SkillsNecAddLife(hUnit, nHeal);
	if (hOwner != NULL && nHeal > 0)
		SkillsNecAddLife(hOwner, nHeal);
	UnitAddAnimOverlay(hUnit, OVERLAY_STEALLIFE, 0);
	if (nPercent > 0 && hOwner != NULL)
		UnitAddAnimOverlay(hOwner, OVERLAY_STEALLIFE, 0);
	return TRUE;
}

BOOL __fastcall SkillsBloodGolemShare(GAME *ptGame, DWORD eEvent, UNIT *hUnit, UNIT *hTarget, DAMAGE *ptDamage, int nSkill, int nLevel)
{
	MONSTATS *ptStats;
	UNIT *hOwner;
	int nLife;
	int nShare;

	if (hUnit == NULL || ptDamage == NULL || UnitGetType(hUnit) != UNIT_MONSTER || ptDamage->nTotalDamage <= 0)
		return FALSE;
	hOwner = AiGetOwner(hUnit);
	if (hOwner == NULL || SUnitIsDead(hOwner))
		return FALSE;
	nLife = StatsUnitGetValue(hOwner, STATS_HITPOINTS, 0);
	if (nLife < 256)
		return FALSE;
	ptStats = MonStatsGetRec(UnitGetClass(hUnit));
	if (ptStats == NULL || ptStats->Skill[0] < 0)
		return FALSE;
	nShare = UnitCalcPercent(ptDamage->nTotalDamage, SkillsReadParamFive(ptStats->Skill[0]), 100);
	nLife -= nShare;
	if (nLife < 256)
		nLife = 256;
	StatsUnitSetValue(hOwner, STATS_HITPOINTS, nLife, 0);
	ptDamage->nTotalDamage -= nShare;
	ptDamage->nTotalDamage = ptDamage->nTotalDamage <= 0 ? 0 : ptDamage->nTotalDamage;
	return TRUE;
}

BOOL __fastcall SkillsNecSlow(GAME *ptGame, DWORD eEvent, UNIT *hUnit, UNIT *hTarget, DAMAGE *ptDamage, int nSkill, int nLevel)
{
	SKILLSTATE tState;
	void *hList;
	int nSlow;

	if (hUnit == NULL || hTarget == NULL)
		return FALSE;
	nSlow = StatsGetTotalValue(hUnit, STATS_ITEM_SLOW, 0);
	if (!nSlow)
		return FALSE;
	if (UnitGetType(hTarget) == UNIT_PLAYER)
		nSlow = D2Min(nSlow, 50);
	else if (UnitGetType(hTarget) != UNIT_MONSTER)
		return FALSE;
	else if (MonsterUniqueTestFlags(hTarget, 12))
		nSlow = D2Min(nSlow, 50);
	else
		nSlow = D2Min(nSlow, 90);
	memset(&tState, 0, sizeof(tState));
	nSlow = -nSlow;
	tState.hSource = hUnit;
	tState.hTarget = hTarget;
	tState.nSkill = 0;
	tState.nLevel = 1;
	tState.nDuration = 750;
	tState.dwStatId = 67;
	tState.nStatValue = nSlow;
	tState.dwState = 24;
	hList = SkillsSetState(&tState);
	if (hList == NULL)
		return FALSE;
	StatsListSetValueA(hList, STATS_ATTACKRATE, nSlow, 0);
	StatsListSetValueA(hList, STATS_OTHER_ANIMRATE, nSlow, 0);
#line 2914
	UnitUpdateAnimRate(hTarget, D2_THIS_FILE, __LINE__);
	return TRUE;
}

int __fastcall SkillsBloodGolemHeal(GAME *ptGame, UNIT *hUnit, int nValue)
{
	MONSTATS *ptStats;
	UNIT *hGolem;
	int nMax;

	if (hUnit == NULL)
		return nValue;
	hGolem = PlayerPetsFind(ptGame, hUnit, 3, FALSE);
	if (hGolem == NULL)
		return nValue;
	if (UnitGetType(hGolem) != UNIT_MONSTER)
		return nValue;
	if (UnitGetClass(hGolem) != MONSTER_BLOODGOLEM)
		return nValue;
	if (nValue)
	{
		ptStats = MonStatsGetRec(UnitGetClass(hGolem));
		if (ptStats == NULL || ptStats->Skill[0] < 0)
			return nValue;
		nValue -= SkillsNecAddLife(hGolem, SkillsReadParamSix(ptStats->Skill[0]) * nValue / 100);
	}
	else
	{
		nMax = StatsUnitCalcMaxHp(hGolem);
		StatsUnitSetValue(hGolem, STATS_HITPOINTS, nMax, 0);
	}
	return nValue;
}
