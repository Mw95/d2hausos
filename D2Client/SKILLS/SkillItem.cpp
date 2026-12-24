#define D2_THIS_FILE "C:\\projects\\D2\\head\\Diablo2\\Source\\D2Client\\SKILLS\\SkillItem.cpp"
#include "D2Client.h"
#include "D2Macros.h"
#include "DataTbls.h"
#include "TblInlines.h"
#include "MonInlines.h"
#include "SkillFuncs.h"

#define STATE_CORPSENOSELECT 118

static DWORD sgdwNextBleedFrame;

BOOL __fastcall SkillsItemBleed(UNIT *ptUnit, int nSkill, int nLevel)
{
	DWORD dwFrame;

	dwFrame = GameGetFrame();
	if (dwFrame > sgdwNextBleedFrame)
	{
		sgdwNextBleedFrame = dwFrame + 5;
		MonsterSpawnBleedMissiles(ptUnit, 1, FALSE);
	}
	return TRUE;
}

BOOL __fastcall SkillItemCast(UNIT *ptUnit, int nSkill, int nLevel, UNIT *ptTarget, int nX, int nY, WORD wItem)
{
	PTSKILLSTXT ptSkill;
	UNIT *ptOldTarget;
	int nOldX;
	int nOldY;
	DWORD dwWasDone;
	BOOL fDone;
	BOOL fHidden;

	ptSkill = DataTblsGetSkills(nSkill);
	if (!ptSkill)
		return FALSE;
	ptOldTarget = UnitFindPathTarget(ptUnit);
	nOldX = PathGetTargetX(ptUnit->ptPath);
	nOldY = PathGetTargetY(ptUnit->ptPath);
	dwWasDone = (ptUnit->dwFlags0 >> 6) & 1;
	if (ptTarget)
		UnitSetTarget(ptUnit, ptTarget);
	else
		PathSetTargetCoord(ptUnit->ptPath, nX, nY);
	fDone = FALSE;
	if (SKILLS_TESTFLAG(ptSkill, SKILLSTXT_FLAG_ItemCltCheckStart))
	{
		fHidden = FALSE;
		if (ptTarget && UnitIsDead(ptTarget) && StatsGetState(ptTarget, STATE_CORPSENOSELECT))
		{
			fHidden = TRUE;
			StatsUnitSetActiveStateBit(ptTarget, STATE_CORPSENOSELECT, FALSE);
		}
		if (!SkillsStartSkill(ptUnit, nSkill, nLevel, -1))
			goto restore;
		if (fHidden)
			StatsUnitSetActiveStateBit(ptTarget, STATE_CORPSENOSELECT, TRUE);
	}
	if (ptSkill->ItemCastSound >= 0)
		SoundInstCreateOrReuse(ptSkill->ItemCastSound, ptUnit, 0, 0, 0);
	if (ptSkill->ItemCastOverlay >= 0 && ptSkill->ItemCastOverlay < sgptDataTables->nNumOverlays)
		GfxUnitAddOverlay(ptUnit, ptSkill->ItemCastOverlay, 2, 0, 0, 0, 0, 0);
	fDone = SkillsDoSkill(ptUnit, nSkill, nLevel, wItem);
restore:
	if (ptOldTarget)
		UnitSetTarget(ptUnit, ptOldTarget);
	else
		PathSetTargetCoord(ptUnit->ptPath, nOldX, nOldY);
	if (dwWasDone)
		ptUnit->dwFlags0 |= 64;
	else
		ptUnit->dwFlags0 &= ~64;
	return fDone;
}

BOOL __fastcall SkillItemCastOnUnit(UNIT *ptUnit, int nSkill, int nLevel, UNIT *ptTarget, WORD wItem)
{
	if (!ptUnit || !ptTarget)
		return FALSE;
	return SkillItemCast(ptUnit, nSkill, nLevel, ptTarget, 0, 0, wItem);
}

BOOL __fastcall SkillItemCastAtPoint(UNIT *ptUnit, int nSkill, int nLevel, int nX, int nY, WORD wItem)
{
	if (!ptUnit || !nX || !nY)
		return FALSE;
	return SkillItemCast(ptUnit, nSkill, nLevel, NULL, nX, nY, wItem);
}
