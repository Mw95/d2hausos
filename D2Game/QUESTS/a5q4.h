#ifndef D2RE_D2GAME_A5Q4_H
#define D2RE_D2GAME_A5Q4_H

#include "../D2game.h"

struct A5Q4RECORD
{
 	QUESTPLAYERS	tPlayers;
 	BYTE		unobserved_84;
 	BYTE		bTimerSet;
 	BYTE		bNpcMessageDone;
 	BYTE		bPortalPending;
 	BYTE		bPortalOpened;
 	BYTE		bAiPortalPending;
 	BYTE		unobserved_8a[2];
 	GAMEROOM	*hDeathRoom;
};
typedef struct A5Q4RECORD A5Q4RECORD;

void __fastcall A5Q4Init(QUEST *pQuest);
void __fastcall A5Q4PortalEvent(GAME *ptGame, UNIT *hObject);
void __fastcall A5Q4RewardTaken(GAME *ptGame, UNIT *hPlayer);
void __fastcall A5Q4NpcSeen(GAME *ptGame, UNIT *hUnit);
void __fastcall A5Q4OpenPortal(GAME *ptGame, UNIT *hUnit);

#endif
