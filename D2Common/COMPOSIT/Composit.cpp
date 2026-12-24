/* The statement logic of COMPOSITGetCofName, COMPOSITGetWeaponClass, COMPOSITGetUnitWeaponClass and COMPOSITIsRangedAttack follows redivivus (https://github.com/jaenster/redivivus), MIT License, Copyright (c) 2026 the Redivivus contributors; licence text: LICENSE-redivivus. */
#define D2_THIS_FILE "C:\\projects\\D2\\head\\Diablo2\\Source\\D2Common\\COMPOSIT\\Composit.cpp"
#include "../D2Common.h"
#include "../GameNumbers.h"
#include "Macros.h"
#include "../DATATBLS/DataTbls.h"
#include "../UNITS/UnitsLocal.h"

#define NUM_COMPONENTS	16

struct COMPOSITMODETOKEN
{
	DWORD	dwToken;
	DWORD	nMode;
};
typedef struct COMPOSITMODETOKEN COMPOSITMODETOKEN;

static COMPOSITMODETOKEN sgtPlayerModeTokens[] =
{
	{ 538994791, 18 },
	{ 538994791, 19 },
};
static DWORD sgnPlayerModeTokens = arrsize(sgtPlayerModeTokens);

static COMPOSITMODETOKEN sgtMonsterModeTokens[] =
{
	{ 538994791, 13 },
};
static DWORD sgnMonsterModeTokens = arrsize(sgtMonsterModeTokens);

struct COMPOSITWEAPONCLASS
{
	DWORD	dwCode;
	DWORD	dwIndex;
};
typedef struct COMPOSITWEAPONCLASS COMPOSITWEAPONCLASS;

static const COMPOSITWEAPONCLASS sgtWeaponClasses[] =
{
	{ 544434225, 2 },
	{ 544499761, 3 },
	{ 544698210, 1 },
	{ 544434226, 5 },
	{ 544499762, 6 },
	{ 544434737, 8 },
	{ 544500273, 9 },
	{ 544437041, 10 },
	{ 544502577, 11 },
	{ 543585395, 4 },
	{ 544694904, 7 },
	{ 540111976, 12 },
	{ 540177512, 13 },
};
extern const int scnWeaponClasses = arrsize(sgtWeaponClasses);

#define COMPOSIT_HTH	543716456

static __inline void COMPOSITFormatCofName(char *pszOut, DWORD dwClassToken, DWORD dwModeToken, DWORD *pdwWeaponClass, const char *pszDir, BOOL fPath, char *szWeapon, char *szClass, char *szMode)
{
	BYTE *pb;

	pb = (BYTE *)pdwWeaponClass;
	szWeapon[0] = pb[0] == ' ' ? 0 : pb[0];
	szWeapon[1] = pb[1] == ' ' ? 0 : pb[1];
	szWeapon[2] = pb[2] == ' ' ? 0 : pb[2];
	szWeapon[3] = 0;
	pb = (BYTE *)&dwClassToken;
	szClass[0] = pb[0] == ' ' ? 0 : pb[0];
	szClass[1] = pb[1] == ' ' ? 0 : pb[1];
	szClass[2] = pb[2] == ' ' ? 0 : pb[2];
	szClass[3] = 0;
	pb = (BYTE *)&dwModeToken;
	szMode[0] = pb[0] == ' ' ? 0 : pb[0];
	szMode[1] = pb[1] == ' ' ? 0 : pb[1];
	szMode[2] = pb[2] == ' ' ? 0 : pb[2];
	szMode[3] = 0;
	if (fPath)
		wsprintfA(pszOut, "%s\\%s\\COF\\%s%s%s.COF", pszDir, szClass, szClass, szMode, szWeapon);
	else
		wsprintfA(pszOut, "%s%s%s", szClass, szMode, szWeapon);
}

void __stdcall COMPOSITGetCofName(HUNIT hUnit, DWORD nClass, DWORD nMode, DWORD eTOU, PTINVENTORY ptInventory, char *pszOut, DWORD *pdwWeaponClass, BOOL fPath, BOOL fResolve)
{
	DWORD dwClassToken;
	DWORD dwModeToken;
	PTTOKENTXT ptToken;
	char szWeapon[4];
	char szClass[4];
	char szMode[4];
	DWORD dwObjectIndex;
	DWORD i;

	switch (eTOU)
	{
	case UNIT_PLAYER:
	{
		char szPlrWeapon[4];
		char szPlrClass[4];
		char szPlrMode[4];

		ptToken = TokTblsGetPlayerToken(nClass, 0);
		dwClassToken = ptToken->token;
		ptToken = TokTblsGetPlayerToken(nMode, 1);
		dwModeToken = ptToken->token;
		if (fResolve)
		{
			if (nMode == PLRMODE_DEATH || nMode == PLRMODE_DEAD)
				*pdwWeaponClass = COMPOSIT_HTH;
			else
			{
				DWORD dwIndex;

				*pdwWeaponClass = COMPOSITGetWeaponClass(hUnit, UNIT_PLAYER, nClass, nMode, ptInventory, &dwIndex);
			}
		}
		for (i = 0; i < sgnPlayerModeTokens; i++)
		{
			if (nMode == sgtPlayerModeTokens[i].nMode)
				dwModeToken = sgtPlayerModeTokens[i].dwToken;
		}
		if (nMode == PLRMODE_THROW && *pdwWeaponClass != 544434225 && *pdwWeaponClass != 544499761 && *pdwWeaponClass != 544434737 && *pdwWeaponClass != 544500273 && *pdwWeaponClass != 544437041 && *pdwWeaponClass != 544502577)
			*pdwWeaponClass = COMPOSIT_HTH;
		COMPOSITFormatCofName(pszOut, dwClassToken, dwModeToken, pdwWeaponClass, "DATA\\GLOBAL\\CHARS", fPath, szPlrWeapon, szPlrClass, szPlrMode);
		return;
	}

	case UNIT_MONSTER:
	{
		char szMonWeapon[4];
		char szMonClass[4];
		char szMonMode[4];
		PTMONSTATS ptMonStats;

		ptMonStats = MonStatsGetRec(nClass);
		if (ptMonStats == NULL)
			return;
		dwClassToken = ptMonStats->Code;
		ptToken = TokTblsGetMonsterToken(nMode, 1);
		dwModeToken = ptToken->token;
		if (nMode != MONMODE_DEATH && nMode != MONMODE_DEAD)
		{
			DWORD dwIndex;

			*pdwWeaponClass = COMPOSITGetWeaponClass(hUnit, UNIT_MONSTER, nClass, nMode, ptInventory, &dwIndex);
		}
		else if (MonStats2TestFlag(MonStats2GetRec(nClass), MONSTATS2TXT_FLAG_compositeDeath))
		{
			DWORD dwIndex;

			*pdwWeaponClass = COMPOSITGetWeaponClass(hUnit, UNIT_MONSTER, nClass, nMode, ptInventory, &dwIndex);
		}
		else
			*pdwWeaponClass = COMPOSIT_HTH;
		for (i = 0; i < sgnMonsterModeTokens; i++)
		{
			if (nMode == sgtMonsterModeTokens[i].nMode)
				dwModeToken = sgtMonsterModeTokens[i].dwToken;
		}
		COMPOSITFormatCofName(pszOut, dwClassToken, dwModeToken, pdwWeaponClass, "DATA\\GLOBAL\\MONSTERS", fPath, szMonWeapon, szMonClass, szMonMode);
		return;
	}

	default:
		return;

	case UNIT_OBJECT:
		ptToken = TokTblsGetObjectToken(nClass, 0);
		dwClassToken = ptToken->token;
		ptToken = TokTblsGetObjectToken(nMode, 1);
		dwModeToken = ptToken->token;
		*pdwWeaponClass = COMPOSITGetWeaponClass(hUnit, UNIT_OBJECT, nClass, nMode, ptInventory, &dwObjectIndex);
		break;
	}
	COMPOSITFormatCofName(pszOut, dwClassToken, dwModeToken, pdwWeaponClass, "DATA\\GLOBAL\\OBJECTS", fPath, szWeapon, szClass, szMode);
}

void __stdcall COMPOSITGetCofNameForUnit(PTUNIT hUnit, char *pszOut, DWORD *pdwWeaponClass, DWORD dwFullPath, DWORD dwResolve, PTINVENTORY ptInventory, DWORD dwMode)
{
	DWORD dwFlag, dwParam3;
	int nMode;
	int nClass;
#line 262
	D2ASSERT(hUnit);
	dwFlag = UnitGetType(hUnit);
	nClass = UnitGetClass(hUnit);
	nMode = UnitGetAnimMode(hUnit);
#line 268
	SkillsClearFlagIfMatched(hUnit, &dwFlag, &nClass, &nMode, D2_THIS_FILE, __LINE__);
	dwParam3 = (dwMode != -1) ? dwMode : nMode;
	COMPOSITGetCofName(hUnit, nClass, dwParam3, dwFlag, ptInventory, pszOut, pdwWeaponClass, dwFullPath, dwResolve);
}

DWORD __stdcall COMPOSITGetWeaponClassIndex(DWORD dwCode)
{
	int i;

	for (i = 0; i < (int)arrsize(sgtWeaponClasses); i++)
	{
		if (sgtWeaponClasses[i].dwCode == dwCode)
			return sgtWeaponClasses[i].dwIndex;
	}
	return 0;
}

DWORD __stdcall COMPOSITGetWeaponClassCode(DWORD dwIndex) /* FIT: uncalled, linked out; chosen for the fold order, no witness in 1.10; text and name ours */
{
	int i;

	for (i = 0; i < (int)arrsize(sgtWeaponClasses); i++)
	{
		if (sgtWeaponClasses[i].dwIndex == dwIndex)
			return sgtWeaponClasses[i].dwCode;
	}
	return COMPOSIT_HTH;
}

DWORD __stdcall COMPOSITGetWeaponClass(HUNIT hUnit, DWORD eTOU, DWORD nClass, DWORD nMode, PTINVENTORY ptInventory, DWORD *pdwIndex)
{
	BYTE bComponent;

	bComponent = 0;
	switch (eTOU)
	{
	case UNIT_OBJECT:
		*pdwIndex = COMPOSITGetWeaponClassIndex(COMPOSIT_HTH);
		return COMPOSIT_HTH;

	case UNIT_PLAYER:
	{
		HUNIT hWeapon;
		HUNIT hRight;
		HUNIT hLeft;
		HUNIT hPrimary;
		PTCHARSTATSTXT ptCharStats;
		DWORD dwPrimary;
		DWORD dwOther;
		DWORD dwCode;

		hWeapon = NULL;
		if (ptInventory != NULL)
		{
			hWeapon = INVENTORYGetLocSlot(ptInventory, 4);
			if (hWeapon != NULL && ITEMSTestEffectsActive(hWeapon))
			{
				if (hWeapon->eType != UNIT_ITEM)
					return 0;
				bComponent = ITEMSGetTypeComponent(hWeapon);
				if (bComponent == 5 || bComponent == 6)
					goto found;
			}
			hWeapon = INVENTORYGetLocSlot(ptInventory, 5);
			if (hWeapon != NULL)
			{
				if (!ITEMSTestEffectsActive(hWeapon))
					hWeapon = NULL;
				else
					bComponent = ITEMSGetTypeComponent(hWeapon);
			}
		}
	found:
		ptCharStats = CharStatsGetRec(nClass);
		if (nMode != PLRMODE_DEATH && nMode != PLRMODE_DEAD)
		{
			if (hWeapon != NULL)
			{
				if (bComponent != 5 && bComponent != 6)
				{
					*pdwIndex = COMPOSITGetWeaponClassIndex(ptCharStats->basewclass);
					return ptCharStats->basewclass;
				}
				hRight = INVENTORYGetLocSlot(ptInventory, 4);
				if (!ITEMSTestEffectsActive(hRight))
					hRight = NULL;
				hLeft = INVENTORYGetLocSlot(ptInventory, 5);
				if (!ITEMSTestEffectsActive(hLeft))
					hLeft = NULL;
				if (nClass == 4 && ITEMSIsA(hRight, ITEMTYPE_WEAPON) && ITEMSIsA(hLeft, ITEMTYPE_WEAPON))
				{
					hPrimary = INVENTORYFindEquippedMatch(ptInventory);
					if (hPrimary == NULL)
					{
						INVENTORYOfferAddDelta(ptInventory, hRight);
						hPrimary = hRight;
					}
					dwPrimary = ITEMSGetWClassIndex(hPrimary);
					if (hRight == hPrimary)
						dwOther = ITEMSGetWClassIndex(hLeft);
					else
						dwOther = ITEMSGetWClassIndex(hRight);
					if (dwPrimary == 2)
					{
						if (dwOther == 2)
						{
							*pdwIndex = COMPOSITGetWeaponClassIndex(544437041);
							return 544437041;
						}
						if (dwOther == 3)
						{
							*pdwIndex = COMPOSITGetWeaponClassIndex(544434737);
							return 544434737;
						}
					}
					else if (dwPrimary == 3)
					{
						if (dwOther == 3)
						{
							*pdwIndex = COMPOSITGetWeaponClassIndex(544500273);
							return 544500273;
						}
						if (dwOther == 2)
						{
							*pdwIndex = COMPOSITGetWeaponClassIndex(544502577);
							return 544502577;
						}
					}
					*pdwIndex = COMPOSITGetWeaponClassIndex(544437041);
					return 544437041;
				}
				if (nClass == 6 && ITEMSIsA(hRight, ITEMTYPE_WEAPON) && ITEMSIsA(hLeft, ITEMTYPE_WEAPON))
				{
					*pdwIndex = COMPOSITGetWeaponClassIndex(540177512);
					return 540177512;
				}
				if (INVENTORYTestCanEquipSlot(hUnit, ptInventory) == 2)
					dwCode = ITEMSGetTypeTwoHandedWClass(hWeapon);
				else
					dwCode = ITEMSGetTypeWClass(hWeapon);
				*pdwIndex = COMPOSITGetWeaponClassIndex(dwCode);
				return dwCode;
			}
			*pdwIndex = COMPOSITGetWeaponClassIndex(ptCharStats->basewclass);
			return ptCharStats->basewclass;
		}
		*pdwIndex = COMPOSITGetWeaponClassIndex(ptCharStats->basewclass);
		return ptCharStats->basewclass;
	}

	case UNIT_MONSTER:
	{
		PTMONSTATS2TXT ptMonStats2;

		ptMonStats2 = MonStats2GetRec(nClass);
		if (ptMonStats2 == NULL)
		{
			*pdwIndex = COMPOSITGetWeaponClassIndex(COMPOSIT_HTH);
			return COMPOSIT_HTH;
		}
		if ((nMode == MONMODE_DEATH || nMode == MONMODE_DEAD) && !(ptMonStats2->abFlags[MONSTATS2TXT_FLAG_compositeDeath >> 3] & (BYTE)gdwBitMasks[MONSTATS2TXT_FLAG_compositeDeath & 7]))
		{
			*pdwIndex = COMPOSITGetWeaponClassIndex(COMPOSIT_HTH);
			return COMPOSIT_HTH;
		}
		*pdwIndex = COMPOSITGetWeaponClassIndex(ptMonStats2->BaseW);
		return ptMonStats2->BaseW;
	}

	default:
		*pdwIndex = 0;
		return 0;
	}
}

static __inline BOOL COMPOSITTestTransformed(PTUNIT hUnit)
{
	if (hUnit == NULL)
		return 0;
	return hUnit->dwFlags >> 3 & 1;
}

DWORD __stdcall COMPOSITGetUnitWeaponClass(PTUNIT hUnit, PTINVENTORY ptInventory, DWORD *pdwIndexOut, int nMode, DWORD dwTranslateMode)
{
	DWORD dwFlag;
	int nModeOrig;
	int nClass;

	if (hUnit == NULL)
		return COMPOSIT_HTH;
	dwFlag = UnitGetType(hUnit);
	nClass = UnitGetClass(hUnit);
	if (nMode == -1)
		nMode = UnitGetAnimMode(hUnit);
	if (COMPOSITTestTransformed(hUnit))
	{
		nModeOrig = nMode;
#line 566
		SkillsClearFlagIfMatched(hUnit, &dwFlag, &nClass, &nMode, D2_THIS_FILE, __LINE__);
		if (dwTranslateMode == 0)
			nMode = nModeOrig;
	}
	return COMPOSITGetWeaponClass(hUnit, dwFlag, nClass, nMode, ptInventory, pdwIndexOut);
}

BOOL __stdcall COMPOSITTestSlotMember(int nSlot)
{
	if (nSlot == 1 || nSlot == 2 || nSlot == 3 || nSlot == 4 || nSlot == 8 || nSlot == 9)
		return TRUE;
	return FALSE;
}

BOOL __stdcall COMPOSITIsRangedAttack(PTUNIT hUnit)
{
	DWORD dwFlag, dwCategory;
	int nMode;
	int nClass;
	PTINVENTORY ptInventory;

	dwCategory = 0;
	nMode = -1;
	ptInventory = hUnit->ptInventory;
	dwFlag = UnitGetType(hUnit);
	nClass = UnitGetClass(hUnit);
	nMode = UnitGetAnimMode(hUnit);
	if (COMPOSITTestTransformed(hUnit))
#line 566
		SkillsClearFlagIfMatched(hUnit, &dwFlag, &nClass, &nMode, D2_THIS_FILE, __LINE__);
	COMPOSITGetWeaponClass(hUnit, dwFlag, nClass, nMode, ptInventory, &dwCategory);
	return dwCategory == 1 || dwCategory == 7;
}

DWORD __stdcall COMPOSITGetComponentByte(int eComponent, BYTE *pbRecord)
{
#line 613
	D2ASSERT(eComponent < NUM_COMPONENTS);
	switch (eComponent)
	{
	case 1:
		return pbRecord[2];
	case 2:
		return pbRecord[3];
	case 3:
		return pbRecord[0];
	case 4:
		return pbRecord[1];
	case 8:
		return pbRecord[4];
	case 9:
		return pbRecord[5];
	}
#line 628
	D2FATAL(NULL);
}
