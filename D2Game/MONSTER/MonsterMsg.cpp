/* The statement logic of MonsterSendSkill and MonsterSendMode (its end) follows redivivus (https://github.com/jaenster/redivivus), MIT License, Copyright (c) 2026 the Redivivus contributors; licence text: LICENSE-redivivus. */
#define D2_THIS_FILE "C:\\projects\\D2\\head\\Diablo2\\Source\\D2Game\\MONSTER\\MonsterMsg.cpp"
#include "../D2game.h"
#include "D2Macros.h"
#include "D2CMP.h"
#include "../GAME/Clients.h"
#include "../GAME/SCmd.h"
#include "../INVENTORY/InvMode.h"
#include "Monster.h"
#include "MonsterAI.h"
#include "MonsterEval.h"
#include "MonsterMsg.h"
#include "MonsterUnique.h"
#include "MonsterRead.h"
#include "../UNIT/SUnit.h"
#include "../UNIT/SUnitMsg.h"
#include "../UNIT/SUNITNPC.h"
#include "../UNIT/sunitproxy.h"
#include "../AI/AiGeneral.h"

struct MONMODEINFO
{
	DWORD fTarget;
	DWORD fStep;
	DWORD fMove;
	DWORD fAttack;
	DWORD dwInfoSpot;
	DWORD dwInfoUnit;
};
typedef struct MONMODEINFO MONMODEINFO;
static const MONMODEINFO sgatMonModeInfo[16] =
	{
		{0, 1, 0, 0, 8, 8},
		{0, 0, 0, 0, 7, 7},
		{1, 1, 1, 0, 1, 0},
		{0, 0, 0, 0, 6, 6},
		{1, 1, 0, 1, 11, 10},
		{1, 1, 0, 1, 17, 16},
		{1, 1, 0, 0, 18, 18},
		{1, 1, 0, 1, 4, 5},
		{1, 1, 0, 1, 12, 13},
		{1, 1, 0, 1, 14, 15},
		{1, 1, 0, 1, 26, 27},
		{1, 1, 0, 1, 28, 29},
		{0, 0, 0, 0, 9, 9},
		{0, 1, 1, 0, 20, 20},
		{1, 1, 0, 1, 12, 13},
		{1, 1, 1, 0, 23, 24},
};

void __fastcall MonsterModeUpdateClient(GAME *ptGame, UNIT *hUnit, CLIENT *ptClient, BOOL fSent)
{
	UNIT *hPlayer;
	BYTE *pbMods;
	BYTE bField;
	BYTE bLife;
	WORD wName;
	WORD wPacked;
	WORD wField;
	WORD wFlags;
	DWORD dwId;

	if (UnitReadFlag(hUnit, 65536))
	{
		SCmdSendUnit(ptClient, S2C_UNIT_WARP, (BYTE)UnitGetType(hUnit), UnitGetId(hUnit), (WORD)UnitReadX(hUnit), (WORD)UnitReadY(hUnit), 1);
		SUnitUpdateClients(ptGame, hUnit, NULL);
	}
	if (UnitReadFlag0(hUnit, 1))
		MonsterSendMode(ptGame, hUnit, ptClient);
	UnitClearFlag0(hUnit, 524288);
	SUnitMsgSendQueued(hUnit, ptClient);
	if (UnitReadFlag0(hUnit, 256))
		SUnitMsgSendChat(hUnit, ptClient);
	if (UnitReadFlag(hUnit, 1))
	{
		hPlayer = ClientGetPlayerUnit(ptClient, FALSE);
		if (hPlayer && MonsterAIThreatAcked(hUnit, hPlayer))
			SUnitProxySendItems(ptGame, hUnit, hPlayer, ptClient);
		else if (MonsterGetHirelingKind(hUnit) && AiGetOwner(hUnit) == hPlayer)
			INVENTORYModeSendItems(ptGame, hUnit, ptClient, NULL);
	}
	if (UnitReadFlag0(hUnit, 1024))
		SUnitNpcSendUnitEvent(hUnit, ptClient);
	if (UnitReadFlag0(hUnit, UNITFLAG0_8000))
	{
		bField = (BYTE)hUnit->dwHitClass;
		bLife = MonsterReadLifeShare(hUnit);
		StatsUnitSetValue(hUnit, STATS_LAST_SENT_HP_PCT, bLife, 0);
		if (bLife > 1)
			bLife--;
		if (MonsterUniqueTestFlags(hUnit, MONUNIQUE_BURST))
			bLife |= 128;
		SCmdSendUnitMode(ptClient, 12, 1, UnitGetId(hUnit), 19, bField, bLife);
	}
	if (!fSent && StatsUnitTestAnyActiveState(hUnit))
		SUnitMsgSendStates(hUnit, ptClient, 0);
	if (StatsTestHasOverlay(hUnit))
		SUnitMsgSendOverlay(hUnit, ptClient);
	if (UnitReadFlag0(hUnit, 2048) && MonsterTestFlags(hUnit, AIFLAG_01))
	{
		pbMods = MonsterUnitGetUniqueMods(hUnit);
		if (pbMods)
		{
			wName = MonsterUnitGetNameNumber(hUnit);
			wPacked = pbMods[0] | (pbMods[1] << 8);
			wField = pbMods[2];
			wFlags = (WORD)MonsterUniqueTestFlags(hUnit, MONUNIQUE_CHAMPION);
			dwId = UnitGetId(hUnit);
			SCmdSendMonsterMods(ptClient, dwId, 1, wName, wPacked, wField, wFlags);
		}
	}
}

__inline void MonsterSendSkill(CLIENT *hClient, UNIT *hTarget, UNIT *hMonster)
{
	void *pSkill;
	DWORD dwSkill;
	DWORD dwUnitId;
	BYTE bLevel;

	pSkill = UnitGetSkillThirdCached(hMonster);
	if (pSkill == NULL)
		return;
#line 150
	dwSkill = SkillsGetNodeType(pSkill, D2_THIS_FILE, __LINE__);
	bLevel = (BYTE)SkillsCalcNodeLevel(hMonster, pSkill, 1);
	dwUnitId = UnitGetId(hMonster);
	if (hTarget && ClientSeesUnit(hTarget, hClient))
		SCmdSendUnitAt(hClient, 1, dwUnitId, (BYTE)UnitGetType(hTarget), UnitGetId(hTarget), dwSkill, 0, bLevel, 0);
	else
		SCmdSendTargetPoint(hClient, 1, dwUnitId, (WORD)PathGetTargetX(hMonster->ptPath), (WORD)PathGetTargetY(hMonster->ptPath), (WORD)dwSkill, 0, bLevel, 0);
}

void __fastcall MonsterSendMode(GAME *ptGame, UNIT *hMonster, CLIENT *hClient)
{
	const MONMODEINFO *ptModeInfo;
	UNIT *hTarget;
	void *hPath;
	DWORD dwMode;
	DWORD dwInfo;
	DWORD dwParam1;
	DWORD dwParam2;
	int nPathType;
	DWORD dwCmd;
	BYTE bField0;
	BYTE bField1;
	BYTE bField2;
	BYTE bField3;

	bField0 = 0;
	bField1 = 0;
	bField2 = 0;
	bField3 = 0;
#line 212
	D2ASSERT(hMonster);
#line 213
	D2ASSERT(hClient);
	dwMode = UnitGetMode(hMonster);
	ptModeInfo = &sgatMonModeInfo[dwMode];
	hTarget = SUnitGetTarget(ptGame, hMonster);
	if ((hTarget && !ClientSeesUnit(hTarget, hClient)) || !ptModeInfo->fTarget)
		hTarget = NULL;
	if (dwMode != 14 && !UnitGetSkillThirdCached(hMonster))
	{

		hPath = hMonster->ptPath;
#line 230
		D2ASSERT(hPath);
		if (hTarget)
		{
			dwCmd = 104;
			dwInfo = ptModeInfo->dwInfoUnit;
			dwParam1 = UnitGetType(hTarget);
			dwParam2 = UnitGetId(hTarget);
			switch (dwMode)
			{
			case 2:
			case 15:
				nPathType = PathGetType(hPath);
				if (nPathType >= 5 && nPathType <= 6)
				{
					dwCmd = 103;
					dwInfo = ptModeInfo->dwInfoSpot;
					dwParam1 = PathGetStepX(hPath);
					dwParam2 = PathGetStepY(hPath);
				}
				break;
			}
		}
		else
		{
			dwInfo = ptModeInfo->dwInfoSpot;
			dwCmd = 103;
			if (ptModeInfo->fStep)
			{
				dwParam1 = PathGetStepX(hPath);
				dwParam2 = PathGetStepY(hPath);
			}
			else
			{
				dwParam1 = PathGetGameX(hPath);
				dwParam2 = PathGetGameY(hPath);
			}
		}
		switch (dwMode)
		{
		case 6:
			if (hTarget == NULL)
			{
				dwParam1 = 0;
				dwParam2 = -1;
			}
			break;
		case 0:
			bField0 = PathGetFacing(hPath);
			bField1 = (BYTE)hMonster->dwHitClass;
			break;
		case 12:
			bField0 = PathGetFacing(hPath);
			break;
		case 13:
			bField0 = PathGetSquareCountdown(hPath);
			bField1 = MonsterReadLifeShare(hMonster);
			bField2 = (BYTE)hMonster->dwHitClass;
			break;
		case 3:
			bField0 = MonsterReadLifeShare(hMonster);
			if (bField0 > 1)
				bField0--;
			if (MonsterUniqueTestFlags(hMonster, 256))
				bField0 |= 128;
			bField1 = (BYTE)hMonster->dwHitClass;
			break;
		default:
			bField3 = PathGetStopDistance(hPath);
			break;
		}
		if (dwMode == 1)
		{
			bField0 = MonsterReadLifeShare(hMonster);
			SCmdSendCmd6D(hClient, UnitGetId(hMonster), (WORD)UnitReadX(hMonster), (WORD)UnitReadY(hMonster), bField0);
			StatsUnitSetValue(hMonster, STATS_PIERCE_IDX, StatsUnitGetBaseValue(hMonster, STATS_PIERCE_IDX, 0) + 1, 0);
			return;
		}
		if (dwMode == 13)
		{
			if (dwCmd == 104)
				SCmdSendMonsterKnockback(hClient, 104, UnitGetId(hMonster), (BYTE)dwInfo, (BYTE)dwParam1, dwParam2, bField0, bField1, bField2);
			else
				SCmdSendMonsterKnockbackTo(hClient, dwCmd, UnitGetId(hMonster), (BYTE)dwInfo, (WORD)dwParam1, (WORD)dwParam2, bField0, bField1, bField2);
			return;
		}
		if (!ptModeInfo->fMove)
		{
			if (ptModeInfo->fAttack)
			{
				if (dwCmd == 104)
				{
					SCmdSendMonsterAttack(hClient, S2C_UNIT_ANIM_POS, UnitGetId(hMonster), (BYTE)dwInfo, (BYTE)dwParam1, dwParam2, bField0, (WORD)UnitReadX(hMonster), (WORD)UnitReadY(hMonster));
				}
				else
				{
					SCmdSendMonsterAttackTo(hClient, 107, UnitGetId(hMonster), (BYTE)dwInfo, (WORD)dwParam1, (WORD)dwParam2, bField0, bField1, (WORD)UnitReadX(hMonster), (WORD)UnitReadY(hMonster));
				}
				return;
			}
			if (dwCmd == 104)
				SCmdSendMonsterInPlace(hClient, 106, UnitGetId(hMonster), (BYTE)dwInfo, (BYTE)dwParam1, dwParam2, bField0);
			else
				SCmdSendMonsterInPlaceTo(hClient, S2C_UNIT_MOVE_SHORT, UnitGetId(hMonster), (BYTE)dwInfo, (WORD)dwParam1, (WORD)dwParam2, bField0, bField1);
			return;
		}
		if (dwCmd == 104)
			SCmdSendMonsterMove(hClient, 104, UnitGetId(hMonster), (BYTE)dwInfo, (BYTE)dwParam1, dwParam2, bField3);
		else
			SCmdSendMonsterMoveTo(hClient, dwCmd, UnitGetId(hMonster), (BYTE)dwInfo, (WORD)dwParam1, (WORD)dwParam2, bField3);
		return;
	}
	MonsterSendSkill(hClient, hTarget, hMonster);
}
