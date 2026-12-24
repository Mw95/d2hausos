#ifndef D2RE_D2GAME_GUILDS_H
#define D2RE_D2GAME_GUILDS_H

#include "../D2game.h"

void __fastcall GuildsSpawnRankObject(GAME *ptGame, int nLevelId, BYTE bRank);
BOOL __stdcall GuildsReceiveSave(WORD wGameId, DWORD dwUnused, WORD wChunk, WORD wOffset, WORD wTotal, const BYTE *pbChunk);
BOOL __stdcall GuildsReceiveRoster(WORD wGameId, DWORD dwUnused, WORD wChunk, WORD wOffset, WORD wTotal, const BYTE *pbChunk);

#endif
