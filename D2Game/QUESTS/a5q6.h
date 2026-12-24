#ifndef D2RE_D2GAME_A5Q6_H
#define D2RE_D2GAME_A5Q6_H

#include "../D2game.h"

struct A5Q6RECORD
{
 	QUESTPLAYERS	tPlayers;
 	BYTE		unobserved_84[2];
 	BYTE		bChamberOpen;
 	BYTE		unobserved_87;
 	int			nCredited;
 	GAMEROOM	*hDeathRoom;
 	BYTE		bNpcMet;
 	BYTE		unobserved_91[3];
 	int			nPortalMode;
 	BYTE		bPortalMade;
 	BYTE		unobserved_99[3];
 	int			nLastPortalMode;
 	BYTE		bZooChosen;
 	BYTE		unobserved_a1[3];
 	DWORD		dwZooClass;
};
typedef struct A5Q6RECORD A5Q6RECORD;

void __fastcall A5Q6Init(QUEST *pQuest);
void __fastcall A5Q6OpenChamber(GAME *ptGame);
void __fastcall A5Q6SpawnMinion(GAME *ptGame, GAMEROOM *hRoom, UNIT *hMissile);
BOOL __fastcall A5Q6ChamberClosed(GAME *ptGame, UNIT *hPlayer);
void __fastcall A5Q6ObjInitPortal(OBJINIT *ptInit);
BOOL __fastcall A5Q6OperatePortal(OBJOPERATE *pObjectParam);
void __fastcall A5Q6ObjInitLastPortal(OBJINIT *ptInit);
BOOL __fastcall A5Q6OperateLastPortal(OBJOPERATE *pObjectParam);
void __fastcall A5Q6ObjInitZoo(OBJINIT *ptInit);

#endif
