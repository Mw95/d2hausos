#ifndef D2RE_D2GAME_GUILDS_H
#define D2RE_D2GAME_GUILDS_H

#include "../D2game.h"

BOOL __fastcall AiRecordTestFlags(AIRECORDHEAD *ptRecord, WORD wMask);
void __fastcall MonsterRegionRefSetFlags(AIRECORDHEAD *ptRecord, WORD wMask, BOOL bSet);
void __fastcall AiSetMonTeleportFlag(UNIT *hUnit, BOOL bSet);
int __fastcall MonsterGetLifePercent(UNIT *hUnit);
BOOL __fastcall UnitLineClear(UNIT *hUnit, UNIT *hTarget);
BOOL __fastcall MonsterTestPrevModeGetHit(UNIT *hUnit);
void __fastcall AiSetUnitRef(UNIT *hUnit, UNIT *hRef);
void __fastcall MonsterScare(GAME *ptGame, UNIT *hUnit, UNIT *hTarget, DWORD dwUnused, DWORD dwUnused2, int nLength);
BOOL __fastcall MonsterCanBeAffected(UNIT *hUnit, int nKind);
void __fastcall GuildsSpawnRankObject(GAME *ptGame, int nLevelId, BYTE bRank);
void __fastcall GuildsClientCreated(CLIENT *ptClient, int nRank, BOOL fNew);
BOOL __stdcall GuildsReceiveSave(WORD wGameId, DWORD dwUnused, WORD wChunk, WORD wOffset, WORD wTotal, const BYTE *pbChunk);
BOOL __stdcall GuildsReceiveRoster(WORD wGameId, DWORD dwUnused, WORD wChunk, WORD wOffset, WORD wTotal, const BYTE *pbChunk);

#endif
