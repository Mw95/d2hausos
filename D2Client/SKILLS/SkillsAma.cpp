#define D2_THIS_FILE "C:\\Projects\\Diablo2\\Source\\D2Client\\Skills\\SkillsAma.cpp"
#include "../D2Client.h"
#include "../D2Macros.h"

#define NUM_AMAZON_SKILLS			30
#define SKILL_AMAZON_FIRST			6

static BOOL __fastcall SkillsAmaOnJabStart(UNIT *ptUnit, int nLevel);
static void __fastcall SkillsAmaOnJabUse(UNIT *ptUnit, int nLevel);
static BOOL __fastcall SkillsAmaOnPoisonJavelinStart(UNIT *ptUnit, int nLevel);
static BOOL __fastcall SkillsAmaOnPlagueJavelinStart(UNIT *ptUnit, int nLevel);
static BOOL __fastcall SkillsAmaOnImpaleStart(UNIT *ptUnit, int nLevel);
static BOOL __fastcall SkillsAmaOnMultipleShotStart(UNIT *ptUnit, int nLevel);
static void __fastcall SkillsAmaOnMultipleShotUse(UNIT *ptUnit, int nLevel);
static BOOL __fastcall SkillsAmaOnStrafeStart(UNIT *ptUnit, int nLevel);
static void __fastcall SkillsAmaOnStrafeUse(UNIT *ptUnit, int nLevel);
static BOOL __fastcall SkillsAmaOnGuidedArrowStart(UNIT *ptUnit, int nLevel);
static void __fastcall SkillsAmaOnGuidedArrowUse(UNIT *ptUnit, int nLevel);
static void __fastcall SkillsAmaOnChargedStrikeUse(UNIT *ptUnit, int nLevel);
static BOOL __fastcall SkillsAmaOnFendStart(UNIT *ptUnit, int nLevel);
static void __fastcall SkillsAmaOnFendUse(UNIT *ptUnit, int nLevel);
static void __fastcall SkillsAmaOnLightningStrikeUse(UNIT *ptUnit, int nLevel);
static BOOL __fastcall SkillsAmaTestWeaponUsable(UNIT *ptUnit, int nLevel);
void __fastcall SkillsAmaOnSkillUse(UNIT *ptUnit, int nSkillId, int nLevel);
void __fastcall SkillsAmaOnSkillStart(UNIT *ptUnit, int nSkillId, int nLevel);

static const SKILLCLASS sgatAmazonSkills[NUM_AMAZON_SKILLS] =
{
	{ 0, -1, NULL, 27, NULL },
	{ 0, -1, SkillsAmaTestWeaponUsable, 12, NULL },
	{ 2241, 47, NULL, 65535, NULL },
	{ 0, -1, NULL, 65535, NULL },
	{ 0, -1, SkillsAmaOnJabStart, 65535, SkillsAmaOnJabUse },
	{ 0, -1, SkillsAmaTestWeaponUsable, 40, NULL },
	{ 0, -1, SkillsAmaOnMultipleShotStart, 65535, SkillsAmaOnMultipleShotUse },
	{ 2236, -1, NULL, 65535, NULL },
	{ 0, -1, NULL, 65535, NULL },
	{ 0, -1, SkillsAmaOnPoisonJavelinStart, 38, NULL },
	{ 0, -1, SkillsAmaTestWeaponUsable, 41, NULL },
	{ 2246, 49, NULL, 65535, NULL },
	{ 2236, -1, NULL, 65535, NULL },
	{ 0, -1, SkillsAmaOnImpaleStart, 65535, NULL },
	{ 0, -1, SkillsAmaTestWeaponUsable, 205, NULL },
	{ 0, -1, SkillsAmaTestWeaponUsable, 28, NULL },
	{ 0, -1, SkillsAmaOnGuidedArrowStart, 65535, SkillsAmaOnGuidedArrowUse },
	{ 0, -1, NULL, 65535, NULL },
	{ 0, -1, NULL, 65535, SkillsAmaOnChargedStrikeUse },
	{ 0, -1, SkillsAmaOnPlagueJavelinStart, 43, NULL },
	{ 2236, -1, SkillsAmaOnStrafeStart, 65535, SkillsAmaOnStrafeUse },
	{ 0, -1, SkillsAmaTestWeaponUsable, 85, NULL },
	{ 2275, -1, NULL, 65535, NULL },
	{ 2236, -1, NULL, 65535, NULL },
	{ 0, -1, SkillsAmaOnFendStart, 65535, SkillsAmaOnFendUse },
	{ 0, -1, SkillsAmaTestWeaponUsable, 87, NULL },
	{ 2275, -1, NULL, 65535, NULL },
	{ 0, -1, NULL, 65535, NULL },
	{ 0, -1, NULL, 65535, SkillsAmaOnLightningStrikeUse },
	{ 0, -1, SkillsAmaTestWeaponUsable, 206, NULL },
};

static BOOL __fastcall SkillsAmaOnJabStart(UNIT *ptUnit, int nLevel)
{
	DWORD ptSkill = D2CommonUnitGetSkillThirdCached(ptUnit);
	D2CommonSkillsSetNodeScratchC(ptSkill, 0);
	if (ptUnit->eType == UNIT_PLAYER)
		SoundInstCreateOrReuse(2251, ptUnit, 1, 0, 0);
	return TRUE;
}

static void __fastcall SkillsAmaOnJabUse(UNIT *ptUnit, int nLevel)
{
	if (ptUnit->bAnimEvent != 3)
		return;
	if (ptUnit->eType == UNIT_PLAYER)
		SoundInstCreateOrReuse(286, ptUnit, 0, 0, 0);
	if (ptUnit->eType == UNIT_MONSTER && ptUnit->dwClassId == 211)
		SoundInstCreateOrReuse(292, ptUnit, 0, 0, 0);
}

static BOOL __fastcall SkillsAmaOnPoisonJavelinStart(UNIT *ptUnit, int nLevel)
{
	int nDelay;

	if (!SkillsTestWeaponUsable(ptUnit))
		return FALSE;
	nDelay = UnitSndGetHitDelay(ptUnit, 3);
	SoundInstCreateOrReuse(2232, ptUnit, (DWORD)nDelay, 0, 0);
	return TRUE;
}

#line 98
static BOOL __fastcall SkillsAmaOnImpaleStart(UNIT *ptUnit, int nLevel)
{
	SoundInstCreateOrReuse(2247, ptUnit, 3, 0, 0);
	SoundInstCreateOrReuse(UnitSndGetHitClassSound(ptUnit, 6), ptUnit, 8, 0, 0);
	return TRUE;
}

static BOOL __fastcall SkillsAmaOnMultipleShotStart(UNIT *ptUnit, int nLevel)
{
	DWORD dwArrows;

	dwArrows = D2CommonCOMPOSITIsRangedAttack(ptUnit);
	if (!dwArrows)
		return dwArrows;
	return SkillsTestWeaponUsable(ptUnit) != 0;
}

static void __fastcall SkillsAmaOnMultipleShotUse(UNIT *ptUnit, int nLevel)
{
	CMISSILEARGS tCreate;
	int nX;
	int nY;
	int nDX;
	int nDY;
	int nCount;
	DWORD dwMissile;
	int i;

	ptUnit->dwFlags0 |= 64;
	nCount = D2CommonSkillsCalcParamOneByLevel(SKILL_MULTIPLE_SHOT, nLevel);
	if (!SkillsGetAimPosition(ptUnit, (DWORD *)&nX, (DWORD *)&nY))
		return;
	nDX = nX - (int)D2CommonUnitGetX(ptUnit);
	nDY = nY - (int)D2CommonUnitGetY(ptUnit);
	SkillsCalcStepLonger(&nDX, &nDY);
	SkillsCalcStepTurnShort(&nDX, &nDY);
	nX -= nDX * nCount / 2;
	nY -= nDY * nCount / 2;
	dwMissile = D2CommonUnitGetItemFlagsWord(ptUnit) != 1 ? 214 : 213;
	for (i = 0; i < 22; i++)
		((DWORD *)&tCreate)[i] = 0;
	tCreate.dwFlags = 2080;
	tCreate.hSource = ptUnit;
	tCreate.hSpawnLocation = ptUnit;
	tCreate.nLevel = nLevel;
	tCreate.dwMissile = dwMissile;
	tCreate.nActivate = (int)D2CommonSkillsGetTypeParamThree(SKILL_MULTIPLE_SHOT);
	if (nCount <= 0)
		return;
	do
	{
		tCreate.nDY = nY;
		tCreate.nDX = nX;
		MissileSpawnFromArgs(&tCreate);
		nX += nDX;
		nY += nDY;
	}
	while (--nCount);
}

#line 87

#line 158
extern BOOL __fastcall SkillsAmaTestMissileWeapon(UNIT *ptUnit);   __inline BOOL __fastcall SkillsAmaTestMissileWeapon(UNIT *ptUnit)
{
	return D2CommonCOMPOSITIsRangedAttack(ptUnit) && SkillsTestWeaponUsable(ptUnit);
}

#line 451
static BOOL __fastcall SkillsAmaTestWeaponUsable(UNIT *ptUnit, int nLevel)
{
	return SkillsTestWeaponUsable(ptUnit) != 0;
}

#line 163
static BOOL __fastcall SkillsAmaOnStrafeStart(UNIT *ptUnit, int nLevel)
{
	DWORD hSkill;
	UNIT *ptTarget;
	DWORD dwId;
	int nCount;
	int nMax;

	hSkill = D2CommonUnitGetSkillThirdCached(ptUnit);
	ptTarget = UnitFindPathTarget(ptUnit);
	if (!SkillsAmaTestMissileWeapon(ptUnit))
		return FALSE;
	if (!hSkill)
		return FALSE;
#line 186
	dwId = D2CommonSkillsGetNodeType(hSkill);
#line 182
	if (!ptTarget)
		ptTarget = SkillsFindNextUnitInRange(ptUnit, 0xFFFFFFFF, (int)D2CommonSkillsGetTypeParamFive(dwId), 0);
	if (!SkillsTestWeaponUsable(ptUnit))
		return FALSE;
	nCount = SkillsCountUnitsInRange(ptUnit, (int)D2CommonSkillsGetTypeParamFive(dwId));
	nMax = (int)D2CommonSkillsGetTypeParamThree(dwId) + nLevel - 1;
	if (nCount >= nMax)
		nCount = nMax;
	nMax = (int)D2CommonSkillsGetTypeParamFour(dwId);
	if (nCount >= nMax)
		nCount = nMax;
	if (!nCount)
		nCount = 1;
	D2CommonSkillsSetNodeScratchC(hSkill, nCount);
	if (ptTarget)
	{
		D2CommonSkillsSetNodeScratchD(hSkill, ptTarget->eType);
		D2CommonSkillsSetNodeScratchE(hSkill, ptTarget->dwId);
	}
	else
	{
		D2CommonSkillsSetNodeScratchD(hSkill, 1);
		D2CommonSkillsSetNodeScratchE(hSkill, 0xFFFFFFFF);
	}
	if (ptTarget)
		D2CommonPathTurnToSquare(ptUnit->ptPath, D2CommonUnitGetX(ptTarget), D2CommonUnitGetY(ptTarget), 0);
	return TRUE;
}

static void __fastcall SkillsAmaOnStrafeUse(UNIT *ptUnit, int nLevel)
{
	CMISSILEARGS tCreate;
	UNIT *ptTarget;
	DWORD dwId;
	int nX;
	int nY;
	int nLeft;
	DWORD hSkill;
	DWORD dwMissile;
	DWORD dwUnitX;
	UNIT *ptNext;
	int i;

	hSkill = D2CommonUnitGetSkillThirdCached(ptUnit);
	if (!hSkill)
		return;
#line 237
	dwId = D2CommonSkillsGetNodeType(hSkill);
#line 226
	nLeft = (int)D2CommonSkillsGetNodeScratchC(hSkill);
	if (!nLeft)
		return;
	ptTarget = UnitGetFromId(D2CommonSkillsGetNodeScratchE(hSkill), D2CommonSkillsGetNodeScratchD(hSkill));

	if (!ptTarget)
		ptTarget = SkillsFindNextUnitInRange(ptUnit, 0xFFFFFFFF, (int)D2CommonSkillsGetTypeParamFive(dwId), 0);
	if (ptTarget)
		D2CommonUnitSetTarget(ptUnit, ptTarget);
	nX = 0;
	nY = 0;
	SkillsGetAimPosition(ptUnit, (DWORD *)&nX, (DWORD *)&nY);
	dwMissile = D2CommonUnitGetItemFlagsWord(ptUnit) != 1 ? 214 : 213;
	for (i = 0; i < 22; i++)
		((DWORD *)&tCreate)[i] = 0;
	tCreate.dwFlags = 33;
	tCreate.hSource = ptUnit;
	dwUnitX = D2CommonUnitGetX(ptUnit);
	tCreate.nX = (int)dwUnitX;
	tCreate.nY = (int)D2CommonUnitGetY(ptUnit);
	tCreate.dwMissile = dwMissile;
	tCreate.nLevel = nLevel;
	tCreate.nDX = nX;
	tCreate.nDY = nY;
	MissileSpawnFromArgs(&tCreate);
	nLeft--;
	D2CommonSkillsSetNodeScratchC(hSkill, nLeft);
	if (!nLeft)
		return;
	if (ptTarget)
		ptNext = SkillsFindNextUnitInRange(ptUnit, ptTarget->dwId, (int)D2CommonSkillsGetTypeParamFive(dwId), 0);
	else
		ptNext = SkillsFindNextUnitInRange(ptUnit, 0xFFFFFFFF, (int)D2CommonSkillsGetTypeParamFive(dwId), 0);
	if (!ptNext)
		return;
	D2CommonPathTurnToSquare(ptUnit->ptPath, D2CommonUnitGetX(ptNext), D2CommonUnitGetY(ptNext), 0);

	D2CommonSkillsSetNodeScratchD(hSkill, ptNext->eType);
	D2CommonSkillsSetNodeScratchE(hSkill, ptNext->dwId);
	SkillsSetMissileSlowerByPercent(ptUnit, (int)D2CommonSkillsGetTypeParamSix(dwId));
}

static BOOL __fastcall SkillsAmaOnGuidedArrowStart(UNIT *ptUnit, int nLevel)
{
	return SkillsTestWeaponUsable(ptUnit) != 0;
}

static void __fastcall SkillsAmaOnGuidedArrowUse(UNIT *ptUnit, int nLevel)
{
	CMISSILEARGS tCreate;
	int nX;
	int nY;
	UNIT *ptTarget;
	UNIT *ptMissile;
	int nDX;
	int nDY;
	int i;

	ptUnit->dwFlags0 |= 64;
	ptTarget = UnitFindPathTarget(ptUnit);
	if (!SkillsGetAimPosition(ptUnit, (DWORD *)&nX, (DWORD *)&nY))
		return;
	for (i = 0; i < 22; i++)
		((DWORD *)&tCreate)[i] = 0;
	tCreate.dwFlags = 32;
	tCreate.hSource = ptUnit;
	tCreate.hSpawnLocation = ptUnit;
	tCreate.hTarget = ptTarget;
	tCreate.nDX = nX;
	tCreate.nDY = nY;
	tCreate.dwMissile = 86;
	if (!ptTarget)
		tCreate.dwFlags = 1056;
	ptMissile = MissileSpawnFromArgs(&tCreate);
	if (!ptMissile)
		return;
	if (ptTarget)
	{
		D2CommonMissileSetScratchFirst(ptMissile, 1);
		return;
	}
	D2CommonMissileSetScratchFirst(ptMissile, 2);
	nDX = nX - (int)D2CommonUnitGetX(ptUnit);
	nDY = nY - (int)D2CommonUnitGetY(ptUnit);
	D2CommonMissileSetScratchSecond(ptMissile, ((DWORD)(int)(short)nDY << 16) + (DWORD)(int)(short)nDX);
}

static void __fastcall SkillsAmaOnChargedStrikeUse(UNIT *ptUnit, int nLevel)
{
	CMISSILEARGS tCreate;
	int nTargetY;
	int nCount;
	UNIT *ptTarget;
	int nTargetX;
	int nFromX;
	int nFromY;
	int i;

	ptTarget = UnitFindPathTarget(ptUnit);
	if (!ptTarget)
		return;
	nCount = D2CommonSkillsCalcParamOneByLevel(SKILL_CHARGED_STRIKE, nLevel);
	nTargetX = (int)D2CommonUnitGetX(ptTarget);
	nTargetY = (int)D2CommonUnitGetY(ptTarget);
	nFromX = nTargetX + nTargetX - (int)D2CommonUnitGetX(ptUnit);
	nFromY = nTargetY + nTargetY - (int)D2CommonUnitGetY(ptUnit);
	for (i = 0; i < 22; i++)
		((DWORD *)&tCreate)[i] = 0;
	tCreate.nDX = nFromX;
	tCreate.nX = nTargetX;
	tCreate.dwFlags = 33;
	tCreate.hSource = ptUnit;
	tCreate.nY = nTargetY;
	tCreate.nDY = nFromY;
	tCreate.nLevel = nLevel;
	tCreate.dwMissile = 215;
	tCreate.pfnModify = SkillsSorOnMissileMadeSetPath;
	i = 0;
	if (0 >= nCount)
		return;
	for (; i < nCount; i++)
	{
		tCreate.dwModifyArg = (DWORD)i;
		MissileSpawnFromArgs(&tCreate);
	}
}

static BOOL __fastcall SkillsAmaOnFendStart(UNIT *ptUnit, int nLevel)
{
	DWORD hSkill;
	UNIT *ptTarget;
	int nY;

	hSkill = D2CommonUnitGetSkillThirdCached(ptUnit);
	ptTarget = UnitFindPathTarget(ptUnit);
	if (!hSkill)
		return FALSE;
	SoundInstCreateOrReuse(2251, ptUnit, 3, 0, 0);
	if (!ptTarget)
	{
		ptTarget = SkillsFindNextUnitInRange(ptUnit, 0xFFFFFFFF, SkillsGetWeaponReach(ptUnit), 4);
		if (!ptTarget)
		{
			D2CommonSkillsSetNodeScratchC(hSkill, 0);
			return TRUE;
		}
	}

	D2CommonPathTurnToSquare(ptUnit->ptPath, D2CommonUnitGetX(ptTarget), ((int)D2CommonUnitGetY(ptTarget)), 0);
	D2CommonSkillsSetNodeScratchC(hSkill, SkillsCountUnitsInRange(ptUnit, SkillsGetWeaponReach(ptUnit)));
	D2CommonSkillsSetNodeScratchD(hSkill, ptTarget->eType);
	D2CommonSkillsSetNodeScratchE(hSkill, ptTarget->dwId);
	return TRUE;
}

static void __fastcall SkillsAmaOnFendUse(UNIT *ptUnit, int nLevel)
{
	DWORD hSkill;
	DWORD dwType;
	UNIT *ptTarget;
	int nLeft;
	int nPercent;
	int nMode;

	hSkill = D2CommonUnitGetSkillThirdCached(ptUnit);
	dwType = D2CommonSkillsGetNodeScratchD(hSkill);
	ptTarget = UnitGetFromId(D2CommonSkillsGetNodeScratchE(hSkill), dwType);
	if (!ptTarget)
	{
		ptTarget = SkillsFindNextUnitInRange(ptUnit, D2CommonSkillsGetNodeScratchE(hSkill), SkillsGetWeaponReach(ptUnit), 4);
		if (!ptTarget)
			return;
	}
	nLeft = (int)D2CommonSkillsGetNodeScratchC(hSkill) - 1;
	D2CommonSkillsSetNodeScratchC(hSkill, nLeft);
	if (nLeft <= 0)
		return;
	ptTarget = SkillsFindNextUnitInRange(ptUnit, ptTarget->dwId, SkillsGetWeaponReach(ptUnit), 4);
	if (!ptTarget)
		return;
	D2CommonPathTurnToSquare(ptUnit->ptPath, D2CommonUnitGetX(ptTarget), D2CommonUnitGetY(ptTarget), 0);
	D2CommonSkillsSetNodeScratchD(hSkill, ptTarget->eType);
	D2CommonSkillsSetNodeScratchE(hSkill, ptTarget->dwId);
#line 508
	nPercent = (int)D2CommonSkillsGetTypeParamTwo(D2CommonSkillsGetNodeType(hSkill));
#line 406
	SkillsSetMissileSlowerByPercent(ptUnit, nPercent);
	nMode = D2CommonUnitGetStateByte(ptUnit);
	SoundInstCreateOrReuse(UnitSndGetHitClassSound(ptUnit, nMode), ptUnit, 0, 0, 0);
}

#line 87
static BOOL __fastcall SkillsAmaOnPlagueJavelinStart(UNIT *ptUnit, int nLevel)
{
	int nDelay;

	if (!SkillsTestWeaponUsable(ptUnit))
		return FALSE;
	nDelay = UnitSndGetHitDelay(ptUnit, 3);
	SoundInstCreateOrReuse(2232, ptUnit, (DWORD)nDelay, 0, 0);
	return TRUE;
}

#line 411
static void __fastcall SkillsAmaOnLightningStrikeUse(UNIT *ptUnit, int nLevel)
{
	SKILLFINDTARGET tFind;
	CMISSILEARGS tCreate;
	DWORD dwValue;
	UNIT *ptTarget;
	UNIT *ptNext;
	UNIT *ptMissile;
	int i;

	ptTarget = UnitFindPathTarget(ptUnit);
	if (!ptTarget)
		return;
	for (i = 0; i < 8; i++)
		((DWORD *)&tFind)[i] = 0;
	tFind.dwFlags = 3;
	tFind.hUnit = ptUnit;
	tFind.dwUnitId = ptTarget->dwId;
	tFind.nX = (int)D2CommonUnitGetX(ptTarget);
	tFind.nY = (int)D2CommonUnitGetY(ptTarget);
	tFind.nRange = (int)D2CommonSkillsGetTypeParamOne(SKILL_LIGHTNING_STRIKE);
	ptNext = SkillsFindNextTarget(&tFind);
	if (!ptNext)
		return;
	dwValue = D2CommonSkillsCalcParamThreeByLevel(SKILL_LIGHTNING_STRIKE, nLevel);
	for (i = 0; i < 22; i++)
		((DWORD *)&tCreate)[i] = 0;
	tCreate.dwFlags = 32;
	tCreate.hSource = ptUnit;
	tCreate.hSpawnLocation = ptTarget;
	tCreate.nLevel = nLevel;
	tCreate.dwMissile = 232;
	tCreate.nDX = (int)D2CommonUnitGetX(ptNext);
	tCreate.nDY = (int)D2CommonUnitGetY(ptNext);
	ptMissile = MissileSpawnFromArgs(&tCreate);
	if (!ptMissile)
		return;
	D2CommonMissileSetScratchFirst(ptMissile, dwValue);
}

#line 456
void __fastcall SkillsAmaOnSkillUse(UNIT *ptUnit, int nSkillId, int nLevel)
{
	DWORD hSkill;
	DWORD dwLight;

	hSkill = D2CommonUnitGetSkillThirdCached(ptUnit);
	nSkillId -= SKILL_AMAZON_FIRST;
#line 655
	D2ASSERT(nSkillId >= 0 && nSkillId < NUM_AMAZON_SKILLS);
	if (!hSkill)
		return;
	if (sgatAmazonSkills[nSkillId].dwMissile != 65535)
	{
		SkillsSpawnMissileTowardAim(ptUnit, sgatAmazonSkills[nSkillId].dwMissile, (DWORD)nLevel);
		ptUnit->dwFlags0 |= 64;
	}
	if (sgatAmazonSkills[nSkillId].pfnDo)
		sgatAmazonSkills[nSkillId].pfnDo(ptUnit, nLevel);
	else
		ptUnit->dwFlags0 |= 64;
	dwLight = D2CommonSkillsExchangeSelected(ptUnit, 0);
	if (dwLight)
		DLightMapDestroyLight((LIGHT *)dwLight);
}

void __fastcall SkillsAmaOnSkillStart(UNIT *ptUnit, int nSkillId, int nLevel)
{

	nSkillId -= SKILL_AMAZON_FIRST;
#line 683
	D2ASSERT(nSkillId >= 0 && nSkillId < NUM_AMAZON_SKILLS);
	if (sgatAmazonSkills[nSkillId].pfnStart && !sgatAmazonSkills[nSkillId].pfnStart(ptUnit, nLevel))
	{
		D2CommonUnitSetSkillThirdCached(ptUnit, 0);
		if (ptUnit->eType == UNIT_PLAYER)
			UnitSndChangeMode(ptUnit, 1);
		if (ptUnit->eType == UNIT_MONSTER)
			UnitSndChangeMode(ptUnit, 1);
		return;
	}
	if (sgatAmazonSkills[nSkillId].dwStartSound)
		SoundInstCreateOrReuse(sgatAmazonSkills[nSkillId].dwStartSound, ptUnit, 0, 0, 0);
	if (sgatAmazonSkills[nSkillId].nOverlay != -1)
		GfxUnitAddOverlay(ptUnit, (DWORD)sgatAmazonSkills[nSkillId].nOverlay, 2, 0, 0, 0, 0, 0);
	if (sgatAmazonSkills[nSkillId].dwMissile != 65535)
		SkillsSetUnitMissileLight(ptUnit, sgatAmazonSkills[nSkillId].dwMissile);
}
