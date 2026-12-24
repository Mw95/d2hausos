#ifndef D2RE_D2GAME_A4Q2_H
#define D2RE_D2GAME_A4Q2_H

#include "../D2game.h"

BOOL __fastcall A4Q2MonstersReleased(GAME *ptGame);
void __fastcall A4Q2Init(QUEST *pQuest);

int __fastcall A4Q3OperateAct5Portal(OBJOPERATE *pObjectParam);
void __fastcall A4Q3ObjInitAct5Portal(OBJINIT *ptInit);
int __fastcall A4Q3OperateObject(OBJOPERATE *pObjectParam);

void __fastcall A4Q3ReleaseMonsters(GAME *ptGame, A4Q2RECORD *pQuestRecord);
void __fastcall A4Q3InitObject(OBJINIT *ptInit);
int __fastcall A4Q3OperateSealFirst(OBJOPERATE *pObjectParam);
int __fastcall A4Q3OperateSealSecond(OBJOPERATE *pObjectParam);
int __fastcall A4Q3OperateSealThird(OBJOPERATE *pObjectParam);
void __fastcall A4Q3ObjectEvent(GAME *ptGame, UNIT *hObject);
BOOL __fastcall A4Q3MonsterKilled(GAME *ptGame);
void __fastcall A4Q3InitSeal(OBJINIT *ptInit);
#endif
