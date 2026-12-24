/* The statement logic of the formula callbacks, the range check, the free function and the velocity getter and MissileTblsCheckRange follows redivivus (https://github.com/jaenster/redivivus), MIT License, Copyright (c) 2026 the Redivivus contributors; licence text: LICENSE-redivivus. */
#define D2_THIS_FILE "C:\\projects\\D2\\head\\Diablo2\\Source\\D2Common\\DATATBLS\\MissileTbls.cpp"
#include "../D2Common.h"
#include "Macros.h"
#include "../MinMax.h"
#include "Storm.h"
#include "DataTbls.h"
#include "NameToCode.h"
#include <stddef.h>

#define FORMULA_CODE_STEP 0x400
#define FORMULA_FUNCTION_SKILL 3
#define FORMULA_FUNCTION_MISS 4
#define MAX_COLLIDE_TYPE 8

int __fastcall MissileTblsFindFormulaFunction(const char *pszName)
{
	if (SStrCmpI(pszName, "min", 32) == 0)
		return 0;
	if (SStrCmpI(pszName, "max", 32) == 0)
		return 1;
	if (SStrCmpI(pszName, "rand", 32) == 0)
		return 2;
	if (SStrCmpI(pszName, "skill", 32) == 0)
		return FORMULA_FUNCTION_SKILL;
	return SStrCmpI(pszName, "miss", 32) == 0 ? FORMULA_FUNCTION_MISS : -1;
}

int __fastcall MissileTblsFindFormulaName(const char *pszName, int *pbConst, int nLastOp, int nLastFunction)
{
	DWORD dwCode;
	int nRow;

	if (nLastOp == 1)
	{
		if (nLastFunction == FORMULA_FUNCTION_SKILL)
		{
			if (sgtDataTables.ptSkillNamesIndex)
			{
				nRow = ExcelIndexGetIndexFromStr(sgtDataTables.ptSkillNamesIndex, pszName, 0);
				if (nRow >= 0)
				{
					*pbConst = TRUE;
					return nRow;
				}
				DataTblsNameToCode(pszName, &dwCode);
				nRow = ExcelIndexGetIndexFromCode(sgtDataTables.ptSkillCalcIndex, dwCode, 1);
				*pbConst = FALSE;
				return nRow;
			}
		}
		else if (nLastFunction == FORMULA_FUNCTION_MISS)
		{
			if (sgtDataTables.ptMissilesIndex)
			{
				nRow = ExcelIndexGetIndexFromStr(sgtDataTables.ptMissilesIndex, pszName, 0);
				if (nRow >= 0)
				{
					*pbConst = TRUE;
					return nRow;
				}
			}
			DataTblsNameToCode(pszName, &dwCode);
			nRow = ExcelIndexGetIndexFromCode(sgtDataTables.ptMissCalcIndex, dwCode, 1);
			*pbConst = FALSE;
			return nRow;
		}
	}
	DataTblsNameToCode(pszName, &dwCode);
	nRow = ExcelIndexGetIndexFromCode(sgtDataTables.ptMissCalcIndex, dwCode, 1);
	*pbConst = FALSE;
	return nRow;
}

void __fastcall MissileTblsCompileMissCode(char *pszText, void *pRecord, int nOffset, int nLength, int nRow, int nColumn)
{
	BYTE abCode[FORMULA_CODE_STEP];
	int nCodeSize;

	if (pRecord)
	{
		if (pszText == NULL)
		{
			*(int *)((BYTE *)pRecord + nOffset) = -1;
			return;
		}
		nCodeSize = FogFormulaCompile(pszText, abCode, sizeof(abCode), MissileTblsFindFormulaFunction, NULL, MissileTblsFindFormulaName);
		if (nCodeSize <= 0)
		{
			*(int *)((BYTE *)pRecord + nOffset) = -1;
			return;
		}
		*(int *)((BYTE *)pRecord + nOffset) = DataTblsAppendFormulaCode(&sgtDataTables.tMissilesCode.pbCode, &sgtDataTables.tMissilesCode.nUsed, &sgtDataTables.tMissilesCode.nSize, abCode, nCodeSize);
	}
}

static __inline PTMISSILESTXT MissileTblsGetRow(int nRow)
{
	return nRow >= 0 && nRow < sgptDataTables->nNumMissiles ? &sgptDataTables->ptMissilesTxt[nRow] : NULL;
}

static __inline void MissileTblsCheckRange(int nKind, int nMin, int nMax, int nOffset, EXCELFIELD *ptDesc, int nRow)
{
	PTMISSILESTXT ptMissile;
	EXCELFIELD *ptFields;
	int nValue;
	int i;
	EXCELFIELD *ptField;
	const char *pszField;

	ptMissile = MissileTblsGetRow(nRow);
	nValue = 0;
	switch (nKind)
	{
	case 0:
		nValue = *((char *)ptMissile + nOffset);
		break;
	case 1:
		nValue = *((BYTE *)ptMissile + nOffset);
		break;
	case 2:
		nValue = *(short *)((BYTE *)ptMissile + nOffset);
		break;
	case 3:
		nValue = *(WORD *)((BYTE *)ptMissile + nOffset);
		break;
	case 4:
		nValue = *(int *)((BYTE *)ptMissile + nOffset);
		break;
	}
	if (nValue < nMin || nValue > nMax)
	{
		ptFields = ptDesc;
		for (i = 0; ptFields[i].nType != EXCEL_TYPE_END; i++)
		{
			if (ptFields[i].nOffset == nOffset)
				break;
		}
		pszField = "???";
		ptField = &ptDesc[i];
		if (ptField->nType != EXCEL_TYPE_END)
			pszField = ptField->pszName;
		ErrorManagerLog("Range error in entry %d in table '%s' field '%s'.  Value must be between %d and %d.", nRow, "missiles", pszField, nMin, nMax);
		nValue = D2CommonMin(D2CommonMax(nValue, nMin), nMax);
		switch (nKind)
		{
		case 0:
		case 1:
			*((BYTE *)ptMissile + nOffset) = nValue;
			break;
		case 2:
		case 3:
			*(WORD *)((BYTE *)ptMissile + nOffset) = nValue;
			break;
		case 4:
			*(int *)((BYTE *)ptMissile + nOffset) = nValue;
			break;
		}
	}
}

void __fastcall MissileTblsLoad(HD2ARCHIVE hArchive)
{
	EXCELFIELD tDesc[] =
	{
		{ "Missile", EXCEL_TYPE_ADDNAMEWORD, 0, offsetof(MISSILESTXT, Missile), &sgtDataTables.ptMissilesIndex },
		{ "LastCollide", EXCEL_TYPE_BIT, 0, offsetof(MISSILESTXT, abFlags), NULL },
		{ "Explosion", EXCEL_TYPE_BIT, 1, offsetof(MISSILESTXT, abFlags), NULL },
		{ "Pierce", EXCEL_TYPE_BIT, 2, offsetof(MISSILESTXT, abFlags), NULL },
		{ "CanSlow", EXCEL_TYPE_BIT, 3, offsetof(MISSILESTXT, abFlags), NULL },
		{ "CanDestroy", EXCEL_TYPE_BIT, 4, offsetof(MISSILESTXT, abFlags), NULL },
		{ "NoMultiShot", EXCEL_TYPE_BIT, 12, offsetof(MISSILESTXT, abFlags), NULL },
		{ "NoUniqueMod", EXCEL_TYPE_BIT, 13, offsetof(MISSILESTXT, abFlags), NULL },
		{ "ClientSend", EXCEL_TYPE_BIT, 5, offsetof(MISSILESTXT, abFlags), NULL },
		{ "GetHit", EXCEL_TYPE_BIT, 6, offsetof(MISSILESTXT, abFlags), NULL },
		{ "SoftHit", EXCEL_TYPE_BIT, 7, offsetof(MISSILESTXT, abFlags), NULL },
		{ "ApplyMastery", EXCEL_TYPE_BIT, 8, offsetof(MISSILESTXT, abFlags), NULL },
		{ "ReturnFire", EXCEL_TYPE_BIT, 9, offsetof(MISSILESTXT, abFlags), NULL },
		{ "Town", EXCEL_TYPE_BIT, 10, offsetof(MISSILESTXT, abFlags), NULL },
		{ "SrcTown", EXCEL_TYPE_BIT, 11, offsetof(MISSILESTXT, abFlags), NULL },
		{ "pCltDoFunc", EXCEL_TYPE_WORD, 0, offsetof(MISSILESTXT, pCltDoFunc), NULL },
		{ "pCltHitFunc", EXCEL_TYPE_WORD, 0, offsetof(MISSILESTXT, pCltHitFunc), NULL },
		{ "pSrvDoFunc", EXCEL_TYPE_WORD, 0, offsetof(MISSILESTXT, pSrvDoFunc), NULL },
		{ "pSrvHitFunc", EXCEL_TYPE_WORD, 0, offsetof(MISSILESTXT, pSrvHitFunc), NULL },
		{ "pSrvDmgFunc", EXCEL_TYPE_WORD, 0, offsetof(MISSILESTXT, pSrvDmgFunc), NULL },
		{ "Param1", EXCEL_TYPE_DWORD, 0, offsetof(MISSILESTXT, Param[0]), NULL },
		{ "Param2", EXCEL_TYPE_DWORD, 0, offsetof(MISSILESTXT, Param[1]), NULL },
		{ "Param3", EXCEL_TYPE_DWORD, 0, offsetof(MISSILESTXT, Param[2]), NULL },
		{ "Param4", EXCEL_TYPE_DWORD, 0, offsetof(MISSILESTXT, Param[3]), NULL },
		{ "Param5", EXCEL_TYPE_DWORD, 0, offsetof(MISSILESTXT, Param[4]), NULL },
		{ "SrvCalc1", EXCEL_TYPE_FORMULA, 0, offsetof(MISSILESTXT, SrvCalc1), MissileTblsCompileMissCode },
		{ "CltParam1", EXCEL_TYPE_DWORD, 0, offsetof(MISSILESTXT, CltParam[0]), NULL },
		{ "CltParam2", EXCEL_TYPE_DWORD, 0, offsetof(MISSILESTXT, CltParam[1]), NULL },
		{ "CltParam3", EXCEL_TYPE_DWORD, 0, offsetof(MISSILESTXT, CltParam[2]), NULL },
		{ "CltParam4", EXCEL_TYPE_DWORD, 0, offsetof(MISSILESTXT, CltParam[3]), NULL },
		{ "CltParam5", EXCEL_TYPE_DWORD, 0, offsetof(MISSILESTXT, CltParam[4]), NULL },
		{ "CltCalc1", EXCEL_TYPE_FORMULA, 0, offsetof(MISSILESTXT, CltCalc1), MissileTblsCompileMissCode },
		{ "sHitPar1", EXCEL_TYPE_DWORD, 0, offsetof(MISSILESTXT, sHitPar[0]), NULL },
		{ "sHitPar2", EXCEL_TYPE_DWORD, 0, offsetof(MISSILESTXT, sHitPar[1]), NULL },
		{ "sHitPar3", EXCEL_TYPE_DWORD, 0, offsetof(MISSILESTXT, sHitPar[2]), NULL },
		{ "SHitCalc1", EXCEL_TYPE_FORMULA, 0, offsetof(MISSILESTXT, SHitCalc1), MissileTblsCompileMissCode },
		{ "cHitPar1", EXCEL_TYPE_DWORD, 0, offsetof(MISSILESTXT, cHitPar[0]), NULL },
		{ "cHitPar2", EXCEL_TYPE_DWORD, 0, offsetof(MISSILESTXT, cHitPar[1]), NULL },
		{ "cHitPar3", EXCEL_TYPE_DWORD, 0, offsetof(MISSILESTXT, cHitPar[2]), NULL },
		{ "CHitCalc1", EXCEL_TYPE_FORMULA, 0, offsetof(MISSILESTXT, CHitCalc1), MissileTblsCompileMissCode },
		{ "dParam1", EXCEL_TYPE_DWORD, 0, offsetof(MISSILESTXT, dParam[0]), NULL },
		{ "dParam2", EXCEL_TYPE_DWORD, 0, offsetof(MISSILESTXT, dParam[1]), NULL },
		{ "DmgCalc1", EXCEL_TYPE_FORMULA, 0, offsetof(MISSILESTXT, DmgCalc1), MissileTblsCompileMissCode },
		{ "TravelSound", EXCEL_TYPE_NAMETOWORD, 0, offsetof(MISSILESTXT, TravelSound), &sgtDataTables.ptSoundsIndex },
		{ "HitSound", EXCEL_TYPE_NAMETOWORD, 0, offsetof(MISSILESTXT, HitSound), &sgtDataTables.ptSoundsIndex },
		{ "ProgSound", EXCEL_TYPE_NAMETOWORD, 0, offsetof(MISSILESTXT, ProgSound), &sgtDataTables.ptSoundsIndex },
		{ "ProgOverlay", EXCEL_TYPE_NAMETOWORD, 0, offsetof(MISSILESTXT, ProgOverlay), &sgtDataTables.ptOverlayIndex },
		{ "ExplosionMissile", EXCEL_TYPE_NAMETOWORD, 0, offsetof(MISSILESTXT, ExplosionMissile), &sgtDataTables.ptMissilesIndex },
		{ "SubMissile1", EXCEL_TYPE_NAMETOWORD, 0, offsetof(MISSILESTXT, SubMissile[0]), &sgtDataTables.ptMissilesIndex },
		{ "SubMissile2", EXCEL_TYPE_NAMETOWORD, 0, offsetof(MISSILESTXT, SubMissile[1]), &sgtDataTables.ptMissilesIndex },
		{ "SubMissile3", EXCEL_TYPE_NAMETOWORD, 0, offsetof(MISSILESTXT, SubMissile[2]), &sgtDataTables.ptMissilesIndex },
		{ "HitSubMissile1", EXCEL_TYPE_NAMETOWORD, 0, offsetof(MISSILESTXT, HitSubMissile[0]), &sgtDataTables.ptMissilesIndex },
		{ "HitSubMissile2", EXCEL_TYPE_NAMETOWORD, 0, offsetof(MISSILESTXT, HitSubMissile[1]), &sgtDataTables.ptMissilesIndex },
		{ "HitSubMissile3", EXCEL_TYPE_NAMETOWORD, 0, offsetof(MISSILESTXT, HitSubMissile[2]), &sgtDataTables.ptMissilesIndex },
		{ "HitSubMissile4", EXCEL_TYPE_NAMETOWORD, 0, offsetof(MISSILESTXT, HitSubMissile[3]), &sgtDataTables.ptMissilesIndex },
		{ "CltSubMissile1", EXCEL_TYPE_NAMETOWORD, 0, offsetof(MISSILESTXT, CltSubMissile[0]), &sgtDataTables.ptMissilesIndex },
		{ "CltSubMissile2", EXCEL_TYPE_NAMETOWORD, 0, offsetof(MISSILESTXT, CltSubMissile[1]), &sgtDataTables.ptMissilesIndex },
		{ "CltSubMissile3", EXCEL_TYPE_NAMETOWORD, 0, offsetof(MISSILESTXT, CltSubMissile[2]), &sgtDataTables.ptMissilesIndex },
		{ "CltHitSubMissile1", EXCEL_TYPE_NAMETOWORD, 0, offsetof(MISSILESTXT, CltHitSubMissile[0]), &sgtDataTables.ptMissilesIndex },
		{ "CltHitSubMissile2", EXCEL_TYPE_NAMETOWORD, 0, offsetof(MISSILESTXT, CltHitSubMissile[1]), &sgtDataTables.ptMissilesIndex },
		{ "CltHitSubMissile3", EXCEL_TYPE_NAMETOWORD, 0, offsetof(MISSILESTXT, CltHitSubMissile[2]), &sgtDataTables.ptMissilesIndex },
		{ "CltHitSubMissile4", EXCEL_TYPE_NAMETOWORD, 0, offsetof(MISSILESTXT, CltHitSubMissile[3]), &sgtDataTables.ptMissilesIndex },
		{ "ResultFlags", EXCEL_TYPE_WORD, 0, offsetof(MISSILESTXT, ResultFlags), NULL },
		{ "HitFlags", EXCEL_TYPE_INT, 0, offsetof(MISSILESTXT, HitFlags), NULL },
		{ "HitClass", EXCEL_TYPE_BYTE, 0, offsetof(MISSILESTXT, HitClass), NULL },
		{ "Range", EXCEL_TYPE_WORD, 0, offsetof(MISSILESTXT, nRange), NULL },
		{ "LevRange", EXCEL_TYPE_WORD, 0, offsetof(MISSILESTXT, LevRange), NULL },
		{ "KnockBack", EXCEL_TYPE_BYTE, 0, offsetof(MISSILESTXT, KnockBack), NULL },
		{ "animrate", EXCEL_TYPE_WORD, 0, offsetof(MISSILESTXT, animrate), NULL },
		{ "xoffset", EXCEL_TYPE_WORD, 0, offsetof(MISSILESTXT, xoffset), NULL },
		{ "yoffset", EXCEL_TYPE_WORD, 0, offsetof(MISSILESTXT, yoffset), NULL },
		{ "zoffset", EXCEL_TYPE_WORD, 0, offsetof(MISSILESTXT, zoffset), NULL },
		{ "MissileSkill", EXCEL_TYPE_BIT, 15, offsetof(MISSILESTXT, abFlags), NULL },
		{ "Skill", EXCEL_TYPE_NAMETOWORD, 0, offsetof(MISSILESTXT, Skill), &sgtDataTables.ptSkillNamesIndex },
		{ "MinDamage", EXCEL_TYPE_DWORD, 0, offsetof(MISSILESTXT, nMinDamage), NULL },
		{ "MinLevDam1", EXCEL_TYPE_DWORD, 0, offsetof(MISSILESTXT, MinLevDam[0]), NULL },
		{ "MinLevDam2", EXCEL_TYPE_DWORD, 0, offsetof(MISSILESTXT, MinLevDam[1]), NULL },
		{ "MinLevDam3", EXCEL_TYPE_DWORD, 0, offsetof(MISSILESTXT, MinLevDam[2]), NULL },
		{ "MinLevDam4", EXCEL_TYPE_DWORD, 0, offsetof(MISSILESTXT, MinLevDam[3]), NULL },
		{ "MinLevDam5", EXCEL_TYPE_DWORD, 0, offsetof(MISSILESTXT, MinLevDam[4]), NULL },
		{ "MaxDamage", EXCEL_TYPE_DWORD, 0, offsetof(MISSILESTXT, nMaxDamage), NULL },
		{ "MaxLevDam1", EXCEL_TYPE_DWORD, 0, offsetof(MISSILESTXT, MaxLevDam[0]), NULL },
		{ "MaxLevDam2", EXCEL_TYPE_DWORD, 0, offsetof(MISSILESTXT, MaxLevDam[1]), NULL },
		{ "MaxLevDam3", EXCEL_TYPE_DWORD, 0, offsetof(MISSILESTXT, MaxLevDam[2]), NULL },
		{ "MaxLevDam4", EXCEL_TYPE_DWORD, 0, offsetof(MISSILESTXT, MaxLevDam[3]), NULL },
		{ "MaxLevDam5", EXCEL_TYPE_DWORD, 0, offsetof(MISSILESTXT, MaxLevDam[4]), NULL },
		{ "DmgSymPerCalc", EXCEL_TYPE_FORMULA, 0, offsetof(MISSILESTXT, DmgSymPerCalc), MissileTblsCompileMissCode },
		{ "EType", EXCEL_TYPE_CODETOBYTE, 0, offsetof(MISSILESTXT, EType), &sgtDataTables.ptElemTypesIndex },
		{ "EMin", EXCEL_TYPE_DWORD, 0, offsetof(MISSILESTXT, EMin), NULL },
		{ "MinELev1", EXCEL_TYPE_DWORD, 0, offsetof(MISSILESTXT, MinELev[0]), NULL },
		{ "MinELev2", EXCEL_TYPE_DWORD, 0, offsetof(MISSILESTXT, MinELev[1]), NULL },
		{ "MinELev3", EXCEL_TYPE_DWORD, 0, offsetof(MISSILESTXT, MinELev[2]), NULL },
		{ "MinELev4", EXCEL_TYPE_DWORD, 0, offsetof(MISSILESTXT, MinELev[3]), NULL },
		{ "MinELev5", EXCEL_TYPE_DWORD, 0, offsetof(MISSILESTXT, MinELev[4]), NULL },
		{ "EMax", EXCEL_TYPE_DWORD, 0, offsetof(MISSILESTXT, EMax), NULL },
		{ "MaxELev1", EXCEL_TYPE_DWORD, 0, offsetof(MISSILESTXT, MaxELev[0]), NULL },
		{ "MaxELev2", EXCEL_TYPE_DWORD, 0, offsetof(MISSILESTXT, MaxELev[1]), NULL },
		{ "MaxELev3", EXCEL_TYPE_DWORD, 0, offsetof(MISSILESTXT, MaxELev[2]), NULL },
		{ "MaxELev4", EXCEL_TYPE_DWORD, 0, offsetof(MISSILESTXT, MaxELev[3]), NULL },
		{ "MaxELev5", EXCEL_TYPE_DWORD, 0, offsetof(MISSILESTXT, MaxELev[4]), NULL },
		{ "EDmgSymPerCalc", EXCEL_TYPE_FORMULA, 0, offsetof(MISSILESTXT, EDmgSymPerCalc), MissileTblsCompileMissCode },
		{ "ELen", EXCEL_TYPE_DWORD, 0, offsetof(MISSILESTXT, ELen), NULL },
		{ "ELevLen1", EXCEL_TYPE_DWORD, 0, offsetof(MISSILESTXT, ELevLen[0]), NULL },
		{ "ELevLen2", EXCEL_TYPE_DWORD, 0, offsetof(MISSILESTXT, ELevLen[1]), NULL },
		{ "ELevLen3", EXCEL_TYPE_DWORD, 0, offsetof(MISSILESTXT, ELevLen[2]), NULL },
		{ "CltSrcTown", EXCEL_TYPE_BYTE, 0, offsetof(MISSILESTXT, CltSrcTown), NULL },
		{ "SrcDamage", EXCEL_TYPE_BYTE, 0, offsetof(MISSILESTXT, SrcDamage), NULL },
		{ "SrcMissDmg", EXCEL_TYPE_BYTE, 0, offsetof(MISSILESTXT, SrcMissDmg), NULL },
		{ "Half2HSrc", EXCEL_TYPE_BIT, 14, offsetof(MISSILESTXT, abFlags), NULL },
		{ "Vel", EXCEL_TYPE_BYTE, 0, offsetof(MISSILESTXT, Vel), NULL },
		{ "VelLev", EXCEL_TYPE_BYTE, 0, offsetof(MISSILESTXT, VelLev), NULL },
		{ "MaxVel", EXCEL_TYPE_BYTE, 0, offsetof(MISSILESTXT, MaxVel), NULL },
		{ "Accel", EXCEL_TYPE_WORD, 0, offsetof(MISSILESTXT, Accel), NULL },
		{ "Holy", EXCEL_TYPE_BYTE, 0, offsetof(MISSILESTXT, Holy), NULL },
		{ "Light", EXCEL_TYPE_BYTE, 0, offsetof(MISSILESTXT, Light), NULL },
		{ "Flicker", EXCEL_TYPE_BYTE, 0, offsetof(MISSILESTXT, Flicker), NULL },
		{ "Red", EXCEL_TYPE_BYTE, 0, offsetof(MISSILESTXT, Red), NULL },
		{ "Green", EXCEL_TYPE_BYTE, 0, offsetof(MISSILESTXT, Green), NULL },
		{ "Blue", EXCEL_TYPE_BYTE, 0, offsetof(MISSILESTXT, Blue), NULL },
		{ "InitSteps", EXCEL_TYPE_BYTE, 0, offsetof(MISSILESTXT, InitSteps), NULL },
		{ "Activate", EXCEL_TYPE_BYTE, 0, offsetof(MISSILESTXT, Activate), NULL },
		{ "LoopAnim", EXCEL_TYPE_BYTE, 0, offsetof(MISSILESTXT, LoopAnim), NULL },
		{ "CelFile", EXCEL_TYPE_STRING, 64, offsetof(MISSILESTXT, CelFile), NULL },
		{ "AnimLen", EXCEL_TYPE_BYTE, 0, offsetof(MISSILESTXT, AnimLen), NULL },
		{ "RandStart", EXCEL_TYPE_DWORD, 0, offsetof(MISSILESTXT, RandStart), NULL },
		{ "SubLoop", EXCEL_TYPE_BYTE, 0, offsetof(MISSILESTXT, SubLoop), NULL },
		{ "SubStart", EXCEL_TYPE_BYTE, 0, offsetof(MISSILESTXT, SubStart), NULL },
		{ "SubStop", EXCEL_TYPE_BYTE, 0, offsetof(MISSILESTXT, SubStop), NULL },
		{ "CollideType", EXCEL_TYPE_BYTE, 0, offsetof(MISSILESTXT, CollideType), NULL },
		{ "CollideKill", EXCEL_TYPE_BYTE, 0, offsetof(MISSILESTXT, CollideKill), NULL },
		{ "CollideFriend", EXCEL_TYPE_BYTE, 0, offsetof(MISSILESTXT, CollideFriend), NULL },
		{ "Collision", EXCEL_TYPE_BYTE, 0, offsetof(MISSILESTXT, Collision), NULL },
		{ "ClientCol", EXCEL_TYPE_BYTE, 0, offsetof(MISSILESTXT, ClientCol), NULL },
		{ "NextHit", EXCEL_TYPE_BYTE, 0, offsetof(MISSILESTXT, NextHit), NULL },
		{ "NextDelay", EXCEL_TYPE_BYTE, 0, offsetof(MISSILESTXT, NextDelay), NULL },
		{ "Size", EXCEL_TYPE_BYTE, 0, offsetof(MISSILESTXT, Size), NULL },
		{ "ToHit", EXCEL_TYPE_BYTE, 0, offsetof(MISSILESTXT, ToHit), NULL },
		{ "AlwaysExplode", EXCEL_TYPE_BYTE, 0, offsetof(MISSILESTXT, AlwaysExplode), NULL },
		{ "Trans", EXCEL_TYPE_BYTE, 0, offsetof(MISSILESTXT, Trans), NULL },
		{ "Qty", EXCEL_TYPE_BYTE, 0, offsetof(MISSILESTXT, Qty), NULL },
		{ "SpecialSetup", EXCEL_TYPE_DWORD, 0, offsetof(MISSILESTXT, SpecialSetup), NULL },
		{ "HitShift", EXCEL_TYPE_BYTE, 0, offsetof(MISSILESTXT, HitShift), NULL },
		{ "NumDirections", EXCEL_TYPE_BYTE, 0, offsetof(MISSILESTXT, NumDirections), NULL },
		{ "AnimSpeed", EXCEL_TYPE_BYTE, 0, offsetof(MISSILESTXT, AnimSpeed), NULL },
		{ "LocalBlood", EXCEL_TYPE_BYTE, 0, offsetof(MISSILESTXT, LocalBlood), NULL },
		{ "DamageRate", EXCEL_TYPE_DWORD, 0, offsetof(MISSILESTXT, DamageRate), NULL },
		{ "end", EXCEL_TYPE_END, 0, 0, NULL },
	};
	int i;

#line 391
	sgtDataTables.ptMissilesIndex = ExcelIndexCreate(D2_THIS_FILE, __LINE__);
	sgtDataTables.ptMissilesTxt = (PTMISSILESTXT)DataTblsAllocAndTokenize(hArchive, "missiles", tDesc, &sgtDataTables.nNumMissiles, sizeof(MISSILESTXT));
	for (i = 0; i < sgtDataTables.nNumMissiles; i++)
		MissileTblsCheckRange(1, 0, MAX_COLLIDE_TYPE, offsetof(MISSILESTXT, CollideType), tDesc, i);
	DataTblsLoadFormulaCode(hArchive, "misscode", &sgtDataTables.tMissilesCode.pbCode, &sgtDataTables.tMissilesCode.nUsed, &sgtDataTables.tMissilesCode.nSize);
}

void __fastcall MissileTblsFree(void)
{
	if (sgtDataTables.tMissilesCode.pbCode)
	{
#line 412
		D2FREEPOOL(NULL, sgtDataTables.tMissilesCode.pbCode);
		sgtDataTables.tMissilesCode.pbCode = NULL;
	}
	sgtDataTables.tMissilesCode.nUsed = 0;
	sgtDataTables.tMissilesCode.nSize = 0;
	if (sgtDataTables.ptMissilesTxt)
		DataTblsFreeBlock(sgtDataTables.ptMissilesTxt);
	if (sgtDataTables.ptMissilesIndex)
		ExcelIndexFree(sgtDataTables.ptMissilesIndex);
	sgtDataTables.nNumMissiles = 0;
}

int __stdcall MissileTblsGetVel(int eMissile, int nLevel)
{
	PTMISSILESTXT ptMissile;

	if (eMissile < 0 || eMissile >= sgtDataTables.nNumMissiles)
		return 0;
	ptMissile = &sgtDataTables.ptMissilesTxt[eMissile];
	if (ptMissile == NULL)
		return 0;
	return ptMissile->VelLev * nLevel / 8 + ptMissile->Vel;
}
