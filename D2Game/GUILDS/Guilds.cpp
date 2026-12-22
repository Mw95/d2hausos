#define D2_THIS_FILE "C:\\Projects\\Diablo2\\Source\\D2Game\\Guilds\\Guilds.cpp"
#include "../D2game.h"
#include "Guilds.h"

BOOL __stdcall GuildsReceiveSave(WORD wGameId, DWORD dwUnused, WORD wChunk, WORD wOffset, WORD wTotal, const BYTE *pbChunk)
{
	return TRUE;
}

#line 17
void __fastcall GuildsSpawnRankObject(GAME *ptGame, int nLevelId, BYTE bRank)
{
}

#line 20
BOOL __stdcall GuildsReceiveRoster(WORD wGameId, DWORD dwUnused, WORD wChunk, WORD wOffset, WORD wTotal, const BYTE *pbChunk)
{
	return TRUE;
}

void __fastcall GuildsClientCreated(CLIENT *ptClient, int nRank, BOOL fNew)
{
}
