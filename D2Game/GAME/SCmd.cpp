/* The statement logic of the two senders of each of the messages 0x67 and 0x68, SCmdSendUnitStatValue, SCmdSendUnitStatDelta, SCmdSendUnitLife, SCmdSendSkill, SCmdSendItemStat, SCmdSendUnitAt, SCmdSendStateOn, SCmdSendStateOff, SCmdSendNewMonster and SCmdTrackLife follows redivivus (https://github.com/jaenster/redivivus), MIT License, Copyright (c) 2026 the Redivivus contributors; licence text: LICENSE-redivivus. */
#define D2_THIS_FILE "C:\\projects\\D2\\head\\Diablo2\\Source\\D2Game\\GAME\\SCmd.cpp"
#include <limits.h>
#include <string.h>
#include "../D2game.h"
#include "D2Macros.h"
#include "Arena.h"
#include "Clients.h"
#include "SCmd.h"
#include "../MONSTER/Monster.h"
#include "../MONSTER/MonsterEval.h"
#include "../MONSTER/MonsterUnique.h"
#include "../OBJECTS/Objects.h"
#include "../PLAYER/PlayerPets.h"
#include "../UNIT/Party.h"
#include "../UNIT/PlayerList.h"
#include "../UNIT/SUnit.h"
#include "../AI/AiGeneral.h"
#include "D2Net.h"
#include "Fog.h"
#include "MinMax.h"

#define NUM_UNITTYPE			6
#define CHAT_MAX_CHAR_LENGTH	256
#define MAX_PLR_NAME_LEN		16
#define SCMD_NODESIZE			512

#pragma pack(push, 1)
struct SCMDPACKET1
{
	BYTE		bCmd;
};
struct SCMDPACKETHDR
{
	WORD		wSize;
	BYTE		bCmd;
	BYTE		unobserved_03[512 - 3];
};
struct SCMDPACKET5
{
	BYTE		bCmd;
	DWORD		dwValue;
};
struct SCMDPACKET6
{
	BYTE		bCmd;
	BYTE		bField01;
	DWORD		dwField02;
};
struct SCMDPACKETB850
{
	BYTE		bCmd;
	BYTE		bAct;
	DWORD		dwSeed;
	WORD		wLevelId;
	DWORD		dwObjectSeed;
};
struct SCMDPACKETB8E0
{
	BYTE		bCmd;
	BYTE		bType;
	DWORD		dwUnitId;
	BYTE		bMode;
	BYTE		bField07;
	BYTE		bField08;
};
struct SCMDPACKETB920
{
	BYTE		bCmd;
	BYTE		bType;
	DWORD		dwUnitId;
	BYTE		bField06;
	BYTE		bField07;
	DWORD		dwField08;
};
struct SCMDPACKETB960
{
	BYTE		bCmd;
	BYTE		bTOU;
	DWORD		dwUnitId;
	BYTE		bMode;
	WORD		wField07;
	WORD		wField09;
	BYTE		bField0b;
	BYTE		bLife;
};
struct SCMDPACKETB9E0
{
	BYTE		bCmd;
	BYTE		bType;
	DWORD		dwUnitId;
	BYTE		bMode;
	BYTE		bField07;
	DWORD		dwField08;
	WORD		wX;
	WORD		wY;
};
struct SCMDPACKETBA40
{
	BYTE		bCmd;
	BYTE		bTOU;
	DWORD		dwUnitId;
	BYTE		bMode;
	WORD		wField07;
	WORD		wField09;
	BYTE		bField0b;
	WORD		wX;
	WORD		wY;
};
struct SCMDPACKETMOVE20
{
	BYTE		bCmd;
	DWORD		dwUnitId;
	BYTE		bMode;
	WORD		wX;
	WORD		wY;
	BYTE		bTargetType;
	DWORD		dwTargetId;
	BYTE		bField0f;
	BYTE		bHitClass;
	BYTE		bPathType;
	WORD		wVelocity;
	BYTE		bField13;
};
struct SCMDPACKETMOVE15
{
	BYTE		bCmd;
	DWORD		dwUnitId;
	BYTE		bMode;
	WORD		wX;
	WORD		wY;
	BYTE		bField0a;
	BYTE		bHitClass;
	BYTE		bPathType;
	WORD		wVelocity;
	BYTE		bField0e;
};
struct SCMDPACKETBEB0
{
	BYTE		bCmd;
	DWORD		dwUnitId;
	BYTE		bMode;
	BYTE		bTargetType;
	DWORD		dwTargetId;
	BYTE		bField0b;
};
struct SCMDPACKETBF00
{
	BYTE		bCmd;
	DWORD		dwUnitId;
	BYTE		bMode;
	WORD		wTargetX;
	WORD		wTargetY;
	BYTE		bField0a;
	BYTE		bHitClass;
};
struct SCMDPACKETBF60
{
	BYTE		bCmd;
	DWORD		dwUnitId;
	BYTE		bMode;
	BYTE		bTargetType;
	DWORD		dwTargetId;
	BYTE		bField0b;
	WORD		wX;
	WORD		wY;
};
struct SCMDPACKETBFD0
{
	BYTE		bCmd;
	DWORD		dwUnitId;
	BYTE		bMode;
	WORD		wTargetX;
	WORD		wTargetY;
	BYTE		bField0a;
	BYTE		bHitClass;
	WORD		wX;
	WORD		wY;
};
struct SCMDPACKETUNIT
{
	BYTE		bCmd;
	BYTE		bType;
	DWORD		dwUnitId;
	WORD		wX;
	WORD		wY;
	BYTE		bField0a;
};
struct SCMDPACKETROOM
{
	BYTE		bCmd;
	WORD		wX;
	WORD		wY;
	BYTE		bLevelId;
};
struct SCMDPACKETC120
{
	BYTE		bCmd;
	BYTE		bType;
	DWORD		dwUnitId;
	BYTE		bClassId;
	WORD		wX;
	WORD		wY;
};
struct SCMDPACKET52
{
	BYTE		bCmd;
	DWORD		dwUnitId;
	BYTE		bClassId;
	char		szName[16];
	WORD		wX;
	WORD		wY;
};
struct SCMDPACKET68
{
	BYTE		bCmd;
	DWORD		dwUnitId;
	WORD		wParty;
	WORD		wLevel;
	WORD		wFlags;
	WORD		wButton;
};
struct SCMDPACKETC260
{
	BYTE		bCmd;
	BYTE		bType;
	DWORD		dwUnitId;
	WORD		wClassId;
	WORD		wX;
	WORD		wY;
	BYTE		bMode;
	BYTE		bField0d;
};
struct SCMDPACKET1A
{
	BYTE		bCmd;
	BYTE		bType;
	BYTE		bRemove;
	DWORD		dwUnitId;
	WORD		wSkill;
	BYTE		bField09;
	BYTE		bBonus;
	BYTE		bField0b;
};
struct SCMDSKILLLEVEL { WORD wSkillId; BYTE bLevel; };
struct SCMDSKILLLIST { BYTE bCmd; BYTE bCount; DWORD dwUnitId; SCMDSKILLLEVEL atSkills[1]; };
struct SCMDPACKET1C
{
	BYTE		bCmd;
	BYTE		bType;
	DWORD		dwUnitId;
	BYTE		bLeft;
	WORD		wSkillId;
	int			nItemId;
};
struct SCMDPACKET54
{
	BYTE		bCmd;
	WORD		wSize;
	DWORD		dwUnitId;
	BYTE		bClass;
	char		szName[16];
	WORD		wLevel;
	WORD		wParty;
	WORD		wField1a;
	WORD		wButton;
	WORD		wField1e;
	char		szText[256];
};
struct SCMDPACKET6D
{
	BYTE		bCmd;
	BYTE		bAdd;
	BYTE		bPetType;
	WORD		wClassId;
	DWORD		dwOwnerId;
	DWORD		dwUnitId;
};
struct SCMDPACKET74
{
	BYTE		bCmd;
	BYTE		bPetType;
	WORD		wClassId;
	DWORD		dwOwnerId;
	DWORD		dwUnitId;
	DWORD		dwSeed;
	DWORD		dwHireId;
};
struct SCMDPACKETLIFE
{
	BYTE		bCmd;
	BYTE		bIsPlayer;
	WORD		wLife;
	DWORD		dwUnitId;
	WORD		wLevelId;
};
struct SCMDPACKET83
{
	BYTE		bCmd;
	DWORD		dwUnitId;
	DWORD		dwX;
	DWORD		dwY;
};
struct SCMDPACKET41
{
	BYTE		bCmd;
	BYTE		bType;
	BYTE		bFlag;
	DWORD		dwUnitId;
	DWORD		field_07;
};
#pragma pack(pop)

#pragma pack(push, 1)
struct SCMDPACKETUNITLIFE { BYTE bCmd; BYTE bType; DWORD dwUnitId; BYTE bLife; };
struct SCMDPACKETUNITSTATE { BYTE bCmd; BYTE bType; DWORD dwUnitId; BYTE bState; };
struct SCMDPACKETNEWMONSTER
{
	BYTE		bCmd;
	DWORD		dwUnitId;
	WORD		wClassId;
	WORD		wX;
	WORD		wY;
	BYTE		bLife;
	BYTE		bSize;
	BYTE		abBits[244];
};
struct SCMDPACKETITEMSTAT { BYTE bCmd; BYTE bSize; BYTE abBits[32]; };
struct SCMDPACKETV93 { BYTE bCmd; DWORD dwUnitId; BYTE bField05; BYTE bField06; BYTE bField07; };
struct SCMDPACKETV6D { BYTE bCmd; DWORD dwUnitId; WORD wField05; WORD wField07; BYTE bField09; };
#pragma pack(pop)

#define NETQUEUE_SYSTEM			0
#define NETQUEUE_GAME			1

DWORD __fastcall SCmdSendSysGameEnd(DWORD dwClientId)
{
	SCMDPACKET1 tPacket;

	tPacket.bCmd = 175;
	return D2NetServerSend(NETQUEUE_SYSTEM, dwClientId, (const BYTE *)&tPacket, sizeof(tPacket));
}

DWORD __fastcall SCmdSendPumpEndNow(DWORD dwClientId)
{
	SCMDPACKET1 tPacket;

	tPacket.bCmd = 6;
	return D2NetServerSend(NETQUEUE_GAME, dwClientId, (const BYTE *)&tPacket, sizeof(tPacket));
}

DWORD __fastcall SCmdSendJoinError(DWORD dwClientId, DWORD dwError)
{
	SCMDPACKET5 tPacket;

	tPacket.bCmd = 179;
	tPacket.dwValue = dwError;
	return D2NetServerSend(NETQUEUE_SYSTEM, dwClientId, (const BYTE *)&tPacket, sizeof(tPacket));
}

void __fastcall SCmdSendCmd(CLIENT *ptClient, BYTE bCmd)
{
	SCMDPACKET1 tPacket;

	tPacket.bCmd = bCmd;
	SCmdQueue(ptClient, &tPacket, sizeof(tPacket));
}

void __fastcall SCmdQueue(CLIENT *ptClient, const void *pData, int nSize)
{
	CLIENTNODE178 *ptNode;
	int nUsed;

	nUsed = 0;
	if (ptClient == NULL)
		return;
	ptNode = ClientGetQueueTail(ptClient);
	if (ptNode)
		nUsed = ptNode->nUsed;
	if (nSize + nUsed > SCMD_NODESIZE || ptNode == NULL)
	{
		ptNode = ptClient->ptFreeNodes;
		nUsed = 0;
		if (ptNode)
			ptClient->ptFreeNodes = ptNode->ptNext;
		else
		{
#line 157
			ptNode = (CLIENTNODE178 *)D2ALLOCPOOL(NULL, sizeof(CLIENTNODE178));
		}
		memset(ptNode, 0, sizeof(CLIENTNODE178));
		ClientQueueAppend(ptClient, ptNode);
	}
	memcpy(&ptNode->abData[nUsed], pData, nSize);
	ptNode->nUsed += nSize;
}

#pragma pack(push, 1)
struct SCMDPACKETFLAGS { BYTE bCmd; BYTE bDifficulty; DWORD dwFlags; BYTE bExpansion; BYTE bLadder; };
#pragma pack(pop)

void __fastcall SCmdSendGameFlags(CLIENT *ptClient, BYTE bCmd, GAME *ptGame)
{
	SCMDPACKETFLAGS tPacket;

	tPacket.bCmd = bCmd;
	tPacket.dwFlags = ArenaGetFlags(ptGame);
	tPacket.bDifficulty = ptGame->bDifficultyLevel;
	tPacket.bExpansion = ptGame->fExpansion != 0;
	tPacket.bLadder = ptGame->fLadder != 0;
	SCmdQueue(ptClient, &tPacket, sizeof(tPacket));
}

void __fastcall SCmdSendLoadAct(CLIENT *ptClient, BYTE bCmd, BYTE bAct, DWORD dwSeed, DWORD dwObjectSeed, WORD wLevelId)
{
	SCMDPACKETB850 tPacket;

	tPacket.bCmd = bCmd;
	tPacket.bAct = bAct;
	tPacket.dwSeed = dwSeed;
	tPacket.dwObjectSeed = dwObjectSeed;
	tPacket.wLevelId = wLevelId;
	SCmdQueue(ptClient, &tPacket, sizeof(tPacket));
}

void __fastcall SCmdSendUnitTypeId(CLIENT *ptClient, BYTE bCmd, BYTE bType, DWORD dwUnitId)
{
	SCMDPACKET6 tPacket;

	tPacket.bCmd = bCmd;
	tPacket.bField01 = bType;
	tPacket.dwField02 = dwUnitId;
	SCmdQueue(ptClient, &tPacket, sizeof(tPacket));
}

void __fastcall SCmdSendDword(CLIENT *ptClient, BYTE bCmd, DWORD dwValue)
{
	SCMDPACKET5 tPacket;

	tPacket.bCmd = bCmd;
	tPacket.dwValue = dwValue;
	SCmdQueue(ptClient, &tPacket, sizeof(tPacket));
}

void __fastcall SCmdSendUnitMode(CLIENT *ptClient, BYTE bCmd, BYTE bType, DWORD dwUnitId, BYTE bMode, BYTE bHitClass, BYTE bLife)
{
	SCMDPACKETB8E0 tPacket;

	tPacket.bCmd = bCmd;
	tPacket.bType = bType;
	tPacket.dwUnitId = dwUnitId;
	tPacket.bMode = bMode;
	tPacket.bField07 = bHitClass;
	tPacket.bField08 = bLife;
	SCmdQueue(ptClient, &tPacket, sizeof(tPacket));
}

void __fastcall SCmdSendUnitModeValue(CLIENT *ptClient, BYTE bCmd, BYTE bType, DWORD dwUnitId, BYTE bMode, BYTE bField07, DWORD dwObjectMode)
{
	SCMDPACKETB920 tPacket;

	tPacket.bCmd = bCmd;
	tPacket.bType = bType;
	tPacket.dwUnitId = dwUnitId;
	tPacket.bField06 = bMode;
	tPacket.bField07 = bField07;
	tPacket.dwField08 = dwObjectMode;
	SCmdQueue(ptClient, &tPacket, sizeof(tPacket));
}

void __fastcall SCmdSendUnitModeAt(CLIENT *ptClient, BYTE bCmd, BYTE bTOU, DWORD dwUnitId, BYTE bMode, WORD wX, WORD wY, BYTE bHitClass, BYTE bLife)
{
	SCMDPACKETB960 tPacket;

	tPacket.bCmd = bCmd;
	tPacket.bTOU = bTOU;
	tPacket.dwUnitId = dwUnitId;
	tPacket.bMode = bMode;
	tPacket.wField07 = wX;
	tPacket.wField09 = wY;
	tPacket.bField0b = bHitClass;
	tPacket.bLife = bLife;
#line 307
	D2ASSERT(bTOU < NUM_UNITTYPE);
	SCmdQueue(ptClient, &tPacket, sizeof(tPacket));
}

void __fastcall SCmdSendUnitModeToUnit(CLIENT *ptClient, BYTE bCmd, BYTE bType, DWORD dwUnitId, BYTE bMode, BYTE bTargetType, DWORD dwTargetId, WORD wX, WORD wY)
{
	SCMDPACKETB9E0 tPacket;

	tPacket.bCmd = bCmd;
	tPacket.bType = bType;
	tPacket.dwUnitId = dwUnitId;
	tPacket.bMode = bMode;
	tPacket.bField07 = bTargetType;
	tPacket.dwField08 = dwTargetId;
	tPacket.wX = wX;
	tPacket.wY = wY;
	SCmdQueue(ptClient, &tPacket, sizeof(tPacket));
}

void __fastcall SCmdSendUnitModeToPoint(CLIENT *ptClient, BYTE bCmd, BYTE bTOU, DWORD dwUnitId, BYTE bMode, WORD wTargetX, WORD wTargetY, BYTE bHitClass, WORD wX, WORD wY)
{
	SCMDPACKETBA40 tPacket;

	tPacket.bCmd = bCmd;
	tPacket.bTOU = bTOU;
	tPacket.dwUnitId = dwUnitId;
	tPacket.bMode = bMode;
	tPacket.wField07 = wTargetX;
	tPacket.wField09 = wTargetY;
	tPacket.bField0b = bHitClass;
	tPacket.wX = wX;
	tPacket.wY = wY;
#line 355
	D2ASSERT(bTOU < NUM_UNITTYPE);
	SCmdQueue(ptClient, &tPacket, sizeof(tPacket));
}

void __fastcall SCmdSendMonsterMove(CLIENT *ptClient, BYTE bCmd, DWORD dwUnitId, BYTE bMode, BYTE bTargetType, DWORD dwTargetId, BYTE bStopDist)
{
	SCMDPACKETMOVE20 tPacket;
	UNIT *hUnit;
	void *ptPath;
	int nVel;

	memset(&tPacket, 0, sizeof(tPacket));
	tPacket.bCmd = bCmd;
	tPacket.dwUnitId = dwUnitId;
	tPacket.bMode = bMode;
	tPacket.bTargetType = bTargetType;
	tPacket.dwTargetId = dwTargetId;
	hUnit = SUnitFind(ClientGetGame(ptClient), UNIT_MONSTER, dwUnitId);
	ptPath = hUnit->ptPath;
	tPacket.wX = (WORD)UnitReadX(hUnit);
	tPacket.wY = (WORD)UnitReadY(hUnit);
	tPacket.bField0f = bStopDist;
	tPacket.bPathType = (BYTE)PathGetType(ptPath);
	if (tPacket.bPathType >= 5)
	{
		if (tPacket.bPathType > 6)
		{
			if (tPacket.bPathType == 8)
				tPacket.bPathType = 11;
		}
		else
			tPacket.bPathType = 2;
	}
	nVel = StatsUnitGetValue(hUnit, STATS_VELOCITYPERCENT, 0);
	nVel = D2Min(D2Max(nVel, -32768), 32767);
	tPacket.wVelocity = (WORD)nVel;
	tPacket.bField13 = PathGetDistMax(ptPath);
	SCmdQueue(ptClient, &tPacket, sizeof(tPacket));
}

void __fastcall SCmdSendMonsterMoveTo(CLIENT *ptClient, BYTE bCmd, DWORD dwUnitId, BYTE bMode, WORD wX, WORD wY, BYTE bStopDist)
{
	SCMDPACKETMOVE15 tPacket;
	UNIT *hUnit;
	void *ptPath;
	int nVel;

	memset(&tPacket, 0, sizeof(tPacket));
	tPacket.bCmd = bCmd;
	tPacket.dwUnitId = dwUnitId;
	tPacket.bMode = bMode;
	tPacket.wX = wX;
	tPacket.wY = wY;
	hUnit = SUnitFind(ClientGetGame(ptClient), UNIT_MONSTER, dwUnitId);
	if (hUnit == NULL)
		return;
	ptPath = hUnit->ptPath;
	tPacket.bField0a = bStopDist;
	tPacket.bPathType = (BYTE)PathGetType(ptPath);
	if (tPacket.bPathType >= 5)
	{
		if (tPacket.bPathType > 6)
		{
			if (tPacket.bPathType == 8)
				tPacket.bPathType = 11;
		}
		else
		{
			tPacket.bPathType = 1;
			tPacket.wX = (WORD)PathGetStepX(ptPath);
			tPacket.wY = (WORD)PathGetStepY(ptPath);
		}
	}
	nVel = StatsUnitGetValue(hUnit, STATS_VELOCITYPERCENT, 0);
	nVel = D2Min(D2Max(nVel, -32768), 32767);
	tPacket.wVelocity = (WORD)nVel;
	tPacket.bField0e = PathGetDistMax(ptPath);
	SCmdQueue(ptClient, &tPacket, sizeof(tPacket));
}

void __fastcall SCmdSendMonsterKnockback(CLIENT *ptClient, BYTE bCmd, DWORD dwUnitId, BYTE bMode, BYTE bTargetType, DWORD dwTargetId, BYTE bDistLeft, BYTE bLife, BYTE bHitClass)
{
	SCMDPACKETMOVE20 tPacket;
	UNIT *hUnit;
	void *ptPath;
	int nVel;

	memset(&tPacket, 0, sizeof(tPacket));
	tPacket.bCmd = bCmd;
	tPacket.dwUnitId = dwUnitId;
	tPacket.bMode = bMode;
	tPacket.bTargetType = bTargetType;
	tPacket.dwTargetId = dwTargetId;
	hUnit = SUnitFind(ClientGetGame(ptClient), UNIT_MONSTER, dwUnitId);
	if (hUnit == NULL)
		return;
	ptPath = hUnit->ptPath;
	tPacket.wX = (WORD)UnitReadX(hUnit);
	tPacket.wY = (WORD)UnitReadY(hUnit);
	tPacket.bField0f = bDistLeft;
	tPacket.bHitClass = bHitClass;
	tPacket.bPathType = (BYTE)PathGetType(ptPath);
	if (tPacket.bPathType == 8)
		tPacket.bPathType = 11;
	nVel = StatsUnitGetValue(hUnit, STATS_VELOCITYPERCENT, 0);
	nVel = D2Min(D2Max(nVel, -32768), 32767);
	tPacket.wVelocity = (WORD)nVel;
	tPacket.bField13 = bLife;
	SCmdQueue(ptClient, &tPacket, sizeof(tPacket));
}

void __fastcall SCmdSendMonsterKnockbackTo(CLIENT *ptClient, BYTE bCmd, DWORD dwUnitId, BYTE bMode, WORD wX, WORD wY, BYTE bDistLeft, BYTE bLife, BYTE bHitClass)
{
	SCMDPACKETMOVE15 tPacket;
	UNIT *hUnit;
	void *ptPath;
	int nVel;

	memset(&tPacket, 0, sizeof(tPacket));
	tPacket.bCmd = bCmd;
	tPacket.dwUnitId = dwUnitId;
	tPacket.bMode = bMode;
	tPacket.wX = wX;
	tPacket.wY = wY;
	hUnit = SUnitFind(ClientGetGame(ptClient), UNIT_MONSTER, dwUnitId);
	if (hUnit == NULL)
		return;
	ptPath = hUnit->ptPath;
	tPacket.bField0a = bDistLeft;
	tPacket.bHitClass = bHitClass;
	tPacket.bPathType = (BYTE)PathGetType(ptPath);
	if (tPacket.bPathType >= 5)
	{
		if (tPacket.bPathType > 6)
		{
			if (tPacket.bPathType == 8)
				tPacket.bPathType = 11;
		}
		else
		{
			tPacket.bPathType = 1;
			tPacket.wX = (WORD)PathGetStepX(ptPath);
			tPacket.wY = (WORD)PathGetStepY(ptPath);
		}
	}
	nVel = StatsUnitGetValue(hUnit, STATS_VELOCITYPERCENT, 0);
	nVel = D2Min(D2Max(nVel, -32768), 32767);
	tPacket.wVelocity = (WORD)nVel;
	tPacket.bField0e = bLife;
	SCmdQueue(ptClient, &tPacket, sizeof(tPacket));
}

void __fastcall SCmdSendMonsterInPlace(CLIENT *ptClient, BYTE bCmd, DWORD dwUnitId, BYTE bMode, BYTE bTargetType, DWORD dwTargetId, BYTE bField0b)
{
	SCMDPACKETBEB0 tPacket;

	memset(&tPacket, 0, sizeof(tPacket));
	tPacket.bCmd = bCmd;
	tPacket.dwUnitId = dwUnitId;
	tPacket.bMode = bMode;
	tPacket.bTargetType = bTargetType;
	tPacket.dwTargetId = dwTargetId;
	tPacket.bField0b = bField0b;
	SCmdQueue(ptClient, &tPacket, sizeof(tPacket));
}

void __fastcall SCmdSendMonsterInPlaceTo(CLIENT *ptClient, BYTE bCmd, DWORD dwUnitId, BYTE bMode, WORD wX, WORD wY, BYTE bField0a, BYTE bHitClass)
{
	SCMDPACKETBF00 tPacket;

	memset(&tPacket, 0, sizeof(tPacket));
	tPacket.bCmd = bCmd;
	tPacket.dwUnitId = dwUnitId;
	tPacket.bMode = bMode;
	tPacket.wTargetX = wX;
	tPacket.wTargetY = wY;
	tPacket.bField0a = bField0a;
	tPacket.bHitClass = bHitClass;
	SCmdQueue(ptClient, &tPacket, sizeof(tPacket));
}

void __fastcall SCmdSendMonsterAttack(CLIENT *ptClient, BYTE bCmd, DWORD dwUnitId, BYTE bMode, BYTE bTargetType, DWORD dwTargetId, BYTE bField0b, WORD wX, WORD wY)
{
	SCMDPACKETBF60 tPacket;

	memset(&tPacket, 0, sizeof(tPacket));
	tPacket.bCmd = bCmd;
	tPacket.dwUnitId = dwUnitId;
	tPacket.bMode = bMode;
	tPacket.bTargetType = bTargetType;
	tPacket.dwTargetId = dwTargetId;
	tPacket.bField0b = bField0b;
	tPacket.wX = wX;
	tPacket.wY = wY;
	SCmdQueue(ptClient, &tPacket, sizeof(tPacket));
}

void __fastcall SCmdSendMonsterAttackTo(CLIENT *ptClient, BYTE bCmd, DWORD dwUnitId, BYTE bMode, WORD wTargetX, WORD wTargetY, BYTE bField0a, BYTE bHitClass, WORD wX, WORD wY)
{
	SCMDPACKETBFD0 tPacket;

	memset(&tPacket, 0, sizeof(tPacket));
	tPacket.bCmd = bCmd;
	tPacket.dwUnitId = dwUnitId;
	tPacket.bMode = bMode;
	tPacket.wTargetX = wTargetX;
	tPacket.wTargetY = wTargetY;
	tPacket.bField0a = bField0a;
	tPacket.bHitClass = bHitClass;
	tPacket.wX = wX;
	tPacket.wY = wY;
	SCmdQueue(ptClient, &tPacket, sizeof(tPacket));
}

void __fastcall SCmdSendCmd6D(CLIENT *ptClient, DWORD dwUnitId, WORD wField05, WORD wField07, BYTE bField09)
{
	SCMDPACKETV6D tPacket;

	memset(&tPacket, 0, sizeof(tPacket));
	tPacket.bCmd = 109;
	tPacket.dwUnitId = dwUnitId;
	tPacket.wField05 = wField05;
	tPacket.wField07 = wField07;
	tPacket.bField09 = bField09;
	SCmdQueue(ptClient, &tPacket, sizeof(tPacket));
}

void __fastcall SCmdSendUnit(CLIENT *ptClient, BYTE bCmd, BYTE bType, DWORD dwUnitId, WORD wX, WORD wY, BYTE bField0a)
{
	SCMDPACKETUNIT tPacket;

	tPacket.bCmd = bCmd;
	tPacket.bType = bType;
	tPacket.dwUnitId = dwUnitId;
	tPacket.wX = wX;
	tPacket.wY = wY;
	tPacket.bField0a = bField0a;
	SCmdQueue(ptClient, &tPacket, sizeof(tPacket));
}

void __fastcall SCmdSendRoom(CLIENT *ptClient, DWORD bLevelId, WORD wX, WORD wY)
{
	SCMDPACKETROOM tPacket;

	tPacket.wX = wX;
	tPacket.bCmd = 7;
	tPacket.wY = wY;
	tPacket.bLevelId = bLevelId;
	SCmdQueue(ptClient, &tPacket, sizeof(tPacket));
}

void __fastcall SCmdSendRoomLeave(CLIENT *ptClient, DWORD bLevelId, WORD wX, WORD wY)
{
	SCMDPACKETROOM tPacket;

	tPacket.wX = wX;
	tPacket.bCmd = 8;
	tPacket.wY = wY;
	tPacket.bLevelId = bLevelId;
	SCmdQueue(ptClient, &tPacket, sizeof(tPacket));
}

void __fastcall SCmdSendUnitClass(CLIENT *ptClient, BYTE bCmd, BYTE bType, DWORD dwUnitId, BYTE bClassId, WORD wX, WORD wY)
{
	SCMDPACKETC120 tPacket;

	tPacket.bCmd = bCmd;
	tPacket.bType = bType;
	tPacket.dwUnitId = dwUnitId;
	tPacket.bClassId = bClassId;
	tPacket.wX = wX;
	tPacket.wY = wY;
	SCmdQueue(ptClient, &tPacket, sizeof(tPacket));
}

void __fastcall SCmdSendPlayerWithInfo(CLIENT *ptClient, DWORD dwUnitId, BYTE bClassId, const char *szName, WORD wX, WORD wY)
{
	SCMDPACKET52 tPacket;
	UNIT *hPlayer;
	UNIT *hUnit;
	CLIENT *ptPlayerClient;

	memset(&tPacket, 0, sizeof(tPacket));
	tPacket.bCmd = S2C_PLAYER_SPAWN;
	tPacket.dwUnitId = dwUnitId;
	tPacket.bClassId = bClassId;
	memset(tPacket.szName, 0, sizeof(tPacket.szName));
	SStrCopy(tPacket.szName, szName, 2147483647);
	tPacket.wX = wX;
	tPacket.wY = wY;
	SCmdQueue(ptClient, &tPacket, sizeof(tPacket));
	hPlayer = ClientGetPlayerUnit(ptClient, FALSE);
	hUnit = SUnitFind(ClientGetGame(ptClient), UNIT_PLAYER, dwUnitId);
	if (hUnit)
	{
		SCMDPACKET68 tPlayer;

#line 2809
		ptPlayerClient = SUnitGetClient(hPlayer, D2_THIS_FILE, __LINE__);
		memset(&tPlayer, 0, sizeof(tPlayer));
		tPlayer.bCmd = S2C_PARTY_UPDATE;
		tPlayer.dwUnitId = UnitGetId(hUnit);
		tPlayer.wLevel = (WORD)StatsUnitGetValue(hUnit, STATS_LEVEL, 0);
		tPlayer.wParty = SUnitGetParty(hUnit);
		tPlayer.wFlags = PlayerListGetFlags(hPlayer, hUnit);
		tPlayer.wButton = PlayerListGetState(hPlayer, hUnit);
		SCmdQueue(ptPlayerClient, &tPlayer, sizeof(tPlayer));
	}
}

void __fastcall SCmdSendObjectAt(CLIENT *ptClient, BYTE bCmd, BYTE bType, DWORD dwUnitId, WORD wClassId, WORD wX, WORD wY, BYTE bMode, BYTE bField0d)
{
	SCMDPACKETC260 tPacket;
	UNIT *hUnit;

	hUnit = SUnitFind(ClientGetGame(ptClient), bType, dwUnitId);
#line 830
	D2ASSERT(hUnit);
	tPacket.bType = bType;
	tPacket.wClassId = wClassId;
	tPacket.wX = wX;
	tPacket.bCmd = bCmd;
	tPacket.dwUnitId = dwUnitId;
	tPacket.wY = wY;
	tPacket.bMode = bMode;
	tPacket.bField0d = bField0d;
	SCmdQueue(ptClient, &tPacket, sizeof(tPacket));
}

void __fastcall SCmdSendUnitRemove(CLIENT *ptClient, BYTE bCmd, BYTE bType, DWORD dwUnitId)
{
	SCMDPACKET6 tPacket;

	if (bType == UNIT_MISSILE)
		return;
	tPacket.bField01 = bType;
	tPacket.bCmd = bCmd;
	tPacket.dwField02 = dwUnitId;
	SCmdQueue(ptClient, &tPacket, sizeof(tPacket));
}

#pragma pack(push, 1)
struct SCMDPACKETDELTA8 { BYTE bCmd; BYTE bDelta; };
struct SCMDPACKETDELTA16 { BYTE bCmd; WORD wDelta; };
struct SCMDPACKETEXP { BYTE bCmd; DWORD dwValue; };
struct SCMDPACKETSTAT8 { BYTE bCmd; BYTE bStat; BYTE bValue; };
struct SCMDPACKETSTAT16 { BYTE bCmd; BYTE bStat; WORD wValue; };
struct SCMDPACKETSTAT32 { BYTE bCmd; BYTE bStat; DWORD dwValue; };
struct SCMDPACKETUNITSTAT { BYTE bCmd; DWORD dwUnitId; BYTE bStat; DWORD dwValue; };
#pragma pack(pop)

void __fastcall SCmdSendGold(CLIENT *ptClient, DWORD dwGold, DWORD dwOldGold)
{
	int nDelta;

	nDelta = dwGold - dwOldGold;
	if (nDelta > 0 && nDelta < 255)
	{
		SCMDPACKETDELTA8 tPacket;

		tPacket.bCmd = 25;
		tPacket.bDelta = (BYTE)nDelta;
		SCmdQueue(ptClient, &tPacket, sizeof(tPacket));
	}
	else
		SCmdSendOwnStat(ptClient, STATS_GOLD, dwGold);
}

void __fastcall SCmdSendExperience(CLIENT *ptClient, DWORD dwExperience, DWORD dwOldExperience)
{
	int nDelta;

	nDelta = dwExperience - dwOldExperience;
	if (nDelta >= 0 && nDelta < 65535)
	{
		if (nDelta < 255)
		{
			SCMDPACKETDELTA8 tPacket;

			tPacket.bCmd = 26;
			tPacket.bDelta = (BYTE)nDelta;
			SCmdQueue(ptClient, &tPacket, sizeof(tPacket));
		}
		else
		{
			SCMDPACKETDELTA16 tPacket;

			tPacket.bCmd = 27;
			tPacket.wDelta = (WORD)nDelta;
			SCmdQueue(ptClient, &tPacket, sizeof(tPacket));
		}
	}
	else
	{
		SCMDPACKETEXP tPacket;

		tPacket.dwValue = dwExperience;
		tPacket.bCmd = 28;
		SCmdQueue(ptClient, &tPacket, sizeof(tPacket));
	}
}

void __fastcall SCmdSendOwnStat(CLIENT *ptClient, WORD wStat, DWORD dwValue)
{
#line 968
	D2ASSERT(wStat < ((BYTE) - 1));
	if (dwValue < 255)
	{
		SCMDPACKETSTAT8 tPacket;

		tPacket.bStat = (BYTE)wStat;
		tPacket.bCmd = 29;
		tPacket.bValue = (BYTE)dwValue;
		SCmdQueue(ptClient, &tPacket, sizeof(tPacket));
	}
	else if (dwValue < 65535)
	{
		SCMDPACKETSTAT16 tPacket;

		tPacket.bStat = (BYTE)wStat;
		tPacket.bCmd = 30;
		tPacket.wValue = (WORD)dwValue;
		SCmdQueue(ptClient, &tPacket, sizeof(tPacket));
	}
	else
	{
		SCMDPACKETSTAT32 tPacket;

		tPacket.bStat = (BYTE)wStat;
		tPacket.bCmd = 31;
		tPacket.dwValue = dwValue;
		SCmdQueue(ptClient, &tPacket, sizeof(tPacket));
	}
}

#pragma pack(push, 1)
struct SCMDPACKETUSTAT8 { BYTE bCmd; BYTE bStat; DWORD dwUnitId; BYTE bValue; };
struct SCMDPACKETUSTAT16 { BYTE bCmd; BYTE bStat; DWORD dwUnitId; WORD wValue; };
struct SCMDPACKETUSTAT32 { BYTE bCmd; BYTE bStat; DWORD dwUnitId; DWORD dwValue; };
struct SCMDPACKETSKILLEVENT { BYTE bCmd; BYTE bArg; WORD wArg1; WORD wArg2; BYTE bUnitType; DWORD dwUnitId; BYTE bTargetType; DWORD dwTargetId; DWORD dwArg3; DWORD dwArg4; };
struct SCMDPACKETSKILLDONE { BYTE bCmd; BYTE bUnitType; DWORD dwUnitId; WORD wSkillId; };
#pragma pack(pop)

void __fastcall SCmdSendUnitStatValue(CLIENT *ptClient, UNIT *hUnit, WORD wStat, DWORD dwValue)
{
	BOOL fWord;

#line 1010
	D2ASSERT(wStat < ((BYTE) - 1));
	fWord = dwValue < 65535;
	if (dwValue < 255)
	{
		SCMDPACKETUSTAT8 tPacket;

		tPacket.bCmd = 158;
		tPacket.bStat = (BYTE)wStat;
		tPacket.dwUnitId = UnitGetId(hUnit);
		tPacket.bValue = (BYTE)dwValue;
		SCmdQueue(ptClient, &tPacket, sizeof(tPacket));
	}
	else if (fWord)
	{
		SCMDPACKETUSTAT16 tPacket;

		tPacket.bCmd = 159;
		tPacket.bStat = (BYTE)wStat;
		tPacket.dwUnitId = UnitGetId(hUnit);
		tPacket.wValue = (WORD)dwValue;
		SCmdQueue(ptClient, &tPacket, sizeof(tPacket));
	}
	else
	{
		SCMDPACKETUSTAT32 tPacket;

		tPacket.bCmd = 160;
		tPacket.bStat = (BYTE)wStat;
		tPacket.dwUnitId = UnitGetId(hUnit);
		tPacket.dwValue = dwValue;
		SCmdQueue(ptClient, &tPacket, sizeof(tPacket));
	}
}

void __fastcall SCmdSendUnitStatDelta(CLIENT *ptClient, UNIT *hUnit, WORD wStat, DWORD dwOld, DWORD dwNew)
{
	BOOL fWord;

#line 1066
	D2ASSERT(wStat < ((BYTE) - 1));
	dwNew -= dwOld;
	fWord = dwNew < 65535;
	if (dwNew < 255)
	{
		SCMDPACKETUSTAT8 tPacket;

		tPacket.bCmd = 161;
		tPacket.bStat = (BYTE)wStat;
		tPacket.dwUnitId = UnitGetId(hUnit);
		tPacket.bValue = (BYTE)dwNew;
		SCmdQueue(ptClient, &tPacket, sizeof(tPacket));
	}
	else if (fWord)
	{
		SCMDPACKETUSTAT16 tPacket;

		tPacket.bCmd = 162;
		tPacket.bStat = (BYTE)wStat;
		tPacket.dwUnitId = UnitGetId(hUnit);
		tPacket.wValue = (WORD)dwNew;
		SCmdQueue(ptClient, &tPacket, sizeof(tPacket));
	}
	else
	{
		SCMDPACKETUSTAT32 tPacket;

		tPacket.bCmd = 160;
		tPacket.bStat = (BYTE)wStat;
		tPacket.dwUnitId = UnitGetId(hUnit);
		tPacket.dwValue = dwOld;
		SCmdQueue(ptClient, &tPacket, sizeof(tPacket));
	}
}

void __fastcall SCmdSendSkillEvent(CLIENT *ptClient, BYTE bArg, WORD wArg1, WORD wArg2, DWORD dwUnitType, DWORD dwUnitId, DWORD dwTargetType, DWORD dwTargetId, DWORD dwArg3, DWORD dwArg4)
{
	SCMDPACKETSKILLEVENT tPacket;

	memset(&tPacket, 0, sizeof(tPacket));
	tPacket.bCmd = 163;
	tPacket.bArg = bArg;
	tPacket.wArg1 = wArg1;
	tPacket.wArg2 = wArg2;
	tPacket.bUnitType = (BYTE)dwUnitType;
	tPacket.dwUnitId = dwUnitId;
	tPacket.bTargetType = (BYTE)dwTargetType;
	tPacket.dwTargetId = dwTargetId;
	tPacket.dwArg3 = dwArg3;
	tPacket.dwArg4 = dwArg4;
	SCmdQueue(ptClient, &tPacket, sizeof(tPacket));
}

void __fastcall SCmdSendUnitLife(CLIENT *ptClient, BYTE bType, DWORD dwUnitId, BYTE bLife)
{
	SCMDPACKETUNITLIFE tPacket;

	memset(&tPacket, 0, sizeof(tPacket));
	tPacket.bCmd = 171;
	tPacket.bType = bType;
	tPacket.dwUnitId = dwUnitId;
	tPacket.bLife = bLife;
	SCmdQueue(ptClient, &tPacket, sizeof(tPacket));
}

void __fastcall SCmdSendSkillDone(CLIENT *ptClient, BYTE bUnitType, DWORD dwUnitId, WORD wSkillId)
{
	SCMDPACKETSKILLDONE tPacket;

	memset(&tPacket, 0, sizeof(tPacket));
	tPacket.bCmd = 165;
	tPacket.bUnitType = bUnitType;
	tPacket.dwUnitId = dwUnitId;
	tPacket.wSkillId = wSkillId;
	SCmdQueue(ptClient, &tPacket, sizeof(tPacket));
}

void __fastcall SCmdSendStat(CLIENT *ptClient, BYTE bCmd, DWORD dwUnitId, WORD wStat, DWORD dwValue)
{
	SCMDPACKETUNITSTAT tPacket;

#line 1205
	D2ASSERT(wStat < ((BYTE) - 1));
	tPacket.bCmd = bCmd;
	tPacket.dwUnitId = dwUnitId;
	tPacket.bStat = (BYTE)wStat;
	tPacket.dwValue = dwValue;
	SCmdQueue(ptClient, &tPacket, sizeof(tPacket));
}

void __fastcall SCmdSendPlayerStatsPacked(CLIENT *ptClient, WORD wLife, WORD wMana, WORD wStamina, BYTE bHpRegen, BYTE bManaRecovery, WORD wX, WORD wY, BYTE bDeltaX, BYTE bDeltaY)
{
	BITBUFFER tBits;
	BYTE abPacket[15];

	BitManipInitBuffer(&tBits, abPacket, 15);
	BitManipWrite(&tBits, 24, 8);
	BitManipWrite(&tBits, wLife, 15);
	BitManipWrite(&tBits, wMana, 15);
	BitManipWrite(&tBits, wStamina, 15);
	BitManipWrite(&tBits, bHpRegen, 7);
	BitManipWrite(&tBits, bManaRecovery, 7);
	BitManipWrite(&tBits, wX, 16);
	BitManipWrite(&tBits, wY, 16);
	BitManipWrite(&tBits, bDeltaX, 8);
	BitManipWrite(&tBits, bDeltaY, 8);
	SCmdQueue(ptClient, abPacket, BitManipGetBytesUsed(&tBits));
}

void __fastcall SCmdSendLifeManaStamina(CLIENT *ptClient, WORD wLife, WORD wMana, WORD wStamina, WORD wX, WORD wY, BYTE bDeltaX, BYTE bDeltaY)
{
	BITBUFFER tBits;
	BYTE abPacket[13];

	BitManipInitBuffer(&tBits, abPacket, 13);
	BitManipWrite(&tBits, 149, 8);
	BitManipWrite(&tBits, wLife, 15);
	BitManipWrite(&tBits, wMana, 15);
	BitManipWrite(&tBits, wStamina, 15);
	BitManipWrite(&tBits, wX, 16);
	BitManipWrite(&tBits, wY, 16);
	BitManipWrite(&tBits, bDeltaX, 8);
	BitManipWrite(&tBits, bDeltaY, 8);
	SCmdQueue(ptClient, abPacket, BitManipGetBytesUsed(&tBits));
}

void __fastcall SCmdSendStamina(CLIENT *ptClient, WORD wStamina, WORD wX, WORD wY, BYTE bDeltaX, BYTE bDeltaY)
{
	BITBUFFER tBits;
	BYTE abPacket[9];

	BitManipInitBuffer(&tBits, abPacket, 9);
	BitManipWrite(&tBits, 150, 8);
	BitManipWrite(&tBits, wStamina, 15);
	BitManipWrite(&tBits, wX, 16);
	BitManipWrite(&tBits, wY, 16);
	BitManipWrite(&tBits, bDeltaX, 8);
	BitManipWrite(&tBits, bDeltaY, 8);
	SCmdQueue(ptClient, abPacket, BitManipGetBytesUsed(&tBits));
}

void __fastcall SCmdSendSkill(CLIENT *ptClient, UNIT *hUnit, WORD wSkill, BYTE bSkillLevel, BYTE bRemove)
{
	SCMDPACKET1A tPacket;
	UNIT *hOwner;

	if (hUnit == NULL)
		return;
	if (ptClient == NULL)
	{
		if (UnitGetType(hUnit) != UNIT_MONSTER)
			return;
		hOwner = AiGetOwner(hUnit);
		if (hOwner == NULL)
			return;
#line 1295
		ptClient = SUnitGetClient(hOwner, D2_THIS_FILE, __LINE__);
		if (ptClient == NULL)
			return;
	}
	tPacket.bType = (BYTE)UnitGetType(hUnit);
	tPacket.bRemove = bRemove;
	tPacket.dwUnitId = UnitGetId(hUnit);
	tPacket.wSkill = wSkill;
	tPacket.bCmd = 33;
	tPacket.bField09 = bSkillLevel;
	tPacket.bBonus = (BYTE)SkillsGetBonusByKey(hUnit, wSkill);
	SCmdQueue(ptClient, &tPacket, sizeof(tPacket));
}

void __fastcall SCmdSendSkillState(CLIENT *ptClient, BYTE bType, DWORD dwUnitId, WORD wSkill, BYTE bCount)
{
	SCMDPACKET1A tPacket;
	UNIT *hUnit;

	tPacket.bType = bType;
	tPacket.bCmd = S2C_SKILL_UPDATE;
	tPacket.dwUnitId = dwUnitId;
	tPacket.wSkill = wSkill;
	tPacket.bField09 = bCount;
	hUnit = SUnitFind(ClientGetGame(ptClient), bType, dwUnitId);
	if (hUnit && StatsGetState(hUnit, STATE_PLAYERBODY))
		tPacket.bField0b = 1;
	else
		tPacket.bField0b = 0;
	SCmdQueue(ptClient, &tPacket, sizeof(tPacket));
}

void __fastcall SCmdSendCurrentSkill(CLIENT *ptClient, BYTE bType, DWORD dwUnitId, BOOL bLeft, WORD wSkillId, int nItemId)
{
	SCMDPACKET1C tPacket;

	tPacket.bType = bType;
	tPacket.bLeft = bLeft;
	tPacket.dwUnitId = dwUnitId;
	tPacket.bCmd = S2C_SKILL_TOGGLE;
	tPacket.wSkillId = wSkillId;
	tPacket.nItemId = nItemId;
	SCmdQueue(ptClient, &tPacket, sizeof(tPacket));
}

void __fastcall SCmdSendSkillList(CLIENT *ptClient, UNIT *hUnit)
{
	void *hSkillInfo;
	void *hSkill;
	int nSkills;
	GAME *ptGame;
	SCMDSKILLLIST *ptPacket;
	SCMDSKILLLEVEL *ptSkill;
	int nSize;

#line 1367
	D2ASSERT(hUnit);
	hSkillInfo = hUnit->ptSkills;
#line 1370
	D2ASSERT(hSkillInfo);
	hSkill = SkillsHeadGetFirst(hSkillInfo);
	nSkills = 0;
	while (hSkill)
	{
		hSkill = SkillsNodeGetNext(hSkill);
		nSkills++;
	}
	ptGame = ClientGetGame(ptClient);
	nSize = nSkills * sizeof(SCMDSKILLLEVEL) + sizeof(SCMDSKILLLIST) - sizeof(SCMDSKILLLEVEL);
#line 1381
	ptPacket = (SCMDSKILLLIST *)D2ALLOCPOOL(ptGame->pMemPool, nSize);
	ptSkill = ptPacket->atSkills;
	ptPacket->bCmd = 148;
#line 1387
	D2ASSERT(nSkills < 256);
	ptPacket->bCount = (BYTE)nSkills;
	ptPacket->dwUnitId = UnitGetId(hUnit);
	for (hSkill = SkillsHeadGetFirst(hSkillInfo); hSkill; )
	{
		ptSkill->bLevel = (BYTE)SkillsCalcNodeLevel(hUnit, hSkill, 0);
#line 1395
		ptSkill->wSkillId = (WORD)SkillsGetNodeType(hSkill, D2_THIS_FILE, __LINE__);
		hSkill = SkillsNodeGetNext(hSkill);
		ptSkill++;
	}
	SCmdQueue(ptClient, ptPacket, nSize);
#line 1403
	D2FREEPOOL(ptGame->pMemPool, ptPacket);
}

void __fastcall SCmdSendChat(CLIENT *ptClient, SCMDCHATDATA *pChatData)
{
	SCMDCHATDATA tPacket;
	char *pszText;
	int nLength;

#line 1463
	D2ASSERT(strlen((char *)pChatData->bCustomText) < CHAT_MAX_CHAR_LENGTH);
	if (pChatData->bCustomText[CHAT_MAX_CHAR_LENGTH - 1])
		pChatData->bCustomText[CHAT_MAX_CHAR_LENGTH - 1] = 0;
	tPacket.bCmd = pChatData->bCmd;
	tPacket.bKind = pChatData->bKind;
	tPacket.field_02 = pChatData->field_02;
	tPacket.bType = pChatData->bType;
	tPacket.dwId = pChatData->dwId;
	tPacket.bColor = pChatData->bColor;
	tPacket.bLevel = pChatData->bLevel;
	pszText = tPacket.szName + SStrCopy(tPacket.szName, pChatData->szName, sizeof(tPacket.szName)) + 1;
	nLength = pszText - (char *)&tPacket;
	SCmdQueue(ptClient, &tPacket, nLength + SStrCopy(pszText, (const char *)pChatData->bCustomText, CHAT_MAX_CHAR_LENGTH) + 1);
}

void __fastcall SCmdSendSystemMsg(CLIENT *ptClient, const GAMEPLAYERMSG *pSystemMsg)
{
	GAMEPLAYERMSG tMsg;

#line 1495
	D2ASSERT(strlen((char*)pSystemMsg->bPlayerName) < MAX_PLR_NAME_LEN);
	tMsg = *pSystemMsg;
	SCmdQueue(ptClient, &tMsg, sizeof(tMsg));
}

void __fastcall SCmdSendUnitMessage(CLIENT *ptClient, const SCMDNPCTEXT *ptPacket)
{
	SCMDNPCTEXT tPacket;

	tPacket = *ptPacket;
	SCmdQueue(ptClient, &tPacket, sizeof(tPacket));
}

void __fastcall SCmdSendEnv(CLIENT *ptClient, SCMDENVPACKET *ptPacket)
{
	SCMDENVPACKET tPacket;

	tPacket = *ptPacket;
	SCmdQueue(ptClient, &tPacket, sizeof(tPacket));
}

void __fastcall SCmdSendPlayer(CLIENT *ptClient, UNIT *hUnit, CLIENT *ptOwner)
{
	SCMDPACKET54 tPacket;
	PLRINFO *ptPlrInfo;
	char *pszNext;
	int nSize;

	ptPlrInfo = UnitGetPlrInfo(hUnit);
	memset(&tPacket, 0, sizeof(tPacket));
	tPacket.bCmd = S2C_PLAYER_LIST_ENTRY;
	tPacket.dwUnitId = UnitGetId(hUnit);
	tPacket.bClass = (BYTE)UnitGetClass(hUnit);
	tPacket.wLevel = (WORD)StatsUnitGetValue(hUnit, STATS_LEVEL, 0);
	tPacket.wParty = (WORD)SUnitGetParty(hUnit);
	tPacket.wField1a = 0;
	tPacket.wButton = 0;
	tPacket.wField1e = ClientGetGuildField(ptOwner);
	SStrCopy(tPacket.szName, (const char *)ptPlrInfo, 2147483647);
	ClientGetGuildTag(ptOwner, (DWORD *)tPacket.szText);
	pszNext = &tPacket.szText[strlen(tPacket.szText) + 1];
	ClientGetGuildName(ptOwner, pszNext);
	nSize = strlen(pszNext) + (pszNext - tPacket.szText) + 35;
	tPacket.wSize = (WORD)nSize;
	SCmdQueue(ptClient, &tPacket, nSize);
	if (UnitGetType(hUnit) == UNIT_PLAYER)
		PlayerPetsSendAll(ptClient, hUnit);
}

void __fastcall SCmdSendRosterRemove(CLIENT *ptClient, DWORD dwValue)
{
	SCMDPACKET5 tPacket;

	tPacket.dwValue = dwValue;
	tPacket.bCmd = S2C_ROSTER_REMOVE;
	SCmdQueue(ptClient, &tPacket, sizeof(tPacket));
}

void __fastcall SCmdSendTradeEvent(CLIENT *ptClient, BYTE bValue)
{
	BYTE abPacket[2];

	abPacket[1] = bValue;
	abPacket[0] = 119;
	SCmdQueue(ptClient, abPacket, sizeof(abPacket));
}

void __fastcall SCmdSendTradeName(CLIENT *ptClient, const SCMDTRADENAME *ptPacket)
{
	SCMDTRADENAME tPacket;

	tPacket = *ptPacket;
	SCmdQueue(ptClient, &tPacket, sizeof(tPacket));
}

void __fastcall SCmdSendPet(CLIENT *ptClient, BYTE bAdd, DWORD bPetType, DWORD dwPetId, DWORD dwOwnerId, WORD wClassId)
{
	SCMDPACKET6D tPacket;

	memset(&tPacket, 0, sizeof(tPacket));
	tPacket.bAdd = bAdd;
	tPacket.bPetType = bPetType;
	tPacket.wClassId = wClassId;
	tPacket.dwUnitId = dwPetId;
	tPacket.bCmd = 122;
	tPacket.dwOwnerId = dwOwnerId;
	SCmdQueue(ptClient, &tPacket, sizeof(tPacket));
}

void __fastcall SCmdSendHireling(CLIENT *ptClient, BYTE bUnused, DWORD bPetType, DWORD dwPetId, DWORD dwOwnerId, WORD wClassId, DWORD dwSeed, DWORD dwHireId)
{
	SCMDPACKET74 tPacket;

	memset(&tPacket, 0, sizeof(tPacket));
	tPacket.bPetType = bPetType;
	tPacket.dwUnitId = dwPetId;
	tPacket.dwOwnerId = dwOwnerId;
	tPacket.wClassId = wClassId;
	tPacket.dwSeed = dwSeed;
	tPacket.bCmd = 129;
	tPacket.dwHireId = dwHireId;
	SCmdQueue(ptClient, &tPacket, sizeof(tPacket));
}

void __fastcall SCmdSendTradeGold(CLIENT *ptClient, DWORD dwGold, BYTE bOwnOffer)
{
	SCMDPACKET6 tPacket;

	tPacket.dwField02 = dwGold;
	tPacket.bCmd = 121;
	tPacket.bField01 = bOwnOffer;
	SCmdQueue(ptClient, &tPacket, sizeof(tPacket));
}

HPTRACK *SCmdGetPetTrack(UNIT *hUnit);
BOOL SCmdLifeChanged(UNIT *hPlayer, UNIT *hUnit, HPTRACK *ptTrack, int nLife);
static BOOL SCmdPartyLifeChanged(UNIT *hPlayer, UNIT *hUnit, int nLife, int nLevelId);

static inline BOOL SCmdPetLifeChanged(UNIT *hPlayer, UNIT *hUnit, int nLife)
{
	HPTRACK *ptTrack;
	UNIT *hOwner;
	BOOL bChanged;

	hOwner = AiGetOwner(hUnit);
	if (hOwner != hPlayer)
		return FALSE;
	ptTrack = SCmdGetPetTrack(hUnit);
	if (ptTrack == NULL)
		return FALSE;
	if (ptTrack->nLife == nLife)
		return FALSE;
	bChanged = SCmdLifeChanged(hPlayer, hUnit, ptTrack, nLife);
	return bChanged;
}

static __inline BOOL SCmdUnitLifeChanged(CLIENT *ptClient, UNIT *hUnit, int nLife, int nLevelId)
{
	UNIT *hPlayer;

	hPlayer = ClientGetPlayerUnit(ptClient, FALSE);
#line 1807
	D2ASSERT(hPlayer);
	switch (UnitGetType(hUnit))
	{
	case UNIT_PLAYER:
		return SCmdPartyLifeChanged(hPlayer, hUnit, nLife, nLevelId);
	case UNIT_MONSTER:
		return SCmdPetLifeChanged(hPlayer, hUnit, nLife);
	}
	return FALSE;
}

void __fastcall SCmdSendLife(CLIENT *ptClient, UNIT *hUnit)
{
	SCMDPACKETLIFE tPacket;
	SCMDPACKET83 tPosition;
	int nLife;
	UNIT *hPlayer;

#line 1831
	D2ASSERT(hUnit);
	nLife = UnitCalcLifePercent(hUnit);
	memset(&tPacket, 0, sizeof(tPacket));
	tPacket.bCmd = 127;
	if (UnitGetType(hUnit) == UNIT_PLAYER)
		tPacket.bIsPlayer = TRUE;
	tPacket.dwUnitId = UnitGetId(hUnit);
	tPacket.wLife = (WORD)nLife;
	if (nLife >= 65535)
		tPacket.wLife = 65535;
	tPacket.wLevelId = (WORD)DungeonRoomGetLevelId(UnitGetPathRoom(hUnit));
	if (SCmdUnitLifeChanged(ptClient, hUnit, nLife, tPacket.wLevelId))
		SCmdQueue(ptClient, &tPacket, sizeof(tPacket));
	if (!tPacket.bIsPlayer)
		return;
	hPlayer = ClientGetPlayerUnit(ptClient, FALSE);
	if ((int)UnitGetProximityMetric(hPlayer, hUnit) > 50)
	{
		memset(&tPosition, 0, sizeof(tPosition));
		tPosition.bCmd = 144;
		tPosition.dwUnitId = UnitGetId(hUnit);
		tPosition.dwX = UnitReadX(hUnit);
		tPosition.dwY = UnitReadY(hUnit);
		SCmdQueue(ptClient, &tPosition, sizeof(tPosition));
	}
}

HPTRACK *SCmdGetPetTrack(UNIT *hUnit)
{
	MONSTERDATA *ptMonsterData;

	ptMonsterData = UnitReadMonsterData(hUnit);
	if (ptMonsterData)
		return &ptMonsterData->tHpTrack;
	return NULL;
}

static __inline BOOL SCmdTrackLife(HPTRACK *ptTrack, int nLife)
{
	int nDiff;

	nDiff = nLife - ptTrack->nLife;
	if (!nDiff)
		return FALSE;
	if (nDiff < 0)
		nDiff = -nDiff;
	if (nDiff > 8)
	{
		ptTrack->bSkipped = 0;
		ptTrack->nLife = nLife;
		return TRUE;
	}
	ptTrack->bSkipped++;
	if (ptTrack->bSkipped > 6)
	{
		ptTrack->bSkipped = 0;
		ptTrack->nLife = nLife;
		return TRUE;
	}
	return FALSE;
}

BOOL SCmdLifeChanged(UNIT *hPlayer, UNIT *hUnit, HPTRACK *ptTrack, int nLife)
{
	return SCmdTrackLife(ptTrack, nLife);
}

static BOOL SCmdPartyLifeChanged(UNIT *hPlayer, UNIT *hUnit, int nLife, int nLevelId)
{
	GAME *ptGame;
	WORD wParty;
	PLRINFO *ptPlrInfo;
	HPTRACK *ptTrack;
	DWORD dwUnitId;

	ptGame = SUnitGetGame(hPlayer);
	if (ptGame == NULL)
		return FALSE;
	wParty = PartyGetId(ptGame, hPlayer);
	if (wParty == 65535 || wParty != PartyGetId(ptGame, hUnit))
		return FALSE;
	ptPlrInfo = UnitGetPlrInfo(hPlayer);
	if (ptPlrInfo == NULL)
		return FALSE;
	ptTrack = ptPlrInfo->ptHpTrack;
	dwUnitId = UnitGetId(hUnit);
	while (1)
	{
		if (ptTrack == NULL)
			break;
		if (dwUnitId == ptTrack->dwUnitId)
			goto lFound;
		ptTrack = ptTrack->ptNext;
	}
#line 1783
	ptTrack = (HPTRACK *)D2ALLOCPOOL(ptGame->pMemPool, sizeof(HPTRACK));
	if (ptTrack == NULL)
		return FALSE;
	memset(ptTrack, 0, sizeof(HPTRACK));
	ptTrack->ptNext = ptPlrInfo->ptHpTrack;
	ptPlrInfo->ptHpTrack = ptTrack;
	ptTrack->dwUnitId = dwUnitId;
lFound:
	if (ptTrack->nLevelId != nLevelId)
	{
		ptTrack->nLife = nLife;
		ptTrack->nLevelId = nLevelId;
		return TRUE;
	}
	return SCmdTrackLife(ptTrack, nLife);
}

#pragma pack(push, 1)
struct SCmdItemEx
{
	BYTE		bCmd;
	BYTE		bAction;
	BYTE		bSize;
	BYTE		bCategory;
	DWORD		dwUnitId;
	BYTE		abData[244];
};
struct SCMDITEMOWNEDEX
{
	BYTE		bCmd;
	BYTE		bAction;
	BYTE		bSize;
	BYTE		bCategory;
	DWORD		dwUnitId;
	BYTE		bOwnerType;
	DWORD		dwOwnerId;
	BYTE		abData[244];
};
#pragma pack(pop)

void __fastcall SCmdSendItemOwnedEx(CLIENT *ptClient, UNIT *hOwner, UNIT *hItem, BYTE bAction, DWORD dwFlags, BOOL fBrief);

static inline BOOL SCmdSendSocketed(CLIENT *ptClient, UNIT *hItem, DWORD dwFlags)
{
	void *pNode;
	UNIT *hSocketed;
	void *pInventory;

	if (!ITEMSGetTypeHasInv(hItem) || ITEMSMaskFlags(dwFlags, 32))
		return FALSE;
	pInventory = hItem->ptInventory;
	if (pInventory == NULL)
		return FALSE;
	for (pNode = INVENTORYGetCategoryListHead(pInventory); pNode; pNode = INVENTORYNodeGetNext(pNode))
	{
		hSocketed = INVENTORYNodeGetKeyA(pNode);
		ITEMSSetOrClearFlags(&dwFlags, 8, TRUE);
		SCmdSendItemOwnedEx(ptClient, hItem, hSocketed, 19, dwFlags, FALSE);
	}
	return TRUE;
}

void __fastcall SCmdSendItemEx(CLIENT *ptClient, UNIT *hItem, BYTE bAction, DWORD dwFlags, BOOL fBrief)
{
	SCmdItemEx tPacket;
	UNIT *hUnit;
	DWORD dwOldFlags;
	int len;

	hUnit = ClientGetPlayerUnit(ptClient, FALSE);
#line 1912
	D2ASSERT(hUnit);
	tPacket.bCmd = 156;
	tPacket.bAction = bAction;
	tPacket.dwUnitId = UnitGetId(hItem);
	tPacket.bCategory = UnitTestEquipSlotConflict(hUnit, hItem);
	dwOldFlags = ITEMSDataGetFlags(hItem);
	ITEMSDataSetFlags(hItem, dwFlags, TRUE);
	memset(tPacket.abData, 0, sizeof(tPacket.abData));
	len = ITEMSPackItem(hItem, tPacket.abData, sizeof(tPacket.abData), FALSE, FALSE, fBrief) + sizeof(tPacket) - sizeof(tPacket.abData);
#line 1930
	D2ASSERT(len <= sizeof(SCmdItemEx));
	tPacket.bSize = (BYTE)len;
	ITEMSDataSetFlags(hItem, -1, FALSE);
	ITEMSDataSetFlags(hItem, dwOldFlags, TRUE);
	SCmdQueue(ptClient, &tPacket, tPacket.bSize);
	SCmdSendSocketed(ptClient, hItem, dwFlags);
}

void __fastcall SCmdSendItemOwnedEx(CLIENT *ptClient, UNIT *hOwner, UNIT *hItem, BYTE bAction, DWORD dwFlags, BOOL fBrief)
{
	SCMDITEMOWNEDEX tPacket;
	DWORD dwOldFlags;
	int len;

	tPacket.bCmd = 157;
	tPacket.bAction = bAction;
	tPacket.bCategory = UnitTestEquipSlotConflict(hOwner, hItem);
	tPacket.dwUnitId = UnitGetId(hItem);
	tPacket.bOwnerType = (BYTE)UnitGetType(hOwner);
	tPacket.dwOwnerId = UnitGetId(hOwner);
	dwOldFlags = ITEMSDataGetFlags(hItem);
	ITEMSDataSetFlags(hItem, dwFlags, TRUE);
	len = ITEMSPackItem(hItem, tPacket.abData, sizeof(tPacket.abData), FALSE, FALSE, fBrief) + sizeof(tPacket) - sizeof(tPacket.abData);
#line 1971
	D2ASSERT(len <= sizeof(SCmdItemEx));
	ITEMSDataSetFlags(hItem, -1, FALSE);
	ITEMSDataSetFlags(hItem, dwOldFlags, TRUE);
	tPacket.bSize = (BYTE)len;
	SCmdQueue(ptClient, &tPacket, (BYTE)len);
	SCmdSendSocketed(ptClient, hItem, dwFlags);
}

#define UnitGetClient(hUnit)	SUnitGetClient((hUnit), D2_THIS_FILE, __LINE__)

void __fastcall SCmdSendItemNoOwner(CLIENT *ptClient, UNIT *hItem, DWORD dwFlags)
{
	SCmdSendItemEx(ptClient, hItem, 0, dwFlags, FALSE);
}

void __fastcall SCmdSendItemToCursor(CLIENT *hClient, UNIT *hUnit, UNIT *hItem, DWORD dwFlags)
{
#line 2001
	D2ASSERT(UnitGetClient(hUnit) == hClient);
	UnitSetX(hItem, 0);
	UnitSetY(hItem, 0);
	SCmdSendItemEx(hClient, hItem, 1, dwFlags, FALSE);
}

void __fastcall SCmdSendItemDropped(CLIENT *hClient, UNIT *hUnit, UNIT *hItem, DWORD dwFlags)
{
#line 2012
	D2ASSERT(UnitGetClient(hUnit) == hClient);
	SCmdSendItemEx(hClient, hItem, 2, dwFlags, FALSE);
}

void __fastcall SCmdSendItemOnGround(CLIENT *hClient, UNIT *hUnit, UNIT *hItem, DWORD dwFlags)
{
#line 2021
	D2ASSERT(UnitGetClient(hUnit) == hClient);
	SCmdSendItemEx(hClient, hItem, 3, dwFlags, FALSE);
}

void __fastcall SCmdSendItemToGrid(CLIENT *hClient, UNIT *hUnit, UNIT *hItem, DWORD dwFlags)
{
#line 2030
	D2ASSERT(UnitGetClient(hUnit) == hClient);
	SCmdSendItemEx(hClient, hItem, 4, dwFlags, FALSE);
}

void __fastcall SCmdSendItemFromGrid(CLIENT *hClient, UNIT *hUnit, UNIT *hItem, DWORD dwFlags)
{
	BYTE bPage;

#line 2049
	D2ASSERT(UnitGetClient(hUnit) == hClient);
	bPage = ITEMSDataGetPage(hItem);
	ITEMSDataSetPage(hItem, ITEMSDataGetPreviousPage(hItem));
	SCmdSendItemOwnedEx(hClient, hUnit, hItem, 5, dwFlags, FALSE);
	ITEMSDataSetPage(hItem, bPage);
}

void __fastcall SCmdSendItemEquip(CLIENT *ptClient, UNIT *hOwner, UNIT *hItem, DWORD dwFlags)
{
	SCmdSendItemOwnedEx(ptClient, hOwner, hItem, 6, dwFlags, FALSE);
}

void __fastcall SCmdSendItemSwapHands(CLIENT *ptClient, UNIT *hOwner, UNIT *hItem, DWORD dwFlags)
{
	SCmdSendItemOwnedEx(ptClient, hOwner, hItem, 7, dwFlags, FALSE);
}

void __fastcall SCmdSendItemUnequip(CLIENT *ptClient, UNIT *hOwner, UNIT *hItem, DWORD dwFlags)
{
	SCmdSendItemOwnedEx(ptClient, hOwner, hItem, 8, dwFlags, FALSE);
}

void __fastcall SCmdSendItemSwapBodyLoc(CLIENT *ptClient, UNIT *hOwner, UNIT *hItem, DWORD dwFlags)
{
	SCmdSendItemOwnedEx(ptClient, hOwner, hItem, 9, dwFlags, FALSE);
}

void __fastcall SCmdSendItemSwapWeapons(CLIENT *ptClient, UNIT *hOwner, UNIT *hItem, DWORD dwFlags)
{
	SCmdSendItemOwnedEx(ptClient, hOwner, hItem, 23, dwFlags, FALSE);
}

void __fastcall SCmdSendItemStack(CLIENT *hClient, UNIT *hUnit, UNIT *hItem, DWORD dwFlags)
{
#line 2120
	D2ASSERT(UnitGetClient(hUnit) == hClient);
	SCmdSendItemEx(hClient, hItem, 10, dwFlags, FALSE);
}

void __fastcall SCmdSendItemSwapGrid(CLIENT *hClient, UNIT *hUnit, UNIT *hItem, DWORD dwFlags)
{
#line 2130
	D2ASSERT(UnitGetClient(hUnit) == hClient);
	SCmdSendItemEx(hClient, hItem, 13, dwFlags, FALSE);
}

void __fastcall SCmdSendItemToBelt(CLIENT *hClient, UNIT *hUnit, UNIT *hItem, DWORD dwFlags)
{
#line 2139
	D2ASSERT(UnitGetClient(hUnit) == hClient);
	SCmdSendItemEx(hClient, hItem, 14, dwFlags, FALSE);
}

void __fastcall SCmdSendItemFromBelt(CLIENT *ptClient, UNIT *hOwner, UNIT *hItem, DWORD dwFlags)
{
	SCmdSendItemEx(ptClient, hItem, 15, dwFlags, FALSE);
}

void __fastcall SCmdSendItemSwapBelt(CLIENT *ptClient, UNIT *hOwner, UNIT *hItem, DWORD dwFlags)
{
	SCmdSendItemEx(ptClient, hItem, 16, dwFlags, FALSE);
}

#pragma pack(push, 1)
struct SCMDPACKET37
{
	BYTE		bCmd;
	DWORD		dwUnitId;
	BYTE		bGate;
	BYTE		bStat;
	DWORD		dwValue;
};
struct SCMDPACKET38
{
	BYTE		bCmd;
	BYTE		bSpellIcon;
	DWORD		dwUnitId;
	WORD		wSkillId;
};
struct SCMDPACKET70
{
	BYTE		bCmd;
	BYTE		bType;
	DWORD		dwUnitId;
	DWORD		dwOtherId;
	DWORD		dwAction;
	DWORD		dwFlagValue;
};
struct SCMDPACKET46
{
	BYTE		bCmd;
	BYTE		bSourceType;
	DWORD		dwSourceId;
	DWORD		dwSkillId;
	BYTE		bField08;
	WORD		wX;
	WORD		wY;
	WORD		wField0d;
};
struct SCMDPACKET45
{
	BYTE		bCmd;
	BYTE		bSourceType;
	DWORD		dwSourceId;
	WORD		wSkillId;
	BYTE		bSkillLevel;
	BYTE		bType;
	DWORD		dwUnitId;
	WORD		wField0e;
};
struct SCMDPACKETQUESTS
{
	BYTE		bCmd;
	BYTE		bType;
	DWORD		dwUnitId;
	BYTE		bField06;
	BYTE		abQuests[96];
};
struct SCMDPACKET7
{
	BYTE		bCmd;
	BYTE		bType;
	DWORD		dwUnitId;
	BYTE		unobserved_06;
};
struct SCMDPACKET15
{
	BYTE		bCmd;
	BYTE		bField01;
	BYTE		bResult;
	BYTE		unobserved_03[4];
	DWORD		dwUnitId;
	DWORD		dwGold;
};
struct SCMDPACKET11
{
	BYTE		bCmd;
	BYTE		bType;
	DWORD		dwUnitId;
	WORD		wOverlay;
};
struct SCMDPACKET12
{
	BYTE		bCmd;
	BYTE		bType;
	DWORD		dwUnitId;
	BYTE		abStates[20];
};
struct SCMDPACKET13
{
	BYTE		bCmd;
	BYTE		bType;
	DWORD		dwUnitId;
	DWORD		dwState;
	DWORD		dwValue;
};
struct SCMDPACKET14
{
	BYTE		bCmd;
	BYTE		bType;
	DWORD		dwUnitId;
	DWORD		dwState;
	DWORD		dwValue;
	DWORD		dwValue2;
};
struct SCMDPACKET4E
{
	BYTE		bCmd;
	DWORD		dwUnitId;
	WORD		wClassId;
	WORD		wX;
	WORD		wY;
	BYTE		bLife;
	BYTE		bMode;
};
struct SCMDPACKET4F
{
	BYTE		bCmd;
	DWORD		dwUnitId;
	WORD		wClass;
	WORD		wX;
	WORD		wY;
	BYTE		bLife;
	BYTE		bMode;
	WORD		wFlags;
	DWORD		dwOwnerId;
	WORD		wNameNumber;
	BYTE		abComponentVariations[16];
	BYTE		abUniqueMods[9];
};
struct SCMDPACKET50
{
	BYTE		bCmd;
	DWORD		dwUnitId;
	BYTE		bType;
	WORD		wNameNumber;
	WORD		wUniqueMods01;
	WORD		wUniqueMods2;
	WORD		wChampion;
};
struct SCMDPACKET59
{
	BYTE		bCmd;
	BYTE		bFlags;
	BYTE		bLevelId;
	DWORD		dwUnitId;
};
struct SCMDPACKET2
{
	BYTE		bCmd;
	BYTE		bValue;
};
struct SCMDPACKET5E
{
	BYTE		bCmd;
	DWORD		dwUnitId;
	WORD		wTag;
};
struct SCMDPACKET67
{
	BYTE		bCmd;
	BYTE		bGate;
	DWORD		dwUnitId;
	DWORD		dwOtherId;
};
struct SCMDPACKET6E
{
	BYTE		bCmd;
	BYTE		bKey;
	WORD		wSkillId;
	DWORD		dwItemId;
};
struct SCMDPACKET75
{
	BYTE		bCmd;
	DWORD		dwUnitId;
	char		szName[16];
	DWORD		dwObjectId;
	DWORD		dwObjectIdB;
};
struct SCMDPACKET76
{
	BYTE		bCmd;
	char		szCode[4];
	WORD		wOffset;
	WORD		wLength;
	WORD		wTotalSize;
	BYTE		abData[412 - 11];
};
struct SCMDPACKET77
{
	BYTE		bCmd;
	BYTE		bCounter;
	BYTE		abData[404 - 2];
};
struct SCMDPACKET7E
{
	BYTE		bCmd;
	DWORD		dwUnitId;
	BYTE		bButton;
};
struct SCMDPACKET7F
{
	BYTE		bCmd;
	DWORD		dwUnitId;
	DWORD		dwOtherId;
	WORD		wFlags;
};
struct SCMDPACKET80
{
	BYTE		bCmd;
	DWORD		dwUnitId;
	WORD		wParty;
};
struct SCMDPACKET81
{
	BYTE		bCmd;
	BYTE		bAdd;
	DWORD		dwUnitId;
	DWORD		dwBodyId;
};
struct SCMDPACKET79
{
	BYTE		bCmd;
	WORD		wOffset;
	WORD		wLength;
	WORD		wTotal;
	BYTE		abData[400];
};
struct SCMDPACKET7A
{
	BYTE		bCmd;
	char		szText[404 - 1];
};
struct SCMDDATA82
{
	DWORD		dwTick;
	DWORD		dwTicks;
	BYTE		abField09[24];
};
struct SCMDPACKET82
{
	BYTE		bCmd;
	SCMDDATA82	tData;
};
struct SCMDPACKET16
{
	BYTE		bCmd;
	WORD		wSize;
	BYTE		bCount;
	CLIENTNEARUNIT	atNear[1];
};
#pragma pack(pop)

void __fastcall SCmdQueueRelation(GAME *ptGame, UNIT *hUnit, void *pPacket);
void __fastcall SCmdQueueParty(GAME *ptGame, UNIT *hUnit, void *pPacket);
void __fastcall SCmdQueueCorpse(GAME *ptGame, UNIT *hUnit, void *pPacket);

static __inline void SCmdWriteNumber(BITBUFFER *ptBits, DWORD dwValue)
{
	if (dwValue < 256)
	{
		BitManipWrite(ptBits, 0, 1);
		BitManipWrite(ptBits, dwValue, 8);
	}
	else
	{
		BitManipWrite(ptBits, 1, 1);
		if (dwValue < 65536)
		{
			BitManipWrite(ptBits, 0, 1);
			BitManipWrite(ptBits, dwValue, 16);
		}
		else
		{
			BitManipWrite(ptBits, 1, 1);
			BitManipWrite(ptBits, dwValue, 32);
		}
	}
}

void __fastcall SCmdSendItemStat(CLIENT *ptClient, UNIT *hUnit, BYTE bGate, int nStat, DWORD dwValue, WORD wLayer)
{
	SCMDPACKETITEMSTAT tPacket;
	BITBUFFER tBits;

	memset(&tPacket, 0, sizeof(tPacket));
	tPacket.bCmd = 62;
	BitManipInitBuffer(&tBits, tPacket.abBits, sizeof(tPacket.abBits));
	SCmdWriteNumber(&tBits, UnitGetId(hUnit));
	BitManipWrite(&tBits, bGate != 0, 1);
	BitManipWrite(&tBits, nStat, 9);
	SCmdWriteNumber(&tBits, dwValue);
	if (wLayer < 256)
	{
		BitManipWrite(&tBits, 0, 1);
		BitManipWrite(&tBits, wLayer, 8);
	}
	else
	{
		BitManipWrite(&tBits, 1, 1);
		BitManipWrite(&tBits, wLayer, 16);
	}
	tPacket.bSize = (BYTE)(BitManipGetBytesUsed(&tBits) + 2);
	SCmdQueue(ptClient, &tPacket, sizeof(tPacket));
}

void __fastcall SCmdSendSpellIcon(CLIENT *ptClient, UNIT *hUnit, BYTE bSpellIcon, DWORD fFlag, DWORD dwUnused, WORD wSkillId)
{
	SCMDPACKET38 tPacket;

	memset(&tPacket, 0, sizeof(tPacket));
	tPacket.bCmd = 63;
	if (fFlag)
	{
		tPacket.bSpellIcon = 255;
		if (hUnit)
			tPacket.dwUnitId = UnitGetId(hUnit);
		else
			tPacket.dwUnitId = 0;
	}
	else
	{
		tPacket.bSpellIcon = bSpellIcon;
		if (hUnit)
			tPacket.dwUnitId = UnitGetId(hUnit);
	}
	tPacket.wSkillId = wSkillId;
	SCmdQueue(ptClient, &tPacket, sizeof(tPacket));
}

void __fastcall SCmdSendItemHandToGrid(CLIENT *ptClient, UNIT *hOwner, UNIT *hItem, DWORD dwFlags)
{
	SCmdSendItemOwnedEx(ptClient, hOwner, hItem, 17, dwFlags, FALSE);
}

void __fastcall SCmdSendCursorCleared(CLIENT *ptClient, UNIT *hUnit)
{
	SCMDPACKET6 tPacket;

	memset(&tPacket, 0, sizeof(tPacket));
	tPacket.bCmd = 66;
	tPacket.bField01 = (BYTE)UnitGetType(hUnit);
	tPacket.dwField02 = UnitGetId(hUnit);
	SCmdQueue(ptClient, &tPacket, sizeof(tPacket));
}

void __fastcall SCmdSendSetHandItem(CLIENT *ptClient, UNIT *hOwner, UNIT *hItem)
{
	SCmdSendItemEx(ptClient, hItem, 18, 0, FALSE);
}

void __fastcall SCmdSendItemEquipFromGrid(CLIENT *ptClient, UNIT *hOwner, UNIT *hItem, DWORD dwFlags)
{
	SCmdSendItemOwnedEx(ptClient, hOwner, hItem, 20, dwFlags, FALSE);
}

void __fastcall SCmdSendItemsRefreshed(CLIENT *ptClient, UNIT *hUnit)
{
	SCMDPACKET41 tPacket;

	memset(&tPacket, 0, sizeof(tPacket));
	tPacket.bCmd = 71;
	tPacket.bType = (BYTE)UnitGetType(hUnit);
	tPacket.dwUnitId = UnitGetId(hUnit);
	SCmdQueue(ptClient, &tPacket, sizeof(tPacket));
}

void __fastcall SCmdSendEquipmentChecked(CLIENT *ptClient, UNIT *hUnit, BYTE bFlag)
{
	SCMDPACKET41 tPacket;

	memset(&tPacket, 0, sizeof(tPacket));
	tPacket.bCmd = S2C_INVENTORY_FLAG_SWEEP_LOCAL;
	tPacket.bFlag = bFlag;
	tPacket.bType = (BYTE)UnitGetType(hUnit);
	tPacket.dwUnitId = UnitGetId(hUnit);
	SCmdQueue(ptClient, &tPacket, sizeof(tPacket));
}

void __fastcall SCmdSendItemHeld(CLIENT *ptClient, UNIT *hOwner, UNIT *hItem, DWORD dwFlags)
{
	SCmdSendItemOwnedEx(ptClient, hOwner, hItem, 21, dwFlags, FALSE);
}

void __fastcall SCmdSendItemFlag(CLIENT *ptClient, UNIT *hUnit, UNIT *hOther, DWORD dwAction, DWORD dwFlagValue)
{
	SCMDPACKET70 tPacket;

	memset(&tPacket, 0, sizeof(tPacket));
	tPacket.bCmd = 125;
	tPacket.bType = (BYTE)UnitGetType(hUnit);
	tPacket.dwUnitId = UnitGetId(hUnit);
	tPacket.dwOtherId = UnitGetId(hOther);
	tPacket.dwAction = dwAction;
	tPacket.dwFlagValue = dwFlagValue;
	SCmdQueue(ptClient, &tPacket, sizeof(tPacket));
}

void __fastcall SCmdSendItemNoPlace(CLIENT *ptClient, UNIT *hOwner, UNIT *hItem, DWORD dwFlags)
{
	SCmdSendItemOwnedEx(ptClient, hOwner, hItem, 22, dwFlags, FALSE);
}

void __fastcall SCmdSendTargetPoint(CLIENT *ptClient, BYTE bSourceType, DWORD dwSourceId, WORD wX, WORD wY, DWORD dwSkillId, WORD wField0d, BYTE bSkillLevel, BOOL fAlternate)
{
	SCMDPACKET46 tPacket;

	tPacket.bCmd = fAlternate ? 154 : 77;
	tPacket.bSourceType = bSourceType;
	tPacket.dwSourceId = dwSourceId;
	tPacket.wX = wX;
	tPacket.wY = wY;
	tPacket.dwSkillId = dwSkillId;
	tPacket.bField08 = bSkillLevel;
	tPacket.wField0d = wField0d;
	SCmdQueue(ptClient, &tPacket, sizeof(tPacket));
}

void __fastcall SCmdSendUnitAt(CLIENT *ptClient, BYTE bSourceType, DWORD dwSourceId, BYTE bType, DWORD dwUnitId, WORD wSkillId, WORD wField0e, BYTE bSkillLevel, BOOL fAlternate)
{
	UNIT *hUnit;
	UNIT *hPlayer;
	GAMEROOM *hRoom;
	GAMEROOM *hUnitRoom;
	GAMEROOM **phNear;
	int nNumNear;
	int i;
	WORD wY;

	hUnit = SUnitFind(ClientGetGame(ptClient), bType, dwUnitId);
	if (hUnit == NULL)
	{
		SCMDPACKET45 tPacket;

		tPacket.bCmd = fAlternate ? 153 : 76;
		tPacket.bSourceType = bSourceType;
		tPacket.dwSourceId = dwSourceId;
		tPacket.bType = bType;
		tPacket.dwUnitId = dwUnitId;
		tPacket.wSkillId = wSkillId;
		tPacket.bSkillLevel = bSkillLevel;
		tPacket.wField0e = wField0e;
		SCmdQueue(ptClient, &tPacket, sizeof(tPacket));
		return;
	}
	hPlayer = ClientGetPlayerUnit(ptClient, FALSE);
	hRoom = UnitGetPathRoom(hPlayer);
	if (hRoom)
	{
		DungeonRoomGetNear(hRoom, &phNear, &nNumNear);
		hUnitRoom = UnitGetPathRoom(hUnit);
		for (i = 0; i < nNumNear; i++)
		{
			if (hUnitRoom == phNear[i])
			{
				SCMDPACKET45 tPacket;

				tPacket.bCmd = fAlternate ? 153 : 76;
				tPacket.bSourceType = bSourceType;
				tPacket.dwSourceId = dwSourceId;
				tPacket.bType = bType;
				tPacket.dwUnitId = dwUnitId;
				tPacket.wSkillId = wSkillId;
				tPacket.bSkillLevel = bSkillLevel;
				tPacket.wField0e = wField0e;
				SCmdQueue(ptClient, &tPacket, sizeof(tPacket));
				return;
			}
		}
	}
	wY = PathGetTargetY(hUnit->ptPath);
	{
		SCMDPACKET46 tPacket;

		tPacket.bCmd = fAlternate ? 154 : 77;
		tPacket.bSourceType = bSourceType;
		tPacket.dwSourceId = dwSourceId;
		tPacket.wX = PathGetTargetX(hUnit->ptPath);
		tPacket.wY = wY;
		tPacket.dwSkillId = wSkillId;
		tPacket.bField08 = bSkillLevel;
		tPacket.wField0d = wField0e;
		SCmdQueue(ptClient, &tPacket, sizeof(tPacket));
	}
}

void __fastcall SCmdSendItemCmd(CLIENT *ptClient, UNIT *hOwner, UNIT *hItem, BYTE bCmd)
{
	BOOL fBrief;
	BYTE bPage;

	switch (bCmd)
	{
	case 56:
		fBrief = FALSE;
#line 2497
		if (ITEMSTestModTypeMagicOrAbove(hItem) && !ITEMSDataTestFlagsDebug(hItem, ITEMFLAG_IDENTIFIED, __LINE__, D2_THIS_FILE))
			fBrief = TRUE;
		SCmdSendItemEx(ptClient, hItem, 11, 0, fBrief);
		break;
	case 57:
		bPage = ITEMSDataGetPage(hItem);
		ITEMSDataSetPage(hItem, ITEMSDataGetPreviousPage(hItem));
		SCmdSendItemEx(ptClient, hItem, 12, 0, FALSE);
		ITEMSDataSetPage(hItem, bPage);
		break;
	}
}

void __fastcall SCmdSendQuests(CLIENT *ptClient, BYTE bCmd, BYTE bType, DWORD dwUnitId, void *ptQuestRecord, BYTE bField06)
{
	SCMDPACKETQUESTS tPacket;

	tPacket.bType = bType;
	tPacket.dwUnitId = dwUnitId;
	tPacket.bCmd = bCmd;
	tPacket.bField06 = bField06;
	QuestRecordCopyOut(ptQuestRecord, tPacket.abQuests, sizeof(tPacket.abQuests), 0);
	SCmdQueue(ptClient, &tPacket, sizeof(tPacket));
}

void __fastcall SCmdSendInteractionStop(CLIENT *ptClient, BYTE bCmd, BYTE bType, DWORD dwUnitId, DWORD dwUnused)
{
	SCMDPACKET7 tPacket;

	tPacket.bCmd = bCmd;
	tPacket.bType = bType;
	tPacket.dwUnitId = dwUnitId;
	SCmdQueue(ptClient, &tPacket, sizeof(tPacket));
}

void __fastcall SCmdSendQuestRecord(CLIENT *ptClient, const void *pPacket)
{
	SCmdQueue(ptClient, pPacket, 97);
}

void __fastcall SCmdSendQuestStatus(CLIENT *ptClient, const SCMDQUESTSTATUS *ptPacket)
{
	SCMDQUESTSTATUS tPacket;

	tPacket = *ptPacket;
	SCmdQueue(ptClient, &tPacket, sizeof(tPacket));
}

void __fastcall SCmdSendNpcResult(CLIENT *ptClient, BYTE bCmd, BYTE bResult, DWORD dwGold, DWORD dwUnitId, BYTE bField01)
{
	SCMDPACKET15 tPacket;

	tPacket.bCmd = bCmd;
	tPacket.bResult = bResult;
	tPacket.dwGold = dwGold;
	tPacket.dwUnitId = dwUnitId;
	tPacket.bField01 = bField01;
	SCmdQueue(ptClient, &tPacket, sizeof(tPacket));
}

void __fastcall SCmdSendUnitSound(CLIENT *ptClient, const SCMDUNITEVENT *ptPacket)
{
	SCMDUNITEVENT tPacket;

	tPacket = *ptPacket;
	SCmdQueue(ptClient, &tPacket, sizeof(tPacket));
}

void __fastcall SCmdSendHire(CLIENT *ptClient, const SCMDHIRE *ptPacket)
{
	SCMDHIRE tPacket;

	tPacket = *ptPacket;
	SCmdQueue(ptClient, &tPacket, sizeof(tPacket));
}

void __fastcall SCmdSendQuestCommand(CLIENT *ptClient, const SCMDQUESTINFO *ptPacket)
{
	SCMDQUESTINFO tPacket;

	tPacket = *ptPacket;
	SCmdQueue(ptClient, &tPacket, sizeof(tPacket));
}

void __fastcall SCmdSendQuestList(CLIENT *ptClient, const void *pPacket)
{
	SCmdQueue(ptClient, pPacket, 38);
}

void __fastcall SCmdSendQuestLog(CLIENT *ptClient, const void *pPacket)
{
	SCmdQueue(ptClient, pPacket, 42);
}

void __fastcall SCmdSendOverlay(CLIENT *ptClient, BYTE bType, DWORD dwUnitId, WORD wOverlay)
{
	SCMDPACKET11 tPacket;

	tPacket.bCmd = 17;
	tPacket.dwUnitId = dwUnitId;
	tPacket.bType = bType;
	tPacket.wOverlay = wOverlay;
	SCmdQueue(ptClient, &tPacket, sizeof(tPacket));
}

void __fastcall SCmdSendMonsterMods(CLIENT *ptClient, DWORD dwUnitId, BYTE bType, WORD wNameNumber, WORD wUniqueMods01, WORD wUniqueMods2, WORD wChampion)
{
	SCMDPACKET50 tPacket;

	tPacket.dwUnitId = dwUnitId;
	tPacket.bType = bType;
	tPacket.wNameNumber = wNameNumber;
	tPacket.wUniqueMods01 = wUniqueMods01;
	tPacket.wUniqueMods2 = wUniqueMods2;
	tPacket.bCmd = 87;
	tPacket.wChampion = wChampion;
	SCmdQueue(ptClient, &tPacket, sizeof(tPacket));
}

void __fastcall SCmdSendUseItemState(CLIENT *ptClient, const SCMDITEMSTATE *ptPacket)
{
	SCMDITEMSTATE tPacket;

	tPacket = *ptPacket;
	SCmdQueue(ptClient, &tPacket, sizeof(tPacket));
}

void __fastcall SCmdSendObject(CLIENT *ptClient, UNIT *hObject)
{
	SCMDPACKET59 tPacket;

	tPacket.bCmd = 96;
	tPacket.bFlags = UnitGetObjectFlags(hObject);
	tPacket.bLevelId = hObject->uTypeData.ptObjectData->bKind;
	tPacket.dwUnitId = UnitGetId(hObject);
	SCmdQueue(ptClient, &tPacket, sizeof(tPacket));
}

void __fastcall SCmdSendVideo(CLIENT *ptClient, BYTE bValue)
{
	SCMDPACKET2 tPacket;

	tPacket.bValue = bValue;
	tPacket.bCmd = 97;
	SCmdQueue(ptClient, &tPacket, sizeof(tPacket));
}

void __fastcall SCmdSendWaypoints(CLIENT *ptClient, const SCMDWAYPOINTS *ptPacket)
{
	SCMDWAYPOINTS tPacket;

	tPacket = *ptPacket;
	SCmdQueue(ptClient, &tPacket, sizeof(tPacket));
}

void __fastcall SCmdSendArenaTag(CLIENT *ptClient, DWORD dwUnitId, WORD wTag)
{
	SCMDPACKET5E tPacket;

	tPacket.dwUnitId = dwUnitId;
	tPacket.bCmd = S2C_ROSTER_FIELD;
	tPacket.wTag = wTag;
	SCmdQueue(ptClient, &tPacket, sizeof(tPacket));
}

void __fastcall SCmdSendMissile(CLIENT *ptClient, const SCMDMISSILE *ptPacket)
{
	SCMDMISSILE tPacket;

	tPacket = *ptPacket;
	SCmdQueue(ptClient, &tPacket, sizeof(tPacket));
}

void __fastcall SCmdSendCorpseOwner(CLIENT *ptClient, UNIT *hUnit, UNIT *hOther, BOOL fGate)
{
	SCMDPACKET67 tPacket;

	tPacket.bCmd = 116;
	tPacket.bGate = (BYTE)fGate;
	tPacket.dwUnitId = UnitGetId(hUnit);
	tPacket.dwOtherId = UnitGetId(hOther);
	SCmdQueue(ptClient, &tPacket, sizeof(tPacket));
}

void __fastcall SCmdSendPlayerInfo(UNIT *hPlayer, UNIT *hUnit)
{
	SCMDPACKET68 tPlayer;
	CLIENT *ptPlayerClient;

#line 2809
	ptPlayerClient = SUnitGetClient(hPlayer, D2_THIS_FILE, __LINE__);
	memset(&tPlayer, 0, sizeof(tPlayer));
	tPlayer.bCmd = S2C_PARTY_UPDATE;
	tPlayer.dwUnitId = UnitGetId(hUnit);
	tPlayer.wLevel = (WORD)StatsUnitGetValue(hUnit, STATS_LEVEL, 0);
	tPlayer.wParty = SUnitGetParty(hUnit);
	tPlayer.wFlags = PlayerListGetFlags(hPlayer, hUnit);
	tPlayer.wButton = PlayerListGetState(hPlayer, hUnit);
	SCmdQueue(ptPlayerClient, &tPlayer, sizeof(tPlayer));
}

void __fastcall SCmdSendPair(CLIENT *ptClient, BYTE bKey, DWORD bSkillId, DWORD bHand, DWORD dwUnitId)
{
	SCMDPACKET6E tPacket;

	tPacket.bKey = bKey;
	tPacket.bCmd = S2C_CMD_0X6E;
	tPacket.wSkillId = (WORD)(bSkillId & 4095);
	tPacket.dwItemId = dwUnitId;
	if (bHand)
		tPacket.wSkillId |= 32768;
	SCmdQueue(ptClient, &tPacket, sizeof(tPacket));
}

void __fastcall SCmdSendMonRegionSeed(CLIENT *ptClient, DWORD dwValue)
{
	SCMDPACKET5 tPacket;

	tPacket.bCmd = S2C_CMD_H71;
	SCmdQueue(ptClient, &tPacket, sizeof(tPacket));
}

void __fastcall SCmdSendPortalOwner(GAME *ptGame, CLIENT *ptClient, DWORD dwObjectId, DWORD dwObjectIdB)
{
	SCMDPACKET75 tPacket;
	UNIT *hObject;
	UNIT *hPlayer;

	tPacket.bCmd = 130;
	hObject = SUnitFind(ptGame, UNIT_OBJECT, dwObjectId);
	tPacket.szName[0] = 0;
	if (hObject == NULL)
		return;
	hPlayer = SUnitFind(ptGame, UNIT_PLAYER, ObjectEvalGetLinkValue(hObject));
	if (hPlayer == NULL)
		return;
	SStrCopy(tPacket.szName, (const char *)UnitGetPlrInfo(hPlayer), sizeof(tPacket.szName));
	tPacket.dwUnitId = UnitGetId(hPlayer);
	tPacket.dwObjectId = dwObjectId;
	tPacket.dwObjectIdB = dwObjectIdB;
	SCmdQueue(ptClient, &tPacket, sizeof(tPacket));
}

void __fastcall SCmdSendRosterState(CLIENT *ptClient, DWORD dwUnitId, BYTE bButton)
{
	SCMDPACKET7E tPacket;

	tPacket.dwUnitId = dwUnitId;
	tPacket.bCmd = S2C_ROSTER_FLAG;
	tPacket.bButton = bButton;
	SCmdQueue(ptClient, &tPacket, sizeof(tPacket));
}

void __fastcall SCmdSendAllRelation(GAME *ptGame, DWORD dwUnitId, DWORD dwOtherId, WORD wFlags)
{
	SCMDPACKET7F tPacket;

	tPacket.dwUnitId = dwUnitId;
	tPacket.dwOtherId = dwOtherId;
	tPacket.wFlags = wFlags;
	tPacket.bCmd = S2C_ROSTER_PAIR;
	SUnitForEachPlayer(ptGame, SCmdQueueRelation, &tPacket);
}

void __fastcall SCmdQueueRelation(GAME *ptGame, UNIT *hUnit, void *pPacket)
{
#line 2989
	SCmdQueue(SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__), pPacket, sizeof(SCMDPACKET7F));
}

void __fastcall SCmdSendRelation(UNIT *hUnit, DWORD dwUnitId, DWORD dwOtherId, WORD wFlags)
{
	SCMDPACKET7F tPacket;

	tPacket.dwUnitId = dwUnitId;
	tPacket.bCmd = S2C_ROSTER_PAIR;
	tPacket.dwOtherId = dwOtherId;
	tPacket.wFlags = wFlags;
#line 3023
	SCmdQueue(SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__), &tPacket, sizeof(tPacket));
}

void __fastcall SCmdSendAllParty(GAME *ptGame, UNIT *hUnit)
{
	SCMDPACKET80 tPacket;

	tPacket.bCmd = S2C_ROSTER_FIELD2;
	tPacket.dwUnitId = UnitGetId(hUnit);
	tPacket.wParty = (WORD)SUnitGetParty(hUnit);
	SUnitForEachPlayer(ptGame, SCmdQueueParty, &tPacket);
}

void __fastcall SCmdQueueParty(GAME *ptGame, UNIT *hUnit, void *pPacket)
{
#line 3031
	SCmdQueue(SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__), pPacket, sizeof(SCMDPACKET80));
}

void __fastcall SCmdSendParty(UNIT *hPlayer, UNIT *hUnit)
{
	SCMDPACKET80 tPacket;

	tPacket.bCmd = S2C_ROSTER_FIELD2;
	tPacket.dwUnitId = UnitGetId(hUnit);
	tPacket.wParty = (WORD)SUnitGetParty(hUnit);
#line 3061
	SCmdQueue(SUnitGetClient(hPlayer, D2_THIS_FILE, __LINE__), &tPacket, sizeof(tPacket));
}

void __fastcall SCmdSendAllCorpse(GAME *ptGame, DWORD dwUnitId, DWORD dwBodyId, BYTE bAdd)
{
	SCMDPACKET81 tPacket;

	tPacket.dwUnitId = dwUnitId;
	tPacket.dwBodyId = dwBodyId;
	tPacket.bAdd = bAdd;
	tPacket.bCmd = 142;
	SUnitForEachPlayer(ptGame, SCmdQueueCorpse, &tPacket);
}

void __fastcall SCmdQueueCorpse(GAME *ptGame, UNIT *hUnit, void *pPacket)
{
#line 3070
	SCmdQueue(SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__), pPacket, sizeof(SCMDPACKET81));
}

void __fastcall SCmdSendCorpse(CLIENT *ptClient, DWORD dwUnitId, DWORD dwBodyId, BYTE bAdd)
{
	SCMDPACKET81 tPacket;

	tPacket.dwUnitId = dwUnitId;
	tPacket.bCmd = 142;
	tPacket.dwBodyId = dwBodyId;
	tPacket.bAdd = bAdd;
	SCmdQueue(ptClient, &tPacket, sizeof(tPacket));
}

void __fastcall SCmdSendQuestTrigger(CLIENT *ptClient, const void *pPacket)
{
	SCmdQueue(ptClient, pPacket, 2);
}

void __fastcall SCmdSendNpcActive(CLIENT *ptClient, const SCMDNPCACTIVE *ptPacket)
{
	SCMDNPCACTIVE tPacket;

	tPacket = *ptPacket;
	SCmdQueue(ptClient, &tPacket, sizeof(tPacket));
}

void __fastcall SCmdSendPing(CLIENT *ptClient, DWORD dwTick)
{
	SCMDPACKET82 tPacket;

	tPacket.bCmd = S2C_PING_REPLY;
	memset(&tPacket.tData, 0, sizeof(tPacket.tData));
	SCmdQueue(ptClient, &tPacket, sizeof(tPacket));
}

void __fastcall SCmdSendNpcIntroduced(CLIENT *ptClient, const SCMDNPCINTROS *ptPacket)
{
	SCMDNPCINTROS tPacket;

	tPacket = *ptPacket;
	SCmdQueue(ptClient, &tPacket, sizeof(tPacket));
}

#pragma pack(push, 1)
struct SCMDPACKETUNITWORD { BYTE bCmd; DWORD dwUnitId; WORD wValue; };
struct SCMDPACKETHIRELING { BYTE bCmd; WORD wHireId; DWORD dwCost; };
struct SCMDPACKETWORD { BYTE bCmd; WORD wValue; };
struct SCMDPACKETDATA { BYTE bCmd; BYTE bType; WORD wSize; WORD wIndex; BYTE abData[4096]; };
#pragma pack(pop)

void __fastcall SCmdSendUnitWord98(CLIENT *ptClient, DWORD dwUnitId, WORD wValue)
{
	SCMDPACKETUNITWORD tPacket;

	memset(&tPacket, 0, sizeof(tPacket));
	tPacket.bCmd = 152;
	tPacket.dwUnitId = dwUnitId;
	tPacket.wValue = wValue;
	SCmdQueue(ptClient, &tPacket, sizeof(tPacket));
}

void __fastcall SCmdSendHirelingHeld(CLIENT *ptClient, WORD wHireId, DWORD dwCost)
{
	SCMDPACKETHIRELING tPacket;

	tPacket.bCmd = 155;
	tPacket.wHireId = wHireId;
	tPacket.dwCost = dwCost;
	SCmdQueue(ptClient, &tPacket, sizeof(tPacket));
}

void __fastcall SCmdSendWeaponSwitch(CLIENT *ptClient)
{
	SCMDPACKET1 tPacket;

	tPacket.bCmd = 151;
	SCmdQueue(ptClient, &tPacket, sizeof(tPacket));
}

void __fastcall SCmdSendNearList(CLIENT *ptClient)
{
	int nNear;
	CLIENTNODE178 *ptNode;
	SCMDPACKET16 *ptPacket;
	CLIENTNEARUNIT *ptDst;
	WORD wSize;
	int i;

	nNear = ptClient->nNear;
	if (!nNear)
		return;
	ptNode = ClientGetQueueHead(ptClient);
	wSize = (WORD)(sizeof(SCMDPACKET16) + nNear * sizeof(CLIENTNEARUNIT));
	ptPacket = (SCMDPACKET16 *)&ptNode->abData[ptNode->nUsed];
	ptPacket->bCmd = 22;
	ptPacket->bCount = (BYTE)nNear;
	ptPacket->wSize = wSize;
	ptDst = ptPacket->atNear;
	for (i = 0; i < nNear; i++)
		*ptDst++ = ptClient->atNear[i];
	ptNode->nUsed += wSize;
}

void __fastcall SCmdSendCmdA4(CLIENT *ptClient, WORD wValue)
{
	SCMDPACKETWORD tPacket;

	tPacket.wValue = wValue;
	tPacket.bCmd = 164;
	SCmdQueue(ptClient, &tPacket, sizeof(tPacket));
}

void __fastcall SCmdSendStateOn(CLIENT *ptClient, BYTE bType, DWORD dwUnitId, int nState)
{
	SCMDPACKETUNITSTATE tPacket;

	tPacket.bCmd = 167;
	tPacket.bType = bType;
	tPacket.dwUnitId = dwUnitId;
	tPacket.bState = (BYTE)nState;
	SCmdQueue(ptClient, &tPacket, sizeof(tPacket));
}

void __fastcall SCmdSendStateOff(CLIENT *ptClient, BYTE bType, DWORD dwUnitId, int nState)
{
	SCMDPACKETUNITSTATE tPacket;

	tPacket.bCmd = 169;
	tPacket.bType = bType;
	tPacket.dwUnitId = dwUnitId;
	tPacket.bState = (BYTE)nState;
	SCmdQueue(ptClient, &tPacket, sizeof(tPacket));
}

static __inline int SCmdBitLength(unsigned int nValue)
{
	if (!nValue)
		return 0;
	__asm bsr eax, nValue
	__asm inc eax
	__asm mov nValue, eax
	return nValue;
}

static __inline int SCmdCountBits(int nSize)
{
	return nSize < 3 ? 1 : SCmdBitLength(nSize - 1);
}

static __inline BYTE *SCmdReadLooks(UNIT *hUnit)
{
	MONSTERDATA *ptMonsterData;

	ptMonsterData = UnitReadMonsterData(hUnit);
	if (ptMonsterData == NULL)
		return NULL;
	return ptMonsterData->abComponentVariations;
}

void __fastcall SCmdSendNewMonster(CLIENT *ptClient, UNIT *hUnit)
{
	SCMDPACKETNEWMONSTER tPacket;
	BITBUFFER tBits;
	ITEMSTATCOSTTXT *ptStat;
	BYTE *pbList;
	UNIT *hOwner;
	void *hList;
	BOOL fChampion;
	BOOL fUnique;
	BOOL fSuperUnique;
	BOOL fMinion;
	BOOL fGhost;
	BOOL fStats;
	int nStats;
	int nStat;
	int nValue;
	int nSize;
	WORD wLayer;
	BYTE bLook;
	int i;

	if (UnitGetType(hUnit) != UNIT_MONSTER)
		return;
	tPacket.bCmd = 172;
	tPacket.dwUnitId = UnitGetId(hUnit);
	tPacket.wClassId = (WORD)UnitGetClass(hUnit);
	tPacket.wX = (WORD)UnitReadX(hUnit);
	tPacket.wY = (WORD)UnitReadY(hUnit);
	tPacket.bLife = MonsterReadLifeShare(hUnit);
	BitManipInitBuffer(&tBits, tPacket.abBits, sizeof(tPacket.abBits));
	if (hUnit->dwMode == 8)
		BitManipWrite(&tBits, UnitGetMode(hUnit), 4);
	else if (UnitGetMode(hUnit) == 9)
		BitManipWrite(&tBits, UnitGetMode(hUnit), 4);
	else if (UnitGetMode(hUnit) == 12 || UnitGetMode(hUnit) == 0)
		BitManipWrite(&tBits, UnitGetMode(hUnit), 4);
	else
		BitManipWrite(&tBits, 1, 4);
	if (MonsterHasComponents(hUnit))
	{
		BitManipWrite(&tBits, 1, 1);
		pbList = SCmdReadLooks(hUnit);
		if (pbList)
		{
			for (i = 0; i < 16; i++)
			{
				bLook = pbList[i];
				BitManipWrite(&tBits, bLook, SCmdCountBits(MonsterRandGetComponentTableByte(hUnit, i)));
			}
		}
	}
	else
		BitManipWrite(&tBits, 0, 1);
	if (MonsterUnitHasUniqueMods(hUnit) || UnitReadFlag0(hUnit, UNITFLAG0_200))
	{
		BitManipWrite(&tBits, 1, 1);
		fChampion = MonsterUniqueTestFlags(hUnit, 4);
		BitManipWrite(&tBits, fChampion != 0, 1);
		fUnique = MonsterUniqueTestFlags(hUnit, 8);
		BitManipWrite(&tBits, fUnique != 0, 1);
		fSuperUnique = MonsterUniqueTestFlags(hUnit, 2);
		BitManipWrite(&tBits, fSuperUnique != 0, 1);
		fMinion = MonsterUniqueTestFlags(hUnit, 16);
		BitManipWrite(&tBits, fMinion != 0, 1);
		fGhost = MonsterUniqueTestFlags(hUnit, 64);
		BitManipWrite(&tBits, fGhost != 0, 1);
		if (MonsterUniqueTestFlags(hUnit, 2))
			BitManipWrite(&tBits, MonsterUnitGetSuperUnique(hUnit), 16);
		pbList = MonsterUnitGetUniqueMods(hUnit);
		if (pbList)
		{
			for (i = 0; i < 9 && pbList[i]; i++)
				BitManipWrite(&tBits, pbList[i], 8);
		}
		BitManipWrite(&tBits, 0, 8);
		BitManipWrite(&tBits, MonsterUnitGetNameNumber(hUnit), 16);
		hOwner = AiGetOwner(hUnit);
		if (UnitGetType(hOwner) == UNIT_PLAYER && PlayerPetsGetType(hOwner, tPacket.dwUnitId) == 7)
		{
			BitManipWrite(&tBits, 1, 1);
			BitManipWrite(&tBits, UnitGetId(hOwner), 32);
		}
		else
			BitManipWrite(&tBits, 0, 1);
	}
	else
		BitManipWrite(&tBits, 0, 1);
	if (UnitReadFlag(hUnit, 1024) && hUnit->dwLinkedUnitType == UNIT_PLAYER)
	{
		BitManipWrite(&tBits, 1, 1);
		BitManipWrite(&tBits, hUnit->dwLinkedUnitId & 0x8fffffff, 31);
	}
	else
		BitManipWrite(&tBits, 0, 1);
	fStats = FALSE;
	hList = StatsGetListWithStateAndFlag(hUnit, 0, 64);
	if (hList)
	{
		UNITSTATENTRY atStats[16];

		nStats = StatsListGetEntries(hList, atStats, 16);
		if (nStats > 0)
		{
			for (i = 0; i < nStats; i++)
			{
				wLayer = atStats[i].wLayer;
				nStat = atStats[i].wStat;
				nValue = atStats[i].nValue;
				ptStat = ItemStatCostGetRec(nStat);
				if (ptStat && (ptStat->abFlags[0] & gdwBitMasks[ITEMSTATCOSTTXT_FLAG_send_other]) && ptStat->send_bits > 0)
				{
					if (!fStats)
					{
						fStats = TRUE;
						BitManipWrite(&tBits, 1, 1);
					}
					BitManipWrite(&tBits, nStat, 9);
					if (ptStat->send_param_bits)
						BitManipWrite(&tBits, wLayer, ptStat->send_param_bits);
					BitManipWrite(&tBits, nValue, ptStat->send_bits);
				}
			}
			if (fStats)
			{
				BitManipWrite(&tBits, 511, 9);
				goto lSend;
			}
			BitManipWrite(&tBits, 0, 1);
		}
		else
			BitManipWrite(&tBits, 0, 1);
	}
	BitManipWrite(&tBits, 0, 1);
lSend:
	nSize = BitManipGetBytesUsed(&tBits) + 13;
	tPacket.bSize = (BYTE)nSize;
	SCmdQueue(ptClient, &tPacket, nSize);
}

void __fastcall SCmdSendStates(CLIENT *ptClient, const BYTE *pbPacket, int nSize)
{
	SCmdQueue(ptClient, pbPacket, nSize);
}
