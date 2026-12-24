#ifndef D2RE_D2GAME_ITEMS_H
#define D2RE_D2GAME_ITEMS_H

#include "../D2game.h"

void __fastcall ITEMSInitUnit(UNIT *hItem, GAME *ptGame, DWORD dwUnitId, DWORD dwUnused);
GAMEROOM *__fastcall ITEMSFindDropSpot(GAMEROOM *hRoom, COLPOINT *ptCoord, COLPOINT *ptSpawn, int nSize);
int __fastcall ITEMSChooseArmor(GAME *ptGame, D2SEED *ptSeed, int nLevelId, int nType, BOOL fNoRarity);
int __fastcall ITEMSChooseWeapon(GAME *ptGame, D2SEED *ptSeed, int nLevelId, int nType, BOOL fNoRarity);
int __fastcall ITEMSChooseOtherItem(GAME *ptGame, D2SEED *ptSeed, int nLevelId, int nType, BOOL fNoRarity, BOOL fType28);
BOOL __fastcall ITEMSApplyQuality(GAME *ptGame, UNIT **phItem, ITEMCREATE *ptCreate);
BOOL __fastcall ITEMSInitStats(GAME *ptGame, UNIT **phItem, ITEMCREATE *ptCreate, BOOL fQuality);
UNIT *__fastcall ITEMSCreateFromRecord(GAME *ptGame, ITEMCREATE *ptCreate, BOOL fSeeds);
UNIT *__fastcall ITEMSDropRandom(GAME *ptGame, GAMEROOM *hRoom, COLPOINT *ptCoord, ITEMCREATE *ptCreateOut);
UNIT *__fastcall ITEMSDropGold(GAME *ptGame, GAMEROOM *hRoom, COLPOINT *ptCoord);
UNIT *__fastcall ITEMSDropArmor(GAME *ptGame, GAMEROOM *hRoom, COLPOINT *ptCoord, int nType, BOOL fNoRarity, UNIT *hSpawner);
UNIT *__fastcall ITEMSDropWeapon(GAME *ptGame, GAMEROOM *hRoom, COLPOINT *ptCoord, int nType, BOOL fNoRarity, UNIT *hSpawner);
UNIT *__fastcall ITEMSDropOtherItem(GAME *ptGame, GAMEROOM *hRoom, COLPOINT *ptCoord, int nType, BOOL fNoRarity, UNIT *hSpawner);
UNIT *__fastcall ITEMSDropFromUnit(GAME *ptGame, UNIT *hUnit, DWORD dwQuality, int *pnLevel, ITEMCREATE *ptCreateOut, int nType, BOOL fNoRarity);
UNIT *__fastcall ITEMSCreate(UNIT *hSpawner, DWORD dwClassId, GAME *ptGame, DWORD dwMode, DWORD dwQuality, DWORD dwNoSockets, DWORD dwNoEthereal, int nLevel, BOOL fSeeds, DWORD dwSeed, DWORD dwItemSeed);
BOOL __fastcall ITEMSIsInInventory(UNIT *hUnit, UNIT *hItem, void *hOtherInventory);
UNIT *__fastcall ITEMSFindByType(GAME *ptGame, UNIT *hUnit, DWORD dwType);
int __fastcall ITEMSGetUnitLevel(UNIT *hUnit, int eLevelId);
void __fastcall ITEMSFree(GAME *ptGame, UNIT *hItem);
void __fastcall ITEMSWear(GAME *ptGame, UNIT *hUnit, UNIT *hItem);
void __fastcall ITEMSFillCreate(GAME *ptGame, ITEMCREATE *ptCreate, UNIT *hItem);
void __fastcall ITEMSDropGoldPiles(GAME *ptGame, UNIT *hUnit, DWORD dwGold);
void __fastcall ITEMSAddGold(GAME *ptGame, UNIT *hUnit, DWORD dwAmount);
void __fastcall ITEMSDropEar(GAME *ptGame, UNIT *hUnit);
DWORD __fastcall ITEMSGetHealingPotion(UNIT *hUnit);
DWORD __fastcall ITEMSGetManaPotion(UNIT *hUnit);
UNIT *__fastcall ITEMSDuplicate(GAME *ptGame, UNIT *hItem, UNIT *hOwner, BOOL fSockets);
void __fastcall ITEMSStartRepair(GAME *ptGame, UNIT *hItem);
void __fastcall ITEMSStartReplenish(GAME *ptGame, UNIT *hItem);
int __fastcall ITEMSCalcExpireFrame(GAME *ptGame, UNIT *hItem);
void __fastcall ITEMSPlaceInRoom(GAME *ptGame, UNIT *hUnit, UNIT *hItem, GAMEROOM *hRoom, int nX, int nY);
void __fastcall ITEMSRemoveExpired(GAME *ptGame, int nAct);
void __fastcall ITEMSRemoveRuneWord(GAME *ptGame, UNIT *hItem);
void __fastcall ITEMSFreeAll(GAME *ptGame);

void __fastcall ITEMSDropTreasureClassIndex(GAME *ptGame, UNIT *hUnit, UNIT *hKiller, WORD nTC, DWORD dwQuality, int nLevel, BOOL fAlways, UNIT **ptItems, int *pnItems, int nMaxItems);
void __fastcall ITEMSDropTreasureClass(GAME *ptGame, UNIT *hUnit, UNIT *hKiller, struct TREASURECLASSREC *ptTC, DWORD dwQuality, int nLevel, BOOL fAlways, UNIT **ptItems, int *pnItems, int nMaxItems);
UNIT *__fastcall ITEMSCreateFromBuffer(GAME *ptGame, GAMEROOM *hRoom, BYTE *pbData, int nSize, BOOL fSave, struct ITEMBRIEF *ptBrief, int *pnUsed, int nVersion);

static __inline DWORD ITEMSRandom(D2SEED *ptSeed, DWORD dwMax)
{
	return SeedRoll(ptSeed, dwMax);
}

void __fastcall ITEMSUnitFree(GAME *ptGame, UNIT *hUnit);
#endif
