#ifndef D2RE_D2GAME_A5Q2_H
#define D2RE_D2GAME_A5Q2_H

#include "../D2game.h"

void __fastcall A5Q2Init(QUEST *pQuest);
void __fastcall A5Q2ObjInitPrison(OBJINIT *ptInit);
BOOL __fastcall A5Q2RowStarted(GAME *ptGame, UNIT *hUnit);
void __fastcall A5Q2PrisonerSaved(GAME *ptGame, UNIT *hUnused, UNIT *hUnit);
void __fastcall A5Q2OpenPortal(GAME *ptGame, UNIT *hPlayer, UNIT *hUnit);
int __fastcall A5Q2GetPrisonersLeft(QUEST *pQuest);
void __fastcall A5Q2PortalStep(QUEST *pQuest, UNIT *hPortal);
BOOL __fastcall A5Q2GetPortal(GAME *ptGame, UNIT *hUnit, UNIT **phPortal);
void __fastcall A5Q2PrisonersSeen(GAME *ptGame, UNIT *hPlayer, UNIT *hUnit);
BOOL __fastcall A5Q2PrisonDoorDead(GAME *ptGame, UNIT *hPlayer, UNIT *hUnit);

#endif
