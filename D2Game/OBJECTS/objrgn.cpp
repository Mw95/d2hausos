#define D2_THIS_FILE "C:\\Projects\\Diablo2\\Source\\D2Game\\OBJECTS\\objrgn.cpp"
#include "../D2game.h"
#include "D2Macros.h"
#include "../GAME/Event.h"
#include "../GAME/SCmd.h"
#include "objrgn.h"
#include "../UNIT/Party.h"
#include "../UNIT/PlayerList.h"
#include "../UNIT/SUnit.h"

#define OBJRGN_MONCLASS_UNSET	575
#define OBJRGN_MONCLASS_DEFAULT	234

#line 30
DWORD __fastcall ObjectRgnCreate(GAME *ptGame  )
{
	OBJREGION *ptRegion;
	OBJRGNLEVEL *ptLevel;
	MISSLEVELDATA *ptLevelTxt;
	SHRINESTXT *ptShrine;
	DWORD dwSeed;
	int anCount[8];
	int nShrines;
	int nLevelId;
	int i, j;

#line 40
	D2ASSERT(ptGame != NULL);
#line 41
	ptRegion = (OBJREGION *)D2ALLOCPOOL(ptGame->pMemPool, sizeof(OBJREGION));
	ptGame->ptObjRegion = ptRegion;
	D2CommonSeedInit(&ptRegion->tSeed);
	dwSeed = D2CommonSeedNext(&ptGame->ptAct[NUM_ACTS]);
	D2CommonSeedSet(&ptRegion->tSeed, dwSeed);
	ptRegion->ptLevels[0] = NULL;
	ptRegion->ptNodes = NULL;
	for (nLevelId = 1; nLevelId < OBJRGN_NUM_LEVELS; nLevelId++)
	{
#line 53
		ptLevel = (OBJRGNLEVEL *)D2ALLOCPOOL(ptGame->pMemPool, sizeof(OBJRGNLEVEL));
		ptLevelTxt = (MISSLEVELDATA *)D2CommonLvlTblsGetLevelData(nLevelId);
		for (i = 0; i < (int)(sizeof(OBJRGNLEVEL) / sizeof(DWORD)); i++)
			((DWORD *)ptLevel)[i] = 0;
		ptLevel->nMonClass = OBJRGN_MONCLASS_UNSET;
		ptLevel->bAct = ptLevelTxt->Act;
		ptLevel->nRooms = 2147483647;
		ptRegion->ptLevels[nLevelId] = ptLevel;
	}

	nShrines = D2CommonObjTblsGetShrineCount();
	for (i = 0; i < 8; i++)
		anCount[i] = 0;
	for (j = 0; j < nShrines; j++)
	{
		BYTE bClass;

		ptShrine = (SHRINESTXT *)D2CommonObjTblsGetShrine(j);
		bClass = ptShrine->effectclass;
		if (bClass < 8)
			anCount[bClass]++;
	}

	memset(ptRegion->field_1fc, 0, (50) * sizeof(ptRegion->field_1fc[0]));
	memset(ptRegion->tShrinePop.apnShrineIds, 0, sizeof(ptRegion->tShrinePop.apnShrineIds));
	for (i = 0; i < 8; i++)
	{
		if (anCount[i] > 0)
		{
#line 83
			ptRegion->tShrinePop.apnShrineIds[i] = (int *)D2ALLOCPOOL(ptGame->pMemPool, anCount[i] * sizeof(int));
			memset(ptRegion->tShrinePop.apnShrineIds[i], 0, anCount[i] * sizeof(int));
		}
		ptRegion->tShrinePop.NumShrineSubTypes[i] = 0;
	}
	for (j = 0; j < nShrines; j++)
	{
		BYTE bClass;

		ptShrine = (SHRINESTXT *)D2CommonObjTblsGetShrine(j);
		bClass = ptShrine->effectclass;
		if (bClass < 8)
		{
			ptRegion->tShrinePop.apnShrineIds[bClass][ptRegion->tShrinePop.NumShrineSubTypes[bClass]] = j;
			ptRegion->tShrinePop.NumShrineSubTypes[bClass]++;
		}
	}
	return dwSeed;
}

void __fastcall ObjectRgnFree(GAME *ptGame  )
{
	OBJREGION *ptRegion;
	OBJRGNNODE *ptNode;
	OBJRGNNODE *ptNext;
	int i;

#line 181
	D2ASSERT(ptGame != NULL);
	ptRegion = ptGame->ptObjRegion;
	if (!ptRegion)
		return;
	ptNode = ptRegion->ptNodes;
	while (ptNode)
	{
		ptNext = ptNode->ptNext;
#line 192
		D2FREEPOOL(ptGame->pMemPool, ptNode);
		ptNode = ptNext;
	}
	ptRegion->ptNodes = NULL;
	for (i = 1; i < OBJRGN_NUM_LEVELS; i++)
	{
#line 225
		D2FREEPOOL(ptGame->pMemPool, ptRegion->ptLevels[i]);
	}
	for (i = 0; i < 8; i++)
	{
		if (ptRegion->tShrinePop.apnShrineIds[i])
		{
#line 231
			D2FREEPOOL(ptGame->pMemPool, ptRegion->tShrinePop.apnShrineIds[i]);
		}
	}
#line 235
	D2FREEPOOL(ptGame->pMemPool, ptGame->ptObjRegion);
}

OBJRGNLEVEL * __fastcall ObjectRgnGetLevel(GAME *ptGame, int nLevelId)
{
	return ptGame->ptObjRegion->ptLevels[nLevelId];
}

D2SEED * __fastcall ObjectRgnGetSeed(GAME *ptGame, GAMEROOM *hRoom)
{
	return &ptGame->ptObjRegion->tSeed;
}

SHRINEPOP * __fastcall ObjectRgnGetShrinePop(GAME *ptGame)
{
	return &ptGame->ptObjRegion->tShrinePop;
}

void __fastcall ObjectRgnAddNode(GAME *ptGame, UNIT *hPlayer, GAMEROOM *hRoom)
{
	OBJREGION *ptRegion;
	OBJRGNNODE *ptNode;

	ptRegion = ptGame->ptObjRegion;
#line 374
	ptNode = (OBJRGNNODE *)D2ALLOCPOOL(ptGame->pMemPool, sizeof(OBJRGNNODE));
	ptNode->nX = D2CommonUnitGetX(hPlayer);
	ptNode->nY = D2CommonUnitGetY(hPlayer);
	ptNode->hRoom = hRoom;
	ptNode->ptNext = ptRegion->ptNodes;
	ptRegion->ptNodes = ptNode;
}

void __fastcall ObjectRgnInitObject(OBJINIT *ptInit)
{
	OBJREGION *ptRegion;
	OBJRGNNODE *ptNode;
	GAMEROOM *hRoom;
	MISSOBJECTSTXT *ptObjectsTxt;

	ptRegion = ptInit->ptGame->ptObjRegion;
	for (ptNode = ptRegion->ptNodes; ptNode; ptNode = ptNode->ptNext)
	{
		hRoom = ptInit->hRoom;
		if (ptNode->hRoom == hRoom)
			goto lFound;
		if (hRoom && ptNode->nX >= hRoom->tRect.nX && ptNode->nX < hRoom->tRect.nX + hRoom->tRect.nWidth && ptNode->nY >= hRoom->tRect.nY && ptNode->nY < hRoom->tRect.nY + hRoom->tRect.nHeight)
			goto lFound;
	}
	if (D2CommonDungeonRoomIsTown(ptInit->hRoom))
		D2CommonUnitSetMode(ptInit->hObject, 2);
	return;
lFound:
	if (!ptInit->hObject->dwMode)
	{
		D2CommonUnitSetMode(ptInit->hObject, 1);
		ptObjectsTxt = (MISSOBJECTSTXT *)D2CommonObjTblsGetObject(ptInit->hObject->dwClassId);
		EventAdd(ptInit->ptGame, ptInit->hObject, 1, ptInit->ptGame->nFrame + ((DWORD)ptObjectsTxt->FrameCnt[1] >> 8));
	}
#line 410
	D2FREEPOOL(ptInit->ptGame->pMemPool, ptNode);
	ptRegion->ptNodes = NULL;
}

BYTE __fastcall ObjectRgnSpotsFull(GAME *ptGame, int nLevelId)
{
	OBJRGNLEVEL *ptLevel;

	ptLevel = ptGame->ptObjRegion->ptLevels[nLevelId];
	if (ptLevel->nSpots == 4 || ptLevel->nSpots > ptLevel->nRooms / 8)
		return TRUE;
	return FALSE;
}

BYTE __fastcall ObjectRgnLevelPopulated(GAME *ptGame, int nLevelId)
{
	OBJRGNLEVEL *ptLevel;

	ptLevel = ptGame->ptObjRegion->ptLevels[nLevelId];
	if (ptLevel->nRooms > 0 && ptLevel->nRoomsPopulated * 128 / ptLevel->nRooms > 96 && !ptLevel->field_10)
		return TRUE;
	return FALSE;
}

BYTE __fastcall ObjectRgnTestOrientedSpotsFull(GAME *ptGame, int nLevelId)
{
	OBJRGNLEVEL *ptLevel;

	ptLevel = ptGame->ptObjRegion->ptLevels[nLevelId];
	if (ptLevel->nSpots2 == 10 || ptLevel->nSpots2 > ptLevel->nRooms / 8)
		return TRUE;
	return FALSE;
}
void __fastcall ObjectRgnCount(GAME *ptGame, int nLevelId)
{
	ptGame->ptObjRegion->ptLevels[nLevelId]->field_10++;
}

BYTE __fastcall ObjectRgnSpotIsFar(GAME *ptGame, int nLevelId, int nX, int nY)
{
	OBJRGNLEVEL *ptLevel;
	int nDist;
	int i;

	ptLevel = ptGame->ptObjRegion->ptLevels[nLevelId];
	for (i = 0; i < ptLevel->nSpots; i++)
	{
		nDist = ptLevel->atSpots[i].nX - nX;
		if (nDist < 0)
			nDist = -nDist;
		if (nDist < 100)
			return FALSE;
		nDist = ptLevel->atSpots[i].nY - nY;
		if (nDist < 0)
			nDist = -nDist;
		if (nDist < 100)
			return FALSE;
	}
	return TRUE;
}
void __fastcall ObjectRgnAddSpot(GAME *ptGame, int nLevelId, int nX, int nY)
{
	OBJRGNLEVEL *ptLevel;

	ptLevel = ptGame->ptObjRegion->ptLevels[nLevelId];
	if (ptLevel->nSpots < 4)
	{
		ptLevel->atSpots[ptLevel->nSpots].nX = nX;
		ptLevel->atSpots[ptLevel->nSpots].nY = nY;
		ptLevel->nSpots++;
	}
}

BYTE __fastcall ObjectRgnIsOrientedSpotFar(GAME *ptGame, int nLevelId, int nX, int nY)
{
	OBJRGNLEVEL *ptLevel;
	int nDist;
	int i;

	ptLevel = ptGame->ptObjRegion->ptLevels[nLevelId];
	for (i = 0; i < ptLevel->nSpots2; i++)
	{
		nDist = ptLevel->atSpots2[i].nX - nX;
		if (nDist < 0)
			nDist = -nDist;
		if (nDist < 50)
			return FALSE;
		nDist = ptLevel->atSpots2[i].nY - nY;
		if (nDist < 0)
			nDist = -nDist;
		if (nDist < 50)
			return FALSE;
	}
	return TRUE;
}
void __fastcall ObjectRgnAddOrientedSpot(GAME *ptGame, int nLevelId, int nX, int nY)
{
	OBJRGNLEVEL *ptLevel;

	ptLevel = ptGame->ptObjRegion->ptLevels[nLevelId];
	if (ptLevel->nSpots2 < 10)
	{
		ptLevel->atSpots2[ptLevel->nSpots2].nX = nX;
		ptLevel->atSpots2[ptLevel->nSpots2].nY = nY;
		ptLevel->nSpots2++;
	}
}

int __fastcall ObjectRgnGetMonClass(OBJOPERATE *pObjectParam)
{
	int nActBase1;
	int nActBase2;
	int anBase[6];
	int *pnBase;
	OBJRGNLEVEL *ptLevel;
	MONREGION *ptMonRegion;
	GAME *ptGame;
	int nLevelId;
	int nSlots;
	int i, j;
	BYTE bAct;

	nLevelId = D2CommonDungeonRoomGetLevelId(D2CommonUnitGetPathRoom(pObjectParam->hObject));
	bAct = D2CommonGetActNum(nLevelId);
	ptGame = pObjectParam->ptGame;
	ptLevel = ptGame->ptObjRegion->ptLevels[nLevelId];
	if (ptLevel->nMonClass == OBJRGN_MONCLASS_UNSET)
	{
		nActBase1 = 5;
		nActBase2 = 96;
		anBase[0] = 0;
		anBase[1] = 170;
		anBase[2] = 274;
		anBase[3] = 379;
		anBase[4] = 383;
		anBase[5] = 387;
		pnBase = &nActBase1;
		if (bAct == 1)
			pnBase = &nActBase2;
		ptMonRegion = (MONREGION *)D2CommonMonsterRegionArrayGetDword(&ptGame->pMonRegions, nLevelId);
		ptLevel->nMonClass = OBJRGN_MONCLASS_DEFAULT;
		nSlots = ptMonRegion->bNumLevelSlots;
		for (i = 0; i < nSlots; i++)
		{
			for (j = 0; j < 1; j++)
			{
				if (ptMonRegion->atSlots[i].nClass >= pnBase[j] && ptMonRegion->atSlots[i].nClass < pnBase[j] + 5)
					return ptLevel->nMonClass = pnBase[j];
			}
			for (j = 0; j < 6; j++)
			{
				if (ptMonRegion->atSlots[i].nClass >= anBase[j] && ptMonRegion->atSlots[i].nClass < anBase[j] + 4)
					return ptLevel->nMonClass = anBase[j];
			}
		}
	}
	return ptLevel->nMonClass;
}
