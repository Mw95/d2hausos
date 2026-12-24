/* The statement logic of all functions but UISkillDescDrawTwoTexts and UISkillDescDrawCountHint follows redivivus (https://github.com/jaenster/redivivus), MIT License, Copyright (c) 2026 the Redivivus contributors; licence text: LICENSE-redivivus. */
#define D2_THIS_FILE "C:\\projects\\D2\\head\\Diablo2\\Source\\D2Client\\UI\\SkillDesc.cpp"
#define DataTblsGetSkills_IN_FILE
#define UIInvCalcPercent_IN_FILE
#include "D2Client.h"
#include "DataTbls.h"
#include "TblInlines.h"
#include "ClientInlines.h"
#include "D2Macros.h"
#include "D2Lang.h"
void __fastcall UISkillDescDrawCountHint(DWORD dwCount, WORD wString);
int __fastcall UISkillDescCalcAuraRange(int nSkill, int nLevel);
static __inline BOOL UISkillDescIsBonusOnly(UNIT *ptUnit, int nSkill);
BOOL __fastcall UISkillDescWriteLine(UNIT *ptUnit, Unicode *pwszText, const SKILLSTXT *ptSkillTxt, int nSkill, int nLevel, int nCharges, int nLine, int nColor);
static __inline BOOL UISkillDescHasClassSkill(UNIT *ptUnit);
#define UIPANELX(nX)	(gnUiPanelX + (nX))
#define UIPANELY(nY)	(gnScreenHeight + gnUiPanelY + (nY) - 480)
#define NO_STRING	5382
#define STR(nString)	StrGetStringByIndex(nString)

typedef void (__fastcall *PFNSKILLDESCDRAW)(UNIT *ptUnit, SKILL *hSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nLeft, int nY, int nRight);
typedef void (__fastcall *PFNSKILLDESCRATING)(UNIT *ptUnit, SKILL *hSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int *pnFirst, DWORD *pdwFirstColor, int *pnSecond, DWORD *pdwSecondColor);
typedef void (__fastcall *PFNSKILLDESCDAMAGE)(UNIT *ptUnit, int *pnMin, int *pnMax, DWORD *pdwColor, int nPercent, int nBonus, SKILL *hSkill, int nSrcDam, UNIT *ptWeapon);

struct SKILLDESCPLACE
{
	int			nLeft;
	int			nY;
	int			nRight;
};

static void __fastcall UISkillDescCalcRatingWeapon(UNIT *ptUnit, SKILL *hSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int *pnFirst, DWORD *pdwFirstColor, int *pnSecond, DWORD *pdwSecondColor);
static void __fastcall UISkillDescCalcRatingPair(UNIT *ptUnit, SKILL *hSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int *pnFirst, DWORD *pdwFirstColor, int *pnSecond, DWORD *pdwSecondColor);
static void __fastcall UISkillDescCalcRatingThrown(UNIT *ptUnit, SKILL *hSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int *pnFirst, DWORD *pdwFirstColor, int *pnSecond, DWORD *pdwSecondColor);
static void __fastcall UISkillDescCalcRatingLeftThrow(UNIT *ptUnit, SKILL *hSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int *pnFirst, DWORD *pdwFirstColor, int *pnSecond, DWORD *pdwSecondColor);
static void __fastcall UISkillDescCalcRatingNoWeapon(UNIT *ptUnit, SKILL *hSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int *pnFirst, DWORD *pdwFirstColor, int *pnSecond, DWORD *pdwSecondColor);
static void __fastcall UISkillDescDrawAttackAndSkill(UNIT *ptUnit, SKILL *hSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nLeft, int nY, int nRight);
static void __fastcall UISkillDescDrawAttack(UNIT *ptUnit, SKILL *hSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nLeft, int nY, int nRight);
static void __fastcall UISkillDescDrawAttackPair(UNIT *ptUnit, SKILL *hSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nLeft, int nY, int nRight);
static void __fastcall UISkillDescDrawAttackPairPlain(UNIT *ptUnit, SKILL *hSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nLeft, int nY, int nRight);
static void __fastcall UISkillDescDrawAttackPairOrWeapon(UNIT *ptUnit, SKILL *hSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nLeft, int nY, int nRight);
static void __fastcall UISkillDescDrawFlatKick(UNIT *ptUnit, SKILL *hSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nLeft, int nY, int nRight);
static void __fastcall UISkillDescDrawThrowElement(UNIT *ptUnit, SKILL *hSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nLeft, int nY, int nRight);
static void __fastcall UISkillDescDrawThrow(UNIT *ptUnit, SKILL *hSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nLeft, int nY, int nRight);
static void __fastcall UISkillDescDrawLeftHandThrow(UNIT *ptUnit, SKILL *hSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nLeft, int nY, int nRight);
static void __fastcall UISkillDescDrawThrowAndSkill(UNIT *ptUnit, SKILL *hSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nLeft, int nY, int nRight);
static void __fastcall UISkillDescDrawWeaponPlusSkill(UNIT *ptUnit, SKILL *hSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nLeft, int nY, int nRight);
static void __fastcall UISkillDescDrawSkillPlusWeapon(UNIT *ptUnit, SKILL *hSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nLeft, int nY, int nRight);
static void __fastcall UISkillDescDrawWeaponAndSkill(UNIT *ptUnit, SKILL *hSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nLeft, int nY, int nRight);
static void __fastcall UISkillDescDrawDoubleThrow(UNIT *ptUnit, SKILL *hSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nLeft, int nY, int nRight);
static void __fastcall UISkillDescDrawPerSecond(UNIT *ptUnit, SKILL *hSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nLeft, int nY, int nRight);
static void __fastcall UISkillDescDrawInferno(UNIT *ptUnit, SKILL *hSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nLeft, int nY, int nRight);
static void __fastcall UISkillDescDrawSmite(UNIT *ptUnit, SKILL *hSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nLeft, int nY, int nRight);
static void __fastcall UISkillDescDrawVengeance(UNIT *ptUnit, SKILL *hSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nLeft, int nY, int nRight);
static void __fastcall UISkillDescDrawBlessedHammer(UNIT *ptUnit, SKILL *hSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nLeft, int nY, int nRight);
static void __fastcall UISkillDescDrawParamPercent(UNIT *ptUnit, SKILL *hSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nLeft, int nY, int nRight);
static void __fastcall UISkillDescDrawKick(UNIT *ptUnit, SKILL *hSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nLeft, int nY, int nRight);
static void __fastcall UISkillDescDrawKickNoWeapon(UNIT *ptUnit, SKILL *hSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nLeft, int nY, int nRight);
static void __fastcall UISkillDescDrawFormulaAndSkill(UNIT *ptUnit, SKILL *hSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nLeft, int nY, int nRight);
static void __fastcall UISkillDescDrawAttackChecked(UNIT *ptUnit, SKILL *hSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nLeft, int nY, int nRight);

int gnSkillDescUnused6fb8ccf0 = 16;	/* STAND-IN: dead data: 1.10 has a 16 here that nothing reads */
static int sgnSkillDescFirstLine = -6;
static int sgnSkillDescSecondLine = 2;

static PFNSKILLDESCDRAW sgapfnSkillDescDraw[36] =
{
	NULL,
	UISkillDescDrawAttackPair,
	UISkillDescDrawFlatKick,
	UISkillDescDrawThrowElement,
	UISkillDescDrawLeftHandThrow,
	UISkillDescDrawWeaponPlusSkill,
	UISkillDescDrawAttackAndSkill,
	UISkillDescDrawAttack,
	UISkillDescDrawPerSecond,
	UISkillDescDrawInferno,
	UISkillDescDrawSmite,
	UISkillDescDrawVengeance,
	UISkillDescDrawBlessedHammer,
	UISkillDescDrawDoubleThrow,
	UISkillDescDrawParamPercent,
	UISkillDescDrawKick,
	UISkillDescDrawKickNoWeapon,
	UISkillDescDrawFormulaAndSkill,
	UISkillDescDrawAttackChecked,
	UISkillDescDrawAttackPairOrWeapon,
	UISkillDescDrawAttackPairPlain,
	UISkillDescDrawThrow,
	UISkillDescDrawThrowAndSkill,
	UISkillDescDrawWeaponAndSkill,
	UISkillDescDrawSkillPlusWeapon,
};

static PFNSKILLDESCRATING sgapfnSkillDescRating[18] =
{
	NULL,
	UISkillDescCalcRatingWeapon,
	UISkillDescCalcRatingPair,
	UISkillDescCalcRatingThrown,
	UISkillDescCalcRatingLeftThrow,
	UISkillDescCalcRatingNoWeapon,
};

static SKILLDESCPLACE sgatSkillDescSheet[12] =
{
	{ 162, 93, 258 },
	{ 162, 101, 258 },
	{ 263, 98, 307 },
	{ 162, 160, 270 },
	{ 162, 163, 270 },
	{ 270, 160, 310 },
	{ 162, 117, 258 },
	{ 162, 125, 258 },
	{ 263, 122, 307 },
	{ 162, 184, 270 },
	{ 162, 187, 270 },
	{ 270, 184, 310 },
};

static const int sgaanSkillDescDamageStats[4][3] =
{
	{ 48, 49, 329 }, { 50, 51, 330 }, { 54, 55, 331 }, { 52, 53, -1 },
};
static const DWORD sgadwSkillDescDamageColors[4] = { 1, 9, 3, 3 };

static BYTE sgbSkillDescLinesSet = 0;
static BOOL sgfSkillDescHasSkill = FALSE;
static BYTE sgbSkillDescSheetSet = 0;

WORD UISkillDescGetNameString(int nSkill)	/* FIT: external and not inline, so that an uncalled copy is there; chosen for the fold order, no witness in 1.10 */
{
	const SKILLDESCTXT *ptDesc;

	ptDesc = SkillGetDescRow(nSkill);
	if (ptDesc == NULL)
		return NO_STRING;
	return ptDesc->str_name;
}

__inline WORD UISkillDescGetShortString(int nSkill)
{
	const SKILLDESCTXT *ptDesc;

	ptDesc = SkillGetDescRow(nSkill);
	if (ptDesc == NULL)
		return NO_STRING;
	return ptDesc->str_short;
}

WORD UISkillDescGetLongString(int nSkill)	/* FIT: external and not inline, so that an uncalled copy is there; chosen for the fold order, no witness in 1.10 */
{
	const SKILLDESCTXT *ptDesc;

	ptDesc = SkillGetDescRow(nSkill);
	if (ptDesc == NULL)
		return NO_STRING;
	return ptDesc->str_long;
}

__inline WORD UISkillDescGetAltString(int nSkill)
{
	const SKILLDESCTXT *ptDesc;

	ptDesc = SkillGetDescRow(nSkill);
	if (ptDesc == NULL)
		return NO_STRING;
	return ptDesc->str_alt;
}

__inline DWORD UISkillDescGetElementColor(BYTE bEType)
{
	switch (bEType)
	{
	case 1:
		return 1;
	case 2:
		return 9;
	case 3:
		return 3;
	case 4:
		return 3;
	case 5:
		return 2;
	default:
		return 0;
	}
}

static BOOL __fastcall UISkillDescWriteInt(Unicode *pwszText, int nValue, BOOL fSigned)
{
	char szNumber[32];

	if (fSigned != FALSE && nValue >= 0)
		wsprintfA(szNumber, "+%d", nValue);
	else
		wsprintfA(szNumber, "%d", nValue);
	Unicode::toUnicode(pwszText, szNumber, 32);
	return TRUE;
}

static void __fastcall UISkillDescWriteMinMaxNumber(Unicode *pwszText, int nMin, int nMax, BOOL fSigned, BOOL fShort)
{
	char szNumber[32];

	if (fShort != FALSE && (nMin >= 10000 || nMax >= 10000))
	{
		if (nMin >= 10000)
			wsprintfA(szNumber, "%s%dK-%dK", fSigned ? "+" : "", (nMin + 500) / 1000, (nMax + 500) / 1000);
		else
			wsprintfA(szNumber, "%s%d-%dK", fSigned ? "+" : "", nMin, (nMax + 500) / 1000);
	}
	else if (fSigned != FALSE)
		wsprintfA(szNumber, "+%d-%d", nMin, nMax);
	else
		wsprintfA(szNumber, "%d-%d", nMin, nMax);
	Unicode::toUnicode(pwszText, szNumber, 32);
}

static BOOL __fastcall UISkillDescWriteDamageNumber(Unicode *pwszText, int nMin, int nMax, BOOL fSigned)
{
	if (nMin == nMax)
		return UISkillDescWriteInt(pwszText, nMin, fSigned);
	else	/* FIT: inline size: the else: UISkillDescDrawThrowAndSkill */
	{
		UISkillDescWriteMinMaxNumber(pwszText, nMin, nMax, fSigned, TRUE);
		return TRUE;
	}
}

int UISkillDescCalcDamagePercent(int nSkill, int nLevel)	/* FIT: external and not static: 1.14d's bytes are nearer to external (0.97 against 0.63), but chosen for the fold order */
{
	PTSKILLSTXT ptSkill;

	ptSkill = DataTblsGetSkills(nSkill);
	if (ptSkill == NULL)
		return 0;
	if (nLevel <= 0)
		return 0;
	return (nLevel - 1) * ptSkill->Param[3] + ptSkill->Param[2];
}

static BOOL __fastcall UISkillDescCalcAttackRating(UNIT *ptUnit, int *pnRating, DWORD *pdwColor, int nLevel, SKILL *hSkill, UNIT *ptWeapon)
{
	const SKILLSTXT *ptSkillTxt;
	int nToHit;
	int nCharges;

	if (ptUnit == NULL || hSkill == NULL)
		return FALSE;
	ptSkillTxt = (const SKILLSTXT *)SkillsGetNodeTypeRecord(hSkill);
	if (ptSkillTxt == NULL)
		return FALSE;
	*pdwColor = 0;
	*pnRating = (int)UnitGetAttackerIndexedValue(ptUnit);
	if (ptWeapon == NULL && ptUnit->ptInventory != NULL)
		ptWeapon = (UNIT *)INVENTORYFindEquippedMatch(ptUnit->ptInventory);
	if (ptWeapon != NULL && ITEMSGetType(ptWeapon) == 38)
	{
		*pnRating = 0;
		*pdwColor = 0;
	}
	nToHit = SkillsGetItemSkillValueAny(ptUnit, ptWeapon, hSkill, 0);
	nToHit += StatsGetTotalValue(ptUnit, 119, 0);
	nToHit += SkillsCalcToHitByLevel(ptUnit, ptSkillTxt->skill, nLevel);
	if (ptSkillTxt->abFlags[0] & gdwBitMasks[3])
	{
		nCharges = StatsUnitGetValue(ptUnit, 325, 0);
		if (nCharges != 0)
		{
			nToHit += nCharges;
			*pdwColor = 3;
		}
	}
	*pnRating += *pnRating * nToHit / 100;
	if (StatsUnitTestToHitRaised(ptUnit) != FALSE)
		*pdwColor = 3;
	if (StatsUnitTestToHitLowered(ptUnit) != FALSE)
		*pdwColor = 1;
	return TRUE;
}

static void __fastcall UISkillDescCalcAttackRatingWeapon(UNIT *ptUnit, int *pnRating, int *pnRatingColor, DWORD *pdwUnused, int nPercent, int nLevel, SKILL *hSkill, int nSrcDam, UNIT *ptWeapon)
{
	UISkillDescCalcAttackRating(ptUnit, pnRating, (DWORD *)pnRatingColor, nLevel, hSkill, ptWeapon);
}

static void __fastcall UISkillDescCalcRatingWeapon(UNIT *ptUnit, SKILL *hSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int *pnFirst, DWORD *pdwFirstColor, int *pnSecond, DWORD *pdwSecondColor)
{
	UNIT *ptWeapon;

	ptWeapon = NULL;
	if (ptUnit->ptInventory != NULL)
		ptWeapon = (UNIT *)INVENTORYFindEquippedMatch(ptUnit->ptInventory);
	*pnFirst = 0;
	*pdwFirstColor = 0;
	UISkillDescCalcAttackRating(ptUnit, pnFirst, pdwFirstColor, nLevel, hSkill, ptWeapon);
}

static void __fastcall UISkillDescCalcRatingNoWeapon(UNIT *ptUnit, SKILL *hSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int *pnFirst, DWORD *pdwFirstColor, int *pnSecond, DWORD *pdwSecondColor)
{
	UNIT *ptWeapon;
	BOOL fInUse;
	int nToHit;
	int nCharges;

	ptWeapon = NULL;
	if (ptUnit->ptInventory != NULL)
		ptWeapon = (UNIT *)INVENTORYFindEquippedMatch(ptUnit->ptInventory);
	*pnFirst = 0;
	*pdwFirstColor = 0;
	if (hSkill == NULL)
		return;
	if (ptWeapon != NULL)
	{
		int nMode = 0;

		fInUse = (BOOL)StatsTestModifying(ptWeapon, &nMode);
		StatsUnitApplyDye(ptUnit, ptWeapon, 0);
		*pnFirst = (int)UnitGetAttackerIndexedValue(ptUnit);
		if (fInUse != FALSE)
			StatsUnitApplyDye(ptUnit, ptWeapon, nMode);
		else
			StatsUnitRemoveDye(ptUnit, ptWeapon);
	}
	else
		*pnFirst = (int)UnitGetAttackerIndexedValue(ptUnit);
	nToHit = StatsGetTotalValue(ptUnit, 119, 0);
	nToHit += SkillsCalcToHitByLevel(ptUnit, ptSkillTxt->skill, nLevel);
	if (ptSkillTxt->abFlags[0] & gdwBitMasks[3])
	{
		nCharges = StatsUnitGetValue(ptUnit, 325, 0);
		if (nCharges != 0)
		{
			nToHit += nCharges;
			*pdwFirstColor = 3;
		}
	}
	*pnFirst += *pnFirst * nToHit / 100;
	if (StatsUnitTestToHitRaised(ptUnit) != FALSE)
		*pdwFirstColor = 3;
	if (StatsUnitTestToHitLowered(ptUnit) != FALSE)
		*pdwFirstColor = 1;
}

static UNIT *__fastcall UISkillDescSelectOtherWeapon(UNIT *ptUnit)
{
	INVENTORY *ptInventory;
	UNIT *ptWeapon;
	UNIT *ptOther;
	int nLoc;

	if (UnitIsBarbarian(ptUnit) == FALSE)
		return NULL;
	ptInventory = ptUnit->ptInventory;
	if (ptInventory == NULL)
		return NULL;
	ptWeapon = (UNIT *)INVENTORYFindEquippedMatch(ptInventory);
	if (ptWeapon == NULL)
		return NULL;
	nLoc = ITEMSGetCategory(ptWeapon);
	ptOther = (UNIT *)INVENTORYGetLocSlot(ptInventory, nLoc == 4 ? 5 : 4);
	if (ptOther == NULL || ptOther == ptWeapon)
		return NULL;
	if (ITEMSIsA(ptOther, 45) == FALSE)
		return NULL;
	if (ITEMSTestEffectsActive(ptWeapon) == FALSE || ITEMSTestEffectsActive(ptOther) == FALSE)
		return NULL;
	if (StatsTestModifying(ptWeapon, NULL) != NULL)
		StatsUnitApplyDye(ptUnit, ptWeapon, 0);
	if (StatsTestModifying(ptOther, NULL) != NULL)
		StatsUnitApplyDye(ptUnit, ptOther, 1);
	return ptOther;
}

static UNIT *__fastcall UISkillDescRestoreWeapon(UNIT *ptUnit)
{
	INVENTORY *ptInventory;
	UNIT *ptWeapon;
	UNIT *ptOther;
	int nLoc;

	if (UnitIsBarbarian(ptUnit) == FALSE)
		return NULL;
	ptInventory = ptUnit->ptInventory;
	if (ptInventory == NULL)
		return NULL;
	ptWeapon = (UNIT *)INVENTORYFindEquippedMatch(ptInventory);
	if (ptWeapon == NULL)
		return NULL;
	nLoc = ITEMSGetCategory(ptWeapon);
	ptOther = (UNIT *)INVENTORYGetLocSlot(ptInventory, nLoc == 4 ? 5 : 4);
	if (ptOther == NULL || ptOther == ptWeapon)
	{
		if (ITEMSTestEffectsActive(ptWeapon) != FALSE)
			StatsUnitApplyDye(ptUnit, ptWeapon, 1);
		return ptWeapon;
	}
	if (ITEMSIsA(ptOther, 45) == FALSE)
	{
		if (ITEMSTestEffectsActive(ptWeapon) != FALSE)
			StatsUnitApplyDye(ptUnit, ptWeapon, 1);
		return ptWeapon;
	}
	if (ITEMSTestEffectsActive(ptWeapon) == FALSE || ITEMSTestEffectsActive(ptOther) == FALSE)
	{
		if (ITEMSTestEffectsActive(ptWeapon) != FALSE)
			StatsUnitApplyDye(ptUnit, ptWeapon, 1);
		return ptWeapon;
	}
	StatsUnitApplyDye(ptUnit, ptOther, 0);
	StatsUnitApplyDye(ptUnit, ptWeapon, 1);
	return ptWeapon;
}

static BOOL __fastcall UISkillDescCalcWeaponPair(UNIT *ptUnit, int *pnMin, int *pnMax, DWORD *pdwColor, int *pnSecondMin, int *pnSecondMax, DWORD *pdwSecondColor, SKILL *hSkill, PFNSKILLDESCDAMAGE pfnCalc, int nPercent, int nBonus)
{
	INVENTORY *ptInventory;
	UNIT *ptFirst;
	UNIT *ptSecond;
	UNIT *ptWeapon;

	ptInventory = ptUnit->ptInventory;
	if (ptInventory == NULL)
		return FALSE;
	if (UnitIsBarbarian(ptUnit) == FALSE)
		return FALSE;
	ptFirst = (UNIT *)INVENTORYGetLocSlot(ptInventory, 4);
	if (ITEMSTestEffectsActive(ptFirst) == FALSE || ITEMSIsA(ptFirst, 38) != FALSE)
		ptFirst = NULL;
	ptSecond = (UNIT *)INVENTORYGetLocSlot(ptInventory, 5);
	if (ITEMSTestEffectsActive(ptSecond) == FALSE || ITEMSIsA(ptSecond, 38) != FALSE)
		ptSecond = NULL;
	if (ptFirst != NULL && ptSecond != NULL)
	{
		ptWeapon = UISkillDescSelectOtherWeapon(ptUnit);
		if (ptWeapon != NULL)
			pfnCalc(ptUnit, pnSecondMin, pnSecondMax, pdwSecondColor, nPercent, nBonus, hSkill, 0, ptWeapon);
		else
		{
			*pnSecondMin = 0;
			*pnSecondMax = 0;
		}
		ptWeapon = UISkillDescRestoreWeapon(ptUnit);
		if (ptWeapon != NULL)
			pfnCalc(ptUnit, pnMin, pnMax, pdwColor, nPercent, nBonus, hSkill, 0, ptWeapon);
		else
		{
			*pnMin = 0;
			*pnMax = 0;
		}
		return TRUE;
	}
	ptWeapon = (UNIT *)INVENTORYFindEquippedMatch(ptInventory);
	if (ptWeapon != NULL && ITEMSTestEffectsActive(ptWeapon) != FALSE)
		StatsUnitApplyDye(ptUnit, ptWeapon, 1);
	pfnCalc(ptUnit, pnMin, pnMax, pdwColor, nPercent, nBonus, hSkill, 0, NULL);
	return TRUE;
}

static void __fastcall UISkillDescCalcRatingPair(UNIT *ptUnit, SKILL *hSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int *pnFirst, DWORD *pdwFirstColor, int *pnSecond, DWORD *pdwSecondColor)
{
	if (UnitIsBarbarian(ptUnit) != FALSE)
	{
		UISkillDescCalcWeaponPair(ptUnit, pnFirst, (int *)pdwFirstColor, NULL, pnSecond, (int *)pdwSecondColor, NULL, hSkill, UISkillDescCalcAttackRatingWeapon, 0, nLevel);
		return;
	}
	UISkillDescCalcRatingWeapon(ptUnit, hSkill, ptSkillTxt, nLevel, pnFirst, pdwFirstColor, pnSecond, pdwSecondColor);
}

static BOOL __fastcall UISkillDescCalcThrownAttackRating(UNIT *ptUnit, int *pnRating, DWORD *pdwColor, int nLevel, SKILL *hSkill, UNIT *ptWeapon)
{
	const SKILLSTXT *ptSkillTxt;
	int nToHit;

	if (hSkill == NULL)
		return FALSE;
	ptSkillTxt = (const SKILLSTXT *)SkillsGetNodeTypeRecord(hSkill);
	if (ptSkillTxt == NULL)
		return FALSE;
	*pnRating = (int)UnitGetAttackerIndexedValue(ptUnit);
	if (ptWeapon == NULL && ptUnit->ptInventory != NULL)
		ptWeapon = (UNIT *)INVENTORYFindEquippedMatch(ptUnit->ptInventory);
	if (ptWeapon != NULL && ITEMSGetType(ptWeapon) == 38)
	{
		*pnRating = 0;
		*pdwColor = 0;
	}
	nToHit = 0;
	if (StatsGetState(ptUnit, 78) != 0)
		nToHit = SkillsGetItemSkillValueAny(ptUnit, ptWeapon, hSkill, 0);
	nToHit += StatsGetTotalValue(ptUnit, 119, 0);
	nToHit += SkillsCalcToHitByLevel(ptUnit, ptSkillTxt->skill, nLevel);
	*pnRating += *pnRating * nToHit / 100;
	*pdwColor = 0;
	if (StatsUnitTestToHitRaised(ptUnit) != FALSE)
		*pdwColor = 3;
	if (StatsUnitTestToHitLowered(ptUnit) != FALSE)
		*pdwColor = 1;
	return TRUE;
}

static void __fastcall UISkillDescCalcRatingThrown(UNIT *ptUnit, SKILL *hSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int *pnFirst, DWORD *pdwFirstColor, int *pnSecond, DWORD *pdwSecondColor)
{
	*pnFirst = 0;
	*pdwFirstColor = 0;
	UISkillDescCalcThrownAttackRating(ptUnit, pnFirst, pdwFirstColor, nLevel, hSkill, NULL);
}

static void __fastcall UISkillDescCalcRatingLeftThrow(UNIT *ptUnit, SKILL *hSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int *pnFirst, DWORD *pdwFirstColor, int *pnSecond, DWORD *pdwSecondColor)
{
	UISkillDescCalcWeaponPair(ptUnit, pnFirst, (int *)pdwFirstColor, NULL, pnSecond, (int *)pdwSecondColor, NULL, hSkill, UISkillDescCalcAttackRatingWeapon, 0, nLevel);
	*pnFirst = *pnSecond;
	*pdwFirstColor = *pdwSecondColor;
	*pnSecond = 0;
	*pdwSecondColor = 0;
}

void __fastcall UISkillDescDrawTwoTexts(const Unicode *pwszFirst, const Unicode *pwszSecond, int nLeft, int nY, int nRight, DWORD dwFirstColor, DWORD dwSecondColor)
{
	D2WinFontSet(6);
	if (sgbSkillDescLinesSet == 0)
	{
		if (StrGetUseLanguage() >= 6 && StrGetUseLanguage() <= 9)
			sgnSkillDescFirstLine = -7;
		else
			sgnSkillDescFirstLine = -6;
		sgbSkillDescLinesSet = 1;
	}
	UICharDrawTextCentered(UIPANELX(nLeft), UIPANELY(sgnSkillDescFirstLine + nY), UIPANELX(nRight), pwszFirst, dwFirstColor);
	UICharDrawTextCentered(UIPANELX(nLeft), UIPANELY(sgnSkillDescSecondLine + nY), UIPANELX(nRight), pwszSecond, dwSecondColor);
}

static int __fastcall UISkillDescCalcChargePercent(void)
{
	UNIT *ptPlayer;
	STATLIST *ptStatsList;
	PTSKILLSTXT ptSkill;
	int nTotal;
	int nSkill;
	int nLevel;
	int nCharges;
	int i;

	ptPlayer = UnitGetPlayer();
	if (ptPlayer == NULL)
		return 0;
	nTotal = 0;
	for (i = 0; i < sgptDataTables->tStatesPgsv.nCount; i++)
	{
		if (StatsGetState(ptPlayer, sgptDataTables->tStatesPgsv.pwStates[i]) != 0)
		{
			ptStatsList = StatsFindListByState(ptPlayer, sgptDataTables->tStatesPgsv.pwStates[i]);
			if (ptStatsList != NULL)
			{
				nSkill = StatsListGetValueA(ptStatsList, 350, 0);
				if (nSkill > 0 && nSkill < sgptDataTables->nNumSkills && (ptSkill = &sgptDataTables->ptSkillsTxt[nSkill]))
				{
					nLevel = StatsListGetValueA(ptStatsList, 351, 0);
					if (nLevel > 0 && ptSkill->prgdam == 1 && ptSkill->aurastat[0] >= 0 && ptSkill->aurastat[0] < sgptDataTables->nNumStats)
					{
						nCharges = StatsListGetValueA(ptStatsList, ptSkill->aurastat[0], 0);
						if (nCharges > 0)
							nTotal += UISkillDescCalcAuraRange(nSkill, nLevel) * nCharges;
					}
				}
			}
		}
	}
	return nTotal;
}

static BOOL __fastcall UISkillDescCalcWeaponDamage(UNIT *ptUnit, int *pnMin, int *pnMax, DWORD *pdwColor, int nPercent, int nBonus, SKILL *hSkill, int nSrcDam, UNIT *ptWeapon, BOOL fWeaponOnly)
{
	const SKILLSTXT *ptSkillTxt;
	INVENTORY *ptInventory;
	int nLow, nHigh;
	int nMinPercent;
	int nMaxPercent;
	int nStat;
	int nItem;

	if (hSkill == NULL)
		return FALSE;
	ptSkillTxt = (const SKILLSTXT *)SkillsGetNodeTypeRecord(hSkill);
	if (ptSkillTxt == NULL)
		return FALSE;
	ptInventory = ptUnit->ptInventory;
	if (ptInventory == NULL)
		return FALSE;
	if (ptWeapon == NULL)
		ptWeapon = (UNIT *)INVENTORYFindEquippedMatch(ptInventory);
	if (ptWeapon != NULL)
	{
		ItemTblsGetItemStats(UnitGetClass(ptWeapon));
		if (fWeaponOnly != FALSE)
		{
			nLow = StatsUnitGetExportValue(ptUnit, ptWeapon, 21);
			nHigh = StatsUnitGetExportValue(ptUnit, ptWeapon, 22);
		}
		else if (INVENTORYTestCanEquipSlot(ptUnit, ptInventory) != 2)
		{
			nLow = StatsUnitGetValue(ptUnit, 21, 0);
			nHigh = StatsUnitGetValue(ptUnit, 22, 0);
		}
		else
		{
			nLow = StatsUnitGetValue(ptUnit, 23, 0);
			nHigh = StatsUnitGetValue(ptUnit, 24, 0);
		}
	}
	else
	{
		nLow = StatsUnitGetValue(ptUnit, 21, 0) + 1;
		nHigh = StatsUnitGetValue(ptUnit, 22, 0) + 2;
	}
	if (nSrcDam == 0)
		nSrcDam = ptSkillTxt->SrcDam;
	if (nSrcDam != 128)
	{
		nLow = nLow * nSrcDam / 128;
		nHigh = nHigh * nSrcDam / 128;
	}
	if (nSrcDam != 0)
	{
		if (nLow < 1)
			nLow = 1;
		*pnMin += nLow;
		if (nHigh < 2)
			nHigh = 2;
		*pnMax += nHigh;
	}
	nPercent += StatsUnitGetValue(ptUnit, 25, 0);
	nPercent += SkillsGetItemSkillValueAny(ptUnit, ptWeapon, hSkill, 1);
	nMinPercent = StatsUnitGetValue(ptUnit, 18, 0);
	nMaxPercent = StatsUnitGetValue(ptUnit, 17, 0);
	if (ptSkillTxt->abFlags[0] & gdwBitMasks[3])
	{
		nStat = UISkillDescCalcChargePercent();
		if (nStat != 0)
		{
			nPercent += nStat;
			*pdwColor = 3;
		}
	}
	nItem = 0;
	if (ptWeapon != NULL)
	{
		nStat = (short)ITEMSGetTypeStrBonus(ptWeapon);
		if (nStat != 0)
			nPercent += StatsUnitGetValue(ptUnit, 0, 0) * nStat / 100;
		nStat = (short)ITEMSGetTypeDexBonus(ptWeapon);
		if (nStat != 0)
			nPercent += StatsUnitGetValue(ptUnit, 2, 0) * nStat / 100;
		nItem = StatsGetTotalValue(ptWeapon, 111, 0);
	}
	else
		nPercent += StatsUnitGetValue(ptUnit, 0, 0);
	if (StatsUnitTestDamageRaised(ptUnit) != FALSE)
		*pdwColor = 3;
	if (StatsUnitTestDamageLowered(ptUnit) != FALSE)
		*pdwColor = 1;
	if (nPercent <= -90)
		nPercent = -90;
	*pnMin = *pnMin * (nMinPercent + nPercent + 100) / 100 + nItem + nBonus;
	*pnMax = *pnMax * (nMaxPercent + nPercent + 100) / 100 + nItem + nBonus;
	return TRUE;
}

static BOOL __fastcall UISkillDescAddChargeDamage(UNIT *ptUnit, int *pnMin, int *pnMax, DWORD *pdwColor)
{
	STATLIST *ptStatsList;
	PTSKILLSTXT ptSkill;
	const SKILLDESCTXT *ptDesc;
	int nSkill;
	int nLevel;
	int nCharges;
	int nMissile;
	int i;

	for (i = 0; i < sgptDataTables->tStatesPgsv.nCount; i++)
	{
		if (StatsGetState(ptUnit, sgptDataTables->tStatesPgsv.pwStates[i]) != 0)
		{
			ptStatsList = StatsFindListByState(ptUnit, sgptDataTables->tStatesPgsv.pwStates[i]);
			if (ptStatsList != NULL)
			{
				nSkill = StatsListGetValueA(ptStatsList, 350, 0);
				if (nSkill > 0 && nSkill < sgptDataTables->nNumSkills && (ptSkill = &sgptDataTables->ptSkillsTxt[nSkill]))
				{
					nLevel = StatsListGetValueA(ptStatsList, 351, 0);
					if (nLevel > 0 && ptSkill->aurastat[0] >= 0 && ptSkill->aurastat[0] < sgptDataTables->nNumStats)
					{
						nCharges = StatsListGetValueA(ptStatsList, ptSkill->aurastat[0], 0);
						if (nCharges > 0)
						{
							ptDesc = SkillGetDescRow(nSkill);
							if (ptDesc == NULL)
							{
								*pnMin += SkillsCalcEMinByLevel(ptUnit, nSkill, nLevel, 1) >> 8;
								*pnMax += SkillsCalcEMaxByLevel(ptUnit, nSkill, nLevel, 1) >> 8;
							}
							else
							{
								nMissile = ClientMin(ClientMax(nCharges, 1), 3);
								*pnMin += SkillsCalcSkillDescFormula(ptUnit, (&ptDesc->p1dmmin)[nMissile - 1], nSkill, nLevel);
								*pnMax += SkillsCalcSkillDescFormula(ptUnit, (&ptDesc->p1dmmax)[nMissile - 1], nSkill, nLevel);
								if ((BYTE)(&ptDesc->p1dmelem)[nMissile - 1] > 0 && (BYTE)(&ptDesc->p1dmelem)[nMissile - 1] < 13)
									*pdwColor = UISkillDescGetElementColor((&ptDesc->p1dmelem)[nMissile - 1]);
							}
						}
					}
				}
			}
		}
	}
	return TRUE;
}

static BOOL __fastcall UISkillDescCalcAddedDamage(UNIT *ptUnit, int *pnMin, int *pnMax, DWORD *pdwColor, UNIT *ptWeapon, SKILL *hSkill)
{
	const SKILLSTXT *ptSkillTxt;
	int nLow, nHigh;
	int nMastery;
	int nLength;
	int nCount;
	int i;

	for (i = 0; i < 4; i++)
	{
		nLow = StatsUnitGetValue(ptUnit, sgaanSkillDescDamageStats[i][0], 0);
		nHigh = StatsUnitGetValue(ptUnit, sgaanSkillDescDamageStats[i][1], 0);
		if (sgaanSkillDescDamageStats[i][2] != -1)
		{
			nMastery = StatsUnitGetValue(ptUnit, sgaanSkillDescDamageStats[i][2], 0);
			if (nMastery != 0)
			{
				nLow += UIInvCalcPercent(nLow, nMastery, 100);
				nHigh += UIInvCalcPercent(nHigh, nMastery, 100);
			}
		}
		if (nLow >= nHigh)
			nLow = nHigh;
		*pnMin += nLow;
		*pnMax += nHigh;
		if (nLow != 0 || nHigh != 0)
			*pdwColor = sgadwSkillDescDamageColors[i];
	}
	nLow = StatsUnitGetValue(ptUnit, 57, 0);
	nHigh = StatsUnitGetValue(ptUnit, 58, 0);
	if (nHigh != 0)
	{
		nMastery = StatsUnitGetValue(ptUnit, 332, 0);
		if (nMastery != 0)
		{
			nLow += UIInvCalcPercent(nLow, nMastery, 100);
			nHigh += UIInvCalcPercent(nHigh, nMastery, 100);
		}
		nLength = StatsUnitGetValue(ptUnit, 101, 0);
		if (nLength <= 0)
		{
			nCount = StatsUnitGetValue(ptUnit, 326, 0);
			if (nCount <= 1)
				nCount = 1;
			nLength = StatsUnitGetValue(ptUnit, 59, 0) / nCount;
		}
		*pdwColor = 2;
		*pnMin += (nLength * nLow) >> 8;
		*pnMax += (nLength * nHigh) >> 8;
	}
	if (*pnMax > 0)
	{
		*pnMin = ClientMax(1, *pnMin);
		*pnMax = ClientMax(*pnMin + 1, *pnMax);
	}
	if (hSkill != NULL)
	{
		ptSkillTxt = (const SKILLSTXT *)SkillsGetNodeTypeRecord(hSkill);
		if (ptSkillTxt != NULL && ptSkillTxt->abFlags[0] & gdwBitMasks[3])
			UISkillDescAddChargeDamage(ptUnit, pnMin, pnMax, pdwColor);
	}
	if (StatsUnitTestDamageRaised(ptUnit) != FALSE)
		*pdwColor = 3;
	if (StatsUnitTestDamageLowered(ptUnit) != FALSE)
		*pdwColor = 1;
	return TRUE;
}

static void __fastcall UISkillDescAddElementStats(UNIT *ptUnit, int *pnMin, int *pnMax, BYTE bEType)
{
	int nLength;
	int nCount;
	int nLow, nHigh;

	switch (bEType)
	{
	case 1:
		*pnMin += StatsUnitGetValue(ptUnit, 48, 0);
		*pnMax += StatsUnitGetValue(ptUnit, 49, 0);
		return;
	case 2:
		*pnMin += StatsUnitGetValue(ptUnit, 50, 0);
		*pnMax += StatsUnitGetValue(ptUnit, 51, 0);
		return;
	case 4:
	case 12:
		*pnMin += StatsUnitGetValue(ptUnit, 54, 0);
		*pnMax += StatsUnitGetValue(ptUnit, 55, 0);
		return;
	case 3:
		*pnMin += StatsUnitGetValue(ptUnit, 52, 0);
		*pnMax += StatsUnitGetValue(ptUnit, 53, 0);
		return;
	case 5:
		nLength = StatsUnitGetValue(ptUnit, 101, 0);
		if (nLength <= 0)
		{
			nCount = StatsUnitGetValue(ptUnit, 326, 0);
			if (nCount <= 1)
				nCount = 1;
			nLength = StatsUnitGetValue(ptUnit, 59, 0) / nCount;
		}
		nLow = StatsUnitGetValue(ptUnit, 57, 0);
		nHigh = StatsUnitGetValue(ptUnit, 58, 0);
		nLow = nLow * nLength >> 8;
		nHigh = nHigh * nLength >> 8;
		*pnMin += nLow;
		*pnMax += nHigh;
		return;
	}
}

static void __fastcall UISkillDescDrawDamage(UNIT *ptUnit, int nMin, int nMax, DWORD dwColor, int nLeft, int nY, int nRight)
{
	int nWidth;
	int nHeight;

	if (nMin >= nMax)
		nMax = nMin + 1;
	Unicode wszNumber[32];
	UISkillDescWriteDamageNumber(wszNumber, nMin, nMax, FALSE);
	nWidth = 0;
	nHeight = 0;
	D2WinFontGetTextSize(wszNumber, &nWidth, &nHeight);
	nWidth = nWidth * 11 / 7;
	if (nWidth > nRight - nLeft)
	{
		D2WinFontSet(6);
		nY--;
	}
	else
		D2WinFontSet(1);
	UICharDrawTextCentered(UIPANELX(nLeft), UIPANELY(nY), UIPANELX(nRight), wszNumber, dwColor);
}

static void __fastcall UISkillDescCalcWeaponTotal(UNIT *ptUnit, int *pnMin, int *pnMax, DWORD *pdwColor, int nPercent, int nBonus, SKILL *hSkill, int nSrcDam, UNIT *ptWeapon)
{
	UISkillDescCalcWeaponDamage(ptUnit, pnMin, pnMax, pdwColor, nPercent, nBonus, hSkill, nSrcDam, ptWeapon, FALSE);
	UISkillDescCalcAddedDamage(ptUnit, pnMin, pnMax, pdwColor, ptWeapon, hSkill);
}

static __inline void UISkillDescAddWeaponShare(UNIT *ptUnit, int *pnMin, int *pnMax, DWORD *pdwColor, SKILL *hSkill, UNIT *ptWeapon, int nSrcDam)
{
	int nLow, nHigh;

	if (nSrcDam == 0)
		return;
	nLow = 0;
	nHigh = 0;
	UISkillDescCalcWeaponTotal(ptUnit, &nLow, &nHigh, pdwColor, 0, 0, hSkill, 128, ptWeapon);
	*pnMin += nLow * nSrcDam / 128;
	*pnMax += nHigh * nSrcDam / 128;
}

static void __fastcall UISkillDescAddSkillElement(UNIT *ptUnit, const SKILLSTXT *ptSkillTxt, int nLevel, int *pnMin, int *pnMax, DWORD *pdwColor)
{
	int nLow, nHigh;
	int nLength;
	DWORD dwColor;

	nLow = 0;
	nHigh = 0;
	if (ptSkillTxt->EType == 5)
	{
		nLength = SkillsCalcELenByLevel(ptUnit, ptSkillTxt->skill, nLevel, 1);
		*pdwColor = 2;
		nLow = SkillsCalcEMinByLevel(ptUnit, ptSkillTxt->skill, nLevel, 1);
		nHigh = SkillsCalcEMaxByLevel(ptUnit, ptSkillTxt->skill, nLevel, 1);
		nLow = (nLength * nLow) >> 8;
		nHigh = (nLength * nHigh) >> 8;
	}
	else
	{
		nLow = SkillsCalcEMinByLevel(ptUnit, ptSkillTxt->skill, nLevel, 1) >> 8;
		nHigh = SkillsCalcEMaxByLevel(ptUnit, ptSkillTxt->skill, nLevel, 1) >> 8;
	}
	if (pdwColor != NULL)
	{
		switch (ptSkillTxt->EType)
		{
		case 1:
			dwColor = 1;
			break;
		case 2:
			dwColor = 9;
			break;
		case 3:
		case 4:
			dwColor = 3;
			break;
		case 5:
			dwColor = 2;
			break;
		default:
			goto add;
		}
		*pdwColor = dwColor;
	}
add:
	*pnMin += nLow;
	*pnMax += nHigh;
}

static void __fastcall UISkillDescDrawWeaponPair(UNIT *ptUnit, SKILL *hSkill, const SKILLSTXT *ptSkillTxt, int nLevel, PFNSKILLDESCDAMAGE pfnCalc, int nPercent, int nBonus, int nLeft, int nY, int nRight, BOOL fElement)
{
	int nMin, nMax;
	int nSecondMin, nSecondMax;
	int nElementMin, nElementMax;
	DWORD dwColor, dwSecondColor;
	int nSrcDam;

	if (hSkill == NULL || ptSkillTxt == NULL || pfnCalc == NULL)
		return;
	nElementMin = 0;
	nElementMax = 0;
	dwColor = 0;
	dwSecondColor = 0;
	if (fElement != FALSE)
		UISkillDescAddSkillElement(ptUnit, ptSkillTxt, nLevel, &nElementMin, &nElementMax, &dwColor);
	dwSecondColor = dwColor;
	nSrcDam = ptSkillTxt->SrcDam;
	nMin = 0;
	nMax = 0;
	nSecondMin = 0;
	nSecondMax = 0;
	UISkillDescCalcWeaponPair(ptUnit, &nMin, &nMax, &dwColor, &nSecondMin, &nSecondMax, &dwSecondColor, hSkill, pfnCalc, nPercent, nBonus);
	if (nMin != 0 && nMax != 0)
	{
		nMin = nMin * nSrcDam / 128 + nElementMin;
		nMax = nMax * nSrcDam / 128 + nElementMax;
	}
	if (nSecondMin != 0 && nSecondMax != 0)
	{
		nSecondMin = nSecondMin * nSrcDam / 128 + nElementMin;
		nSecondMax = nSecondMax * nSrcDam / 128 + nElementMax;
	}
	if (nMin == 0 && nMax == 0)
	{
		UISkillDescDrawDamage(ptUnit, nSecondMin, nSecondMax, dwSecondColor, nLeft, nY, nRight);
	}
	else if (nSecondMin == 0 && nSecondMax == 0)
	{
		UISkillDescDrawDamage(ptUnit, nMin, nMax, dwColor, nLeft, nY, nRight);
	}
	else
	{
		Unicode wszFirst[32];
		UISkillDescWriteDamageNumber(wszFirst, nMin, nMax, FALSE);
		Unicode wszSecond[32];
		UISkillDescWriteDamageNumber(wszSecond, nSecondMin, nSecondMax, FALSE);
		UISkillDescDrawTwoTexts(wszFirst, wszSecond, nLeft, nY, nRight, dwColor, dwSecondColor);
	}
}

static void __fastcall UISkillDescDrawAttackAndSkill(UNIT *ptUnit, SKILL *hSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nLeft, int nY, int nRight)
{
	int nMin, nMax;
	int nSkillMin, nSkillMax;
	DWORD dwColor, dwSkillColor;

	if (hSkill == NULL || ptSkillTxt == NULL)
		return;
	nMin = 0;
	nMax = 0;
	dwColor = 0;
	UISkillDescAddWeaponShare(ptUnit, &nMin, &nMax, &dwColor, hSkill, NULL, ptSkillTxt->SrcDam);
	nSkillMin = 0;
	nSkillMax = 0;
	dwSkillColor = UISkillDescGetElementColor(ptSkillTxt->EType);
	nSkillMin += SkillsCalcValueA(ptUnit, ptSkillTxt->skill, nLevel, 0) >> 8;
	nSkillMax += SkillsCalcValueB(ptUnit, ptSkillTxt->skill, nLevel, 0) >> 8;
	nSkillMin += SkillsCalcEMinByLevel(ptUnit, ptSkillTxt->skill, nLevel, 1) >> 8;
	nSkillMax += SkillsCalcEMaxByLevel(ptUnit, ptSkillTxt->skill, nLevel, 1) >> 8;
	UISkillDescAddElementStats(ptUnit, &nSkillMin, &nSkillMax, ptSkillTxt->EType);
	if (nMin == 0 && nMax == 0)
	{
		UISkillDescDrawDamage(ptUnit, nSkillMin, nSkillMax, dwSkillColor, nLeft, nY, nRight);
	}
	else if (nSkillMin == 0 && nSkillMax == 0)
	{
		UISkillDescDrawDamage(ptUnit, nMin, nMax, dwColor, nLeft, nY, nRight);
	}
	else
	{
		Unicode wszFirst[32];
		UISkillDescWriteDamageNumber(wszFirst, nMin, nMax, FALSE);
		Unicode wszSecond[32];
		UISkillDescWriteDamageNumber(wszSecond, nSkillMin, nSkillMax, FALSE);
		UISkillDescDrawTwoTexts(wszFirst, wszSecond, nLeft, nY, nRight, dwColor, dwSkillColor);
	}
}

static void __fastcall UISkillDescDrawAttack(UNIT *ptUnit, SKILL *hSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nLeft, int nY, int nRight)
{
	const SKILLDESCTXT *ptDesc;
	int nMin, nMax;
	DWORD dwColor;
	int nPercent;
	int nBonus;

	if (hSkill == NULL || ptSkillTxt == NULL)
		return;
	ptDesc = SkillGetDescRow(ptSkillTxt->skill);
	if (ptDesc == NULL)
		return;
	nMin = 0;
	nMax = 0;
	dwColor = 0;
#line 2444
	nPercent = SkillsCalcSkillDescFormula(ptUnit, ptDesc->ddam_calc[0], SkillsGetNodeType(hSkill, D2_THIS_FILE, __LINE__), nLevel);
	nBonus = SkillsCalcSkillDescFormula(ptUnit, ptDesc->ddam_calc[1], SkillsGetNodeType(hSkill, D2_THIS_FILE, __LINE__), nLevel);
	UISkillDescCalcWeaponTotal(ptUnit, &nMin, &nMax, &dwColor, nPercent, nBonus, hSkill, 128, NULL);
	if (ptSkillTxt->SrcDam != 128)
	{
		nMin = UIInvCalcPercent(nMin, ptSkillTxt->SrcDam, 128);
		nMax = UIInvCalcPercent(nMax, ptSkillTxt->SrcDam, 128);
	}
	nMin += SkillsCalcValueA(ptUnit, ptSkillTxt->skill, nLevel, 0) >> 8;
	nMax += SkillsCalcValueB(ptUnit, ptSkillTxt->skill, nLevel, 0) >> 8;
	nMin += SkillsCalcEMinByLevel(ptUnit, ptSkillTxt->skill, nLevel, 1) >> 8;
	nMax += SkillsCalcEMaxByLevel(ptUnit, ptSkillTxt->skill, nLevel, 1) >> 8;
	UISkillDescDrawDamage(ptUnit, nMin, nMax, dwColor, nLeft, nY, nRight);
}

static void __fastcall UISkillDescDrawAttackPair(UNIT *ptUnit, SKILL *hSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nLeft, int nY, int nRight)
{
	const SKILLDESCTXT *ptDesc;
	int nPercent;
	int nBonus;

	if (hSkill == NULL || ptSkillTxt == NULL)
		return;
	ptDesc = SkillGetDescRow(ptSkillTxt->skill);
	if (ptDesc == NULL)
		return;
	if (UnitIsBarbarian(ptUnit) != FALSE)
	{
#line 2488
		nPercent = SkillsCalcSkillDescFormula(ptUnit, ptDesc->ddam_calc[0], SkillsGetNodeType(hSkill, D2_THIS_FILE, __LINE__), nLevel);
		nBonus = SkillsCalcSkillDescFormula(ptUnit, ptDesc->ddam_calc[1], SkillsGetNodeType(hSkill, D2_THIS_FILE, __LINE__), nLevel);
		UISkillDescDrawWeaponPair(ptUnit, hSkill, ptSkillTxt, nLevel, UISkillDescCalcWeaponTotal, nPercent, nBonus, nLeft, nY, nRight, TRUE);
		return;
	}
	UISkillDescDrawAttack(ptUnit, hSkill, ptSkillTxt, nLevel, nLeft, nY, nRight);
}

static void __fastcall UISkillDescDrawAttackPairPlain(UNIT *ptUnit, SKILL *hSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nLeft, int nY, int nRight)
{
	const SKILLDESCTXT *ptDesc;
	int nPercent;
	int nBonus;

	if (hSkill == NULL || ptSkillTxt == NULL)
		return;
	ptDesc = SkillGetDescRow(ptSkillTxt->skill);
	if (ptDesc == NULL)
		return;
	if (UnitIsBarbarian(ptUnit) != FALSE)
	{
#line 2525
		nPercent = SkillsCalcSkillDescFormula(ptUnit, ptDesc->ddam_calc[0], SkillsGetNodeType(hSkill, D2_THIS_FILE, __LINE__), nLevel);
		nBonus = SkillsCalcSkillDescFormula(ptUnit, ptDesc->ddam_calc[1], SkillsGetNodeType(hSkill, D2_THIS_FILE, __LINE__), nLevel);
		UISkillDescDrawWeaponPair(ptUnit, hSkill, ptSkillTxt, nLevel, UISkillDescCalcWeaponTotal, nPercent, nBonus, nLeft, nY, nRight, FALSE);
		return;
	}
	UISkillDescDrawAttack(ptUnit, hSkill, ptSkillTxt, nLevel, nLeft, nY, nRight);
}

static void __fastcall UISkillDescDrawAttackPairOrWeapon(UNIT *ptUnit, SKILL *hSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nLeft, int nY, int nRight)
{
	const SKILLDESCTXT *ptDesc;
	int nMin, nMax;
	DWORD dwColor;
	int nPercent;
	int nWeaponPercent;
	int nWeaponBonus;
	int nBonus;

	if (hSkill == NULL || ptSkillTxt == NULL)
		return;
	ptDesc = SkillGetDescRow(ptSkillTxt->skill);
	if (ptDesc == NULL)
		return;
	if (UnitIsBarbarian(ptUnit) != FALSE)
	{
#line 2562
		nPercent = SkillsCalcSkillDescFormula(ptUnit, ptDesc->ddam_calc[0], SkillsGetNodeType(hSkill, D2_THIS_FILE, __LINE__), nLevel);
		nBonus = SkillsCalcSkillDescFormula(ptUnit, ptDesc->ddam_calc[1], SkillsGetNodeType(hSkill, D2_THIS_FILE, __LINE__), nLevel);
		UISkillDescDrawWeaponPair(ptUnit, hSkill, ptSkillTxt, nLevel, UISkillDescCalcWeaponTotal, nPercent, nBonus, nLeft, nY, nRight, TRUE);
		return;
	}
	nMin = 0;
	nMax = 0;
	dwColor = 0;
#line 2572
	nWeaponPercent = SkillsCalcSkillDescFormula(ptUnit, ptDesc->ddam_calc[0], SkillsGetNodeType(hSkill, D2_THIS_FILE, __LINE__), nLevel);
	nWeaponBonus = SkillsCalcSkillDescFormula(ptUnit, ptDesc->ddam_calc[1], SkillsGetNodeType(hSkill, D2_THIS_FILE, __LINE__), nLevel);
	UISkillDescCalcWeaponTotal(ptUnit, &nMin, &nMax, &dwColor, nWeaponPercent, nWeaponBonus, hSkill, 0, NULL);
	UISkillDescDrawDamage(ptUnit, nMin, nMax, dwColor, nLeft, nY, nRight);
}

static void __fastcall UISkillDescDrawFlatKick(UNIT *ptUnit, SKILL *hSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nLeft, int nY, int nRight)
{
	int nDamage;

	if (hSkill == NULL || ptSkillTxt == NULL)
		return;
	nDamage = ptSkillTxt->MinDam << (ptSkillTxt->HitShift - 8);
	nDamage += StatsGetTotalValue(ptUnit, 137, 0);
	UISkillDescDrawDamage(ptUnit, nDamage, nDamage, 0, nLeft, nY, nRight);
}

static void __fastcall UISkillDescCalcThrownDamage(UNIT *ptUnit, int *pnMin, int *pnMax, DWORD *pdwColor, int nPercent, int nBonus, SKILL *hSkill, int nSrcDam, UNIT *ptWeapon)
{
	*pnMin = 0;
	*pnMax = 0;
	if (hSkill == NULL)
		return;
	if (ptWeapon == NULL)
	{
		if (ptUnit->ptInventory == NULL)
			return;
		ptWeapon = (UNIT *)INVENTORYFindEquippedMatch(ptUnit->ptInventory);
		if (ptWeapon == NULL)
			return;
	}
	if (ITEMSGetTypeThrowable(ptWeapon) == 0)
		return;
	if (ITEMSIsA(ptWeapon, 38) != FALSE)
	{
		int nMissile = ITEMSGetTypeMissileType(ptWeapon);
		*pdwColor = 0;
		int nLow = MissileCalcEMin(NULL, ptUnit, nMissile, 1) + MissileCalcMinDamage(NULL, ptUnit, nMissile, 1);
		int nHigh = MissileCalcEMax(NULL, ptUnit, nMissile, 1) + MissileCalcMaxDamage(NULL, ptUnit, nMissile, 1);
		switch ((BYTE)MissileGetElemType(nMissile))
		{
		case 5:
		{
			*pdwColor = 2;
			int nLength = MissileGetELevLen(NULL, ptUnit, nMissile, 1) / 25;
			if (nLength <= 0)
				nLength = 1;
			nLow /= nLength;
			nHigh /= nLength;
			break;
		}
		case 4:
			*pdwColor = 3;
			break;
		case 1:
			*pdwColor = 1;
			break;
		case 2:
			*pdwColor = 4;
			break;
		}
		nLow >>= 8;
		nHigh >>= 8;
		if (nHigh <= nLow)
			nHigh = nLow;
		*pnMin = nLow;
		*pnMax = nHigh;
		return;
	}
	int nRaise = 0;
	int nStat = (short)ITEMSGetTypeStrBonus(ptWeapon);
	if (nStat != 0)
		nRaise = StatsUnitGetValue(ptUnit, 0, 0) * nStat / 100;
	nStat = (short)ITEMSGetTypeDexBonus(ptWeapon);
	if (nStat != 0)
		nRaise += StatsUnitGetValue(ptUnit, 2, 0) * nStat / 100;
	*pnMin = StatsUnitGetValue(ptUnit, 159, 0);
	*pnMax = StatsUnitGetValue(ptUnit, 160, 0);
	nRaise += StatsUnitGetValue(ptUnit, 25, 0);
	int nMinRaise = StatsUnitGetValue(ptUnit, 18, 0);
	int nMaxRaise = StatsUnitGetValue(ptUnit, 17, 0);
	if (nRaise <= -90)
		nRaise = -90;
	*pnMin += *pnMin * (nMinRaise + nRaise) / 100;
	*pnMax += *pnMax * (nMaxRaise + nRaise) / 100;
	int nBonusRaise = nPercent;
	if (StatsGetState(ptUnit, 78) != 0)
		nBonusRaise += SkillsGetItemSkillValueAny(ptUnit, ptWeapon, hSkill, 1);
	*pnMin += UIInvCalcPercent(*pnMin, nBonusRaise, 100);
	*pnMax += UIInvCalcPercent(*pnMax, nBonusRaise, 100);
	if (*pnMax < *pnMin)
		*pnMax = *pnMin;
	int nAddLow = 0;
	int nAddHigh = 0;
	UISkillDescCalcAddedDamage(ptUnit, &nAddLow, &nAddHigh, pdwColor, ptWeapon, hSkill);
	if (nAddHigh < nAddLow)
		nAddHigh = nAddLow;
	*pnMin += nAddLow;
	*pnMax += nAddHigh;
}

static void __fastcall UISkillDescDrawThrow(UNIT *ptUnit, SKILL *hSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nLeft, int nY, int nRight)
{
	UNIT *ptWeapon;
	int nMin, nMax;
	DWORD dwColor;
	int nRaise;
	int nStat;
	int nMinRaise;
	int nMaxRaise;
	int nSrcDam;
	int nBonus;

	if (hSkill == NULL)
		return;
	if (ptSkillTxt == NULL)
		return;
	dwColor = 0;
	if (ptUnit->ptInventory == NULL)
		return;
	ptWeapon = (UNIT *)INVENTORYFindEquippedMatch(ptUnit->ptInventory);
	if (ptWeapon == NULL)
		return;
	int nThrow = ITEMSGetTypeThrowable(ptWeapon);
	if (nThrow == 0)
		return;
	nRaise = 0;
	nStat = (short)ITEMSGetTypeStrBonus(ptWeapon);
	if (nStat != 0)
	{
		nRaise = StatsUnitGetValue(ptUnit, 0, 0);
		nRaise = nRaise * nStat / 100;
	}
	nStat = (short)ITEMSGetTypeDexBonus(ptWeapon);
	if (nStat != 0)
	{
		int nDex = StatsUnitGetValue(ptUnit, 2, 0);
		nRaise += nDex * nStat / 100;
	}
	nMin = StatsUnitGetValue(ptUnit, 159, 0);
	nMax = StatsUnitGetValue(ptUnit, 160, 0);
	nMinRaise = StatsUnitGetValue(ptUnit, 25, 0);
	nRaise += nMinRaise;
	nMinRaise = StatsUnitGetValue(ptUnit, 18, 0);
	nMaxRaise = StatsUnitGetValue(ptUnit, 17, 0);
	if (nRaise <= -90)
		nRaise = -90;
	nMinRaise += nRaise;
	nMaxRaise += nRaise;
	nMin += nMinRaise * nMin / 100;
	nMax += nMaxRaise * nMax / 100;
	nBonus = 0;
	int nState = StatsGetState(ptUnit, 78);
	if (nState != 0)
		nBonus = SkillsGetItemSkillValueAny(ptUnit, ptWeapon, hSkill, 1);
	int nAdd = UIInvCalcPercent(nMin, nBonus, 100);
	nMin += nAdd;
	nAdd = UIInvCalcPercent(nMax, nBonus, 100);
	nMax += nAdd;
	UISkillDescAddElementStats(ptUnit, &nMin, &nMax, ptSkillTxt->EType);
	if (nMax < nMin)
		nMax = nMin;
	nSrcDam = ptSkillTxt->SrcDam;
	nMin = UIInvCalcPercent(nMin, nSrcDam, 128);
	nMax = UIInvCalcPercent(nMax, nSrcDam, 128);
	UISkillDescAddSkillElement(ptUnit, ptSkillTxt, nLevel, &nMin, &nMax, &dwColor);
	UISkillDescDrawDamage(ptUnit, nMin, nMax, dwColor, nLeft, nY, nRight);
}

static void __fastcall UISkillDescDrawThrowElement(UNIT *ptUnit, SKILL *hSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nLeft, int nY, int nRight)
{
	int nMin, nMax;
	int nLow, nHigh;
	DWORD dwColor;
	int nSrcDam;

	if (hSkill == NULL || ptSkillTxt == NULL)
		return;
	dwColor = 0;
	nSrcDam = ptSkillTxt->SrcDam;
	UISkillDescCalcThrownDamage(ptUnit, &nLow, &nHigh, &dwColor, 0, 0, hSkill, 0, NULL);
	nMin = nLow * nSrcDam / 128;
	nMax = nHigh * nSrcDam / 128;
	UISkillDescAddSkillElement(ptUnit, ptSkillTxt, nLevel, &nMin, &nMax, &dwColor);
	UISkillDescDrawDamage(ptUnit, nMin, nMax, dwColor, nLeft, nY, nRight);
}

static void __fastcall UISkillDescDrawLeftHandThrow(UNIT *ptUnit, SKILL *hSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nLeft, int nY, int nRight)
{
	UNIT *ptWeapon;
	int nMin, nMax;
	DWORD dwColor;

	if (hSkill == NULL || ptSkillTxt == NULL)
		return;
	nMin = 0;
	nMax = 0;
	dwColor = 0;
	ptWeapon = UISkillDescSelectOtherWeapon(ptUnit);
	if (ptWeapon == NULL)
		return;
	UISkillDescCalcThrownDamage(ptUnit, &nMin, &nMax, &dwColor, 0, 0, hSkill, 0, ptWeapon);
	UISkillDescRestoreWeapon(ptUnit);
	UISkillDescDrawDamage(ptUnit, nMin, nMax, dwColor, nLeft, nY, nRight);
}

static void __fastcall UISkillDescDrawThrowAndSkill(UNIT *ptUnit, SKILL *hSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nLeft, int nY, int nRight)
{
	int nMin, nMax;
	int nSkillMin, nSkillMax;
	DWORD dwColor, dwSkillColor;
	int nSrcDam;

	if (hSkill == NULL || ptSkillTxt == NULL)
		return;
	nMin = 0;
	nMax = 0;
	nSrcDam = ptSkillTxt->SrcDam;
	dwColor = 0;
	UISkillDescCalcThrownDamage(ptUnit, &nMin, &nMax, &dwColor, 0, 0, hSkill, 0, NULL);
	nMin = UIInvCalcPercent(nMin, nSrcDam, 128);
	nMax = UIInvCalcPercent(nMax, nSrcDam, 128);
	nSkillMin = 0;
	nSkillMax = 0;
	dwSkillColor = 0;
	UISkillDescAddSkillElement(ptUnit, ptSkillTxt, nLevel, &nSkillMin, &nSkillMax, &dwSkillColor);
	if (nMin == 0 && nMax == 0)
	{
		UISkillDescDrawDamage(ptUnit, nSkillMin, nSkillMax, dwSkillColor, nLeft, nY, nRight);
	}
	else if (nSkillMin == 0 && nSkillMax == 0)
	{
		UISkillDescDrawDamage(ptUnit, nMin, nMax, dwColor, nLeft, nY, nRight);
	}
	else
	{
		Unicode wszFirst[32];
		UISkillDescWriteDamageNumber(wszFirst, nMin, nMax, FALSE);
		Unicode wszSecond[32];
		UISkillDescWriteDamageNumber(wszSecond, nSkillMin, nSkillMax, FALSE);
		UISkillDescDrawTwoTexts(wszFirst, wszSecond, nLeft, nY, nRight, dwColor, dwSkillColor);
	}
}

static void __fastcall UISkillDescDrawWeaponPlusSkill(UNIT *ptUnit, SKILL *hSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nLeft, int nY, int nRight)
{
	int nMin, nMax;
	DWORD dwColor;
	int nLength;
	int nSrcDam;

	if (hSkill == NULL || ptSkillTxt == NULL)
		return;
	nMin = 0;
	nMax = 0;
	nSrcDam = ptSkillTxt->SrcDam;
	dwColor = UISkillDescGetElementColor(ptSkillTxt->EType);
	UISkillDescAddWeaponShare(ptUnit, &nMin, &nMax, &dwColor, hSkill, NULL, nSrcDam);
	nMin += SkillsCalcValueA(ptUnit, ptSkillTxt->skill, nLevel, 0) >> 8;
	nMax += SkillsCalcValueB(ptUnit, ptSkillTxt->skill, nLevel, 0) >> 8;
	if (ptSkillTxt->EType == 5)
	{
		nLength = SkillsCalcELenByLevel(ptUnit, ptSkillTxt->skill, nLevel, 1);
		nMin += (nLength * SkillsCalcEMinByLevel(ptUnit, ptSkillTxt->skill, nLevel, 1)) >> 8;
		nMax += (nLength * SkillsCalcEMaxByLevel(ptUnit, ptSkillTxt->skill, nLevel, 1)) >> 8;
	}
	else
	{
		nMin += SkillsCalcEMinByLevel(ptUnit, ptSkillTxt->skill, nLevel, 1) >> 8;
		nMax += SkillsCalcEMaxByLevel(ptUnit, ptSkillTxt->skill, nLevel, 1) >> 8;
	}
	UISkillDescDrawDamage(ptUnit, nMin, nMax, dwColor, nLeft, nY, nRight);
}

static void __fastcall UISkillDescDrawSkillPlusWeapon(UNIT *ptUnit, SKILL *hSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nLeft, int nY, int nRight)
{
	int nMin, nMax;
	DWORD dwColor;
	int nLength;
	int nSrcDam;
	int nEMin;
	int nEMax;

	if (hSkill == NULL || ptSkillTxt == NULL)
		return;
	nSrcDam = ptSkillTxt->SrcDam;
	dwColor = UISkillDescGetElementColor(ptSkillTxt->EType);
	nMin = SkillsCalcValueA(ptUnit, ptSkillTxt->skill, nLevel, 0) >> 8;
	nMax = SkillsCalcValueB(ptUnit, ptSkillTxt->skill, nLevel, 0) >> 8;
	UISkillDescAddWeaponShare(ptUnit, &nMin, &nMax, &dwColor, hSkill, NULL, nSrcDam);
	if (ptSkillTxt->EType == 5)
	{
		nLength = SkillsCalcELenByLevel(ptUnit, ptSkillTxt->skill, nLevel, 1);
		nEMin = SkillsCalcEMinByLevel(ptUnit, ptSkillTxt->skill, nLevel, 1);
		nEMax = SkillsCalcEMaxByLevel(ptUnit, ptSkillTxt->skill, nLevel, 1);
		nMin += (nLength * nEMin) >> 8;
		nMax += (nLength * nEMax) >> 8;
	}
	else
	{
		nEMin = SkillsCalcEMinByLevel(ptUnit, ptSkillTxt->skill, nLevel, 1);
		nEMax = SkillsCalcEMaxByLevel(ptUnit, ptSkillTxt->skill, nLevel, 1);
		nMin += nEMin >> 8;
		nMax += nEMax >> 8;
	}
	UISkillDescDrawDamage(ptUnit, nMin, nMax, dwColor, nLeft, nY, nRight);
}

static void __fastcall UISkillDescDrawWeaponAndSkill(UNIT *ptUnit, SKILL *hSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nLeft, int nY, int nRight)
{
	int nMin, nMax;
	int nSkillMin, nSkillMax;
	DWORD dwColor, dwSkillColor;

	if (hSkill == NULL || ptSkillTxt == NULL)
		return;
	nMin = 0;
	nMax = 0;
	dwColor = 0;
	UISkillDescCalcWeaponTotal(ptUnit, &nMin, &nMax, &dwColor, 0, 0, hSkill, 128, NULL);
	nSkillMin = 0;
	nSkillMax = 0;
	dwSkillColor = 0;
	UISkillDescAddSkillElement(ptUnit, ptSkillTxt, nLevel, &nSkillMin, &nSkillMax, &dwSkillColor);
	if (nMin == 0 && nMax == 0)
	{
		UISkillDescDrawDamage(ptUnit, nSkillMin, nSkillMax, dwSkillColor, nLeft, nY, nRight);
	}
	else if (nSkillMin == 0 && nSkillMax == 0)
	{
		UISkillDescDrawDamage(ptUnit, nMin, nMax, dwColor, nLeft, nY, nRight);
	}
	else
	{
		Unicode wszFirst[32];
		UISkillDescWriteDamageNumber(wszFirst, nMin, nMax, FALSE);
		Unicode wszSecond[32];
		UISkillDescWriteDamageNumber(wszSecond, nSkillMin, nSkillMax, FALSE);
		UISkillDescDrawTwoTexts(wszFirst, wszSecond, nLeft, nY, nRight, dwColor, dwSkillColor);
	}
}

static void __fastcall UISkillDescDrawDoubleThrow(UNIT *ptUnit, SKILL *hSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nLeft, int nY, int nRight)
{
	int nPercent;

	nPercent = SkillsCalcSkillsFormula(ptUnit, ptSkillTxt->calc[0], ptSkillTxt->skill, nLevel);
	UISkillDescDrawWeaponPair(ptUnit, hSkill, ptSkillTxt, nLevel, UISkillDescCalcThrownDamage, nPercent, 0, nLeft, nY, nRight, TRUE);
}

static void __fastcall UISkillDescDrawPerSecond(UNIT *ptUnit, SKILL *hSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nLeft, int nY, int nRight)
{
	const SKILLDESCTXT *ptDesc;
	int nMin, nMax;
	DWORD dwColor;
	int nTimes;
	int nFrames;

	if (hSkill == NULL || ptSkillTxt == NULL)
		return;
	ptDesc = SkillGetDescRow(ptSkillTxt->skill);
	if (ptDesc == NULL)
		return;
	nMin = SkillsCalcEMinByLevel(ptUnit, ptSkillTxt->skill, nLevel, 1);
	nMax = SkillsCalcEMaxByLevel(ptUnit, ptSkillTxt->skill, nLevel, 1);
	dwColor = UISkillDescGetElementColor(ptSkillTxt->EType);
#line 3114
	nTimes = SkillsCalcSkillDescFormula(ptUnit, ptDesc->ddam_calc[0], SkillsGetNodeType(hSkill, D2_THIS_FILE, __LINE__), nLevel);
	if (nTimes == 0)
		nTimes = 1;
#line 3119
	nFrames = SkillsCalcSkillDescFormula(ptUnit, ptDesc->ddam_calc[1], SkillsGetNodeType(hSkill, D2_THIS_FILE, __LINE__), nLevel);
	if (nFrames == 0)
		nFrames = 1;
	nMin = nTimes * nMin * 25 / nFrames >> 8;
	nMax = nTimes * nMax * 25 / nFrames >> 8;
	UISkillDescDrawDamage(ptUnit, nMin, nMax, dwColor, nLeft, nY, nRight);
}

static void __fastcall UISkillDescDrawInferno(UNIT *ptUnit, SKILL *hSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nLeft, int nY, int nRight)
{
	int nMin, nMax;
	DWORD dwColor;
	int nSrcDam;

	if (hSkill == NULL || ptSkillTxt == NULL)
		return;
	nMin = ptSkillTxt->MinDam << ptSkillTxt->HitShift;
	nMax = ptSkillTxt->MaxDam << ptSkillTxt->HitShift;
	nMin += SkillsCalcEMinByLevel(ptUnit, ptSkillTxt->skill, nLevel, 1);
	nMax += SkillsCalcEMaxByLevel(ptUnit, ptSkillTxt->skill, nLevel, 1);
	nSrcDam = ptSkillTxt->SrcDam;
	dwColor = UISkillDescGetElementColor(ptSkillTxt->EType);
	nMin = nMin * 75 >> 8;
	nMax = nMax * 75 >> 8;
	UISkillDescAddWeaponShare(ptUnit, &nMin, &nMax, &dwColor, hSkill, NULL, nSrcDam);
	UISkillDescDrawDamage(ptUnit, nMin, nMax, dwColor, nLeft, nY, nRight);
}

static void __fastcall UISkillDescDrawSmite(UNIT *ptUnit, SKILL *hSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nLeft, int nY, int nRight)
{
	UNIT *ptShield;
	const ITEMSTXT *ptItemStats;
	SKILL *hHolyShield;
	int nMin, nMax;
	int nShieldLevel;
	DWORD dwColor;
	int nPercent;
	int nStat;
	int nMinPercent;
	int nMaxPercent;

	if (hSkill == NULL || ptSkillTxt == NULL)
		return;
	if (INVENTORYFindShieldInHands(ptUnit->ptInventory, &ptShield) == FALSE)
		return;
	ptItemStats = (const ITEMSTXT *)ItemTblsGetItemStats(UnitGetClass(ptShield));
	nMin = ptItemStats->mindam;
	nMax = ptItemStats->maxdam;
	hHolyShield = SkillsFindByKey(ptUnit, 117, -1);
	if (hHolyShield != NULL && StatsGetState(ptUnit, 101) != 0)
	{
		nShieldLevel = SkillsCalcNodeLevel(ptUnit, hHolyShield, 1);
		nMin += SkillsCalcValueA(ptUnit, 117, nShieldLevel, 1) >> 8;
		nMax += SkillsCalcValueB(ptUnit, 117, nShieldLevel, 1) >> 8;
	}
	dwColor = 0;
	nPercent = UISkillDescCalcDamagePercent(ptSkillTxt->skill, nLevel);
	nStat = (short)ITEMSGetTypeStrBonus(ptShield);
	if (nStat != 0)
		nPercent += StatsUnitGetValue(ptUnit, 0, 0) * nStat / 100;
	nStat = (short)ITEMSGetTypeDexBonus(ptShield);
	if (nStat != 0)
		nPercent += StatsUnitGetValue(ptUnit, 2, 0) * nStat / 100;
	nPercent += StatsUnitGetValue(ptUnit, 25, 0);
	nMinPercent = StatsUnitGetValue(ptUnit, 18, 0);
	nMaxPercent = StatsUnitGetValue(ptUnit, 17, 0);
	if (StatsUnitTestDamageRaised(ptUnit) != FALSE)
		dwColor = 3;
	if (StatsUnitTestDamageLowered(ptUnit) != FALSE)
		dwColor = 1;
	if (nPercent <= -90)
		nPercent = -90;
	nMin += (nMin * nPercent + nMinPercent) / 100;
	nMax += (nMax * nPercent + nMaxPercent) / 100;
	UISkillDescDrawDamage(ptUnit, nMin, nMax, dwColor, nLeft, nY, nRight);
}

static __inline void UISkillDescAddWeaponPercent(UNIT *ptUnit, int *pnMin, int *pnMax, int nWeaponMin, int nWeaponMax, int nPercent, int nRaiseStat)
{
	int nMastery;

	if (nPercent != 0)
	{
		nMastery = StatsUnitGetValue(ptUnit, nRaiseStat, 0);
		if (nMastery != 0)
			nPercent += UIInvCalcPercent(nPercent, nMastery, 100);
	}
	*pnMin += UIInvCalcPercent(nWeaponMin, nPercent, 100);
	*pnMax += UIInvCalcPercent(nWeaponMax, nPercent, 100);
}

static void __fastcall UISkillDescDrawVengeance(UNIT *ptUnit, SKILL *hSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nLeft, int nY, int nRight)
{
	int nMin, nMax;
	int nWeaponMin, nWeaponMax;
	DWORD dwColor;
	int nSkill;
	int nSrcDam;
	int nPercent;
	int nMastery;

	if (hSkill == NULL)
		return;
	if (ptSkillTxt == NULL)
		return;
	nMin = 0;
	nMax = 0;
	nSrcDam = ptSkillTxt->SrcDam;
	dwColor = UISkillDescGetElementColor(ptSkillTxt->EType);
	UISkillDescAddWeaponShare(ptUnit, &nMin, &nMax, &dwColor, hSkill, NULL, nSrcDam);
	if (UnitGetActiveWeapon(ptUnit, 1) != NULL)
	{
		if (INVENTORYTestCanEquipSlot(ptUnit, ptUnit->ptInventory) == 2)
		{
			nWeaponMin = StatsUnitGetValue(ptUnit, 23, 0);
			nWeaponMax = StatsUnitGetValue(ptUnit, 24, 0);
		}
		else
		{
			nWeaponMin = StatsUnitGetValue(ptUnit, 21, 0);
			nWeaponMax = StatsUnitGetValue(ptUnit, 22, 0);
		}
	}
	else
	{
		nWeaponMin = StatsUnitGetValue(ptUnit, 21, 0);
		nWeaponMax = StatsUnitGetValue(ptUnit, 22, 0);
	}
	if (nWeaponMin <= 1)
		nWeaponMin = 1;
	if (nWeaponMax <= 2)
		nWeaponMax = 2;
	if (nWeaponMax < nWeaponMin)
		nWeaponMax = nWeaponMin;
	nSkill = ptSkillTxt->skill;
	nPercent = SkillsCalcSkillsFormula(ptUnit, ptSkillTxt->calc[0], nSkill, nLevel);
	if (nPercent != 0)
	{
		nMastery = StatsUnitGetValue(ptUnit, 329, 0);
		if (nMastery != 0)
			nPercent += UIInvCalcPercent(nPercent, nMastery, 100);
	}
	nMin += UIInvCalcPercent(nWeaponMin, nPercent, 100);
	nMax += UIInvCalcPercent(nWeaponMax, nPercent, 100);
	nPercent = SkillsCalcSkillsFormula(ptUnit, ptSkillTxt->calc[1], nSkill, nLevel);
	if (nPercent != 0)
	{
		nMastery = StatsUnitGetValue(ptUnit, 331, 0);
		if (nMastery != 0)
			nPercent += UIInvCalcPercent(nPercent, nMastery, 100);
	}
	nMin += UIInvCalcPercent(nWeaponMin, nPercent, 100);
	nMax += UIInvCalcPercent(nWeaponMax, nPercent, 100);
	nPercent = SkillsCalcSkillsFormula(ptUnit, ptSkillTxt->calc[2], nSkill, nLevel);
	if (nPercent != 0)
	{
		nMastery = StatsUnitGetValue(ptUnit, 330, 0);
		if (nMastery != 0)
			nPercent += UIInvCalcPercent(nPercent, nMastery, 100);
	}
	nMin += UIInvCalcPercent(nWeaponMin, nPercent, 100);
	nMax += UIInvCalcPercent(nWeaponMax, nPercent, 100);
	if (dwColor == 0)
		dwColor = 3;
	UISkillDescDrawDamage(ptUnit, nMin, nMax, dwColor, nLeft, nY, nRight);
}

static void __fastcall UISkillDescDrawBlessedHammer(UNIT *ptUnit, SKILL *hSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nLeft, int nY, int nRight)
{

	if (hSkill == NULL || ptSkillTxt == NULL)
		return;
	if (GameIsExpansion() != FALSE)
	{
		int nMin = 0;
		int nMax = 0;
		DWORD dwColor = 0;
		UISkillDescAddSkillElement(ptUnit, ptSkillTxt, nLevel, &nMin, &nMax, &dwColor);
		int nPercent = SkillsCalcStateDamage(ptUnit, ptSkillTxt->skill);
		nMin += nMin * nPercent / 100;
		nMax += nMax * nPercent / 100;
		UISkillDescDrawDamage(ptUnit, nMin, nMax, dwColor, nLeft, nY, nRight);
	}
	else
	{
		int nMin = 0;
		int nMax = 0;
		DWORD dwColor = 0;
		UISkillDescAddSkillElement(ptUnit, ptSkillTxt, nLevel, &nMin, &nMax, &dwColor);
		int nPercent = StatsUnitGetValue(ptUnit, 25, 0);
		if (nPercent <= -90)
			nPercent = -90;
		nMin += nMin * nPercent / 100;
		nMax += nMax * nPercent / 100;
		UISkillDescDrawDamage(ptUnit, nMin, nMax, dwColor, nLeft, nY, nRight);
	}
}

static void __fastcall UISkillDescDrawParamPercent(UNIT *ptUnit, SKILL *hSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nLeft, int nY, int nRight)
{
	PTSKILLSTXT ptSkill;
	int nMin, nMax;
	DWORD dwColor;
	int nPercent;

	if (hSkill == NULL || ptSkillTxt == NULL)
		return;
	nMin = 0;
	nMax = 0;
	dwColor = 0;
	UISkillDescCalcWeaponDamage(ptUnit, &nMin, &nMax, &dwColor, 0, 0, hSkill, 0, NULL, FALSE);
#line 3392
	ptSkill = DataTblsGetSkills(SkillsGetNodeType(hSkill, D2_THIS_FILE, __LINE__));
	nPercent = ptSkill == NULL ? 0 : ptSkill->Param[4];
	nMin += nMin * nPercent / 100;
	nMax += nMax * nPercent / 100;
	UISkillDescCalcAddedDamage(ptUnit, &nMin, &nMax, &dwColor, NULL, hSkill);
	UISkillDescDrawDamage(ptUnit, nMin, nMax, dwColor, nLeft, nY, nRight);
}

static void __fastcall UISkillDescDrawKick(UNIT *ptUnit, SKILL *hSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nLeft, int nY, int nRight)
{
	int nSkill;
	int nMin, nMax;
	int nKickMin, nKickMax;
	int nKickPercent;
	int nAddMin, nAddMax;
	int nPercent;
	DWORD dwColor;

	if (hSkill == NULL || ptSkillTxt == NULL)
		return;
	nSkill = ptSkillTxt->skill;
	dwColor = 0;
	nMin = SkillsCalcValueA(ptUnit, nSkill, nLevel, 1) >> 8;
	nMax = SkillsCalcValueB(ptUnit, nSkill, nLevel, 1) >> 8;
	nPercent = UISkillDescCalcChargePercent();
	nPercent += UISkillDescCalcAuraRange(nSkill, nLevel);
	if (nPercent != 0)
		dwColor = 3;
	nMin += UIInvCalcPercent(nMin, nPercent, 100);
	nMax += UIInvCalcPercent(nMax, nPercent, 100);
	nKickMin = 0;
	nKickMax = 0;
	nKickPercent = nPercent;
	SkillsCalcKickDamage(ptUnit, &nKickMin, &nKickMax, &nKickPercent);
	nKickMin += UIInvCalcPercent(nKickMin, nKickPercent, 100);
	nKickMax += UIInvCalcPercent(nKickMax, nKickPercent, 100);
	nKickMin += nMin;
	nKickMax += nMax;
	nAddMin = 0;
	nAddMax = 0;
	UISkillDescAddChargeDamage(ptUnit, &nAddMin, &nAddMax, &dwColor);
	nKickMin += nAddMin;
	nKickMax += nAddMax;
	UISkillDescDrawDamage(ptUnit, nKickMin, nKickMax, dwColor, nLeft, nY, nRight);
}

static void __fastcall UISkillDescDrawKickNoWeapon(UNIT *ptUnit, SKILL *hSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nLeft, int nY, int nRight)
{
	INVENTORY *ptInventory;
	UNIT *ptWeapon;
	UNIT *ptOther;
	int nSkill;
	int nMin, nMax;
	int nSkillMin, nSkillMax;
	int nPercent;
	int nKickPercent;
	DWORD dwColor;

	if (hSkill == NULL || ptSkillTxt == NULL)
		return;
	nSkill = ptSkillTxt->skill;
	dwColor = UISkillDescGetElementColor(ptSkillTxt->EType);
	nSkillMin = SkillsCalcValueA(ptUnit, nSkill, nLevel, 0) >> 8;
	nSkillMax = SkillsCalcValueB(ptUnit, nSkill, nLevel, 0) >> 8;
	nPercent = UISkillDescCalcChargePercent();
	nSkillMin += UIInvCalcPercent(nSkillMin, nPercent, 100);
	nSkillMax += UIInvCalcPercent(nSkillMax, nPercent, 100);
	nMin = 0;
	nMax = 0;
	nKickPercent = nPercent;
	SkillsCalcKickDamage(ptUnit, &nMin, &nMax, &nKickPercent);
	nMin += UIInvCalcPercent(nMin, nKickPercent, 100);
	nMax += UIInvCalcPercent(nMax, nKickPercent, 100);
	nMin += nSkillMin;
	nMax += nSkillMax;
	nPercent = SkillsCalcSkillsFormula(ptUnit, ptSkillTxt->calc[0], nSkill, nLevel);
	nMin += UIInvCalcPercent(nMin, nPercent, 100);
	nMax += UIInvCalcPercent(nMax, nPercent, 100);
	ptInventory = ptUnit->ptInventory;
	if (ptInventory != NULL)
	{
		ptWeapon = (UNIT *)INVENTORYFindEquippedMatch(ptInventory);
		ptOther = NULL;
		if (ptWeapon != NULL)
		{
			int nLoc = ITEMSGetCategory(ptWeapon);
			ptOther = (UNIT *)INVENTORYGetLocSlot(ptInventory, nLoc == 4 ? 5 : 4);
		}
		if (ITEMSIsA(ptWeapon, 45) != FALSE && ITEMSTestEffectsActive(ptWeapon) != FALSE && StatsTestModifying(ptWeapon, NULL) != NULL)
			StatsUnitApplyDye(ptUnit, ptWeapon, 0);
		else
			ptWeapon = NULL;
		if (ptOther != NULL && ptOther != ptWeapon && ITEMSIsA(ptOther, 45) != FALSE && ITEMSTestEffectsActive(ptOther) != FALSE && StatsTestModifying(ptOther, NULL) != NULL)
			StatsUnitApplyDye(ptUnit, ptOther, 0);
		UISkillDescCalcAddedDamage(ptUnit, &nMin, &nMax, &dwColor, NULL, hSkill);
		if (ptWeapon != NULL)
			StatsUnitApplyDye(ptUnit, ptWeapon, 1);
	}
	UISkillDescDrawDamage(ptUnit, nMin, nMax, dwColor, nLeft, nY, nRight);
}

__inline int __fastcall UIInvCalcPercent(int nValue, int nPercent, int nDivisor)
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

static void __fastcall UISkillDescDrawFormulaAndSkill(UNIT *ptUnit, SKILL *hSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nLeft, int nY, int nRight)
{
	const SKILLDESCTXT *ptDesc;
	int nSkill;
	int nMin, nMax;
	int nSkillMin, nSkillMax;
	int nPercent;
	int nBonus;
	DWORD dwColor, dwSkillColor;

	if (hSkill == NULL || ptSkillTxt == NULL)
		return;
	nSkill = ptSkillTxt->skill;
	ptDesc = SkillGetDescRow(nSkill);
	if (ptDesc == NULL)
		return;
	nMin = 0;
	nMax = 0;
	dwColor = 0;
	nPercent = SkillsCalcSkillDescFormula(ptUnit, ptDesc->ddam_calc[0], nSkill, nLevel);
	nBonus = SkillsCalcSkillDescFormula(ptUnit, ptDesc->ddam_calc[1], nSkill, nLevel);
	UISkillDescCalcWeaponTotal(ptUnit, &nMin, &nMax, &dwColor, nPercent, nBonus, hSkill, 128, NULL);
	nSkillMin = 0;
	nSkillMax = 0;
	dwSkillColor = 0;
	UISkillDescAddSkillElement(ptUnit, ptSkillTxt, nLevel, &nSkillMin, &nSkillMax, &dwSkillColor);
	if (nMin == 0 && nMax == 0)
	{
		UISkillDescDrawDamage(ptUnit, nSkillMin, nSkillMax, dwSkillColor, nLeft, nY, nRight);
	}
	else if (nSkillMin == 0 && nSkillMax == 0)
	{
		UISkillDescDrawDamage(ptUnit, nMin, nMax, dwColor, nLeft, nY, nRight);
	}
	else
	{
		Unicode wszFirst[32];
		UISkillDescWriteDamageNumber(wszFirst, nMin, nMax, FALSE);
		Unicode wszSecond[32];
		UISkillDescWriteDamageNumber(wszSecond, nSkillMin, nSkillMax, FALSE);
		UISkillDescDrawTwoTexts(wszFirst, wszSecond, nLeft, nY, nRight, dwColor, dwSkillColor);
	}
}

static void __fastcall UISkillDescDrawAttackChecked(UNIT *ptUnit, SKILL *hSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nLeft, int nY, int nRight)
{
	if (hSkill == NULL || ptSkillTxt == NULL)
		return;
	if (SkillGetDescRow(ptSkillTxt->skill) == 0)
		return;
	UISkillDescDrawAttack(ptUnit, hSkill, ptSkillTxt, nLevel, nLeft, nY, nRight);
}

static void __fastcall UISkillDescAddFireMastery(const SKILLSTXT *ptSkillTxt, int *pnMin, int *pnMax)
{
	UNIT *ptPlayer;
	int nMastery;

	ptPlayer = UnitGetPlayer();
	if (ptSkillTxt == NULL || ptSkillTxt->EType != 1)
		return;
	nMastery = StatsUnitGetValue(ptPlayer, 329, 0);
	if (nMastery == 0)
		return;
	*pnMin += UIInvCalcPercent(*pnMin, nMastery, 100);
	*pnMax += UIInvCalcPercent(*pnMax, nMastery, 100);
}

static void __fastcall UISkillDescAddLightningMastery(const SKILLSTXT *ptSkillTxt, int *pnMin, int *pnMax)
{
	UNIT *ptPlayer;
	int nMastery;

	ptPlayer = UnitGetPlayer();
	if (ptSkillTxt == NULL || ptSkillTxt->EType != 2)
		return;
	nMastery = StatsUnitGetValue(ptPlayer, 330, 0);
	if (nMastery == 0)
		return;
	*pnMin += UIInvCalcPercent(*pnMin, nMastery, 100);
	*pnMax += UIInvCalcPercent(*pnMax, nMastery, 100);
}

static BOOL __fastcall UISkillDescWriteDecimal(Unicode *pwszText, int nWhole, int nTenth, BOOL fSigned)
{
	char szNumber[32];

	if (fSigned != FALSE && nWhole >= 0)
		wsprintfA(szNumber, "+%d.%d", nWhole, nTenth);
	else
		wsprintfA(szNumber, "%d.%d", nWhole, nTenth);
	Unicode::toUnicode(pwszText, szNumber, 32);
	return TRUE;
}

static BOOL __fastcall UISkillDescWriteNumber(Unicode *pwszText, int nWhole, int nTenth, BOOL fSigned)
{
	if (nWhole == 0 && nTenth == 0)
		return FALSE;
	if (nTenth != 0)
		return UISkillDescWriteDecimal(pwszText, nWhole, nTenth, fSigned);
	return UISkillDescWriteInt(pwszText, nWhole, fSigned);
}

static void __fastcall UISkillDescWriteDecimalRange(Unicode *pwszText, int nMinWhole, int nMinTenth, int nMaxWhole, int nMaxTenth, BOOL fSigned)
{
	char szNumber[32];

	if (fSigned != FALSE)
		wsprintfA(szNumber, "+%d.%d-%d.%d", nMinWhole, nMinTenth, nMaxWhole, nMaxTenth);
	else
		wsprintfA(szNumber, "%d.%d-%d.%d", nMinWhole, nMinTenth, nMaxWhole, nMaxTenth);
	Unicode::toUnicode(pwszText, szNumber, 32);
}

static BOOL __fastcall UISkillDescWriteSeconds(Unicode *pwszText, WORD wString, int nFrames, BOOL fSigned)
{
	int nWhole, nTenth;

	Unicode wszNumber[32];
	nWhole = nFrames / 25;
	nTenth = nFrames % 25 * 10 / 25;
	if (nWhole == 0 && nTenth == 0)
		return FALSE;
	if (nTenth != 0)
		UISkillDescWriteDecimal(wszNumber, nWhole, nTenth, fSigned);
	else
		UISkillDescWriteInt(wszNumber, nWhole, fSigned);
	Unicode::strcat(pwszText, STR(wString));
	Unicode::strcat(pwszText, wszNumber);
	if (nWhole == 1 && nTenth == 0)
		Unicode::strcat(pwszText, STR(4267));
	else
		Unicode::strcat(pwszText, STR(4268));
	Unicode::strcat(pwszText, STR(3998));
	return TRUE;
}

static __inline BOOL UISkillDescWriteSecondsRange(Unicode *pwszText, WORD wString, int nMin, int nMax)
{
	int nMinWhole, nMinTenth;
	int nMaxWhole, nMaxTenth;

	Unicode wszNumber[32];
	nMinWhole = nMin / 25;
	nMinTenth = nMin % 25 * 10 / 25;
	nMaxWhole = nMax / 25;
	nMaxTenth = nMax % 25 * 10 / 25;
	if (nMinWhole == 0 && nMinTenth == 0 && nMaxWhole == 0)
		return FALSE;
	if (nMinTenth != 0 || nMaxTenth != 0)
		UISkillDescWriteDecimalRange(wszNumber, nMinWhole, nMinTenth, nMaxWhole, nMaxTenth, FALSE);
	else
		UISkillDescWriteMinMaxNumber(wszNumber, nMinWhole, nMaxWhole, FALSE, FALSE);
	Unicode::strcat(pwszText, STR(wString));
	Unicode::strcat(pwszText, wszNumber);
	Unicode::strcat(pwszText, STR(4268));
	Unicode::strcat(pwszText, STR(3998));
	return TRUE;
}

static BOOL __fastcall UISkillDescWriteFixedRange(Unicode *pwszText, WORD wString, WORD wString2, int nMin, int nMax, int nUnits)
{
	int nMinWhole, nMinPart;
	int nMaxWhole, nMaxPart;

	Unicode wszNumber[32];
	nMinWhole = nMin / 256;
	nMinPart = nMin % 256 * nUnits / 256;
	nMaxWhole = nMax / 256;
	nMaxPart = nMax % 256 * nUnits / 256;
	if (nMinWhole == 0 && nMaxWhole == 0 && nMinPart == 0 && nMaxPart == 0)
		return FALSE;
	if ((nMinWhole != 0 || nMaxWhole != 0) && nMinPart == 0 && nMaxPart == 0)
		UISkillDescWriteMinMaxNumber(wszNumber, nMinWhole, nMaxWhole, FALSE, FALSE);
	else
		UISkillDescWriteDecimalRange(wszNumber, nMinWhole, nMinPart, nMaxWhole, nMaxPart, FALSE);
	if (wString != NO_STRING)
		Unicode::strcat(pwszText, STR(wString));
	Unicode::strcat(pwszText, wszNumber);
	if (wString2 != NO_STRING)
		Unicode::strcat(pwszText, STR(wString2));
	Unicode::strcat(pwszText, STR(3998));
	return TRUE;
}

static BOOL __fastcall UISkillDescWriteString(Unicode *pwszText, WORD wString)
{
	Unicode::strcat(pwszText, STR(wString));
	Unicode::strcat(pwszText, STR(3998));
	return TRUE;
}

static BOOL __fastcall UISkillDescWriteLabelNumber(Unicode *pwszText, WORD wString, int nValue, BOOL fSigned)
{
	Unicode wszNumber[32];
	if (nValue == 0)
		return FALSE;
	UISkillDescWriteInt(wszNumber, nValue, fSigned);
	Unicode::strcat(pwszText, STR(wString));
	Unicode::strcat(pwszText, wszNumber);
	Unicode::strcat(pwszText, STR(3998));
	return TRUE;
}

__inline BOOL __fastcall UISkillDescWriteFixed(Unicode *pwszText, WORD wString, WORD wString2, int nValue, int nUnits, BOOL fSigned)
{
	int nWhole, nPart;

	Unicode wszNumber[32];
	if (nValue == 0)
		return FALSE;
	nPart = nValue % 256 * nUnits / 256;
	nWhole = nValue / 256;
	if (nWhole != 0 || nPart != 0)
	{
		if (nPart != 0)
			UISkillDescWriteDecimal(wszNumber, nWhole, nPart, fSigned);
		else
			UISkillDescWriteInt(wszNumber, nWhole, fSigned);
	}
	if (wString != NO_STRING)
		Unicode::strcat(pwszText, STR(wString));
	Unicode::strcat(pwszText, wszNumber);
	if (wString2 != NO_STRING)
		Unicode::strcat(pwszText, STR(wString2));
	Unicode::strcat(pwszText, STR(3998));
	return TRUE;
}

static BOOL __fastcall UISkillDescWriteLabelDecimal(Unicode *pwszText, WORD wString, int nWhole, int nTenth, BOOL fSigned)
{
	Unicode wszNumber[32];
	if (nWhole == 0 && nTenth <= 0)
		return FALSE;
	UISkillDescWriteNumber(wszNumber, nWhole, nTenth, fSigned);
	Unicode::strcat(pwszText, STR(wString));
	Unicode::strcat(pwszText, wszNumber);
	Unicode::strcat(pwszText, STR(3998));
	return TRUE;
}

static BOOL __fastcall UISkillDescWriteNumberLabel(Unicode *pwszText, WORD wString, int nValue, BOOL fSigned)
{
	Unicode wszNumber[32];
	if (nValue == 0)
		return FALSE;
	UISkillDescWriteInt(wszNumber, nValue, fSigned);
	Unicode::strcat(pwszText, wszNumber);
	Unicode::strcat(pwszText, STR(wString));
	Unicode::strcat(pwszText, STR(3998));
	return TRUE;
}

static BOOL __fastcall UISkillDescWriteNumberTwoLabels(Unicode *pwszText, WORD wString, WORD wString2, int nValue, BOOL fSigned)
{
	Unicode wszNumber[32];
	if (nValue == 0)
		return FALSE;
	UISkillDescWriteInt(wszNumber, nValue, fSigned);
	Unicode::strcat(pwszText, wszNumber);
	Unicode::strcat(pwszText, STR(wString));
	Unicode::strcat(pwszText, STR(wString2));
	Unicode::strcat(pwszText, STR(3998));
	return TRUE;
}

static __inline BOOL UISkillDescWriteNumberPlural(Unicode *pwszText, int nValue, int wOne, int wMany, BOOL fSigned)
{
	Unicode wszNumber[32];
	if (nValue == 0)
		return FALSE;
	UISkillDescWriteInt(wszNumber, nValue, fSigned);
	Unicode::strcat(pwszText, wszNumber);
	if (nValue == 1)
		Unicode::strcat(pwszText, STR(wOne));
	else
		Unicode::strcat(pwszText, STR(wMany));
	Unicode::strcat(pwszText, STR(3998));
	return TRUE;
}

static BOOL __fastcall UISkillDescWriteLabelNumberUnit(Unicode *pwszText, WORD wString, WORD wString2, int nValue, BOOL fSigned)
{
	Unicode wszNumber[32];
	if (nValue == 0)
		return FALSE;
	UISkillDescWriteInt(wszNumber, nValue, fSigned);
	Unicode::strcat(pwszText, STR(wString));
	Unicode::strcat(pwszText, wszNumber);
	Unicode::strcat(pwszText, STR(wString2));
	Unicode::strcat(pwszText, STR(3998));
	return TRUE;
}

static __inline BOOL UISkillDescWriteMinMaxUnit(Unicode *pwszText, WORD wString, WORD wString2, int nMin, int nMax, BOOL fSigned)
{
	if (nMin == nMax)
		return UISkillDescWriteLabelNumberUnit(pwszText, wString, wString2, nMin, FALSE);
	else	/* FIT: inline size: the else: UISkillDescWriteLine */
	{
		Unicode wszNumber[32];
		UISkillDescWriteMinMaxNumber(wszNumber, nMin, nMax, fSigned, FALSE);
		if (wString != NO_STRING)
			Unicode::strcat(pwszText, STR(wString));
		Unicode::strcat(pwszText, wszNumber);
		if (wString2 != NO_STRING)
			Unicode::strcat(pwszText, STR(wString2));
		Unicode::strcat(pwszText, STR(3998));
		return TRUE;
	}
}

static BOOL __fastcall UISkillDescWriteLabelsMinMax(Unicode *pwszText, WORD wString, WORD wString2, int nMin, int nMax, BOOL fSigned)
{
	if (nMin == nMax)
		return UISkillDescWriteLabelNumberUnit(pwszText, wString, wString2, nMin, FALSE);
	Unicode wszNumber[32];
	UISkillDescWriteMinMaxNumber(wszNumber, nMin, nMax, fSigned, FALSE);
	Unicode::strcat(pwszText, STR(wString));
	Unicode::strcat(pwszText, STR(wString2));
	Unicode::strcat(pwszText, wszNumber);
	Unicode::strcat(pwszText, STR(3998));
	return TRUE;
}

static BOOL __fastcall UISkillDescWriteMinMax(Unicode *pwszText, WORD wString, int nMin, int nMax, BOOL fSigned, BOOL fSpace)
{
	if (nMin == nMax)
		return UISkillDescWriteLabelNumber(pwszText, wString, nMin, fSigned);
	Unicode wszNumber[32];
	UISkillDescWriteMinMaxNumber(wszNumber, nMin, nMax, fSigned, FALSE);
	Unicode::strcat(pwszText, STR(wString));
	if (fSpace != FALSE)
		Unicode::strcat(pwszText, STR(3995));
	Unicode::strcat(pwszText, wszNumber);
	Unicode::strcat(pwszText, STR(3998));
	return TRUE;
}

static __inline BOOL UISkillDescWriteLabelNumberTwoUnits(Unicode *pwszText, WORD wString, WORD wString2, WORD wString3, int nValue, BOOL fSigned)
{
	Unicode wszNumber[32];
	if (nValue == 0)
		return FALSE;
	UISkillDescWriteInt(wszNumber, nValue, fSigned);
	Unicode::strcat(pwszText, STR(wString));
	Unicode::strcat(pwszText, wszNumber);
	Unicode::strcat(pwszText, STR(wString2));
	Unicode::strcat(pwszText, STR(wString3));
	Unicode::strcat(pwszText, STR(3998));
	return TRUE;
}

static __inline BOOL UISkillDescWriteRadiusLine(Unicode *pwszText, WORD wString, int nDistance)
{
	int nWhole, nTenth;

	Unicode wszNumber[32];
	nWhole = nDistance * 20 / 3;
	nTenth = nWhole % 10;
	nWhole = nWhole / 10;
	if (nWhole < 1)
		nWhole = 1;
	UISkillDescWriteNumber(wszNumber, nWhole, nTenth, FALSE);
	Unicode::strcat(pwszText, STR(wString));
	Unicode::strcat(pwszText, wszNumber);
	if (nWhole == 1)
		Unicode::strcat(pwszText, STR(4288));
	else
		Unicode::strcat(pwszText, STR(4278));
	Unicode::strcat(pwszText, STR(3998));
	return TRUE;
}

static __inline BOOL UISkillDescWriteYardsLine(Unicode *pwszText, WORD wString, int nDistance)
{
	int nWhole, nTenth;

	Unicode wszNumber[32];
	nWhole = nDistance * 10 / 3;
	nTenth = nWhole % 10;
	nWhole = nWhole / 10;
	if (nWhole < 1)
		nWhole = 1;
	UISkillDescWriteNumber(wszNumber, nWhole, nTenth, FALSE);
	Unicode::strcat(pwszText, STR(wString));
	Unicode::strcat(pwszText, wszNumber);
	if (nWhole == 1)
		Unicode::strcat(pwszText, STR(4288));
	else
		Unicode::strcat(pwszText, STR(4278));
	Unicode::strcat(pwszText, STR(3998));
	return TRUE;
}

static BOOL __fastcall UISkillDescWriteCharges(Unicode *pwszText, int nCharges)
{
	const Unicode *pwszCharges;
	const Unicode *pwszOpen;
	const Unicode *pwszClose;
	const Unicode *pwszSpace;
	char szNumber[32];

	pwszCharges = STR(21248);
	pwszOpen = STR(21252);
	pwszClose = STR(21253);
	pwszSpace = STR(3995);
	Unicode wszNumber[16];
	wsprintfA(szNumber, "%d", nCharges);
	Unicode::toUnicode(wszNumber, szNumber, 32);
	Unicode::strcat(pwszText, pwszOpen);
	Unicode::strcat(pwszText, wszNumber);
	Unicode::strcat(pwszText, pwszSpace);
	Unicode::strcat(pwszText, pwszCharges);
	Unicode::strcat(pwszText, pwszClose);
	Unicode::strcat(pwszText, STR(3998));
	return TRUE;
}

static __inline int SkillGetDescId(int nSkill)
{
	PTSKILLSTXT ptSkillTxt;

	ptSkillTxt = DataTblsGetSkills(nSkill);
	if (ptSkillTxt == NULL)
		return -1;
	return ptSkillTxt->skilldesc;
}

static __inline BOOL UISkillDescWriteManaCost(Unicode *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nUnits, int nCharges)
{
	const SKILLDESCTXT *ptDesc;
	WORD wString;
	int nMana;
	int nLevelMana;

	if (ptSkillTxt->mana == 0 && ptSkillTxt->lvlmana == 0)
		return FALSE;
	if (nCharges != 0)
		return UISkillDescWriteCharges(pwszText, nCharges);
	ptDesc = DataTblsGetSkillDesc(SkillGetDescId(nSkill));
	if (ptDesc == NULL)
		return FALSE;
	Unicode wszNumber[32];
	wString = ptDesc->str_mana;
	nLevelMana = ptSkillTxt->lvlmana << ptSkillTxt->manashift;
	nMana = ((nLevel - 1) * ptSkillTxt->lvlmana + ptSkillTxt->mana) << ptSkillTxt->manashift;
	if (ptSkillTxt->minmana << 8 > nMana)
		nMana = ptSkillTxt->minmana << 8;
	if (ptSkillTxt->manashift == 8 || nLevelMana > 256 || nMana > 6400)
		return UISkillDescWriteLabelNumber(pwszText, wString, nMana >> 8, FALSE);
	if (nUnits <= 10)
		return UISkillDescWriteLabelDecimal(pwszText, wString, nMana / 256, nMana % 256 * 10 / 256, FALSE);
	return UISkillDescWriteFixed(pwszText, wString, NO_STRING, nMana, nUnits, FALSE);
}

static __inline WORD UISkillDescGetElementString(int nEType)
{
	switch (nEType)
	{
	case 1:
		return 4257;
	case 2:
		return 4259;
	case 4:
		return 4258;
	case 3:
		return 4291;
	case 5:
		return 4260;
	case 6:
		return 3524;
	default:
		return 0;
	}
}

static BOOL __fastcall UISkillDescWriteElementLength(UNIT *ptUnit, Unicode *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel)
{
	int nLength;

	nLength = SkillsCalcELenByLevel(ptUnit, nSkill, nLevel, 0);
	if (nLength != 0)
	{
		int nString;

		switch (ptSkillTxt->EType)
		{
		case 4:
			nString = 4265;
			break;
		case 5:
			nString = 4266;
			break;
		default:
			return FALSE;
		}
		return UISkillDescWriteSeconds(pwszText, nString, nLength, FALSE);
	}
	return FALSE;
}

static __inline BOOL __fastcall UISkillDescWriteElementRange(Unicode *pwszText, int nMin, int nMax, int nEType, WORD wString)
{
	Unicode wszNumber[32];
	if (wString == 0)
	{
		wString = UISkillDescGetElementString(nEType);
		if (wString == 0)
			return FALSE;
	}
	if ((nMin != 0 || nMax != 0) && nMin != nMax)
		UISkillDescWriteMinMaxNumber(wszNumber, nMin, nMax, FALSE, FALSE);
	else
		UISkillDescWriteInt(wszNumber, nMin, FALSE);
	Unicode::strcat(pwszText, STR(wString));
	Unicode::strcat(pwszText, wszNumber);
	Unicode::strcat(pwszText, STR(3998));
	return TRUE;
}

static BOOL __fastcall UISkillDescWriteElementDamage(UNIT *ptUnit, Unicode *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, WORD wString)
{
	int nMin, nMax;

	nMin = SkillsCalcEMinByLevel(ptUnit, nSkill, nLevel, 1);
	nMax = SkillsCalcEMaxByLevel(ptUnit, nSkill, nLevel, 1);
	if (nMin == 0 && nMax == 0)
		return FALSE;
	nMin >>= 8;
	nMax >>= 8;
	return UISkillDescWriteElementRange(pwszText, nMin, nMax, ptSkillTxt->EType, wString);
}

static __inline BOOL UISkillDescWriteMissileElement(UNIT *ptUnit, Unicode *pwszText, int nMissile, int nLevel, WORD wString)
{
	int nMin, nMax;

	nMin = MissileCalcEMin(NULL, ptUnit, nMissile, nLevel) >> 8;
	nMax = MissileCalcEMax(NULL, ptUnit, nMissile, nLevel) >> 8;
	if (nMin == 0 && nMax == 0)
		return FALSE;
	return UISkillDescWriteElementRange(pwszText, nMin, nMax, (BYTE)MissileGetElemType(nMissile), wString);
}

static BOOL __fastcall UISkillDescWriteDamageLine(UNIT *ptUnit, Unicode *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nPercent, int nBonus)
{
	int nMin, nMax;

	Unicode wszNumber[32];
	nMin = SkillsCalcValueA(ptUnit, nSkill, nLevel, 0) >> 8;
	nMax = SkillsCalcValueB(ptUnit, nSkill, nLevel, 0) >> 8;
	nMin += UIInvCalcPercent(nMin, nPercent, 100) + nBonus;
	nMax += UIInvCalcPercent(nMax, nPercent, 100) + nBonus;
	if (nMin == 0 && nMax == 0)
		return FALSE;
	if (nMin != nMax)
		UISkillDescWriteMinMaxNumber(wszNumber, nMin, nMax, FALSE, FALSE);
	else
		UISkillDescWriteInt(wszNumber, nMin, TRUE);
	Unicode::strcat(pwszText, STR(4256));
	Unicode::strcat(pwszText, wszNumber);
	Unicode::strcat(pwszText, STR(3998));
	return TRUE;
}

static BOOL __fastcall UISkillDescWriteToHit(UNIT *ptUnit, Unicode *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel)
{
	int nToHit;

	nToHit = SkillsCalcToHitByLevel(ptUnit, nSkill, nLevel);
	if (nToHit == 0)
		return FALSE;
	return UISkillDescWriteLabelNumberUnit(pwszText, 4262, 4275, nToHit, TRUE);
}

static BOOL __fastcall UISkillDescWriteRateLine(Unicode *pwszText, int nMin, int nMax, WORD wString)
{
	Unicode wszNumber[32];
	if (nMin == 0 && nMax == 0)
		return FALSE;
	if (nMin == nMax)
		UISkillDescWriteInt(wszNumber, nMin, FALSE);
	else
		UISkillDescWriteMinMaxNumber(wszNumber, nMin, nMax, FALSE, FALSE);
	Unicode::strcat(pwszText, STR(4322));
	Unicode::strcat(pwszText, STR(wString));
	Unicode::strcat(pwszText, wszNumber);
	Unicode::strcat(pwszText, STR(4286));
	Unicode::strcat(pwszText, STR(3998));
	return TRUE;
}

static __inline WORD UISkillDescGetRateString(int nEType)
{
	switch (nEType)
	{
	case 1:
		return 4257;
	case 2:
		return 4259;
	case 4:
		return 4258;
	case 3:
		return 4291;
	case 5:
		return 4260;
	case 6:
		return 3524;
	default:
		return 4257;
	}
}

static __inline BOOL UISkillDescWriteMissileRate(UNIT *ptUnit, Unicode *pwszText, const SKILLSTXT *ptSkillTxt, int nMissile, int nLevel)
{
	int nMin, nMax;

	nMin = MissileCalcEMin(NULL, ptUnit, nMissile, nLevel) * 75;
	nMax = MissileCalcEMax(NULL, ptUnit, nMissile, nLevel) * 75;
	UISkillDescAddFireMastery(ptSkillTxt, &nMin, &nMax);
	UISkillDescAddLightningMastery(ptSkillTxt, &nMin, &nMax);
	nMin >>= 8;
	nMax >>= 8;
	return UISkillDescWriteRateLine(pwszText, nMin, nMax, UISkillDescGetRateString((BYTE)MissileGetElemType(nMissile)));
}

static __inline BOOL UISkillDescWriteFireRate(UNIT *ptUnit, Unicode *pwszText, int nSkill, int nLevel)
{
	int nMin, nMax;

	nMin = SkillsCalcEMinByLevel(ptUnit, nSkill, nLevel, 1) * 75 >> 8;
	nMax = SkillsCalcEMaxByLevel(ptUnit, nSkill, nLevel, 1) * 75 >> 8;
	return UISkillDescWriteRateLine(pwszText, nMin, nMax, 4257);
}

static __inline BOOL UISkillDescWriteElementRate(UNIT *ptUnit, Unicode *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel)
{
	int nMin, nMax;
	WORD wString;

	nMin = SkillsCalcEMinByLevel(ptUnit, nSkill, nLevel, 1);
	nMax = SkillsCalcEMaxByLevel(ptUnit, nSkill, nLevel, 1);
	nMin = nMin * 25 >> 8;
	nMax = nMax * 25 >> 8;
	switch (ptSkillTxt->EType)
	{
	case 2:
		wString = 4259;
		break;
	case 4:
		wString = 4258;
		break;
	case 3:
		wString = 4291;
		break;
	case 5:
		wString = 4260;
		break;
	case 6:
		wString = 3524;
		break;
	case 1:
		wString = 4257;
		break;
	default:
		wString = 4257;
		break;
	}
	return UISkillDescWriteRateLine(pwszText, nMin, nMax, wString);
}

__inline BOOL __fastcall UISkillDescWriteBonus(Unicode *pwszText, WORD wString, WORD wString2, int nValue, BOOL fSigned, BOOL fPercent)
{
	if (nValue == 0)
		return FALSE;
	Unicode wszNumber[32];
	UISkillDescWriteInt(wszNumber, nValue, fSigned);
	if (wString != NO_STRING)
	{
		Unicode::strcat(pwszText, STR(wString));
		Unicode::strcat(pwszText, STR(3997));
		Unicode::strcat(pwszText, STR(3995));
	}
	Unicode::strcat(pwszText, wszNumber);
	if (fPercent != FALSE)
		Unicode::strcat(pwszText, STR(4001));
	Unicode::strcat(pwszText, STR(3995));
	Unicode::strcat(pwszText, STR(wString2));
	Unicode::strcat(pwszText, STR(3998));
	return TRUE;
}

static __inline BOOL UISkillDescWriteBonusDecimal(Unicode *pwszText, WORD wString, WORD wString2, int nWhole, int nTenth, BOOL fSigned, BOOL fPercent)
{
	if (wString == NO_STRING)
		return FALSE;
	if (nWhole == 0 && nTenth == 0)
		return FALSE;
	Unicode wszNumber[32];
	UISkillDescWriteDecimal(wszNumber, nWhole, nTenth, fSigned);
	Unicode::strcat(pwszText, STR(wString));
	Unicode::strcat(pwszText, STR(3997));
	Unicode::strcat(pwszText, STR(3995));
	Unicode::strcat(pwszText, wszNumber);
	if (fPercent != FALSE)
		Unicode::strcat(pwszText, STR(4001));
	Unicode::strcat(pwszText, STR(3995));
	Unicode::strcat(pwszText, STR(wString2));
	Unicode::strcat(pwszText, STR(3998));
	return TRUE;
}

static BOOL __fastcall UISkillDescWriteBonusPair(Unicode *pwszText, WORD wString, WORD wString2, int nValue, int nValue2, BOOL fSigned)
{
	if (wString == NO_STRING || nValue == 0 || nValue2 <= 0)
		return FALSE;
	Unicode wszNumber[32];
	Unicode::strcat(pwszText, STR(wString));
	Unicode::strcat(pwszText, STR(3997));
	Unicode::strcat(pwszText, STR(3995));
	UISkillDescWriteInt(wszNumber, nValue, fSigned);
	Unicode::strcat(pwszText, wszNumber);
	Unicode::strcat(pwszText, STR(4000));
	UISkillDescWriteInt(wszNumber, nValue2, FALSE);
	Unicode::strcat(pwszText, wszNumber);
	Unicode::strcat(pwszText, STR(3995));
	Unicode::strcat(pwszText, STR(wString2));
	Unicode::strcat(pwszText, STR(3998));
	return TRUE;
}

static BOOL __fastcall UISkillDescWriteBonusText(Unicode *pwszText, WORD wString, WORD wString2)
{
	if (wString == NO_STRING || wString2 == NO_STRING)
		return FALSE;
	Unicode wszUnused[32];
	Unicode::strcat(pwszText, STR(wString));
	Unicode::strcat(pwszText, STR(3997));
	Unicode::strcat(pwszText, STR(3995));
	Unicode::strcat(pwszText, STR(wString2));
	Unicode::strcat(pwszText, STR(3998));
	return TRUE;
}

static BOOL __fastcall UISkillDescWriteBonusTextFirst(Unicode *pwszText, WORD wString, WORD wString2, int nValue, BOOL fSigned, BOOL fPercent)
{
	if (wString == NO_STRING)
		return FALSE;
	if (nValue == 0)
		return FALSE;
	Unicode wszNumber[32];
	UISkillDescWriteInt(wszNumber, nValue, fSigned);
	Unicode::strcat(pwszText, STR(wString));
	Unicode::strcat(pwszText, STR(3997));
	Unicode::strcat(pwszText, STR(3995));
	Unicode::strcat(pwszText, STR(wString2));
	Unicode::strcat(pwszText, STR(3995));
	Unicode::strcat(pwszText, wszNumber);
	if (fPercent != FALSE)
		Unicode::strcat(pwszText, STR(4001));
	Unicode::strcat(pwszText, STR(3998));
	return TRUE;
}

static BOOL __fastcall UISkillDescWriteFormat(Unicode *pwszText, WORD wString, int nValue)
{
	if (wString == NO_STRING)
		return FALSE;
	Unicode wszLine[256];
	Unicode::sprintf(256, wszLine, STR(wString), nValue);
	Unicode::strcat(pwszText, wszLine);
	Unicode::strcat(pwszText, STR(3998));
	return TRUE;
}

static int __fastcall UISkillDescCheckMonster(int nClass)
{
	if (nClass < 0)
		return -1;
	if (nClass >= sgptDataTables->nMonsterStats)
		return -1;
	return nClass;
}

static __inline BOOL UISkillDescWriteFormatOrString(Unicode *pwszText, WORD wString, int nValue)
{
	Unicode wszLine[256];
	if (wString == NO_STRING)
		return UISkillDescWriteString(pwszText, NO_STRING);
	Unicode::sprintf(256, wszLine, STR(wString), nValue);
	Unicode::strcat(wszLine, STR(3998));
	Unicode::strcat(pwszText, wszLine);
	return TRUE;
}

__inline PTSKILLSTXT DataTblsGetSkills(int nRow)
{
	if (nRow < 0 || nRow >= sgptDataTables->nNumSkills)
		return NULL;
	return &sgptDataTables->ptSkillsTxt[nRow];
}

static __inline BOOL UISkillDescWriteSummonLife(Unicode *pwszText, int nClass, int nPercent, int nBonus)
{
	struct MONSTATS *ptMonStats;
	MONSTERLEVELSTATS tStats;
	int nDifficulty;
	int nLife;

	ptMonStats = DataTblsGetMonStats(nClass);
	if (ptMonStats == NULL)
		return FALSE;
	nDifficulty = GameGetDifficulty();
	memset(&tStats, 0, sizeof(tStats));
	if (MonsterTblsCalcLevelStats(nClass, GameIsLadder(), nDifficulty, ptMonStats->Level[nDifficulty], 1, &tStats) == FALSE)
		return FALSE;
	nLife = (tStats.nMinHP + tStats.nMaxHP) / 2;
	nLife += nLife * nPercent / 100;
	nLife += nBonus;
	if (nLife == 0)
		return FALSE;
	return UISkillDescWriteLabelNumber(pwszText, 4294, nLife, FALSE);
}

static __inline BOOL UISkillDescWriteSummonDamage(UNIT *ptUnit, Unicode *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel)
{
	struct MONSTATS *ptMonStats;
	MONSTERLEVELSTATS tStats;
	int nMin, nMax;
	int nPercent;
	int i;

	ptMonStats = DataTblsGetMonStats(ptSkillTxt->summon);
	if (ptMonStats == NULL)
		return FALSE;
	memset(&tStats, 0, sizeof(tStats));
	MonsterTblsCalcLevelStats(ptSkillTxt->summon, GameIsLadder(), GameGetDifficulty(), ptMonStats->Level[GameGetDifficulty()], 8, &tStats);
	nMin = tStats.nA1MinD;
	nMax = tStats.nA1MaxD;
	nPercent = 0;
	for (i = 0; i < 6; i++)
	{
		if (ptSkillTxt->aurastat[i] == 25)
			nPercent += SkillsCalcSkillsFormula(ptUnit, ptSkillTxt->aurastatcalc[i], nSkill, nLevel);
	}
	for (i = 0; i < 5; i++)
	{
		if (ptSkillTxt->passivestat[i] == 25)
			nPercent += SkillsCalcSkillsFormula(ptUnit, ptSkillTxt->passivecalc[i], nSkill, nLevel);
	}
	if (nPercent != 0)
	{
		if (nPercent <= -90)
			nPercent = -90;
		nMin += UIInvCalcPercent(nMin, nPercent, 100);
		nMax += UIInvCalcPercent(nMax, nPercent, 100);
	}
	UISkillDescWriteElementRange(pwszText, nMin, nMax, 0, 4256);
	return TRUE;
}

static __inline BOOL UISkillDescWriteSummonDamageAdded(UNIT *ptUnit, Unicode *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel)
{
	struct MONSTATS *ptMonStats;
	MONSTERLEVELSTATS tStats;
	int nMin, nMax;
	int nPercent;
	int nBonus;
	int i;

	ptMonStats = DataTblsGetMonStats(ptSkillTxt->summon);
	if (ptMonStats == NULL)
		return FALSE;
	memset(&tStats, 0, sizeof(tStats));
	MonsterTblsCalcLevelStats(ptSkillTxt->summon, GameIsLadder(), GameGetDifficulty(), ptMonStats->Level[GameGetDifficulty()], 8, &tStats);
	nMin = tStats.nA1MinD;
	nMax = tStats.nA1MaxD;
	nPercent = 0;
	for (i = 0; i < 6; i++)
	{
		if (ptSkillTxt->aurastat[i] == 25)
			nPercent += SkillsCalcSkillsFormula(ptUnit, ptSkillTxt->aurastatcalc[i], nSkill, nLevel);
		if (ptSkillTxt->aurastat[i] == 111)
		{
			nBonus = SkillsCalcSkillsFormula(ptUnit, ptSkillTxt->aurastatcalc[i], nSkill, nLevel);
			nMin += nBonus;
			nMax += nBonus;
		}
	}
	for (i = 0; i < 5; i++)
	{
		if (ptSkillTxt->passivestat[i] == 25)
			nPercent += SkillsCalcSkillsFormula(ptUnit, ptSkillTxt->passivecalc[i], nSkill, nLevel);
		if (ptSkillTxt->passivestat[i] == 111)
		{
			nBonus = SkillsCalcSkillsFormula(ptUnit, ptSkillTxt->passivecalc[i], nSkill, nLevel);
			nMin += nBonus;
			nMax += nBonus;
		}
	}
	if (nPercent != 0)
	{
		if (nPercent <= -90)
			nPercent = -90;
		nMin += UIInvCalcPercent(nMin, nPercent, 100);
		nMax += UIInvCalcPercent(nMax, nPercent, 100);
	}
	UISkillDescWriteElementRange(pwszText, nMin, nMax, 0, 4256);
	return TRUE;
}

static __inline BOOL UISkillDescWriteSummonElement(Unicode *pwszText, const SKILLSTXT *ptSkillTxt, int nAddMin, int nAddMax)
{
	struct MONSTATS *ptMonStats;
	MONSTERLEVELSTATS tStats;
	int nDifficulty;

	ptMonStats = DataTblsGetMonStats(ptSkillTxt->summon);
	if (ptMonStats == NULL)
		return FALSE;
	nDifficulty = GameGetDifficulty();
	memset(&tStats, 0, sizeof(tStats));
	MonsterTblsCalcLevelStats(UISkillDescCheckMonster(292), GameIsLadder(), nDifficulty, ptMonStats->Level[nDifficulty], 8, &tStats);
	UISkillDescWriteElementRange(pwszText, tStats.nA1MinD + nAddMin, tStats.nA1MaxD + nAddMax, ptSkillTxt->EType, 0);
	return TRUE;
}

static __inline BOOL UISkillDescWritePerSummon(Unicode *pwszText, int nSkill, int nLevel)
{
	if (nLevel > 1)
	{
		UISkillDescWriteNumberLabel(pwszText, 4309, UISkillDescCalcAuraRange(nSkill, nLevel - 1), FALSE);
		Unicode::strcat(pwszText, STR(4365));
		Unicode::strcat(pwszText, STR(3998));
	}
	return TRUE;
}

static __inline BOOL UISkillDescWritePoison(UNIT *ptUnit, Unicode *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel)
{
	int nMin, nMax;
	int nLength;

	nLength = SkillsCalcELenByLevel(ptUnit, nSkill, nLevel, 0);
	nMin = SkillsCalcEMinByLevel(ptUnit, nSkill, nLevel, 1);
	nMax = SkillsCalcEMaxByLevel(ptUnit, nSkill, nLevel, 1);
	nMin = nMin * nLength >> 8;
	nMax = nMax * nLength >> 8;
	UISkillDescWriteSeconds(pwszText, 11022, nLength, FALSE);
	UISkillDescWriteElementRange(pwszText, nMin, nMax, ptSkillTxt->EType, 0);
	return TRUE;
}

static __inline BOOL UISkillDescWriteAllDamage(UNIT *ptUnit, Unicode *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel)
{
	int nMin, nMax;
	DWORD dwColor;

	if (GameIsExpansion() != FALSE)
	{
		UISkillDescWriteElementLength(ptUnit, pwszText, nSkill, ptSkillTxt, nLevel);
		UISkillDescWriteElementDamage(ptUnit, pwszText, nSkill, ptSkillTxt, nLevel, 0);
		UISkillDescWriteDamageLine(ptUnit, pwszText, nSkill, ptSkillTxt, nLevel, 0, 0);
		UISkillDescWriteToHit(ptUnit, pwszText, nSkill, ptSkillTxt, nLevel);
		return TRUE;
	}
	nMin = 0;
	nMax = 0;
	UISkillDescAddSkillElement(ptUnit, ptSkillTxt, nLevel, &nMin, &nMax, &dwColor);
	UISkillDescWriteMinMax(pwszText, 4256, nMin, nMax, FALSE, FALSE);
	return TRUE;
}

BOOL __fastcall UISkillDescWriteLine(UNIT *ptUnit, Unicode *pwszText, const SKILLSTXT *ptSkillTxt, int nSkill, int nLevel, int nCharges, int nLine, int nColor)
{
	const SKILLDESCTXT *ptDesc;
	PTMISSILESTXT ptMissile;
	int nFirstCalc;
	int nSecondCalc;
	WORD wTextA;
	WORD wTextB;
	int nMin, nMax;

	if (ptSkillTxt == NULL)
		return FALSE;
	ptDesc = SkillGetDescRow(nSkill);
	if (ptDesc == NULL)
		return FALSE;
	nFirstCalc = SkillsCalcSkillDescFormula(ptUnit, ptDesc->desccalca[nLine], nSkill, nLevel);
	nSecondCalc = SkillsCalcSkillDescFormula(ptUnit, ptDesc->desccalcb[nLine], nSkill, nLevel);
	wTextA = ptDesc->desctexta[nLine];
	wTextB = ptDesc->desctextb[nLine];
	switch (ptDesc->descline[nLine])
	{
	case 1:
		UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel, nFirstCalc, nCharges);
		break;
	case 2:
		UISkillDescWriteLabelNumberUnit(pwszText, wTextA, wTextB, nFirstCalc, TRUE);
		break;
	case 3:
		UISkillDescWriteLabelNumberUnit(pwszText, wTextA, wTextB, nFirstCalc, FALSE);
		break;
	case 4:
		UISkillDescWriteLabelNumber(pwszText, wTextA, nFirstCalc, TRUE);
		break;
	case 5:
		UISkillDescWriteLabelNumber(pwszText, wTextA, nFirstCalc, FALSE);
		break;
	case 6:
		UISkillDescWriteNumberLabel(pwszText, wTextA, nFirstCalc, TRUE);
		break;
	case 7:
		UISkillDescWriteNumberLabel(pwszText, wTextA, nFirstCalc, FALSE);
		break;
	case 8:
		if (wTextA != NO_STRING)
			Unicode::strcat(pwszText, STR(wTextA));
		if (wTextB != NO_STRING)
			Unicode::strcat(pwszText, STR(wTextB));
		UISkillDescWriteToHit(ptUnit, pwszText, nSkill, ptSkillTxt, nLevel);
		break;
	case 9:
		if (wTextA != NO_STRING)
			Unicode::strcat(pwszText, STR(wTextA));
		if (wTextB != NO_STRING)
			Unicode::strcat(pwszText, STR(wTextB));
		UISkillDescWriteDamageLine(ptUnit, pwszText, nSkill, ptSkillTxt, nLevel, nFirstCalc, nSecondCalc);
		break;
	case 10:
		if (wTextA != NO_STRING)
			Unicode::strcat(pwszText, STR(wTextA));
		if (wTextB != NO_STRING)
			Unicode::strcat(pwszText, STR(wTextB));
		UISkillDescWriteElementDamage(ptUnit, pwszText, nSkill, ptSkillTxt, nLevel, 0);
		break;
	case 11:
		if (wTextA != NO_STRING)
			Unicode::strcat(pwszText, STR(wTextA));
		if (wTextB != NO_STRING)
			Unicode::strcat(pwszText, STR(wTextB));
		UISkillDescWriteElementLength(ptUnit, pwszText, nSkill, ptSkillTxt, nLevel);
		break;
	case 12:
		if (wTextB != NO_STRING)
			Unicode::strcat(pwszText, STR(wTextB));
		UISkillDescWriteSeconds(pwszText, wTextA, nFirstCalc, FALSE);
		break;
	case 13:
		UISkillDescWriteSummonLife(pwszText, ptSkillTxt->summon, nFirstCalc, nSecondCalc);
		break;
	case 14:
		if (wTextA != NO_STRING)
			Unicode::strcat(pwszText, STR(wTextA));
		if (wTextB != NO_STRING)
			Unicode::strcat(pwszText, STR(wTextB));
		UISkillDescWritePoison(ptUnit, pwszText, nSkill, ptSkillTxt, nLevel);
		break;
	case 15:
		Unicode::strcat(pwszText, STR(wTextA));
		Unicode::strcat(pwszText, STR(3997));
		Unicode::strcat(pwszText, STR(3995));
		Unicode::strcat(pwszText, STR(wTextB));
		Unicode::strcat(pwszText, STR(3998));
		break;
	case 16:
		UISkillDescWriteSecondsRange(pwszText, 4272, nFirstCalc, nSecondCalc);
		break;
	case 17:
		if (wTextB != NO_STRING)
			Unicode::strcat(pwszText, STR(wTextB));
		UISkillDescWriteMinMaxUnit(pwszText, wTextA, 4286, nFirstCalc, nSecondCalc, FALSE);
		break;
	case 18:
	{
		Unicode wszLine[256];
		Unicode::strcpy(wszLine, STR(wTextA));
		if (nFirstCalc > 0)
			UIPrependColorCode(wszLine, nFirstCalc);
		Unicode::strcat(pwszText, wszLine);
		Unicode::strcpy(wszLine, STR(3998));
		UIPrependColorCode(wszLine, nColor);
		Unicode::strcat(pwszText, wszLine);
		break;
	}
	case 19:
		if (wTextB != NO_STRING)
			Unicode::strcat(pwszText, STR(wTextB));
		UISkillDescWriteRadiusLine(pwszText, wTextA, nFirstCalc);
		break;
	case 20:
		UISkillDescWriteLabelNumberTwoUnits(pwszText, wTextA, 4275, wTextB, nFirstCalc, TRUE);
		break;
	case 21:
		UISkillDescWriteLabelNumberTwoUnits(pwszText, wTextA, 4275, wTextB, nFirstCalc, FALSE);
		break;
	case 22:
		UISkillDescWriteMissileRate(ptUnit, pwszText, ptSkillTxt, ptDesc->descmissile[0], nLevel);
		break;
	case 23:
		ptMissile = DataTblsGetMissiles(ptDesc->descmissile[0]);
		if (ptMissile == NULL)
			return FALSE;
		UISkillDescWriteSeconds(pwszText, wTextA, ptMissile->LevRange * nLevel + ptMissile->nRange, FALSE);
		break;
	case 24:
		if (wTextB != NO_STRING)
			Unicode::strcat(pwszText, STR(wTextB));
		UISkillDescWriteElementDamage(ptUnit, pwszText, nSkill, ptSkillTxt, nLevel, wTextA);
		break;
	case 25:
	{
		Unicode wszLine[256];
		Unicode::strcpy(wszLine, STR(wTextA));
		if (wTextB != NO_STRING)
			Unicode::strcat(wszLine, STR(wTextB));
		if (nFirstCalc > 0)
			UIPrependColorCode(wszLine, nFirstCalc);
		Unicode::strcat(pwszText, wszLine);
		Unicode::strcpy(wszLine, STR(3998));
		UIPrependColorCode(wszLine, nColor);
		Unicode::strcat(pwszText, wszLine);
		break;
	}
	case 26:
		if (wTextA != NO_STRING)
			Unicode::strcat(pwszText, STR(wTextA));
		if (wTextB != NO_STRING)
			Unicode::strcat(pwszText, STR(wTextB));
		UISkillDescWriteElementRate(ptUnit, pwszText, nSkill, ptSkillTxt, nLevel);
		break;
	case 27:
		if (wTextA != NO_STRING)
			Unicode::strcat(pwszText, STR(wTextA));
		if (wTextB != NO_STRING)
			Unicode::strcat(pwszText, STR(wTextB));
		UISkillDescWriteFireRate(ptUnit, pwszText, nSkill, nLevel);
		break;
	case 28:
		ptMissile = DataTblsGetMissiles(ptDesc->descmissile[0]);
		if (ptMissile == NULL)
			return FALSE;
		UISkillDescWriteRadiusLine(pwszText, 4270, ptMissile->Param[0]);
		break;
	case 29:
		ptMissile = DataTblsGetMissiles(ptDesc->descmissile[0]);
		if (ptMissile == NULL)
			return FALSE;
		UISkillDescWriteNumberLabel(pwszText, 4278, ((nLevel - 1) * ptMissile->LevRange + ptMissile->nRange) * 2 / 3, FALSE);
		break;
	case 30:
		ptMissile = DataTblsGetMissiles(ptDesc->descmissile[0]);
		if (ptMissile == NULL)
			return FALSE;
		ptMissile = DataTblsGetMissiles(ptMissile->SubMissile[0]);
		if (ptMissile == NULL)
			return FALSE;
		UISkillDescWriteSeconds(pwszText, wTextA, ptMissile->LevRange * nLevel + ptMissile->nRange, FALSE);
		break;
	case 31:
	{
		int nDivisor;

		nDivisor = ((DIFFICULTYLEVELSTXT *)DataTblsGetDifficultyLevel(GameGetDifficulty()))->AiCurseDivisor;
		UISkillDescWriteSeconds(pwszText, wTextA, nDivisor > 0 ? nFirstCalc / nDivisor : nFirstCalc, FALSE);
		break;
	}
	case 32:
		Unicode::strcat(pwszText, STR(wTextA));
		UISkillDescWriteLabelNumberUnit(pwszText, wTextB, 4275, nFirstCalc, TRUE);
		break;
	case 33:
		if (nLevel > 1)
		{
			Unicode::strcat(pwszText, STR(wTextA));
			UISkillDescWriteString(pwszText, wTextB);
		}
		break;
	case 34:
		UISkillDescWriteSummonDamageAdded(ptUnit, pwszText, nSkill, ptSkillTxt, nLevel);
		break;
	case 35:
	{
		Unicode::strcat(pwszText, STR(wTextA));
		Unicode::strcat(pwszText, STR(3997));
		Unicode::strcat(pwszText, STR(3995));
		Unicode wszNumber[32];
		UISkillDescWriteMinMaxNumber(wszNumber, nFirstCalc, nSecondCalc, FALSE, FALSE);
		Unicode::strcat(pwszText, wszNumber);
		Unicode::strcat(pwszText, STR(3998));
		break;
	}
	case 36:
		UISkillDescWriteNumberPlural(pwszText, nFirstCalc, wTextA, wTextB, FALSE);
		break;
	case 37:
		UISkillDescWriteYardsLine(pwszText, wTextA, nFirstCalc);
		break;
	case 38:
		UISkillDescWriteMinMaxUnit(pwszText, wTextA, wTextB, nFirstCalc, nSecondCalc, FALSE);
		break;
	case 39:
		UISkillDescWriteSummonDamage(ptUnit, pwszText, nSkill, ptSkillTxt, nLevel);
		break;
	case 40:
	{
		if (wTextA == NO_STRING)
			return FALSE;
		Unicode wszLine[256];
		Unicode::sprintf(256, wszLine, STR(wTextA), STR(wTextB));
		if (nFirstCalc > 0)
			UIPrependColorCode(wszLine, nFirstCalc);
		Unicode::strcat(pwszText, wszLine);
		Unicode::strcpy(wszLine, STR(3998));
		UIPrependColorCode(wszLine, nColor);
		Unicode::strcat(pwszText, wszLine);
		break;
	}
	case 41:
		UISkillDescWriteSummonElement(pwszText, ptSkillTxt, nFirstCalc, nSecondCalc);
		break;
	case 42:
		UISkillDescWriteBonusDecimal(pwszText, wTextA, wTextB, nFirstCalc, nSecondCalc, TRUE, FALSE);
		break;
	case 43:
		UISkillDescWriteFixedRange(pwszText, wTextA, wTextB, nFirstCalc, nSecondCalc, 10);
		break;
	case 44:
		UISkillDescWriteFixedRange(pwszText, wTextA, wTextB, nFirstCalc, nSecondCalc, 100);
		break;
	case 45:
		UISkillDescWritePerSummon(pwszText, nSkill, nLevel);
		break;
	case 46:
	{
		if (nSecondCalc == 0)
			return FALSE;
		if (wTextA == NO_STRING)
			return FALSE;
		Unicode wszLine[256];
		Unicode::sprintf(256, wszLine, STR(wTextA), STR(wTextB));
		if (nFirstCalc > 0)
			UIPrependColorCode(wszLine, nFirstCalc);
		Unicode::strcat(pwszText, wszLine);
		Unicode::strcpy(wszLine, STR(3998));
		UIPrependColorCode(wszLine, nColor);
		Unicode::strcat(pwszText, wszLine);
		break;
	}
	case 47:
		UISkillDescWriteMinMax(pwszText, wTextA, nFirstCalc, nSecondCalc, FALSE, FALSE);
		break;
	case 48:
		UISkillDescWriteAllDamage(ptUnit, pwszText, nSkill, ptSkillTxt, nLevel);
		break;
	case 49:
		nMin = SkillsCalcValueA(ptUnit, nSkill, nLevel, 1) >> 8;
		nMax = SkillsCalcValueB(ptUnit, nSkill, nLevel, 1) >> 8;
		UISkillDescWriteMinMax(pwszText, wTextA, nMin, nMax, TRUE, TRUE);
		break;
	case 50:
		UISkillDescWriteMissileElement(ptUnit, pwszText, ptDesc->descmissile[0], nLevel, wTextA);
		break;
	case 51:
		UISkillDescWriteFormatOrString(pwszText, wTextA, nFirstCalc);
		break;
	case 52:
		UISkillDescWriteMinMaxUnit(pwszText, wTextA, wTextB, nFirstCalc, nSecondCalc, TRUE);
		break;
	case 53:
		UISkillDescDrawCountHint(UISpellselGetNumScrollIdentify(ptUnit, nSkill), wTextA);
		break;
	case 54:
		UISkillDescDrawCountHint(UISpellselGetNumBookIdentify(ptUnit, nSkill), wTextA);
		break;
	case 55:
		UISkillDescDrawCountHint(UISpellselGetNumScrollTownportal(ptUnit, nSkill), wTextA);
		break;
	case 56:
		UISkillDescDrawCountHint(UISpellselGetNumBookTownportal(ptUnit, nSkill), wTextA);
		break;
	case 57:
		UISkillDescWriteSeconds(pwszText, wTextA, nFirstCalc, TRUE);
		break;
	case 58:
		UISkillDescWriteLabelsMinMax(pwszText, wTextA, wTextB, nFirstCalc, nSecondCalc, TRUE);
		break;
	case 59:
		if (wTextB != NO_STRING)
			Unicode::strcat(pwszText, STR(wTextB));
		UISkillDescWriteElementRange(pwszText, nFirstCalc, nSecondCalc, ptSkillTxt->EType, wTextA);
		break;
	case 60:
		if (nSecondCalc == 0)
			nSecondCalc = 10;
		UISkillDescWriteFixed(pwszText, wTextA, wTextB, nFirstCalc, nSecondCalc, TRUE);
		break;
	case 61:
		if (nSecondCalc == 0)
			nSecondCalc = 10;
		UISkillDescWriteFixed(pwszText, wTextA, wTextB, nFirstCalc, nSecondCalc, FALSE);
		break;
	case 62:
		UISkillDescWriteLabelsMinMax(pwszText, wTextA, wTextB, nFirstCalc, nSecondCalc, FALSE);
		break;
	case 63:
		UISkillDescWriteBonus(pwszText, wTextA, wTextB, nFirstCalc, TRUE, TRUE);
		break;
	case 64:
		UISkillDescWriteBonusPair(pwszText, wTextA, wTextB, nFirstCalc, nSecondCalc, TRUE);
		break;
	case 65:
		UISkillDescWriteBonusText(pwszText, wTextA, wTextB);
		break;
	case 66:
		UISkillDescWriteFormat(pwszText, wTextA, nFirstCalc);
		break;
	case 67:
		UISkillDescWriteBonus(pwszText, wTextA, wTextB, nFirstCalc, TRUE, FALSE);
		break;
	case 68:
		UISkillDescWriteNumberTwoLabels(pwszText, wTextA, wTextB, nFirstCalc, FALSE);
		break;
	case 69:
		UISkillDescWriteBonusTextFirst(pwszText, wTextA, wTextB, nFirstCalc, FALSE, FALSE);
		break;
	case 70:
		Unicode::strcat(pwszText, STR(wTextA));
		UISkillDescWriteLabelNumber(pwszText, wTextB, nFirstCalc, TRUE);
		break;
	case 71:
	{
		if (wTextA == NO_STRING || wTextB == NO_STRING)
			return FALSE;
		Unicode wszLine[100];
		Unicode::sprintf(100, wszLine, STR(wTextB), nFirstCalc);
		Unicode::strcat(pwszText, STR(wTextA));
		Unicode::strcat(pwszText, STR(3997));
		Unicode::strcat(pwszText, STR(3995));
		Unicode::strcat(pwszText, wszLine);
		Unicode::strcat(pwszText, STR(3998));
		break;
	}
	case 72:
	{
		if (nFirstCalc == 0)
			return FALSE;
		if (nSecondCalc <= 0)
			return FALSE;
		Unicode wszNumber[32];
		UISkillDescWriteInt(wszNumber, nFirstCalc, TRUE);
		Unicode::strcat(pwszText, wszNumber);
		Unicode::strcat(pwszText, STR(4000));
		UISkillDescWriteInt(wszNumber, nSecondCalc, FALSE);
		Unicode::strcat(pwszText, wszNumber);
		Unicode::strcat(pwszText, STR(3995));
		Unicode::strcat(pwszText, STR(wTextA));
		Unicode::strcat(pwszText, STR(3998));
		break;
	}
	case 73:
	{
		if (nFirstCalc == 0)
			return FALSE;
		if (nSecondCalc <= 0)
			return FALSE;
		Unicode wszNumber[32];
		UISkillDescWriteInt(wszNumber, nFirstCalc, FALSE);
		Unicode::strcat(pwszText, wszNumber);
		Unicode::strcat(pwszText, STR(4000));
		UISkillDescWriteInt(wszNumber, nSecondCalc, FALSE);
		Unicode::strcat(pwszText, wszNumber);
		Unicode::strcat(pwszText, STR(3995));
		Unicode::strcat(pwszText, STR(wTextA));
		Unicode::strcat(pwszText, STR(3998));
		break;
	}
	case 74:
	{
		if (wTextA == NO_STRING)
			return FALSE;
		Unicode wszLine[100];
		Unicode::sprintf(100, wszLine, STR(wTextA), nFirstCalc);
		Unicode::strcat(pwszText, wszLine);
		Unicode::strcat(pwszText, STR(3998));
		break;
	}
	case 75:
	{
		if (wTextA == NO_STRING)
			return FALSE;
		Unicode wszLine[100];
		Unicode::sprintf(100, wszLine, STR(wTextA), nFirstCalc, nSecondCalc);
		Unicode::strcat(pwszText, wszLine);
		Unicode::strcat(pwszText, STR(3998));
		break;
	}
	default:
		return FALSE;
	}
	return TRUE;
}

static __inline BOOL UISkillDescHasClassSkill(UNIT *ptUnit)
{
	PTSKILLSTXT ptSkill;
	SKILL *hSkill;
	int i;

	if (sgfSkillDescHasSkill != FALSE)
		return TRUE;
	for (i = 0; i < sgptDataTables->nNumSkills; i++)
	{
		ptSkill = DataTblsGetSkills(i);
		if (ptSkill != NULL && ptSkill->charclass == (char)UnitGetClass(ptUnit))
		{
			hSkill = SkillsFindByKey(ptUnit, i, -1);
			if (hSkill != NULL && SkillsCalcNodeLevel(ptUnit, hSkill, 0) != 0)
			{
				sgfSkillDescHasSkill = TRUE;
				return TRUE;
			}
		}
	}
	return FALSE;
}

static __inline BOOL UISkillDescIsBonusOnly(UNIT *ptUnit, int nSkill)
{
	SKILL *hSkill;

	hSkill = SkillsFindByKey(ptUnit, nSkill, -1);
	if (hSkill != NULL)
	{
		if (SkillsCalcNodeLevel(ptUnit, hSkill, 1) != 0 && SkillsCalcNodeLevel(ptUnit, hSkill, 0) == 0)
			return TRUE;
		return FALSE;
	}
	return FALSE;
}

void __fastcall UISkillDescDrawCountHint(DWORD dwCount, WORD wString)
{
	Unicode wszCount[100];

	Unicode::sprintf(100, wszCount, StrGetStringByIndex(4184), dwCount);
	Unicode::strcat(wszCount, STR(3998));
	Unicode::strcat(wszCount, STR(wString));
	D2WinFontSetHoverText(wszCount, gnScreenWidth - 128, gnScreenHeight - 52, 0, 1);
}

int __fastcall UISkillDescCalcAuraRange(int nSkill, int nLevel)
{
	PTSKILLSTXT ptSkill;

	ptSkill = DataTblsGetSkills(nSkill);
	if (ptSkill == NULL)
		return 0;
	if (nLevel <= 0)
		return 0;
	return (nLevel - 1) * ptSkill->Param[1] + ptSkill->Param[0];
}

void __fastcall UISkillDescDrawTreeHint(UNIT *ptUnit, int nSkill, int nLevel, int nCharges, int nX, int nY)
{
	const SKILLSTXT *ptSkillTxt;
	char szLevel[32];
	SKILL *hSkill;
	BOOL fBonusOnly;
	BOOL fMaximum;
	BOOL fBonusLines;
	BOOL fLevelLines;
	BOOL fNextLines;
	BOOL fOtherLines;
	int nWidth, nHeight;
	int i;

	if (ptUnit == NULL)
		return;
	ptSkillTxt = DataTblsGetSkills(nSkill);
	if (ptSkillTxt == NULL)
		return;
	fBonusOnly = UISkillDescIsBonusOnly(ptUnit, nSkill);
	Unicode wszText[1024];
	Unicode wszLevel[32];
	Unicode::strcpy(wszText, STR(4252));
	hSkill = SkillsFindByKey(ptUnit, nSkill, -1);
	if (hSkill != NULL && (int)SkillsCalcNodeLevel(ptUnit, hSkill, 0) >= SkillGetMaxLevel(nSkill))
		fMaximum = TRUE;
	else
		fMaximum = FALSE;
	fBonusLines = FALSE;
	for (i = 16; i >= 10; i--)
	{
		if (UISkillDescWriteLine(ptUnit, wszText, ptSkillTxt, nSkill, nLevel + 1, nCharges, i, 0) != FALSE)
			fBonusLines = TRUE;
	}
	if (fBonusLines != FALSE)
		Unicode::strcat(wszText, STR(3998));
	if (fMaximum == FALSE)
	{
		fNextLines = FALSE;
		for (i = 0; i < 6; i++)
		{
			if (UISkillDescWriteLine(ptUnit, wszText, ptSkillTxt, nSkill, nLevel + 1, nCharges, i, 0) != FALSE)
				fNextLines = TRUE;
		}
		if (fNextLines != FALSE)
		{
			if (nLevel != 0)
				Unicode::strcat(wszText, STR(4253));
			else
				Unicode::strcat(wszText, STR(4269));
			Unicode::strcat(wszText, STR(3998));
			Unicode::strcat(wszText, STR(3998));
		}
	}
	if (nLevel > 0)
	{
		fLevelLines = FALSE;
		for (i = 0; i < 6; i++)
		{
			if (UISkillDescWriteLine(ptUnit, wszText, ptSkillTxt, nSkill, nLevel, nCharges, i, 0) != FALSE)
				fLevelLines = TRUE;
		}
		if (fLevelLines != FALSE)
		{
			wsprintfA(szLevel, "%d", nLevel);
			Unicode::toUnicode(wszLevel, szLevel, 32);
			Unicode::strcat(wszText, STR(4254));
			Unicode::strcat(wszText, wszLevel);
			if (fBonusOnly != FALSE)
				Unicode::strcat(wszText, STR(4370));
			Unicode::strcat(wszText, STR(3998));
			Unicode::strcat(wszText, STR(3998));
		}
	}
	fOtherLines = FALSE;
	for (i = 6; i < 10; i++)
	{
		if (UISkillDescWriteLine(ptUnit, wszText, ptSkillTxt, nSkill, nLevel + 1, nCharges, i, 0) != FALSE)
			fOtherLines = TRUE;
	}
	if (fOtherLines != FALSE)
		Unicode::strcat(wszText, STR(3998));
	Unicode::strcat(wszText, STR(UISkillDescGetLongString(nSkill)));
	Unicode::strcat(wszText, STR(3998));
	Unicode wszName[1024];
	Unicode::strcpy(wszName, STR(UISkillDescGetNameString(nSkill)));
	UIPrependColorCode(wszName, 2);
	Unicode::strcat(wszText, wszName);
	if (fBonusOnly != FALSE)
	{
		Unicode::strcat(wszText, STR(3998));
		Unicode::strcat(wszText, STR(3998));
		Unicode::strcat(wszText, STR(4371));
	}
	if (UISkillDescHasClassSkill(ptUnit) == FALSE)
	{
		Unicode::strcat(wszText, STR(3998));
		Unicode::strcat(wszText, STR(3998));
		Unicode::strcat(wszText, STR(4372));
	}
	D2WinFontGetTextSize(wszText, &nWidth, &nHeight);
	D2WinFontSetHoverText(wszText, nX - 24, nHeight + nY + 3, 0, 0);
}

void __fastcall UISkillDescDrawRequiredHint(UNIT *ptUnit, int nSkill, int nLevel, int nCharges, int nX, int nY)
{
	const SKILLSTXT *ptSkillTxt;
	SKILL *hSkill;
	BOOL fBonusOnly;
	BOOL fBonusLines;
	BOOL fLevelLines;
	BOOL fNextLines;
	int nWidth, nHeight;
	int i;

	if (ptUnit == NULL)
		return;
	ptSkillTxt = DataTblsGetSkills(nSkill);
	if (ptSkillTxt == NULL)
		return;
	hSkill = SkillsFindByKey(ptUnit, nSkill, -1);
	fBonusOnly = UISkillDescIsBonusOnly(ptUnit, nSkill);
	Unicode wszText[1024];
	Unicode wszLevel[32];
	Unicode::strcpy(wszText, STR(4252));
	fBonusLines = FALSE;
	for (i = 16; i >= 10; i--)
	{
		if (UISkillDescWriteLine(ptUnit, wszText, ptSkillTxt, nSkill, nLevel + 1, nCharges, i, 1) != FALSE)
			fBonusLines = TRUE;
	}
	if (fBonusLines != FALSE)
		Unicode::strcat(wszText, STR(3998));
	fNextLines = FALSE;
	for (i = 0; i < 6; i++)
	{
		if (UISkillDescWriteLine(ptUnit, wszText, ptSkillTxt, nSkill, nLevel > 0 ? nLevel : 1, nCharges, i, 1) != FALSE)
			fNextLines = TRUE;
	}
	if (fNextLines != FALSE)
	{
		if (nLevel <= 0)
			Unicode::strcat(wszText, STR(4269));
		else
		{
			UISkillDescWriteInt(wszLevel, nLevel, FALSE);
			Unicode::strcat(wszText, STR(4254));
			Unicode::strcat(wszText, wszLevel);
		}
		if (fBonusOnly != FALSE)
			Unicode::strcat(wszText, STR(4370));
		Unicode::strcat(wszText, STR(3998));
		Unicode::strcat(wszText, STR(3998));
	}
	fLevelLines = FALSE;
	for (i = 6; i < 10; i++)
	{
		if (UISkillDescWriteLine(ptUnit, wszText, ptSkillTxt, nSkill, nLevel > 0 ? nLevel : 1, nCharges, i, 1) != FALSE)
			fLevelLines = TRUE;
	}
	if (fLevelLines != FALSE)
		Unicode::strcat(wszText, STR(3998));
	if (hSkill != NULL && (int)SkillsCalcNodeLevel(ptUnit, hSkill, 0) >= SkillGetMaxLevel(nSkill))
	{
		Unicode::strcat(wszText, STR(4369));
		Unicode::strcat(wszText, STR(3998));
	}
	else
	{
		UISkillDescWriteLabelNumber(wszText, 4187, ptSkillTxt->reqlevel + nLevel, FALSE);
	}
	Unicode::strcat(wszText, STR(UISkillDescGetLongString(nSkill)));
	Unicode::strcat(wszText, STR(3998));
	Unicode wszName[256];
	Unicode::strcpy(wszName, STR(UISkillDescGetNameString(nSkill)));
	UIPrependColorCode(wszName, 2);
	Unicode::strcat(wszText, wszName);
	if (fBonusOnly != FALSE)
	{
		Unicode::strcat(wszText, STR(3998));
		Unicode::strcat(wszText, STR(3998));
		Unicode::strcat(wszText, STR(4371));
	}
	if (UISkillDescHasClassSkill(ptUnit) == FALSE)
	{
		Unicode::strcat(wszText, STR(3998));
		Unicode::strcat(wszText, STR(3998));
		Unicode::strcat(wszText, STR(4372));
	}
	D2WinFontGetTextSize(wszText, &nWidth, &nHeight);
	D2WinFontSetHoverText(wszText, nX, nHeight + nY + 3, 1, 0);
}

void __fastcall UISkillDescDrawButtonHint(UNIT *ptUnit, int nSkill, int nLevel, int nCharges, DWORD dwColor, int nX, int nY)
{
	const SKILLSTXT *ptSkillTxt;
	char szLevel[32];
	BOOL fWritten;
	int nWidth, nHeight;
	int i;

	if (ptUnit == NULL)
		return;
	ptSkillTxt = DataTblsGetSkills(nSkill);
	if (ptSkillTxt == NULL)
		return;
	Unicode wszText[1024];
	Unicode wszLevel[32];
	Unicode::strcpy(wszText, STR(4252));
	fWritten = FALSE;
	for (i = 0; i < 10; i++)
	{
		if (UISkillDescWriteLine(ptUnit, wszText, ptSkillTxt, nSkill, nLevel, nCharges, i, dwColor) != FALSE)
			fWritten = TRUE;
	}
	if (fWritten != FALSE)
	{
		wsprintfA(szLevel, "%d", nLevel);
		Unicode::toUnicode(wszLevel, szLevel, 32);
		Unicode::strcat(wszText, STR(4254));
		Unicode::strcat(wszText, wszLevel);
		Unicode::strcat(wszText, STR(3998));
		Unicode::strcat(wszText, STR(3998));
	}
	if (nSkill == 0 && ptUnit->eType == UNIT_PLAYER && ptUnit->dwClassId == 6)
		Unicode::strcat(wszText, STR(22306));
	Unicode::strcat(wszText, STR(UISkillDescGetShortString(nSkill)));
	Unicode::strcat(wszText, STR(3998));
	Unicode::strcat(wszText, STR(UISkillDescGetNameString(nSkill)));
	D2WinFontGetTextSize(wszText, &nWidth, &nHeight);
	D2WinFontSetHoverText(wszText, nX, nHeight + nY + 3, dwColor, 0);
}

#define UISkillDescDrawPanelText(nLeft, nY, nRight, pwszText, dwColor)	UICharDrawTextCentered(UIPANELX(nLeft), UIPANELY(nY), UIPANELX(nRight), pwszText, dwColor)

static __inline void UISkillDescDrawSheetNumber(int nValue, DWORD dwColor, int nLeft, int nY, int nRight)
{
	char szNumber[32];

	Unicode wszNumber[32];
	wsprintfA(szNumber, "%d", nValue);
	Unicode::toUnicode(wszNumber, szNumber, 32);
	if (nValue < 1000)
		D2WinFontSet(1);
	else
		D2WinFontSet(0);
	UISkillDescDrawPanelText(nLeft, nY, nRight, wszNumber, dwColor);
}

void __fastcall UISkillDescDrawSheetSkill(UNIT *ptUnit, SKILL *hSkill, int nPlace)
{
	const SKILLSTXT *ptSkillTxt;
	const SKILLDESCTXT *ptDesc;
	int nLevel;
	int nSkill;
	int nIndex;
	BOOL fDraw, fNumbers;

	ptSkillTxt = (const SKILLSTXT *)SkillsGetNodeTypeRecord(hSkill);
	if (ptSkillTxt == NULL)
		return;
	nLevel = SkillsCalcNodeLevel(ptUnit, hSkill, 1);
#line 5512
	nSkill = SkillsGetNodeType(hSkill, D2_THIS_FILE, __LINE__);
	ptDesc = SkillGetDescRow(nSkill);
	if (ptDesc == NULL)
		return;
	D2WinFontSet(6);
	Unicode wszName[32];
	Unicode::strcpy(wszName, STR(UISkillDescGetAltString(nSkill)));
	UIUpperCaseText(wszName);
	nIndex = nPlace;
	UISkillDescDrawPanelText(sgatSkillDescSheet[nIndex].nLeft, sgatSkillDescSheet[nIndex].nY, sgatSkillDescSheet[nIndex].nRight, wszName, 0);
	fDraw = FALSE;
	fNumbers = FALSE;
	switch (PlrSkillsTestUsable(ptUnit, hSkill))
	{
	case 0:
	case 1:
	case 6:
	case 8:
		fDraw = TRUE;
		fNumbers = TRUE;
		break;
	}
	if (ptDesc->descdam >= sizeof(sgapfnSkillDescDraw) || sgapfnSkillDescDraw[ptDesc->descdam] == 0)
		fDraw = FALSE;
	if (ptDesc->descatt >= sizeof(sgapfnSkillDescRating) || sgapfnSkillDescRating[ptDesc->descatt] == 0)
		fNumbers = FALSE;
	nIndex++;
	if (fDraw != FALSE)
		UISkillDescDrawPanelText(sgatSkillDescSheet[nIndex].nLeft, sgatSkillDescSheet[nIndex].nY, sgatSkillDescSheet[nIndex].nRight, STR(4061), 0);
	nIndex++;
	if (fDraw != FALSE)
		sgapfnSkillDescDraw[ptDesc->descdam](ptUnit, hSkill, ptSkillTxt, nLevel, sgatSkillDescSheet[nIndex].nLeft, sgatSkillDescSheet[nIndex].nY, sgatSkillDescSheet[nIndex].nRight);
	if (fNumbers == FALSE)
		return;
	Unicode wszText[200];
	int nFirst = 0;
	int nSecond = 0;
	DWORD dwFirstColor = 0;
	DWORD dwSecondColor = 0;
	sgapfnSkillDescRating[ptDesc->descatt](ptUnit, hSkill, ptSkillTxt, nLevel, &nFirst, &dwFirstColor, &nSecond, &dwSecondColor);
	nIndex++;
	if (nFirst != 0 || nSecond != 0)
	{
		D2WinFontSet(6);
		if (nSkill != 0)
			Unicode::sprintf(200, wszText, StrGetStringByIndex(4063), wszName);
		else
			Unicode::sprintf(200, wszText, StrGetStringByIndex(4065), wszName);
		wszText[199].wUnit = 0;
		Unicode *pwszSecond;
		if (UICharSplitText(wszText, &pwszSecond) != FALSE)
		{
			UISkillDescDrawPanelText(sgatSkillDescSheet[nIndex].nLeft, sgatSkillDescSheet[nIndex].nY - 4, sgatSkillDescSheet[nIndex].nRight, wszText, 0);
			UISkillDescDrawPanelText(sgatSkillDescSheet[nIndex].nLeft, sgatSkillDescSheet[nIndex].nY + 4, sgatSkillDescSheet[nIndex].nRight, pwszSecond, 0);
		}
		else
			UISkillDescDrawPanelText(sgatSkillDescSheet[nIndex].nLeft, sgatSkillDescSheet[nIndex].nY, sgatSkillDescSheet[nIndex].nRight, wszName, 0);
	}
	nIndex += 2;
	if (nSecond != 0)
	{
		char szNumber[32];

		Unicode wszFirst[32];
		Unicode wszSecond[32];
		wsprintfA(szNumber, "%d", nFirst);
		Unicode::toUnicode(wszFirst, szNumber, 32);
		wsprintfA(szNumber, "%d", nSecond);
		Unicode::toUnicode(wszSecond, szNumber, 32);
		UISkillDescDrawTwoTexts(wszFirst, wszSecond, sgatSkillDescSheet[nIndex].nLeft, sgatSkillDescSheet[nIndex].nY, sgatSkillDescSheet[nIndex].nRight, dwFirstColor, dwSecondColor);
	}
	else if (nFirst != 0)
		UISkillDescDrawSheetNumber(nFirst, dwFirstColor, sgatSkillDescSheet[nIndex].nLeft, sgatSkillDescSheet[nIndex].nY, sgatSkillDescSheet[nIndex].nRight);
}

void __fastcall UISkillDescDrawSheetSkills(UNIT *ptUnit)
{
	SKILL *hSkill;

	if (sgbSkillDescSheetSet == 0)
	{
		if (StrGetUseLanguage() >= 6 && StrGetUseLanguage() <= 9)
		{
			sgatSkillDescSheet[0].nY--;
			sgatSkillDescSheet[6].nY--;
		}
		sgbSkillDescSheetSet = 1;
	}
	if (ptUnit == NULL)
		return;
	hSkill = UnitGetLeftSkill(ptUnit);
	UISkillDescDrawSheetSkill(ptUnit, hSkill, 0);
	hSkill = UnitGetRightSkill(ptUnit);
	UISkillDescDrawSheetSkill(ptUnit, hSkill, 6);
}

int __fastcall UISkillDescCalcSheetRating(UNIT *ptUnit, BOOL fLeft)
{
	const SKILLSTXT *ptSkillTxt;
	const SKILLDESCTXT *ptDesc;
	SKILL *hSkill;
	int nFirst;
	int nSecond;
	DWORD dwFirstColor;
	DWORD dwSecondColor;

	if (ptUnit == NULL)
		return 0;
	if (fLeft != FALSE)
		hSkill = UnitGetLeftSkill(ptUnit);
	else
		hSkill = UnitGetRightSkill(ptUnit);
	ptSkillTxt = (const SKILLSTXT *)SkillsGetNodeTypeRecord(hSkill);
	if (ptSkillTxt == NULL)
		return 0;
	ptDesc = SkillGetDescRow(ptSkillTxt->skill);
	if (ptDesc == NULL)
		return 0;
	nFirst = 0;
	nSecond = 0;
	if (ptDesc->descatt < sizeof(sgapfnSkillDescRating) && sgapfnSkillDescRating[ptDesc->descatt] != 0)
	{
		int nLevel;

		nLevel = SkillsCalcNodeLevel(ptUnit, hSkill, 1);
		sgapfnSkillDescRating[ptDesc->descatt](ptUnit, hSkill, ptSkillTxt, nLevel, &nFirst, &dwFirstColor, &nSecond, &dwSecondColor);
	}
	return nFirst;
}
