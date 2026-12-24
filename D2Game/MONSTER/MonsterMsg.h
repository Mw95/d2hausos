#ifndef D2RE_D2GAME_MONSTERMSG_H
#define D2RE_D2GAME_MONSTERMSG_H

#include "../D2game.h"

struct DRLGLOGICNODE;
struct FORMATIONPOINT;
struct MONSPAWNCTX;

void __fastcall MonsterSendMode(GAME *ptGame, UNIT *hMonster, CLIENT *hClient);
BOOL __fastcall MonsterFindSpawnPoint(GAME *ptGame, GAMEROOM *hRoom, struct DRLGLOGICNODE *ptArea, int nClass, int *pnX, int *pnY, BOOL bAwayFromWarps);
UNIT *__fastcall MonsterSpawnClass(GAME *ptGame, GAMEROOM *hRoom, int nClass, int nX, int nY, DWORD dwArg);
void __fastcall MonsterPopulateRoom(GAME *ptGame, GAMEROOM *hRoom);
BOOL __fastcall MonsterFindFormationPoint(GAME *ptGame, GAMEROOM *hRoom, struct DRLGLOGICNODE *ptArea, int nClass, struct FORMATIONPOINT *ptFormation, int *pnX, int *pnY);
void __fastcall MonsterSpawnCritter(GAME *ptGame, GAMEROOM *hRoom);
void __fastcall MonsterRegionsInit(GAME *ptGame);
void __fastcall MonsterRegionsFree(D2POOLSYSTEM *pMemPool, MONREGION **pptRegions);
MONPOPSLOT *__fastcall MonsterRegionAddClass(MONREGION **pptRegions, GAMEROOM *hRoom, UNIT *hUnit);
void __fastcall MonsterRegionAdd(MONREGION **pptRegions, GAMEROOM *hRoom, UNIT *hUnit, BOOL fNoCount);
void __fastcall MonsterRegionModeChange(MONREGION **pptRegions, UNIT *hUnit, int nAlignOld, int nAlignNew);
void __fastcall MonsterRegionAddKilled(MONREGION **pptRegions, UNIT *hUnit);
void __fastcall MonsterRegionRemoveKilled(MONREGION **pptRegions, UNIT *hUnit);
void __fastcall MonsterRegionRemove(MONREGION **pptRegions, int nLevel, int nLevelOld, int nAlign, BOOL fDead, BOOL fNoCount, UNIT *hUnit);

void __fastcall MonsterModeUpdateClient(GAME *ptGame, UNIT *hUnit, CLIENT *ptClient, BOOL fSent);
#endif
