/* The statement logic of the functions that build file names and tokens, the readers of COFs and overlays, sGetCelContextInfo, the draw mode, component and colour getters and GfxUtilPadCodeShort follows redivivus (https://github.com/jaenster/redivivus), MIT License, Copyright (c) 2026 the Redivivus contributors; licence text: LICENSE-redivivus. */
#define D2_THIS_FILE "C:\\projects\\D2\\head\\Diablo2\\Source\\D2Client\\Engine\\GfxUtil.cpp"
#include "D2Client.h"
#include "DataTbls.h"
#include "TblInlines.h"
#include "D2Macros.h"
#include "DataTbls.h"
#include "TblInlines.h"
#include "UNIT/UnitRead.h"
#include "Engine.h"

DWORD sgadwGfxMonModeCodes[16] = {0};
DWORD sgadwGfxCompCodes[16] = {0};
DWORD sgadwGfxObjModeCodes[8] = {0};
DWORD sgadwGfxArmorCodes[3] = {0};
DWORD sgadwGfxPlrModeCodes[20] = {0};

#define GFXTOKEN_LIT	544500076u
#define GFXTOKEN_XXX	544766072u
#define GFXTOKEN_HSH	543716200u
#define GFXTOKEN_XBW	544694904u
#define GFXTOKEN_BOW	544698210u
extern const DWORD scdwGfxTokenLit = GFXTOKEN_LIT;
typedef struct GFXUTILNODE GFXUTILNODE;
struct GFXUTILNODE
{
 	DWORD		field_00;
 	DWORD		field_04;
 	DWORD		field_08;
 	GFXUTILNODE	*ptNext;
};

static BOOL __fastcall sGetCelContextInfo(UNIT *ptUnit, D2CELCONTEXT *ptCelContext, DWORD *pdwArg3, DWORD dwMode);
void __fastcall GfxUtilPadCode(const char *pszFrom, char *pcTo);
static __inline void GfxUtilPadCodeShort(const char *pszFrom, char *pcTo);

BYTE GfxUtilGetVariation(UNIT *ptUnit, BYTE bComponent)
{
	if (ptUnit && UnitGetType(ptUnit) == UNIT_MONSTER && bComponent < NUM_COMPONENTS && MonsterData(ptUnit))
		return MonsterData(ptUnit)->abComponentVariations[bComponent];
	return 0;
}

void __fastcall GFXUTILInitTokenCodes(void)
{
	TOKENTXT *ptToken;
	DWORD i;

	memset(sgadwGfxCompCodes, 0, sizeof(sgadwGfxCompCodes));
	for (i = 0; i < 16; i++)
	{
		ptToken = (TOKENTXT *)TokTblsGetComponent(i);
#line 54
		D2ASSERT(ptToken);
		sgadwGfxCompCodes[i] = ptToken->token;
	}
	memset(sgadwGfxPlrModeCodes, 0, sizeof(sgadwGfxPlrModeCodes));
	for (i = 0; i < 20; i++)
	{
		ptToken = (TOKENTXT *)TokTblsGetPlayerToken(i, 1);
#line 63
		D2ASSERT(ptToken);
		sgadwGfxPlrModeCodes[i] = ptToken->token;
	}
	memset(sgadwGfxMonModeCodes, 0, sizeof(sgadwGfxMonModeCodes));
	for (i = 0; i < 16; i++)
	{
		ptToken = (TOKENTXT *)TokTblsGetMonsterToken(i, 1);
#line 72
		D2ASSERT(ptToken);
		sgadwGfxMonModeCodes[i] = ptToken->token;
	}
	memset(sgadwGfxObjModeCodes, 0, sizeof(sgadwGfxObjModeCodes));
	for (i = 0; i < 8; i++)
	{
		ptToken = (TOKENTXT *)TokTblsGetObjectToken(i, 1);
#line 81
		D2ASSERT(ptToken);
		sgadwGfxObjModeCodes[i] = ptToken->token;
	}
	memset(sgadwGfxArmorCodes, 0, sizeof(sgadwGfxArmorCodes));
	for (i = 0; i < 3; i++)
	{
		ptToken = (TOKENTXT *)TokTblsGetArmor(i);
#line 90
		D2ASSERT(ptToken);
		sgadwGfxArmorCodes[i] = ptToken->token;
	}
}

void __fastcall GFXUTILAddNode(GFXUTILNODE **pptHead, DWORD dwArg2, DWORD dwArg3, DWORD dwArg4, DWORD *pdwCount, DWORD *pdwBytes)
{
	GFXUTILNODE *ptNode;

#line 171
	ptNode = (GFXUTILNODE *)D2ALLOC2(sizeof(GFXUTILNODE));
	D2ASSERT(ptNode);
	*pdwBytes += sizeof(GFXUTILNODE);
	memset(ptNode, 0, sizeof(GFXUTILNODE));

	ptNode->field_00 = dwArg2;
	ptNode->field_04 = dwArg3;
	ptNode->field_08 = dwArg4;
	ptNode->ptNext = *pptHead;
	*pptHead = ptNode;
	(*pdwCount)++;
}

GFXUTILNODE *__fastcall GFXUTILFindNode(GFXUTILNODE *ptHead, DWORD dwArg2, DWORD dwArg3)
{
	GFXUTILNODE *ptNode;

	for (ptNode = ptHead; ptNode; ptNode = ptNode->ptNext)
		if (ptNode->field_08 == dwArg3 && ptNode->field_04 == dwArg2)
			return ptNode;
	return NULL;
}

void __fastcall GFXUTILFreeNodes(GFXUTILNODE **pptHead, DWORD *pdwBytes)
{
	GFXUTILNODE *ptNode, *ptNext;

	ptNode = *pptHead;
	while (ptNode)
	{
		ptNext = ptNode->ptNext;
#line 211
		D2FREE2(ptNode);
		*pdwBytes -= sizeof(GFXUTILNODE);
		ptNode = ptNext;
	}
	*pptHead = NULL;
}

DWORD __fastcall GfxUtilGetToken(UNIT *ptUnit, DWORD eType, int nClassId)	/* FIT: the word (external): inline fits as well, in 1.10 and in 1.14d */
{
	TOKENTXT *ptToken;
	MONSTATS *ptMonStats;

	switch (eType)
	{
	case UNIT_PLAYER:
		ptToken = (TOKENTXT *)TokTblsGetPlayerToken(nClassId, 0);
		if (!ptToken)
			return 0;
		return ptToken->token;
	case UNIT_MONSTER:
		ptMonStats = DataTblsGetMonStats(nClassId);
		if (!ptMonStats)
			return 0;
		return ptMonStats->Code;
	case UNIT_OBJECT:
		ptToken = (TOKENTXT *)TokTblsGetObjectToken(nClassId, 0);
		if (!ptToken)
			return 0;
		return ptToken->token;
	}
	return 0;
}

__inline void __fastcall GfxUtilItemPictureMode(UNIT *ptUnit, DWORD *pdwMode)	/* FIT: `__inline`, so that no copy is left; the word is chosen for the fold order, external fits as well */
{
	switch (*pdwMode)
	{
	case 0:
	case 1:
	case 2:
	case 4:
	case 6:
		*pdwMode = 4;
		break;
	case 3:
	case 5:
		*pdwMode = 3;
		break;
	}
}

void __fastcall GfxUtilGetTorsoArmor(UNIT *ptUnit, INVENTORY *hInventory, BOOL fNoArmor, BYTE *pbArmor)	/* FIT: the word (external): inline fits as well, in 1.10 and in 1.14d */
{
	UNIT *ptItem;
	ITEMSTXT *ptStats;
	const BYTE *pbFrom;
	int i;

	if (!hInventory)
		return;
	ptItem = INVENTORYGetLocSlot(hInventory, 3);
	if (!fNoArmor && ITEMSTestEffectsActive(ptItem))
	{
		ptStats = ItemTblsGetItemStats(UnitGetClass(ptItem));
		if (ptStats)
		{
			pbFrom = &ptStats->rArm;
			for (i = 0; i < 6; i++)
				pbArmor[i] = pbFrom[i];
		}
	}
	else
		memset(pbArmor, 0, 6);
}

void __fastcall GFXUTILUnitGetCelSize(UNIT *ptUnit, DWORD dwDirection, DWORD dwFrame, DWORD *pdwWidth, DWORD *pdwHeight)
{
	D2CELCONTEXT tCelContext;

	memset(&tCelContext, 0, sizeof(tCelContext));
	tCelContext.hCelFile = NULL;
	tCelContext.dwDirection = dwDirection;
	tCelContext.dwFrame = dwFrame;
	tCelContext.bComponent = 1;
	if (sGetCelContextInfo(ptUnit, &tCelContext, &dwFrame, -1) && D2CMPSpriteCacheGetContextCel(&tCelContext, 0, 1) && tCelContext.hCel)
	{
		*pdwWidth = D2CMPCelGetWidth(tCelContext.hCel);
		*pdwHeight = D2CMPCelGetHeight(tCelContext.hCel);
	}
}

BOOL __fastcall GFXUTILUnitTestCelOnScreen(UNIT *ptUnit, int nX, int nY)
{
	D2CELCONTEXT tCelContext;
	DWORD dwFrame, dwFrame2;
	DWORD dwOut;
	int nScreenX, nScreenY;
	int i;

	nScreenX = nX - ScrollGetOffsetX();
	nScreenY = nY - ScrollGetOffsetY();
	if (GfxUnitTestOnScreen(ptUnit, nScreenX, nScreenY, 0, FALSE))
	{
		UnitGetAnimFrameAndCount(ptUnit, &dwFrame, &dwFrame2);
		for (i = 0; i < (int)(sizeof(tCelContext) / sizeof(DWORD)); i++)
			((DWORD *)&tCelContext)[i] = 0;
		if (GFXUTILUnitGetCelContext(&tCelContext, ptUnit, 0, UnitGetPathFlagByte(ptUnit), dwFrame, &dwOut, 1, -1) && D2CMPSpriteCacheGetContextCel(&tCelContext, 0, 1) && tCelContext.hCel)
			return GFXUTILCelTestOnScreen(tCelContext.hCel, nScreenX, nScreenY, FALSE);
	}
	return FALSE;
}

BOOL __fastcall GFXUTILCelTestOnScreen(D2CEL *hCel, int nX, int nY, BOOL fWiden)
{
	int nHeight, nBottom, nLeft, nWidth;

	nHeight = D2CMPCelGetHeight(hCel);
	nBottom = D2CMPCelGetOffsetY(hCel) + nY;
	nLeft = D2CMPCelGetOffsetX(hCel) + nX;
	nWidth = D2CMPCelGetWidth(hCel);
	if (fWiden)
	{
		nLeft -= nHeight;
		nWidth += nHeight;
	}
	if (nLeft > gnScreenWidth)
		return FALSE;
	if (nWidth + nLeft < 0)
		return FALSE;
	if (nBottom - nHeight > gnScreenHeight)
		return FALSE;
	return nBottom + nHeight >= 0;
}

BOOL __fastcall GFXUTILDoesUnitUseComponent(UNIT *ptUnit, int eComponent)
{
	DWORD eType;
	int nClassId;
	int nMode;
	PTMONSTATS2TXT ptMonStats2;
	OBJECTSTXT *ptStats;

	if (eComponent >= NUM_COMPONENTS)
		return FALSE;
	eType = EngineReadType(ptUnit);
	nClassId = EngineReadClassId(ptUnit);
	nMode = UnitGetAnimMode(ptUnit);
#line 603
	SkillsClearFlagIfMatched(ptUnit, &eType, &nClassId, &nMode, D2_THIS_FILE, __LINE__);
	switch (eType)
	{
	case UNIT_PLAYER:
		switch (eComponent)
		{
		case 0:
		case 1:
		case 2:
		case 3:
		case 4:
		case 8:
		case 9:
			return TRUE;
		}
		break;
	case UNIT_MONSTER:
		ptMonStats2 = MonStatsGetMonStats2(nClassId);
		if (ptMonStats2 && ptMonStats2->abPieces[eComponent >> 3] & gdwBitMasks[eComponent & 7])
			return TRUE;
		break;
	case UNIT_OBJECT:
		ptStats = ObjTblsGetObject(nClassId);
		if (ptStats && (&ptStats->HD)[eComponent] == 1)
			return TRUE;
		break;
	case UNIT_ITEM:
		if (eComponent == 1)
			return TRUE;
		break;
	}
	return FALSE;
}

static __inline void GfxUtilItemFileName(UNIT *ptUnit, D2CELCONTEXT *ptCelContext)
{
	ITEMSTXT *ptStats;
	PTSETITEMSTXT ptSetItem;
	PTUNIQUEITEMSTXT ptUniqueItem;
	BYTE bGfxIndex;
	char *pszFile;
	int nRow;

	ptStats = ItemTblsGetItemStats(UnitGetShownClass(ptUnit));
	if (!ptStats)
		return;
	if (ptCelContext->dwMode == 4)
	{
		bGfxIndex = ITEMSDataGetGfxIndex(ptUnit);
#line 406
		if (ITEMSDataTestFlags(ptUnit, 16) && ITEMSDataGetModType(ptUnit) == 5)
		{
			ptSetItem = DataTblsGetSetItems(ITEMSDataGetUniqueOrSetRow(ptUnit));
			if (ptSetItem && ptSetItem->invfile[0])
			{
				ptCelContext->bUnitFlags |= 16;
				ptCelContext->tUnitInfo.pszFileName = ptSetItem->invfile;
				return;
			}
			if (ptStats->setinvfile[0])
			{
				ptCelContext->bUnitFlags |= 16;
				ptCelContext->tUnitInfo.pszFileName = ptStats->setinvfile;
				return;
			}
		}
#line 430
		if (ITEMSDataTestFlags(ptUnit, 16) && ITEMSDataGetModType(ptUnit) == 7)
		{
			nRow = ITEMSDataGetUniqueOrSetRow(ptUnit);
			if (nRow > 0)
			{
				ptUniqueItem = DataTblsGetUniqueItems(nRow);
				if (ptUniqueItem && ptUniqueItem->invfile[0])
				{
					ptCelContext->bUnitFlags |= 1;
					ptCelContext->tUnitInfo.pszFileName = ptUniqueItem->invfile;
					return;
				}
			}
			if (ptStats->uniqueinvfile[0])
			{
				ptCelContext->bUnitFlags |= 1;
				ptCelContext->tUnitInfo.pszFileName = ptStats->uniqueinvfile;
				return;
			}
		}
		if (ITEMSGetVarInvGfx(ptUnit))
		{
			ptCelContext->tUnitInfo.pszFileName = ITEMSGetVarInvGfxFile(ptUnit, bGfxIndex);
			return;
		}
		ptCelContext->tUnitInfo.pszFileName = ptStats->invfile;
		return;
	}
	if (ptCelContext->dwMode == 3)
	{
		ptCelContext->tUnitInfo.pszFileName = ptStats->flippyfile;
		if (ITEMSDataGetModType(ptUnit) == 7)
		{
			if ((int)ITEMSDataGetUniqueOrSetRow(ptUnit) < 0)
				return;
			ptUniqueItem = DataTblsGetUniqueItems(ITEMSDataGetUniqueOrSetRow(ptUnit));
			if (!ptUniqueItem)
				return;
			pszFile = ptUniqueItem->flippyfile;
		}
		else if (ITEMSDataGetModType(ptUnit) == 5)
		{
			ptSetItem = DataTblsGetSetItems(ITEMSDataGetUniqueOrSetRow(ptUnit));
			if (!ptSetItem)
				return;
			pszFile = ptSetItem->flippyfile;
		}
		else
			return;
		if (*pszFile)
			ptCelContext->tUnitInfo.pszFileName = pszFile;
	}
}

static __inline DWORD GfxUtilWeaponToken(UNIT *ptUnit, int eComponent)
{
	DWORD dwIndex, dwKey;
	INVENTORY *hInventory;
	UNIT *ptItem;
	ITEMSTXT *ptStats;

	if (eComponent >= NUM_COMPONENTS)
		return GFXTOKEN_LIT;
	hInventory = UnitGetShownInventory(ptUnit, NULL);
	dwKey = COMPOSITGetUnitWeaponClass(ptUnit, hInventory, &dwIndex, (DWORD)-1, 1);
	if (dwKey == GFXTOKEN_XBW)
	{
		if (eComponent == 5 || eComponent == 6)
		{
			ptItem = INVENTORYGetBodyLocItem(hInventory, 5);
			if (ptItem)
			{
				ptStats = ItemTblsGetItemStats(UnitGetClass(ptItem));
				if (!ptStats)
					return GFXTOKEN_LIT;
				if (ptStats->alternategfx)
					return ptStats->alternategfx;
				return ptStats->code;
			}
			return GFXTOKEN_LIT;
		}
	}
	else if (dwKey == GFXTOKEN_BOW && eComponent == 5)
		return GFXTOKEN_LIT;
	if (eComponent == 7 && StatsGetState(ptUnit, 101) && INVENTORYFindShieldInHands(hInventory, 0))
		return GFXTOKEN_HSH;
	return 0;
}

static BOOL __fastcall sGetCelContextInfo(UNIT *ptUnit, D2CELCONTEXT *ptCelContext, DWORD *pdwArg3, DWORD dwMode)
{
	DWORD eType;
	INVENTORY *hInventory;
	DWORD dwIndex;
	int nTokenIndex;
	BYTE *lpbCofData;
	GFXCOFLAYER *ptLayer;
	int nLayers, i;

	eType = 6;
	if (ptUnit)
	{
		int nClassId;
		int nShownMode;

		eType = EngineReadType(ptUnit);
		nClassId = EngineReadClassId(ptUnit);
		nShownMode = UnitGetAnimMode(ptUnit);
#line 752
		SkillsClearFlagIfMatched(ptUnit, &eType, &nClassId, &nShownMode, D2_THIS_FILE, __LINE__);
		ptCelContext->dwUnitType = eType;
		ptCelContext->dwClassId = nClassId;
		if (dwMode == -1)
			dwMode = nShownMode;
		ptCelContext->dwMode = dwMode;
	}
	else
		ptCelContext->dwUnitType = eType;
	switch (eType)
	{
	case UNIT_PLAYER:
	case UNIT_MONSTER:
	case UNIT_OBJECT:
	{
		*pdwArg3 = (DWORD)-1;
		hInventory = UnitGetShownInventory(ptUnit, NULL);
		ptCelContext->tUnitInfo.dwComponentToken = sgadwGfxCompCodes[ptCelContext->bComponent];
		ptCelContext->tUnitInfo.dwWClassToken = COMPOSITGetUnitWeaponClass(ptUnit, hInventory, &dwIndex, ptCelContext->dwMode, 0);
		if (!GfxUnitFindCofNode(ptUnit, ptCelContext->tUnitInfo.dwWClassToken, ptCelContext->dwMode) && !GfxUnitLoadCofNode(ptUnit, ptCelContext->tUnitInfo.dwWClassToken, ptCelContext->dwMode))
			return FALSE;
		lpbCofData = GfxUnitFindCofData(ptUnit, ptCelContext->dwMode);
		if (!lpbCofData)
			return FALSE;
		if (!UnitGetGfx(ptUnit))
			return FALSE;
		ptCelContext->tUnitInfo.dwVariantToken = GFXTOKEN_LIT;
		ptCelContext->tUnitInfo.dwUnitToken = GfxUtilGetToken(ptUnit, ptCelContext->dwUnitType, ptCelContext->dwClassId);
		ptLayer = ((GFXCOFHEADER *)lpbCofData)->atLayers;
		nLayers = ((GFXCOFHEADER *)lpbCofData)->bNumLayers;
		for (i = 0; ; ptLayer++, i++)
		{
			if (i >= nLayers)
				return FALSE;
			if (ptLayer->bComponent >= NUM_COMPONENTS)
				return FALSE;
			if (ptLayer->bComponent == ptCelContext->bComponent)
				break;
		}
		switch (eType)
		{
		case UNIT_PLAYER:
		{
			UNIT *ptItem;
			BYTE abArmor[6];

			if (ptUnit == UnitGetPlayer())
				ptCelContext->bUnitFlags |= 8;
			if (!hInventory)
			{
				ptCelContext->tUnitInfo.dwVariantToken = GFXTOKEN_LIT;
				return FALSE;
			}
			ptCelContext->tUnitInfo.dwModeToken = sgadwGfxPlrModeCodes[ptCelContext->dwMode];
			GfxUtilGetTorsoArmor(ptUnit, hInventory, eType, abArmor);
			ptItem = INVENTORYGetBodyLocItem(hInventory, ptCelContext->bComponent);
			if (COMPOSITTestSlotMember(ptCelContext->bComponent))
			{
				if (ptCelContext->dwMode != 17 && ptCelContext->dwMode != 0)
					ptCelContext->tUnitInfo.dwVariantToken = sgadwGfxArmorCodes[COMPOSITGetComponentByte(ptCelContext->bComponent, abArmor)];
				else
					ptCelContext->tUnitInfo.dwVariantToken = GFXTOKEN_LIT;
			}
			else
			{
				ptCelContext->tUnitInfo.dwVariantToken = GfxUtilWeaponToken(ptUnit, ptCelContext->bComponent);
				if (ptItem && !ptCelContext->tUnitInfo.dwVariantToken && ITEMSTestEffectsActive(ptItem))
					ptCelContext->tUnitInfo.dwVariantToken = ITEMSGetTypeAlternateGfxOrCode(ptItem);
				else if (!ptCelContext->tUnitInfo.dwVariantToken)
					ptCelContext->tUnitInfo.dwVariantToken = GFXTOKEN_LIT;
			}
			if (!ptCelContext->tUnitInfo.dwVariantToken)
				return FALSE;
			break;
		}
		case UNIT_MONSTER:
		{
			BYTE bVariation;

			dwMode = ptCelContext->dwMode;
			ptCelContext->tUnitInfo.dwModeToken = sgadwGfxMonModeCodes[dwMode];
			bVariation = GfxUtilGetVariation(ptUnit, ptLayer->bComponent);
			if (dwMode != 0 && dwMode != 12)
				ptCelContext->tUnitInfo.dwVariantToken = MonsterRandGetComponentCode(ptUnit, ptLayer->bComponent, bVariation);
			else if (MonStats2TestFlag(ptCelContext->dwClassId, 16))
				ptCelContext->tUnitInfo.dwVariantToken = MonsterRandGetComponentCode(ptUnit, ptLayer->bComponent, bVariation);
			break;
		}
		case UNIT_OBJECT:
			ptCelContext->tUnitInfo.dwModeToken = sgadwGfxObjModeCodes[ptCelContext->dwMode];
			break;
		}
		{
			DWORD dwWClass = 0;

			GfxUtilPadCodeShort(ptLayer->szWClass, (char *)&dwWClass);
			ptCelContext->tUnitInfo.dwWClassToken = dwWClass;
			if (!ptCelContext->tUnitInfo.dwComponentToken || !ptCelContext->tUnitInfo.dwUnitToken || !ptCelContext->tUnitInfo.dwWClassToken)
				return FALSE;
			if (!ptCelContext->tUnitInfo.dwModeToken)
				ptCelContext->tUnitInfo.dwModeToken = GFXTOKEN_XXX;
			if (!ptCelContext->tUnitInfo.dwVariantToken)
				ptCelContext->tUnitInfo.dwVariantToken = GFXTOKEN_LIT;
			if (ItemTblsFindItemByCode(ptCelContext->tUnitInfo.dwVariantToken, &nTokenIndex))
				*pdwArg3 = nTokenIndex;
			return TRUE;
		}
	}
	case UNIT_ITEM:
		GfxUtilItemPictureMode(ptUnit, &ptCelContext->dwMode);
		GfxUtilItemFileName(ptUnit, ptCelContext);
		return TRUE;
	case UNIT_MISSILE:
	{
		PTMISSILESTXT ptMissile;

		if (ptUnit)
		{
			ptMissile = DataTblsGetMissiles(ptUnit->dwClassId);
			if (ptMissile)
				ptCelContext->tUnitInfo.pszFileName = ptMissile->CelFile;
		}
		return TRUE;
	}
	case 6:
	{
		PTOVERLAYTXT ptOverlay;

		ptCelContext->bUnitFlags |= 2;
		ptOverlay = DataTblsGetOverlay(ptCelContext->dwOverlayClass);
		if (ptOverlay)
			ptCelContext->tUnitInfo.pszFileName = ptOverlay->Filename;
		return TRUE;
	}
	}
	return FALSE;
}

DWORD __fastcall GFXUTILUnitGetCelContext(D2CELCONTEXT *ptCelContext, UNIT *ptUnit, DWORD dwCelFile, DWORD dwDirection, DWORD dwFrame, DWORD *pdwArg6, BYTE bComponent, DWORD dwMode)
{
	ptCelContext->hCelFile = (HCELFILE)dwCelFile;
	ptCelContext->dwDirection = dwDirection;
	ptCelContext->dwFrame = dwFrame;
	ptCelContext->bComponent = bComponent;
	return sGetCelContextInfo(ptUnit, ptCelContext, pdwArg6, dwMode);
}

DWORD __fastcall GFXUTILPopSlotGetCelContext(D2CELCONTEXT *ptCelContext, DWORD dwDirection, DWORD dwFrame, int eComponent, DWORD dwMode, DWORD dwWClass, GFXCOFDATA *ptCofData, MONPOPSLOT *ptSlot, MONSTATS *ptUnused9, DWORD dwVariation)
{
	BYTE *lpbCofData;
	GFXCOFLAYER *ptCofActionData;
	DWORD nLayers, i;
	int nClassId;
	DWORD dwComponent;
	BYTE bVariation;
	DWORD dwCode;

	ptCelContext->dwFrame = dwFrame;
	ptCelContext->dwDirection = dwDirection;
	ptCelContext->bComponent = (BYTE)eComponent;
#line 994
	D2ASSERT(dwWClass);
	D2ASSERT(ptCofData);
	ptCelContext->dwClassId = ((GFXMONSLOT *)ptSlot)->nClass;
	ptCelContext->dwMode = dwMode;
	ptCelContext->dwUnitType = 1;
	ptCelContext->tUnitInfo.dwComponentToken = sgadwGfxCompCodes[ptCelContext->bComponent];
	ptCelContext->tUnitInfo.dwWClassToken = dwWClass;
	ptCelContext->tUnitInfo.dwVariantToken = GFXTOKEN_LIT;
	ptCelContext->tUnitInfo.dwUnitToken = ptUnused9->Code;
	lpbCofData = ptCofData->lpbData;
#line 1008
	D2ASSERT(lpbCofData);
	ptCofActionData = ((GFXCOFHEADER *)lpbCofData)->atLayers;
	nLayers = ((GFXCOFHEADER *)lpbCofData)->bNumLayers;
	for (i = 0; ; ptCofActionData++, i++)
	{
		if (i >= nLayers)
			return 0;
#line 1019
		D2ASSERT(ptCofActionData->bComponent < NUM_COMPONENTS);
		if (ptCofActionData->bComponent == ptCelContext->bComponent)
			break;
	}
	ptCelContext->tUnitInfo.dwModeToken = sgadwGfxMonModeCodes[ptCelContext->dwMode];
	nClassId = ptCelContext->dwClassId;
	dwComponent = ptCelContext->bComponent;
	bVariation = ((GFXMONSLOT *)ptSlot)->abVariations[dwVariation][dwComponent];
	if (ptCelContext->dwMode != 0 && ptCelContext->dwMode != 12)
		ptCelContext->tUnitInfo.dwVariantToken = MonsterRandGetClassComponentCode(nClassId, dwComponent, bVariation);
	else if (MonStats2TestFlag(nClassId, 16))
		ptCelContext->tUnitInfo.dwVariantToken = MonsterRandGetClassComponentCode(nClassId, dwComponent, bVariation);
	dwCode = 0;
	GfxUtilPadCode(ptCofActionData->szWClass, (char *)&dwCode);
	ptCelContext->tUnitInfo.dwWClassToken = dwCode;
#line 1061
	D2ASSERT(ptCelContext->tUnitInfo.dwComponentToken);
	D2ASSERT(ptCelContext->tUnitInfo.dwUnitToken);
	D2ASSERT(ptCelContext->tUnitInfo.dwWClassToken);
	if (!ptCelContext->tUnitInfo.dwVariantToken)
		ptCelContext->tUnitInfo.dwVariantToken = GFXTOKEN_XXX;
	if (!ptCelContext->tUnitInfo.dwModeToken)
		ptCelContext->tUnitInfo.dwModeToken = GFXTOKEN_XXX;
	return 1;
}

GFXCOFHEADER *__fastcall GFXUTILCofGetHeader(BYTE *lpbCofData)
{
	return (GFXCOFHEADER *)lpbCofData;
}

DWORD __fastcall GFXUTILCofHasLayerDrawMode(BYTE *lpbCofData, int eComponent)
{
	GFXCOFHEADER *ptHeader;
	DWORD dwRet;
	int i;

	if (!lpbCofData)
		return 0;
	if (eComponent >= NUM_COMPONENTS)
		return 0;
	dwRet = 0;
	ptHeader = (GFXCOFHEADER *)lpbCofData;
	lpbCofData = (BYTE *)ptHeader->atLayers;
	for (i = 0; i < ptHeader->bNumLayers; lpbCofData += sizeof(GFXCOFLAYER), i++)
	{
		if (((GFXCOFLAYER *)lpbCofData)->bComponent == eComponent)
		{
			dwRet = ((GFXCOFLAYER *)lpbCofData)->bHasDrawMode;
			break;
		}
	}
	return dwRet;
}

DWORD __fastcall GFXUTILCofTestLayerShadow(BYTE *lpbCofData, int eComponent)
{
	GFXCOFHEADER *ptHeader;
	DWORD dwRet;
	int i;

	if (!lpbCofData)
		return 0;
	if (eComponent >= NUM_COMPONENTS)
		return 0;
	dwRet = 0;
	ptHeader = (GFXCOFHEADER *)lpbCofData;
	lpbCofData = (BYTE *)ptHeader->atLayers;
	for (i = 0; i < ptHeader->bNumLayers; lpbCofData += sizeof(GFXCOFLAYER), i++)
	{
		if (((GFXCOFLAYER *)lpbCofData)->bComponent == eComponent)
		{
			dwRet = ((GFXCOFLAYER *)lpbCofData)->bShadow;
			break;
		}
	}
	return dwRet;
}

DWORD GfxUtilCofTestLayerSelect(BYTE *lpbCofData, int eComponent)	/* FIT: the word (external): inline fits as well, in 1.10 and in 1.14d */
{
	GFXCOFHEADER *ptHeader;
	DWORD dwRet;
	int i;

	if (!lpbCofData)
		return 0;
	if (eComponent >= NUM_COMPONENTS)
		return 0;
	dwRet = 0;
	ptHeader = (GFXCOFHEADER *)lpbCofData;
	lpbCofData = (BYTE *)ptHeader->atLayers;
	for (i = 0; i < ptHeader->bNumLayers; lpbCofData += sizeof(GFXCOFLAYER), i++)
	{
		if (((GFXCOFLAYER *)lpbCofData)->bComponent == eComponent)
		{
			dwRet = ((GFXCOFLAYER *)lpbCofData)->bSelectable;
			break;
		}
	}
	return dwRet;
}

BYTE *__fastcall GFXUTILCofGetFrameComponents(BYTE *lpbCofData, DWORD dwDirection, DWORD dwFrame)
{
	DWORD dwLayers, dwFrames;

	if (!lpbCofData)
		return NULL;
	dwFrames = ((GFXCOFHEADER *)lpbCofData)->bNumFrames;
	dwLayers = ((GFXCOFHEADER *)lpbCofData)->bNumLayers;
	return (BYTE *)((GFXCOFHEADER *)lpbCofData)->atLayers + dwLayers * sizeof(GFXCOFLAYER) + dwFrames + (dwDirection * dwFrames + dwFrame) * dwLayers;
}

DWORD __fastcall GFXUTILCofGetLayerDrawMode(BYTE *lpbCofData, int eComponent)
{
	GFXCOFHEADER *ptHeader;
	DWORD dwRet = 5;
	int i;

	if (lpbCofData && eComponent < NUM_COMPONENTS)
	{
		ptHeader = (GFXCOFHEADER *)lpbCofData;
		lpbCofData = (BYTE *)ptHeader->atLayers;
		for (i = 0; i < ptHeader->bNumLayers; lpbCofData += sizeof(GFXCOFLAYER), i++)
		{
			if (((GFXCOFLAYER *)lpbCofData)->bComponent == eComponent)
				return ((GFXCOFLAYER *)lpbCofData)->bDrawMode;
		}
	}
	return dwRet;
}

BOOL __fastcall GFXUTILUnitHasSets(UNIT *ptUnit)
{
	if (ptUnit && (int)ptUnit->eType >= UNIT_PLAYER && (int)ptUnit->eType <= UNIT_OBJECT)
		return TRUE;
	return FALSE;
}

BYTE __fastcall GFXUTILUnitGetModeLoaded(UNIT *ptUnit, int eComponent)
{
	GFXINFO *ptGfxInfo = (GFXINFO *)UnitGetGfx(ptUnit);

	if (!ptGfxInfo)
		return 0;
	return ptGfxInfo->atComponent[eComponent].bLoaded;
}

void __fastcall GFXUTILUnitSetModeLoaded(UNIT *ptUnit, int eComponent, BYTE bValue)
{
	GFXINFO *ptGfxInfo = (GFXINFO *)UnitGetGfx(ptUnit);

	if (ptGfxInfo)
		ptGfxInfo->atComponent[eComponent].bLoaded = bValue;
}

/* 1.09d's helper with a test in front of the call: 1.09d's bytes are the same with it, 1.10's need it (FIT in the spelling of the test: !=, > or ?:) */
static void sGFXSnapDirection(DWORD *pnDirection, DWORD nGameDirections, DWORD dwDirections)
{
	DWORD dwIndex;

	dwIndex = *pnDirection * nGameDirections >> 6;
	if (nGameDirections != dwDirections)
		dwIndex = D2CMPCelConvertDirection(dwIndex, nGameDirections, dwDirections, 0);
	*pnDirection = dwIndex * 64 / nGameDirections;
}

static __inline int sGFXGetOverlayDirections(int nClassId)
{
	PTOVERLAYTXT ptOverlay = DataTblsGetOverlay(nClassId);

	if (!ptOverlay)
		return 1;
	else
		return ptOverlay->NumDirections;
}

static __inline int sGFXGetShownDirections(UNIT *ptUnit, DWORD eType, int nClassId, int nMode)
{
	int nDirections = 1;
	PTMONSTATS2TXT ptMonStats2;
	PTMISSILESTXT ptMissile;
	GFXCLASSSETS *ptSets;

	if (nMode >= 0)
	{
		switch (eType)
		{
		case UNIT_PLAYER:
			if (!sgdwNeedPlayDisc && ptUnit == UnitGetPlayer())
				nDirections = 16;
			else
				nDirections = 8;
			break;
		case UNIT_MONSTER:
			ptMonStats2 = MonStatsGetMonStats2(nClassId);
			if (ptMonStats2)
			{
				nDirections = (&ptMonStats2->dDT)[nMode];
				if (nDirections == 8)
				{
					ptSets = GfxGetMonsterClassSets(nClassId);
					if (ptSets && !ptSets->adwLoaded[nMode])
						nDirections = 4;
				}
			}
			break;
		case UNIT_OBJECT:
		case UNIT_ITEM:
			nDirections = 1;
			break;
		case UNIT_MISSILE:
			ptMissile = DataTblsGetMissiles(nClassId);
			if (ptMissile)
				nDirections = ptMissile->NumDirections;
			break;
		case 6:
			nDirections = sGFXGetOverlayDirections(nClassId);
			break;
		}
	}
	return nDirections;
}

static void sGFXSetDeathDirection(DWORD dwDirection, BOOL fConvertDirection, UNIT *ptUnit, DWORD dwDirections, DWORD dwGameDirections)
{
	DWORD eShownType;
	int nShownClass;
	int nShownMode;

	if (!fConvertDirection)
		return;
	eShownType = UnitGetType(ptUnit);
	nShownClass = UnitGetClass(ptUnit);
	nShownMode = UnitGetAnimMode(ptUnit);
#line 1340
	SkillsClearFlagIfMatched(ptUnit, &eShownType, &nShownClass, &nShownMode, D2_THIS_FILE, __LINE__);
	switch (eShownType)
	{
	case UNIT_PLAYER:
		if ((nShownMode == 0 || nShownMode == 17) && dwDirections != dwGameDirections)
			PathSetFacingImmediate(ptUnit->ptPath, dwDirection);
		break;
	case UNIT_MONSTER:
		if ((nShownMode == 0 || nShownMode == 12) && dwDirections != dwGameDirections)
			PathSetFacingImmediate(ptUnit->ptPath, dwDirection);
		break;
	}
}

void __fastcall GFXUTILUnitFindFrame(UNIT *ptUnit, DWORD eType, int nClassId, int nMode, DWORD *pdwDirection, DWORD *pdwFrame, DWORD *pdwNumDirections, DWORD dwDirections, BOOL fConvertDirection)
{
	if (*pdwDirection >= 64)
	{
		*pdwNumDirections = 1;
		*pdwFrame = 0;
		return;
	}
	*pdwNumDirections = sGFXGetShownDirections(ptUnit, eType, nClassId, nMode);
	if (fConvertDirection)
	{
		if (dwDirections == 8)
		{
			if (*pdwNumDirections == 4)
				sGFXSnapDirection(pdwDirection, 8, *pdwNumDirections);
		}
		else if (dwDirections == 16 && *pdwNumDirections == 8)
			sGFXSnapDirection(pdwDirection, 16, *pdwNumDirections);
		sGFXSetDeathDirection(*pdwDirection, fConvertDirection, ptUnit, *pdwNumDirections, dwDirections);
	}
	*pdwFrame = D2CMPCelGetDirectionIndex(*pdwDirection, dwDirections);
}

int __fastcall GFXUTILUnitCountComponentCels(UNIT *ptUnit, GFXCOFHEADER *ptCofHeader, BYTE *lpbCompByte, int *pnMax, DWORD dwDirection, DWORD dwFrame)
{
	D2CELCONTEXT tCelContext;
	DWORD dwOut;
	int nCount, i, j, eComponent, nY;

	nCount = 0;
	for (i = 0; i < ptCofHeader->bNumLayers; i++)
	{
		eComponent = lpbCompByte[i];
#line 1437
		D2ASSERT(eComponent < NUM_COMPONENTS);
		for (j = 0; j < (int)(sizeof(tCelContext) / sizeof(DWORD)); j++)
			((DWORD *)&tCelContext)[j] = 0;
		tCelContext.hCelFile = NULL;
		tCelContext.dwDirection = dwDirection;
		tCelContext.dwFrame = dwFrame;
		tCelContext.bComponent = (BYTE)eComponent;
		if (sGetCelContextInfo(ptUnit, &tCelContext, &dwOut, -1) && D2CMPSpriteCacheGetContextCel(&tCelContext, 0, 1) && tCelContext.hCel)
		{
			nY = D2CMPCelGetOffsetY(tCelContext.hCel);
			nY -= ScrollGetOffsetY();
			nY += UnitGetScreenY(ptUnit);
			if (nY > *pnMax)
				*pnMax = nY;
			nCount++;
		}
	}
	return nCount;
}

BOOL __fastcall GFXUTILUnitGetOwnDrawMode(UNIT *ptUnit, int eComponent, int *pnDrawMode, DWORD dwIndex)
{
	ITEMSTXT *ptStats;
	DWORD eType;
	INVENTORY *hInventory;
	UNIT *hNode;
	UNIT *hItem;
	int nValue;

	eType = UnitGetShownType(ptUnit);
	switch (eType)
	{
	case UNIT_PLAYER:
		if (StatsUnitGetValue(ptUnit, 181, 0))
		{
			*pnDrawMode = 1;
			return TRUE;
		}
		break;
	case UNIT_MONSTER:
		nValue = StatsUnitGetValue(ptUnit, 181, 0);
		if (nValue > 0)
		{
			if (nValue > 15)
			{
				if (!ptUnit->ptInventory)
					return FALSE;
				for (hNode = INVENTORYGetCategoryListHead(ptUnit->ptInventory); hNode; hNode = INVENTORYNodeGetNext(hNode))
				{
					hItem = INVENTORYNodeGetKeyA(hNode);
#line 1510
					if (hItem && ITEMSDataTestFlags(hItem, 4194304))
					{
						*pnDrawMode = 1;
						return TRUE;
					}
				}
				return FALSE;
			}
			*pnDrawMode = 1;
			return TRUE;
		}
		break;
	}
	if (dwIndex != -1)
	{
		ptStats = ItemTblsGetItemStats(dwIndex);
		if (ptStats && ptStats->transparent)
		{
			*pnDrawMode = ptStats->transtbl;
			return TRUE;
		}
	}
	if (eType == UNIT_PLAYER)
	{
		hInventory = UnitGetShownInventory(ptUnit, NULL);
		if (!hInventory)
			return FALSE;
		switch (eComponent)
		{
		case 5:
			hItem = INVENTORYGetBodyLocItem(hInventory, 5);
#line 1553
			if (hItem && ITEMSDataTestFlags(hItem, 4194304))
			{
				*pnDrawMode = 1;
				return TRUE;
			}
			break;
		case 6:
			hItem = INVENTORYGetBodyLocItem(hInventory, 6);
#line 1564
			if (hItem && ITEMSDataTestFlags(hItem, 4194304))
			{
				*pnDrawMode = 1;
				return TRUE;
			}
			break;
		case 7:
			hItem = INVENTORYGetBodyLocItem(hInventory, 7);
#line 1575
			if (hItem && ITEMSDataTestFlags(hItem, 4194304))
			{
				*pnDrawMode = 2;
				return TRUE;
			}
			break;
		}
	}
	return FALSE;
}

BYTE *__fastcall GFXUTILUnitGetComponentColors(UNIT *ptUnit, int eComponent, BYTE *pbShift)
{
	INVENTORY *hInventory;
	UNIT *ptItem;
	BYTE *pbColors;
	BYTE bTransform;

	if (eComponent >= NUM_COMPONENTS)
		return pbShift;
	if (!ptUnit || UnitGetShownType(ptUnit) != UNIT_PLAYER)
		return pbShift;
	hInventory = UnitGetShownInventory(ptUnit, NULL);
	if (!hInventory)
		return pbShift;
	ptItem = INVENTORYGetBodyLocItem(hInventory, eComponent);
	if (!ptItem)
	{
		if (eComponent == 1 || !COMPOSITTestSlotMember(eComponent))
			return pbShift;
		ptItem = INVENTORYGetBodyLocItem(hInventory, 1);
	}
	if (!ptItem)
		return pbShift;
#line 1622
	if (ITEMSDataTestFlags(ptItem, 256))
		return pbShift;
#line 1623
	if (ITEMSDataTestFlags(ptItem, 16384))
		return pbShift;
	if (ITEMSGetTypeAlternateGfxOrCode(ptItem) == GFXTOKEN_LIT)
		return NULL;
	pbColors = ITEMSGetColorTransform(ptUnit, ptItem, &bTransform, 0);
	if (pbColors)
		return pbColors;
	return pbShift;
}

DWORD __fastcall GFXUTILUnitTestComponentSelect(UNIT *ptUnit, int eComponent)
{
	int nX = 0;
	int nY = 0;
	DWORD dwIndex;
	DWORD dwKey;
	BYTE *lpbCofData;

	if (D2GfxGetPerspective())
	{
		D2GfxScaleProjectPoint(UnitGetXFixed(ptUnit), UnitGetYFixed(ptUnit), 0, &nX, &nY);
		switch (ScrollGetSplit())
		{
		case 1:
			nX -= gnScreenWidth / 4;
			break;
		case 2:
			nX += gnScreenWidth / 4;
			break;
		}
	}
	else
	{
		nX = UnitGetScreenX(ptUnit) - ScrollGetOffsetX();
		nY = UnitGetScreenY(ptUnit) - ScrollGetOffsetY();
	}
	if (!GfxUnitTestOnScreen(ptUnit, nX, nY, 0, FALSE))
		return 0;
	dwKey = COMPOSITGetUnitWeaponClass(ptUnit, UnitGetShownInventory(ptUnit, NULL), &dwIndex, (DWORD)-1, 1);
	if (!GfxUnitFindCofNode(ptUnit, dwKey, -1) && !GfxUnitLoadCofNode(ptUnit, dwKey, -1))
		return 0;
	lpbCofData = GfxUnitFindCofData(ptUnit, UnitGetShownMode(ptUnit));
	if (!lpbCofData)
		return 0;
	if (eComponent >= NUM_COMPONENTS)
		return 0;
	return GfxUtilCofTestLayerSelect(lpbCofData, eComponent);
}

DWORD __fastcall GFXUTILGetOverlayAnimLength(UNIT *ptUnit, GFXOVERLAY *ptOverlay)
{
	D2CELCONTEXT tCelContext;
	DWORD dwOut;
	DWORD dwFrame, dwDirection;
	int i;

	for (i = 0; i < (int)(sizeof(tCelContext) / sizeof(DWORD)); i++)
		((DWORD *)&tCelContext)[i] = 0;
	tCelContext.dwOverlayClass = ptOverlay->eClass;
	dwFrame = ptOverlay->nAnimPos;
	dwDirection = UnitGetPathFlagByte(ptUnit);
	tCelContext.hCelFile = NULL;
	tCelContext.dwDirection = dwDirection;
	tCelContext.dwFrame = dwFrame;
	tCelContext.bComponent = 1;
	if (!sGetCelContextInfo(NULL, &tCelContext, &dwOut, -1))
		return 1;
	if (!D2CMPSpriteCacheGetContextCel(&tCelContext, 0, 1))
		return 1;
	return tCelContext.dwCelsPerDirection << 8;
}

static __inline void GfxUtilPadCodeShort(const char *pszFrom, char *pcTo)
{
	if (!pszFrom[0])
	{
		pcTo[0] = ' ';
		pcTo[1] = ' ';
		pcTo[2] = ' ';
		pcTo[3] = ' ';
		return;
	}
	pcTo[0] = pszFrom[0];
	if (!pszFrom[1])
	{
		pcTo[1] = ' ';
		pcTo[2] = ' ';
		pcTo[3] = ' ';
		return;
	}
	pcTo[1] = pszFrom[1];
	if (!pszFrom[2])
	{
		pcTo[2] = ' ';
		pcTo[3] = ' ';
		return;
	}
	pcTo[2] = pszFrom[2];
	pcTo[3] = ' ';
}

void __fastcall GfxUtilPadCode(const char *pszFrom, char *pcTo)
{
	if (!pszFrom[0])
	{
		pcTo[0] = ' ';
		pcTo[1] = ' ';
		pcTo[2] = ' ';
		pcTo[3] = ' ';
	}
	else
	{
		pcTo[0] = pszFrom[0];
		if (!pszFrom[1])
		{
			pcTo[1] = ' ';
			pcTo[2] = ' ';
			pcTo[3] = ' ';
		}
		else
		{
			pcTo[1] = pszFrom[1];
			if (!pszFrom[2])
			{
				pcTo[2] = ' ';
				pcTo[3] = ' ';
			}
			else
			{
				pcTo[2] = pszFrom[2];
				pcTo[3] = ' ';
			}
		}
	}
}
