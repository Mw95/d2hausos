#ifndef D2RE_D2GAME_SCMD_H
#define D2RE_D2GAME_SCMD_H

#include "../D2game.h"

#pragma pack(push, 1)
struct SCMDENVPACKET
{
	BYTE bCmd;
	DWORD dwCycle;
	DWORD dwAngle;
	BYTE bAlt;
};

struct SCMDCHATDATA
{
	BYTE bCmd;

	BYTE bKind;
	BYTE field_02;
	BYTE bType;
	DWORD dwId;
	BYTE bColor;
	BYTE bLevel;
	char szName[16];
	BYTE bCustomText[256];
};

#define MAX_TEXT_LIST_NODES	8

struct TEXTLISTMSG
{
	BYTE bCount;
	BYTE unobserved_1;
	struct
	{
		BYTE bTag;
		BYTE unobserved_1;
		WORD wId;
	} aEntry[MAX_TEXT_LIST_NODES];
};

struct SCMDNPCTEXT
{
	BYTE bCmd;
	BYTE bUnitType;
	DWORD dwUnitId;
	TEXTLISTMSG tText;
};

struct SCMDQUESTSTATUS
{
	BYTE bCmd;
	BYTE bQuest;
	BYTE bStatusFlags;
	BYTE bStatus;
	WORD wValue;
};

struct SCMDQUESTINFO
{
	BYTE bCmd;
	WORD wQuest;
	WORD wOrder[5];
	BYTE unobserved_0d[2];
};

struct SCMDNPCACTIVE
{
	BYTE bCmd;
	BYTE bActive;
	DWORD dwUnitId;
};

struct SCMDNPCINTROS
{
	BYTE bCmd;
	BYTE bAct;
	WORD awNpcs[12];
};

struct SCMDUNITEVENT
{
	BYTE bCmd;
	BYTE bType;
	DWORD dwUnitId;
	WORD wEvent;
};

struct SCMDITEMSTATE
{
	BYTE bCmd;
	DWORD dwUnitId;
	BYTE bState;
	BYTE bResult;
};

struct SCMDHIRE
{
	BYTE bCmd;
	WORD wId;
	DWORD dwSeed;
};

struct SCMDWAYPOINTS
{
	BYTE bCmd;
	DWORD dwObjectId;
	WORD awHistory[8];
};

struct SCMDTRADENAME
{
	BYTE bCmd;
	char szName[16];
	DWORD dwUnitId;
};

struct SCMDMISSILE
{
	BYTE bCmd;
	BYTE unobserved_01[4];
	WORD wClass;
	int nX;
	int nY;
	int nTargetX;
	int nTargetY;
	WORD wRangeLeft;
	BYTE bOwnerType;
	DWORD dwOwnerId;
	BYTE bLevel;
	BYTE bPierce;
};
#pragma pack(pop)

DWORD __fastcall SCmdSendSysGameEnd(DWORD dwClientId);
DWORD __fastcall SCmdSendPumpEndNow(DWORD dwClientId);
DWORD __fastcall SCmdSendJoinError(DWORD dwClientId, DWORD dwError);
void __fastcall SCmdSendCmd(CLIENT *ptClient, BYTE bCmd);
void __fastcall SCmdQueue(CLIENT *ptClient, const void *pData, int nSize);
void __fastcall SCmdSendGameFlags(CLIENT *ptClient, BYTE bCmd, GAME *ptGame);
void __fastcall SCmdSendLoadAct(CLIENT *ptClient, BYTE bCmd, BYTE bAct, DWORD dwSeed, DWORD dwObjectSeed, WORD wLevelId);
void __fastcall SCmdSendUnitTypeId(CLIENT *ptClient, BYTE bCmd, BYTE bType, DWORD dwUnitId);
void __fastcall SCmdSendDword(CLIENT *ptClient, BYTE bCmd, DWORD dwValue);
void __fastcall SCmdSendRoom(CLIENT *ptClient, DWORD bLevelId, WORD wX, WORD wY);
void __fastcall SCmdSendRoomLeave(CLIENT *ptClient, DWORD bLevelId, WORD wX, WORD wY);
void __fastcall SCmdSendUnit(CLIENT *ptClient, BYTE bCmd, BYTE bType, DWORD dwUnitId, WORD wX, WORD wY, BYTE bField0a);
void __fastcall SCmdSendUnitRemove(CLIENT *ptClient, BYTE bCmd, BYTE bType, DWORD dwUnitId);
void __fastcall SCmdSendStat(CLIENT *ptClient, BYTE bCmd, DWORD dwUnitId, WORD wStat, DWORD dwValue);
void __fastcall SCmdSendOwnStat(CLIENT *ptClient, WORD wStat, DWORD dwValue);
void __fastcall SCmdSendGold(CLIENT *ptClient, DWORD dwGold, DWORD dwOldGold);
void __fastcall SCmdSendExperience(CLIENT *ptClient, DWORD dwExperience, DWORD dwOldExperience);
void __fastcall SCmdSendEnv(CLIENT *ptClient, SCMDENVPACKET *ptPacket);

void __fastcall SCmdSendTargetPoint(CLIENT *ptClient, BYTE bSourceType, DWORD dwSourceId, WORD wX, WORD wY, DWORD dwSkillId, WORD wField0d, BYTE bSkillLevel, BOOL fAlternate);
void __fastcall SCmdSendUnitAt(CLIENT *ptClient, BYTE bSourceType, DWORD dwSourceId, BYTE bType, DWORD dwUnitId, WORD wSkillId, WORD wField0e, BYTE bSkillLevel, BOOL fAlternate);
void __fastcall SCmdSendMonsterMove(CLIENT *ptClient, BYTE bCmd, DWORD dwUnitId, BYTE bMode, BYTE bTargetType, DWORD dwTargetId, BYTE bStopDist);
void __fastcall SCmdSendMonsterMoveTo(CLIENT *ptClient, BYTE bCmd, DWORD dwUnitId, BYTE bMode, WORD wX, WORD wY, BYTE bStopDist);
void __fastcall SCmdSendMonsterKnockback(CLIENT *ptClient, BYTE bCmd, DWORD dwUnitId, BYTE bMode, BYTE bTargetType, DWORD dwTargetId, BYTE bDistLeft, BYTE bLife, BYTE bHitClass);
void __fastcall SCmdSendMonsterKnockbackTo(CLIENT *ptClient, BYTE bCmd, DWORD dwUnitId, BYTE bMode, WORD wX, WORD wY, BYTE bDistLeft, BYTE bLife, BYTE bHitClass);
void __fastcall SCmdSendMonsterInPlace(CLIENT *ptClient, BYTE bCmd, DWORD dwUnitId, BYTE bMode, BYTE bTargetType, DWORD dwTargetId, BYTE bField0b);
void __fastcall SCmdSendMonsterInPlaceTo(CLIENT *ptClient, BYTE bCmd, DWORD dwUnitId, BYTE bMode, WORD wX, WORD wY, BYTE bField0a, BYTE bHitClass);
void __fastcall SCmdSendMonsterAttack(CLIENT *ptClient, BYTE bCmd, DWORD dwUnitId, BYTE bMode, BYTE bTargetType, DWORD dwTargetId, BYTE bField0b, WORD wX, WORD wY);
void __fastcall SCmdSendMonsterAttackTo(CLIENT *ptClient, BYTE bCmd, DWORD dwUnitId, BYTE bMode, WORD wTargetX, WORD wTargetY, BYTE bField0a, BYTE bHitClass, WORD wX, WORD wY);

void __fastcall SCmdSendPlayer(CLIENT *ptClient, UNIT *hUnit, CLIENT *ptOwner);
void __fastcall SCmdSendRosterRemove(CLIENT *ptClient, DWORD dwValue);
void __fastcall SCmdSendArenaTag(CLIENT *ptClient, DWORD dwUnitId, WORD wTag);
void __fastcall SCmdSendPair(CLIENT *ptClient, BYTE bKey, DWORD bSkillId, DWORD bHand, DWORD dwUnitId);
void __fastcall SCmdSendMonRegionSeed(CLIENT *ptClient, DWORD dwValue);
void __fastcall SCmdSendPing(CLIENT *ptClient, DWORD dwTick);
void __fastcall SCmdSendCorpse(CLIENT *ptClient, DWORD dwUnitId, DWORD dwBodyId, BYTE bAdd);
void __fastcall SCmdSendNearList(CLIENT *ptClient);
void __fastcall SCmdSendItemStat(CLIENT *ptClient, UNIT *hUnit, BYTE bGate, int nStat, DWORD dwValue, WORD wLayer);
void __fastcall SCmdSendMissile(CLIENT *ptClient, const SCMDMISSILE *ptPacket);

void __fastcall SCmdSendSkillState(CLIENT *ptClient, BYTE bType, DWORD dwUnitId, WORD wSkill, BYTE bCount);
void __fastcall SCmdSendItemToCursor(CLIENT *ptClient, UNIT *hOwner, UNIT *hItem, DWORD dwFlags);
void __fastcall SCmdSendItemDropped(CLIENT *ptClient, UNIT *hOwner, UNIT *hItem, DWORD dwFlags);
void __fastcall SCmdSendItemOnGround(CLIENT *ptClient, UNIT *hOwner, UNIT *hItem, DWORD dwFlags);
void __fastcall SCmdSendItemToGrid(CLIENT *ptClient, UNIT *hOwner, UNIT *hItem, DWORD dwFlags);
void __fastcall SCmdSendItemFromGrid(CLIENT *ptClient, UNIT *hOwner, UNIT *hItem, DWORD dwFlags);
void __fastcall SCmdSendItemEquip(CLIENT *ptClient, UNIT *hOwner, UNIT *hItem, DWORD dwFlags);
void __fastcall SCmdSendItemSwapHands(CLIENT *ptClient, UNIT *hOwner, UNIT *hItem, DWORD dwFlags);
void __fastcall SCmdSendItemUnequip(CLIENT *ptClient, UNIT *hOwner, UNIT *hItem, DWORD dwFlags);
void __fastcall SCmdSendItemSwapBodyLoc(CLIENT *ptClient, UNIT *hOwner, UNIT *hItem, DWORD dwFlags);
void __fastcall SCmdSendItemStack(CLIENT *ptClient, UNIT *hOwner, UNIT *hItem, DWORD dwFlags);
void __fastcall SCmdSendItemSwapGrid(CLIENT *ptClient, UNIT *hOwner, UNIT *hItem, DWORD dwFlags);
void __fastcall SCmdSendItemToBelt(CLIENT *ptClient, UNIT *hOwner, UNIT *hItem, DWORD dwFlags);
void __fastcall SCmdSendItemFromBelt(CLIENT *ptClient, UNIT *hOwner, UNIT *hItem, DWORD dwFlags);
void __fastcall SCmdSendItemSwapBelt(CLIENT *ptClient, UNIT *hOwner, UNIT *hItem, DWORD dwFlags);
void __fastcall SCmdSendSpellIcon(CLIENT *ptClient, UNIT *hUnit, BYTE bSpellIcon, DWORD fFlag, DWORD dwUnused, WORD wSkillId);
void __fastcall SCmdSendItemHandToGrid(CLIENT *ptClient, UNIT *hOwner, UNIT *hItem, DWORD dwFlags);
void __fastcall SCmdSendCursorCleared(CLIENT *ptClient, UNIT *hUnit);
void __fastcall SCmdSendSetHandItem(CLIENT *ptClient, UNIT *hOwner, UNIT *hItem);
void __fastcall SCmdSendItemEquipFromGrid(CLIENT *ptClient, UNIT *hOwner, UNIT *hItem, DWORD dwFlags);
void __fastcall SCmdSendItemsRefreshed(CLIENT *ptClient, UNIT *hUnit);
void __fastcall SCmdSendEquipmentChecked(CLIENT *ptClient, UNIT *hUnit, BYTE bFlag);
void __fastcall SCmdSendItemHeld(CLIENT *ptClient, UNIT *hOwner, UNIT *hItem, DWORD dwFlags);
void __fastcall SCmdSendItemFlag(CLIENT *ptClient, UNIT *hUnit, UNIT *hOther, DWORD dwAction, DWORD dwFlagValue);
void __fastcall SCmdSendItemNoPlace(CLIENT *ptClient, UNIT *hOwner, UNIT *hItem, DWORD dwFlags);
void __fastcall SCmdSendItemCmd(CLIENT *ptClient, UNIT *hOwner, UNIT *hItem, BYTE bCmd);

void __fastcall SCmdSendUnitMode(CLIENT *ptClient, BYTE bCmd, BYTE bType, DWORD dwUnitId, BYTE bMode, BYTE bHitClass, BYTE bLife);
void __fastcall SCmdSendUnitMessage(CLIENT *ptClient, const SCMDNPCTEXT *ptPacket);
void __fastcall SCmdSendQuests(CLIENT *ptClient, BYTE bCmd, BYTE bType, DWORD dwUnitId, void *ptQuestRecord, BYTE bField06);
void __fastcall SCmdSendInteractionStop(CLIENT *ptClient, BYTE bCmd, BYTE bType, DWORD dwUnitId, DWORD dwUnused);
void __fastcall SCmdSendMonsterMods(CLIENT *ptClient, DWORD dwUnitId, BYTE bType, WORD wNameNumber, WORD wUniqueMods01, WORD wUniqueMods2, WORD wChampion);
void __fastcall SCmdSendUseItemState(CLIENT *ptClient, const SCMDITEMSTATE *ptPacket);

void __fastcall SCmdSendSystemMsg(CLIENT *ptClient, const GAMEPLAYERMSG *pSystemMsg);
void __fastcall SCmdSendPet(CLIENT *ptClient, BYTE bAdd, DWORD bPetType, DWORD dwPetId, DWORD dwOwnerId, WORD wClassId);
void __fastcall SCmdSendHireling(CLIENT *ptClient, BYTE bUnused, DWORD bPetType, DWORD dwPetId, DWORD dwOwnerId, WORD wClassId, DWORD dwSeed, DWORD dwHireId);
void __fastcall SCmdSendLife(CLIENT *ptClient, UNIT *hUnit);
void __fastcall SCmdSendPlayerInfo(UNIT *hPlayer, UNIT *hUnit);
void __fastcall SCmdSendAllParty(GAME *ptGame, UNIT *hUnit);
void __fastcall SCmdSendParty(UNIT *hPlayer, UNIT *hUnit);
void __fastcall SCmdSendAllCorpse(GAME *ptGame, DWORD dwUnitId, DWORD dwBodyId, BYTE bAdd);

void __fastcall SCmdSendChat(CLIENT *ptClient, SCMDCHATDATA *pChatData);
void __fastcall SCmdSendUnitModeAt(CLIENT *ptClient, BYTE bCmd, BYTE bTOU, DWORD dwUnitId, BYTE bMode, WORD wX, WORD wY, BYTE bHitClass, BYTE bLife);
void __fastcall SCmdSendUnitModeToUnit(CLIENT *ptClient, BYTE bCmd, BYTE bType, DWORD dwUnitId, BYTE bMode, BYTE bTargetType, DWORD dwTargetId, WORD wX, WORD wY);
void __fastcall SCmdSendUnitModeToPoint(CLIENT *ptClient, BYTE bCmd, BYTE bTOU, DWORD dwUnitId, BYTE bMode, WORD wTargetX, WORD wTargetY, BYTE bHitClass, WORD wX, WORD wY);
void __fastcall SCmdSendPlayerStatsPacked(CLIENT *ptClient, WORD wLife, WORD wMana, WORD wStamina, BYTE bHpRegen, BYTE bManaRecovery, WORD wX, WORD wY, BYTE bDeltaX, BYTE bDeltaY);
void __fastcall SCmdSendLifeManaStamina(CLIENT *ptClient, WORD wLife, WORD wMana, WORD wStamina, WORD wX, WORD wY, BYTE bDeltaX, BYTE bDeltaY);
void __fastcall SCmdSendStamina(CLIENT *ptClient, WORD wStamina, WORD wX, WORD wY, BYTE bDeltaX, BYTE bDeltaY);
void __fastcall SCmdSendSkillList(CLIENT *ptClient, UNIT *hUnit);
void __fastcall SCmdSendCmd6D(CLIENT *ptClient, DWORD dwUnitId, WORD wField05, WORD wField07, BYTE bField09);

void __fastcall SCmdSendQuestRecord(CLIENT *ptClient, const void *pPacket);
void __fastcall SCmdSendQuestStatus(CLIENT *ptClient, const SCMDQUESTSTATUS *ptPacket);
void __fastcall SCmdSendQuestCommand(CLIENT *ptClient, const SCMDQUESTINFO *ptPacket);
void __fastcall SCmdSendQuestList(CLIENT *ptClient, const void *pPacket);
void __fastcall SCmdSendQuestLog(CLIENT *ptClient, const void *pPacket);
void __fastcall SCmdSendVideo(CLIENT *ptClient, BYTE bValue);
void __fastcall SCmdSendQuestTrigger(CLIENT *ptClient, const void *pPacket);
void __fastcall SCmdSendNpcActive(CLIENT *ptClient, const SCMDNPCACTIVE *ptPacket);
void __fastcall SCmdSendNpcIntroduced(CLIENT *ptClient, const SCMDNPCINTROS *ptPacket);

void __fastcall SCmdSendRosterState(CLIENT *ptClient, DWORD dwUnitId, BYTE bButton);
void __fastcall SCmdSendAllRelation(GAME *ptGame, DWORD dwUnitId, DWORD dwOtherId, WORD wFlags);
void __fastcall SCmdSendRelation(UNIT *hUnit, DWORD dwUnitId, DWORD dwOtherId, WORD wFlags);
void __fastcall SCmdSendUnitClass(CLIENT *ptClient, BYTE bCmd, BYTE bType, DWORD dwUnitId, BYTE bClassId, WORD wX, WORD wY);
void __fastcall SCmdSendPlayerWithInfo(CLIENT *ptClient, DWORD dwUnitId, BYTE bClassId, const char *szName, WORD wX, WORD wY);
void __fastcall SCmdSendObjectAt(CLIENT *ptClient, BYTE bCmd, BYTE bType, DWORD dwUnitId, WORD wClassId, WORD wX, WORD wY, BYTE bMode, BYTE bField0d);
void __fastcall SCmdSendItemNoOwner(CLIENT *ptClient, UNIT *hItem, DWORD dwFlags);
void __fastcall SCmdSendOverlay(CLIENT *ptClient, BYTE bType, DWORD dwUnitId, WORD wOverlay);
void __fastcall SCmdSendObject(CLIENT *ptClient, UNIT *hObject);
void __fastcall SCmdSendCorpseOwner(CLIENT *ptClient, UNIT *hUnit, UNIT *hOther, BOOL fGate);
void __fastcall SCmdSendPortalOwner(GAME *ptGame, CLIENT *ptClient, DWORD dwObjectId, DWORD dwObjectIdB);

void __fastcall SCmdSendNpcResult(CLIENT *ptClient, BYTE bCmd, BYTE bResult, DWORD dwGold, DWORD dwUnitId, BYTE bField01);
void __fastcall SCmdSendUnitSound(CLIENT *ptClient, const SCMDUNITEVENT *ptPacket);
void __fastcall SCmdSendHire(CLIENT *ptClient, const SCMDHIRE *ptPacket);
void __fastcall SCmdSendSkill(CLIENT *ptClient, UNIT *hUnit, WORD wSkill, BYTE bSkillLevel, BYTE bRemove);
void __fastcall SCmdSendUnitLife(CLIENT *ptClient, BYTE bType, DWORD dwUnitId, BYTE bLife);
void __fastcall SCmdSendStateOn(CLIENT *ptClient, BYTE bType, DWORD dwUnitId, int nState);
void __fastcall SCmdSendStateOff(CLIENT *ptClient, BYTE bType, DWORD dwUnitId, int nState);
void __fastcall SCmdSendNewMonster(CLIENT *ptClient, UNIT *hUnit);
void __fastcall SCmdSendStates(CLIENT *ptClient, const BYTE *pbPacket, int nSize);
void __fastcall SCmdSendCurrentSkill(CLIENT *ptClient, BYTE bType, DWORD dwUnitId, BOOL bLeft, WORD wSkillId, int nItemId);

void __fastcall SCmdSendItemSwapWeapons(CLIENT *ptClient, UNIT *hOwner, UNIT *hItem, DWORD dwFlags);
void __fastcall SCmdSendWeaponSwitch(CLIENT *ptClient);
void __fastcall SCmdSendHirelingHeld(CLIENT *ptClient, WORD wHireId, DWORD dwCost);
void __fastcall SCmdSendWaypoints(CLIENT *ptClient, const SCMDWAYPOINTS *ptPacket);
void __fastcall SCmdSendUnitModeValue(CLIENT *ptClient, BYTE bCmd, BYTE bType, DWORD dwUnitId, BYTE bMode, BYTE bField07, DWORD dwObjectMode);
void __fastcall SCmdSendTradeEvent(CLIENT *ptClient, BYTE bValue);
void __fastcall SCmdSendTradeName(CLIENT *ptClient, const SCMDTRADENAME *ptPacket);
void __fastcall SCmdSendTradeGold(CLIENT *ptClient, DWORD dwGold, BYTE bOwnOffer);
void __fastcall SCmdSendUnitStatDelta(CLIENT *ptClient, UNIT *hUnit, WORD wStat, DWORD dwOld, DWORD dwNew);
void __fastcall SCmdSendUnitWord98(CLIENT *ptClient, DWORD dwUnitId, WORD wValue);
void __fastcall SCmdSendUnitStatValue(CLIENT *ptClient, UNIT *hUnit, WORD wStat, DWORD dwValue);
void __fastcall SCmdSendSkillEvent(CLIENT *ptClient, BYTE bArg, WORD wArg1, WORD wArg2, DWORD dwUnitType, DWORD dwUnitId, DWORD dwTargetType, DWORD dwTargetId, DWORD dwArg3, DWORD dwArg4);
void __fastcall SCmdSendCmdA4(CLIENT *ptClient, WORD wValue);
void __fastcall SCmdSendSkillDone(CLIENT *ptClient, BYTE bUnitType, DWORD dwUnitId, WORD wSkillId);

#endif
