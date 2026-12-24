#ifndef D2RE_D2GAME_MONSTERCHOOSE_H
#define D2RE_D2GAME_MONSTERCHOOSE_H

#include "../D2game.h"

__inline BOOL MonStatsTestFlag(MONSTATS *ptStats, int nFlag)
{
	if (ptStats == NULL)
		return FALSE;
	if (ptStats->abFlags[nFlag >> 3] & gdwBitMasks[nFlag & 7])
		return TRUE;
	return FALSE;
}

void __stdcall MonsterChooseComponents(D2SEED *hRand, MONPOPSLOT *ptMonsterNode, int nSets);
int __fastcall MonsterRegionPickClass(GAME *ptGame, MONREGION *ptRegion, GAMEROOM *hRoom, MONSTATS **pptStats, BYTE bPercent, BOOL fUnique);

FORMATIONPOINT *__fastcall MonsterPickFormation(GAMEROOM *hRoom);
int __fastcall MonsterRegionGetKind(MONREGION *ptRegion, GAMEROOM *hRoom);

#endif
