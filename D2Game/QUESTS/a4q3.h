#ifndef D2RE_D2GAME_A4Q3_H
#define D2RE_D2GAME_A4Q3_H

#include "../D2game.h"

void __fastcall A4Q3InitObjectMode(OBJINIT *ptInit);
int __fastcall A4Q3OperateHellforge(OBJOPERATE *pObjectParam);
void __fastcall A4Q3Init(QUEST *pQuest);
void __fastcall A4Q3SoulstonesDropped(GAME *ptGame, int nCount);

void __fastcall QuestsFXDropGems(QUEST *pQuest, UNIT *hObject);
void __fastcall QuestsFXInit(QUEST *pQuest);
void __fastcall QuestsFXTalk(QUEST *pQuest, QUESTPARAM *pqParam);
BYTE __fastcall QuestsFXActive(QUEST *pQuest, int nNpcClass, UNIT *hPlayer, void *pPlayerRecord, DWORD dwUnused);
#endif
