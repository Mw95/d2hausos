/* The statement logic of ObjectRgnCreate and the functions without a caller follows redivivus (https://github.com/jaenster/redivivus), MIT License, Copyright (c) 2026 the Redivivus contributors; licence text: LICENSE-redivivus. */
#define D2_THIS_FILE "C:\\projects\\D2\\head\\Diablo2\\Source\\D2Game\\OBJECTS\\objrgn.cpp"
#include "../D2game.h"
#include "D2Macros.h"
#include "../GAME/Event.h"
#include "../GAME/Game.h"
#include "../GAME/SCmd.h"
#include "objrgn.h"

#define OBJRGN_MONCLASS_DEFAULT	234

DWORD __fastcall ObjectRgnCreate(GAME *ptGame  )
{
	OBJREGION *ptRegion;
	OBJRGNLEVEL *ptLevel;
	LEVELDATAREC *ptLevelTxt;
	SHRINESTXT *ptShrine;
	DWORD dwSeed;
	int anCount[8];
	int nShrines;
	int nLevelId;
	int i, j;

#line 41
	D2ASSERT(ptGame != NULL);
#line 42
	ptRegion = (OBJREGION *)D2ALLOCPOOL(ptGame->pMemPool, sizeof(OBJREGION));
	ptGame->ptObjRegion = ptRegion;
	SeedInit(&ptRegion->tSeed);
	dwSeed = SeedStep(&ptGame->tSeed);
	SeedSet(&ptRegion->tSeed, dwSeed);
	ptRegion->ptLevels[0] = NULL;
	ptRegion->ptNodes = NULL;
	for (nLevelId = 1; nLevelId < sgptDataTables->nLevelData; nLevelId++)
	{
#line 54
		ptLevel = (OBJRGNLEVEL *)D2ALLOCPOOL(ptGame->pMemPool, sizeof(OBJRGNLEVEL));
		ptLevelTxt = LvlTblsGetLevelData(nLevelId);
		memset(ptLevel, 0, sizeof(OBJRGNLEVEL));
		ptLevel->nMonClass = -1;
		ptLevel->bAct = ptLevelTxt->Act;
		ptLevel->nRooms = 2147483647;
		ptRegion->ptLevels[nLevelId] = ptLevel;
	}

	nShrines = ObjTblsGetShrineCount();
	memset(anCount, 0, sizeof(anCount));
	for (j = 0; j < nShrines; j++)
	{
		BYTE bClass;

		ptShrine = ObjTblsGetShrine(j);
		bClass = ptShrine->effectclass;
		if (bClass < 8)
			anCount[bClass]++;
	}

	memset(ptRegion->awTypes, 0, sizeof(ptRegion->awTypes));
	memset(ptRegion->tShrinePop.apnShrineIds, 0, sizeof(ptRegion->tShrinePop.apnShrineIds));
	for (i = 0; i < 8; i++)
	{
		if (anCount[i] > 0)
		{
#line 84
			ptRegion->tShrinePop.apnShrineIds[i] = (int *)D2ALLOCPOOL(ptGame->pMemPool, anCount[i] * sizeof(int));
			memset(ptRegion->tShrinePop.apnShrineIds[i], 0, anCount[i] * sizeof(int));
		}
		ptRegion->tShrinePop.NumShrineSubTypes[i] = 0;
	}
	for (j = 0; j < nShrines; j++)
	{
		BYTE bClass;

		ptShrine = ObjTblsGetShrine(j);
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

#line 182
	D2ASSERT(ptGame != NULL);
	ptRegion = ptGame->ptObjRegion;
	if (ptRegion == NULL)
		return;
	ptNode = ptRegion->ptNodes;
	while (ptNode)
	{
		ptNext = ptNode->ptNext;
#line 193
		D2FREEPOOL(ptGame->pMemPool, ptNode);
		ptNode = ptNext;
	}
	ptRegion->ptNodes = NULL;
	for (i = 1; i < sgptDataTables->nLevelData; i++)
	{
#line 226
		D2FREEPOOL(ptGame->pMemPool, ptRegion->ptLevels[i]);
	}
	for (i = 0; i < 8; i++)
	{
		if (ptRegion->tShrinePop.apnShrineIds[i])
		{
#line 232
			D2FREEPOOL(ptGame->pMemPool, ptRegion->tShrinePop.apnShrineIds[i]);
		}
	}
#line 236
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

/* STAND-IN: dead function: no caller in 1.10, dropped by the link; 1.14d still has it here (00546fc0): the only user of awTypes */
void __fastcall ObjectRgnCountType(GAME *ptGame, DWORD dwType)
{
	if (dwType < 100)
		ptGame->ptObjRegion->awTypes[dwType]++;
}

/* STAND-IN: dead function: no caller in 1.10, dropped by the link; 1.14d still has it here (00546fe0, 00546ff0, 00547080): the assert lines of the file are the same in both */
void __fastcall ObjectRgnSendChatEach(CLIENT *ptClient, void *pArg)
{
	SCmdSendChat(ptClient, *(SCMDCHATDATA **)pArg);
}

static void ObjectRgnSendChat(GAME *ptGame, const char *szText)
{
	SCMDCHATDATA tChat;
	SCMDCHATDATA *ptChat;

	tChat.szName[0] = 0;
	tChat.bLevel = 0;
	strcpy((char *)tChat.bCustomText, szText);
	tChat.bColor = 0;
	tChat.bCmd = 38;
	tChat.dwId = 0;
	tChat.bType = 2;
	tChat.bKind = 1;
	ptChat = &tChat;
	GameForEachClient(ptGame, ObjectRgnSendChatEach, &ptChat);
}

void __fastcall ObjectRgnSendCounts(GAME *ptGame)
{
	OBJREGION *ptRegion;
	char szText[128];
	int i;

	ptRegion = ptGame->ptObjRegion;
	for (i = 1; i < 97; i++)
	{
		if (ptRegion->awTypes[i])
		{
			wsprintf(szText, "Attempted to place group %d %d times\n", i, ptRegion->awTypes[i]);
			ObjectRgnSendChat(ptGame, szText);
		}
	}
	wsprintf(szText, "%d Rooms where we wanted to place - no group beat the odds\n", ptRegion->awTypes[98]);
	ObjectRgnSendChat(ptGame, szText);
	wsprintf(szText, "%d rooms tried to place 1+ group(s); %d rooms w/no objs\n", ptRegion->awTypes[97], ptRegion->awTypes[0]);
	ObjectRgnSendChat(ptGame, szText);
}

void __fastcall ObjectRgnAddNode(GAME *ptGame, UNIT *hPlayer, GAMEROOM *hRoom)
{
	OBJREGION *ptRegion;
	OBJRGNNODE *ptNode;

	ptRegion = ptGame->ptObjRegion;
#line 375
	ptNode = (OBJRGNNODE *)D2ALLOCPOOL(ptGame->pMemPool, sizeof(OBJRGNNODE));
	ptNode->nX = UnitReadX(hPlayer);
	ptNode->nY = UnitReadY(hPlayer);
	ptNode->hRoom = hRoom;
	ptNode->ptNext = ptRegion->ptNodes;
	ptRegion->ptNodes = ptNode;
}

void __fastcall ObjectRgnInitObject(OBJINIT *ptInit)
{
	OBJREGION *ptRegion;
	OBJRGNNODE *ptNode;
	GAMEROOM *hRoom;
	OBJECTSTXT *ptObjectsTxt;

	ptRegion = ptInit->ptGame->ptObjRegion;
	for (ptNode = ptRegion->ptNodes; ptNode; ptNode = ptNode->ptNext)
	{
		hRoom = ptInit->hRoom;
		if (ptNode->hRoom == hRoom)
			goto lFound;
		if (hRoom && ptNode->nX >= hRoom->tRect.nX && ptNode->nX < hRoom->tRect.nX + hRoom->tRect.nWidth && ptNode->nY >= hRoom->tRect.nY && ptNode->nY < hRoom->tRect.nY + hRoom->tRect.nHeight)
			goto lFound;
	}
	if (DungeonRoomIsTown(ptInit->hRoom))
		UnitSetMode(ptInit->hObject, 2);
	return;
lFound:
	if (!UnitGetMode(ptInit->hObject))
	{
		UnitSetMode(ptInit->hObject, 1);
		ptObjectsTxt = ObjTblsGetObject(UnitGetClass(ptInit->hObject));
		EventAdd(ptInit->ptGame, ptInit->hObject, EVENT_MODEEND, ptInit->ptGame->nFrame + ((DWORD)ptObjectsTxt->FrameCnt[1] >> 8), 0, 0);
	}
#line 411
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
	if (ptLevel->nRooms > 0 && ptLevel->nRoomsPopulated * 128 / ptLevel->nRooms > 96 && !ptLevel->nHealthShrines)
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
	ptGame->ptObjRegion->ptLevels[nLevelId]->nHealthShrines++;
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

	nLevelId = DungeonRoomGetLevelId(UnitGetPathRoom(pObjectParam->hObject));
	bAct = DrlgGetActNum(nLevelId);
	ptGame = pObjectParam->ptGame;
	ptLevel = ptGame->ptObjRegion->ptLevels[nLevelId];
	if (ptLevel->nMonClass < 0 || ptLevel->nMonClass >= sgptDataTables->nMonsterStats)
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
		ptMonRegion = MonsterRegionGet(ptGame->aptMonRegions, nLevelId);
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
