/* The statement logic of the readers and checks of the messages, PlrMsgInteract, PlrMsgHandleCommand and PlrMsgOnUseObject, PlrMsgWarpToLevel, PlrMsgCheckUnit and the functions without a caller follows redivivus (https://github.com/jaenster/redivivus), MIT License, Copyright (c) 2026 the Redivivus contributors; licence text: LICENSE-redivivus. */
#define D2_THIS_FILE "C:\\projects\\D2\\head\\Diablo2\\Source\\D2Game\\PLAYER\\PlrMsg.cpp"
#include "../D2game.h"
#include "D2Macros.h"
#include "../GAME/Arena.h"
#include "../GAME/Clients.h"
#include "../GAME/Event.h"
#include "../GAME/Game.h"
#include "../GAME/Level.h"
#include "../GAME/SCmd.h"
#include "../ITEMS/ItemMode.h"
#include "../ITEMS/Items.h"
#include "../MONSTER/MonsterAI.h"
#include "../MONSTER/MonsterRead.h"
#include "../MONSTER/MonsterUnique.h"
#include "../OBJECTS/ObjMode.h"
#include "PartyScreen.h"
#include "Player.h"
#include "PlayerPets.h"
#include "PlrModes.h"
#include "PlrMsg.h"
#include "PlrSave.h"
#include "PlrTrade.h"
#include "../QUESTS/QUESTS.h"
#include "../UNIT/PlayerList.h"
#include "../UNIT/SUnit.h"
#include "../UNIT/SUNITNPC.h"
#include "../AI/AiGeneral.h"
#include "../SKILLS/Skills.h"
#include "Fog.h"
#include "PlrIntro.h"
#include "../SKILLS/SkillItem.h"

#define NUM_UNIT_TYPES			6

#define NUM_BODYLOCS			11
#define PLRMSG_ITEMRANGE		10

#define PLRMSG_RANGE			50

static inline int PlrMsgAbs(int nValue)
{
	if (nValue < 0)
		return -nValue;
	else
		return nValue;
}
#define ABS(nValue)			PlrMsgAbs(nValue)

#pragma pack(push, 1)
struct PLRMSGXY
{
 	BYTE		bCmd;
 	WORD		wX;
 	WORD		wY;
};
typedef struct PLRMSGXY PLRMSGXY;

struct PLRMSGUNIT
{
 	BYTE		bCmd;
 	DWORD		dwUnitType;
 	DWORD		dwUnitId;
};
typedef struct PLRMSGUNIT PLRMSGUNIT;

struct PLRMSGPETTARGET
{
 	BYTE		bCmd;
 	DWORD		dwPetId;
 	DWORD		dwUnitId;
 	DWORD		dwUnitType;
};
typedef struct PLRMSGPETTARGET PLRMSGPETTARGET;

struct PLRMSGINTERACT
{
 	BYTE		bCmd;
 	DWORD		dwUnitType;
 	DWORD		dwUnitId;
 	DWORD		dwFlag;
};
typedef struct PLRMSGINTERACT PLRMSGINTERACT;

struct PLRMSGITEM
{
 	BYTE		bCmd;
 	DWORD		dwItemId;
};
typedef struct PLRMSGITEM PLRMSGITEM;

struct PLRMSGCHAT
{
 	BYTE		bCmd;
 	BYTE		bKind;
 	BYTE		field_02;
 	char		szText[256];
 	char		szName[16];
};
typedef struct PLRMSGCHAT PLRMSGCHAT;

struct PLRMSGITEMGRID
{
 	BYTE		bCmd;
 	DWORD		dwItemId;
 	DWORD		dwX;
 	DWORD		dwY;
 	DWORD		dwPage;
};
typedef struct PLRMSGITEMGRID PLRMSGITEMGRID;

struct PLRMSGITEMBODY
{
 	BYTE		bCmd;
 	DWORD		dwItemId;
 	BYTE		bBodyLoc;
 	BYTE		unobserved_06[3];
};
typedef struct PLRMSGITEMBODY PLRMSGITEMBODY;

struct PLRMSGBODYLOC
{
 	BYTE		bCmd;
 	WORD		wBodyLoc;
};
typedef struct PLRMSGBODYLOC PLRMSGBODYLOC;

struct PLRMSGSWAPGRID
{
 	BYTE		bCmd;
 	DWORD		dwItemId;
 	DWORD		dwGridItemId;
 	DWORD		dwX;
 	DWORD		dwY;
};
typedef struct PLRMSGSWAPGRID PLRMSGSWAPGRID;

struct PLRMSGITEMXY
{
 	BYTE		bCmd;
 	DWORD		dwItemId;
 	DWORD		dwX;
 	DWORD		dwY;
};
typedef struct PLRMSGITEMXY PLRMSGITEMXY;

struct PLRMSGTWOIDS
{
 	BYTE		bCmd;
 	DWORD		dwItemId;
 	DWORD		dwOtherId;
};
typedef struct PLRMSGTWOIDS PLRMSGTWOIDS;

struct PLRMSGIDCODE
{
 	BYTE		bCmd;
 	DWORD		dwId;
 	WORD		wCode;
 	BYTE		unobserved_07[2];
};
typedef struct PLRMSGIDCODE PLRMSGIDCODE;

struct PLRMSGNPC
{
 	BYTE		bCmd;
 	DWORD		dwNpcId;
 	DWORD		dwItemId;
 	DWORD		dwField09;
 	DWORD		dwField0d;
};
typedef struct PLRMSGNPC PLRMSGNPC;

struct PLRMSGID
{
 	BYTE		bCmd;
 	DWORD		dwId;
};
typedef struct PLRMSGID PLRMSGID;

struct PLRMSGNPC38
{
 	BYTE		bCmd;
 	DWORD		dwAction;
 	DWORD		dwNpcId;
 	DWORD		dwField09;
};
typedef struct PLRMSGNPC38 PLRMSGNPC38;
#pragma pack(pop)

typedef void (__fastcall *PFNCLIENTCALLBACK)(CLIENT *ptClient, void *pArg);

struct PLRMSGWHISPER
{
 	SCMDCHATDATA	*pChatData;
 	PLRMSGCHAT	*ptMsg;
 	DWORD		dwSpeakerId;
};
typedef struct PLRMSGWHISPER PLRMSGWHISPER;

static BOOL sgbWhisperSent = 0;
static BOOL sgbWhisperRefused = 0;

#define NUM_PLAYER_STATS		16
#define PLRMSG_MAXSKILLLEVEL	20
#define PLRMSG_OPERATERANGE		10
#define PLRMSG_FIRSTSOUND		25
#define PLRMSG_LASTSOUND		32
#define PLRMSG_NUMHOTKEYS		16
#define PLRMSG_NUMQUESTFLAGS	41
#define PLRMSG_NUMVAULTCMDS		4
#define PLRMSG_NUMPARTYCMDS		10
#define PLRMSG_NUMCOMMANDS		102
#define PLRMSG_RUNRANGE			15
#define PLRMSG_MAXRANGE			45
#define PLRMSG_MINRANGE			5
#define ITEMCODE_EAR			544366949
#define GUILDRANK_LEADER		2

#pragma pack(push, 1)
struct PLRMSGWORD
{
 	BYTE		bCmd;
 	WORD		wValue;
};
typedef struct PLRMSGWORD PLRMSGWORD;

struct PLRMSGSELECTSKILL
{
 	BYTE		bCmd;
 	DWORD		dwSkill;
 	DWORD		dwItemId;
};
typedef struct PLRMSGSELECTSKILL PLRMSGSELECTSKILL;

struct PLRMSGOBJECTITEM
{
 	BYTE		bCmd;
 	BYTE		unobserved_01[4];
 	DWORD		dwObjectId;
 	DWORD		dwItemId;
 	WORD		wCall;
 	BYTE		unobserved_0f[2];
};
typedef struct PLRMSGOBJECTITEM PLRMSGOBJECTITEM;

struct PLRMSGWARP
{
 	BYTE		bCmd;
 	DWORD		dwObjectId;
 	WORD		wLevelId;
 	BYTE		unobserved_07[2];
};
typedef struct PLRMSGWARP PLRMSGWARP;

struct PLRMSGPETMOVE
{
 	BYTE		bCmd;
 	DWORD		dwPetId;
 	WORD		wX;
 	BYTE		unobserved_07[2];
 	WORD		wY;
 	BYTE		unobserved_0b[2];
};
typedef struct PLRMSGPETMOVE PLRMSGPETMOVE;

struct PLRMSGTRADE
{
 	BYTE		bCmd;
 	WORD		wCmd;
 	WORD		wArgHigh;
 	WORD		wArgLow;
};
typedef struct PLRMSGTRADE PLRMSGTRADE;

struct PLRMSGGOLD
{
 	BYTE		bCmd;
 	DWORD		dwUnitId;
 	DWORD		dwAmount;
};
typedef struct PLRMSGGOLD PLRMSGGOLD;

struct PLRMSGHOTKEY
{
 	BYTE		bCmd;
 	DWORD		dwKey;
 	DWORD		dwItemId;
};
typedef struct PLRMSGHOTKEY PLRMSGHOTKEY;

struct PLRMSGPARTY
{
 	BYTE		bCmd;
 	BYTE		bCommand;
 	BYTE		bArg;
 	DWORD		dwUnitId;
};
typedef struct PLRMSGPARTY PLRMSGPARTY;

struct PLRMSGPARTYID
{
 	BYTE		bCmd;
 	BYTE		bCommand;
 	DWORD		dwUnitId;
};
typedef struct PLRMSGPARTYID PLRMSGPARTYID;

struct PLRMSGVAULT
{
 	BYTE		bCmd;
 	BYTE		bSubCmd;
 	DWORD		dwItemId;
 	BYTE		bY;
 	BYTE		bX;
};
typedef struct PLRMSGVAULT PLRMSGVAULT;

struct PLRMSGVAULTSWAP
{
 	BYTE		bCmd;
 	BYTE		bSubCmd;
 	DWORD		dwCursorId;
 	DWORD		dwItemId;
 	BYTE		bX;
 	BYTE		bY;
};
typedef struct PLRMSGVAULTSWAP PLRMSGVAULTSWAP;

struct PLRMSGGUILDTEXT
{
 	BYTE		bCmd;
 	BYTE		unobserved_01;
 	char		szText[256];
};
typedef struct PLRMSGGUILDTEXT PLRMSGGUILDTEXT;

struct PLRMSGGUILDSET
{
 	BYTE		bCmd;
 	BYTE		bSubCmd;
 	char		szText[258];
};
typedef struct PLRMSGGUILDSET PLRMSGGUILDSET;

struct PLRMSGGUILDSETTING
{
 	BYTE		bCmd;
 	BYTE		bIcon;
 	BYTE		bColor1;
 	BYTE		bColor2;
};
typedef struct PLRMSGGUILDSETTING PLRMSGGUILDSETTING;

struct PLRMSGGUILDMEMBER
{
 	BYTE		bCmd;
 	BYTE		bSubCmd;
 	int			nRank;
 	char		szName[16];
};
typedef struct PLRMSGGUILDMEMBER PLRMSGGUILDMEMBER;

struct PLRMSGNPCINTERACT
{
 	BYTE		bCmd;
 	DWORD		dwUnitType;
 	DWORD		dwUnitId;
 	DWORD		dwUnitX;
 	DWORD		dwUnitY;
};
typedef struct PLRMSGNPCINTERACT PLRMSGNPCINTERACT;
#pragma pack(pop)

typedef int (__fastcall *PFNPLRMSGPROCESS)(GAME *ptGame, UNIT *hPlayer, BYTE *pMsg, int nSize);
struct PLRMSGCHART
{
 	PFNPLRMSGPROCESS	pfnProcess;
	DWORD		dwKind;
};
typedef struct PLRMSGCHART PLRMSGCHART;

typedef void (__fastcall *PFNGUILDEVENT)(BYTE *pbTag, BYTE bEvent, const char *pszName, DWORD dwValue);

BOOL __fastcall PlrEvalAddStatPoint(UNIT *hPlayer, int nStat);

typedef void (__fastcall *PFNSENDMODE)(GAME *ptGame, UNIT *hUnit, CLIENT *ptClient, int nMode);
struct PLRMSGSENDMODE
{
 	PFNSENDMODE	pfnSendMode;
 	int			nClientMode;
 	int			nClientTargetMode;
};
typedef struct PLRMSGSENDMODE PLRMSGSENDMODE;

void __fastcall PlrModeSendSkill(GAME *ptGame, UNIT *hUnit, CLIENT *ptClient, int nMode);
void __fastcall PlrMsgSendModeTarget(GAME *ptGame, UNIT *hUnit, CLIENT *ptClient, int nMode);
void __fastcall PlrMsgSendModePath(GAME *ptGame, UNIT *hUnit, CLIENT *ptClient, int nMode);
void __fastcall PlrMsgSendModeLife(GAME *ptGame, UNIT *hUnit, CLIENT *ptClient, int nMode);
void __fastcall PlrMsgSendModeDeath(GAME *ptGame, UNIT *hUnit, CLIENT *ptClient, int nMode);
void __fastcall PlrMsgSendModeOther(GAME *ptGame, UNIT *hUnit, CLIENT *ptClient, int nMode);
static PLRMSGSENDMODE sgatSendModes[] =
{
	{ PlrMsgSendModeDeath, 8, 8 },
	{ PlrMsgSendModeOther, 7, 7 },
	{ PlrMsgSendModeTarget, 1, 0 },
	{ PlrMsgSendModeTarget, 23, 24 },
	{ PlrMsgSendModeLife, 6, 6 },
	{ PlrMsgSendModeOther, 7, 7 },
	{ PlrMsgSendModeTarget, 1, 0 },
	{ PlrModeSendSkill, 21, 22 },
	{ PlrModeSendSkill, 21, 22 },
	{ PlrMsgSendModeLife, 18, 18 },
	{ PlrModeSendSkill, 21, 22 },
	{ PlrModeSendSkill, 21, 22 },
	{ PlrModeSendSkill, 21, 22 },
	{ PlrModeSendSkill, 21, 22 },
	{ PlrModeSendSkill, 21, 22 },
	{ PlrModeSendSkill, 21, 22 },
	{ PlrModeSendSkill, 21, 22 },
	{ PlrMsgSendModeLife, 9, 9 },
	{ PlrModeSendSkill, 21, 22 },
	{ PlrMsgSendModePath, 20, 20 },
};

static int sganSentStats[] = { STATS_VELOCITYPERCENT, STATS_ATTACKRATE, STATS_LEVEL, STATS_STRENGTH, STATS_DEXTERITY, -1 };

static int __fastcall PlrMsgSkillAtXY(GAME *ptGame, UNIT *hPlayer, void *ptSkill, int nX, int nY);
static void * __fastcall PlrMsgSwapSkill(UNIT *hUnit, void *ptSkill);
static int __fastcall PlrMsgSkillAtUnit(GAME *ptGame, UNIT *hPlayer, void *ptSkill, DWORD dwUnitType, DWORD dwUnitId, BOOL bFlag);
static BOOL __fastcall PlrMsgOutOfRange(UNIT *hUnit, WORD wX, WORD wY, int nRange);
static int __fastcall PlrMsgCheckAct(UNIT *hUnit, UNIT *hOther);
static int __fastcall PlrMsgCheckUnit(GAME *ptGame, UNIT *hPlayer, DWORD dwUnitType, DWORD dwUnitId, int nRange);
int __fastcall PlrMsgOnLeftSkillAtXY(GAME *ptGame, UNIT *hPlayer, BYTE *pMsg, int nSize);
int __fastcall PlrMsgOnLeftSkillAtUnitGo(GAME *ptGame, UNIT *hPlayer, BYTE *pMsg, int nSize);
int __fastcall PlrMsgOnLeftSkillAtUnit(GAME *ptGame, UNIT *hPlayer, BYTE *pMsg, int nSize);
int __fastcall PlrMsgOnRightSkillAtXY(GAME *ptGame, UNIT *hPlayer, BYTE *pMsg, int nSize);
int __fastcall PlrMsgOnRightSkillAtUnitGo(GAME *ptGame, UNIT *hPlayer, BYTE *pMsg, int nSize);
int __fastcall PlrMsgOnRightSkillAtUnit(GAME *ptGame, UNIT *hPlayer, BYTE *pMsg, int nSize);

static inline BOOL PlrMsgCheckSize(int nSize, int nExpected)
{
	return nSize == nExpected;
}

static int PlrMsgNeedLeftSkill(UNIT *hPlayer)
{
	if (!UnitGetLeftSkill(hPlayer))
		return 3;
	return 0;
}

static int PlrMsgNeedRightSkill(UNIT *hPlayer)
{
	if (!UnitGetRightSkill(hPlayer))
		return 3;
	return 0;
}

static inline int PlrMsgCheckUnitMsg(GAME *ptGame, UNIT *hPlayer, BYTE *pMsg, int nSize, DWORD *pdwUnitType, DWORD *pdwUnitId)
{
	PLRMSGUNIT *ptMsg;
	DWORD dwUnitType, dwUnitId;
	int nResult;

	*pdwUnitType = 0;
	*pdwUnitId = 0;
	if (nSize != sizeof(PLRMSGUNIT))
		return 3;
	ptMsg = (PLRMSGUNIT *)pMsg;
	dwUnitType = ptMsg->dwUnitType;
	dwUnitId = ptMsg->dwUnitId;
	if (dwUnitType >= NUM_UNIT_TYPES)
		return 2;
	nResult = PlrMsgCheckUnit(ptGame, hPlayer, dwUnitType, dwUnitId, PLRMSG_RANGE);
	if (nResult)
		return nResult;
	*pdwUnitType = dwUnitType;
	*pdwUnitId = dwUnitId;
	return 0;
}

void __fastcall PlrModeSendLife(UNIT *hUnit, CLIENT *ptClient)
{
	BYTE bLife;
	BYTE bField;

	bField = (BYTE)hUnit->dwHitClass;
	bLife = (BYTE)UnitCalcLifePercent(hUnit);

	SCmdSendUnitModeAt(ptClient, S2C_UNIT_MODE_POS, 0, UnitGetId(hUnit), 19, (WORD)UnitReadX(hUnit), ((WORD)UnitReadY(hUnit)), bField, bLife);
}

void __fastcall PlrModeSendPosition(UNIT *hUnit, CLIENT *ptClient, BOOL fArg)
{
	SCmdSendUnit(ptClient, S2C_UNIT_WARP, (BYTE)UnitGetType(hUnit), UnitGetId(hUnit), (WORD)UnitReadX(hUnit), (WORD)UnitReadY(hUnit), (BYTE)fArg);
}

void __fastcall PlrModeSendSkill(GAME *ptGame, UNIT *hUnit, CLIENT *ptClient, int nMode)
{
	void *ptSkill;
	DWORD dwFlags;
	DWORD dwUnitId;
	UNIT *hTarget;
	DWORD dwSkillId;
	BYTE bLevel;

	ptSkill = UnitGetSkillThirdCached(hUnit);
	if (ptSkill == NULL)
		return;
	dwFlags = SkillsGetNodeFlags(ptSkill);
	if (!(dwFlags & 4) && hUnit == ClientGetPlayerUnit(ptClient, FALSE))
		return;
	dwUnitId = UnitGetId(hUnit);
	hTarget = SUnitGetTarget(ptGame, hUnit);
#line 196
	dwSkillId = SkillsGetNodeType(ptSkill, D2_THIS_FILE, __LINE__);
	bLevel = (BYTE)SkillsCalcNodeLevel(hUnit, ptSkill, 1);
	if (hTarget && ClientSeesUnit(hTarget, ptClient))
	{
		SCmdSendUnitAt(ptClient, 0, dwUnitId, (BYTE)UnitGetType(hTarget), UnitGetId(hTarget), (WORD)dwSkillId, 0, bLevel, 0);
		return;
	}

	SCmdSendTargetPoint(ptClient, 0, dwUnitId, PathGetTargetX(hUnit->ptPath), PathGetTargetY(hUnit->ptPath), (WORD)dwSkillId, 0, bLevel, 0);
}

void __fastcall PlrMsgSendModeTarget(GAME *ptGame, UNIT *hUnit, CLIENT *ptClient, int nMode)
{
	UNIT *hTarget;
	void *ptPath;

	if (hUnit == ClientGetPlayerUnit(ptClient, FALSE))
		return;
	hTarget = SUnitGetTarget(ptGame, hUnit);
	if (hTarget && ClientSeesUnit(hTarget, ptClient))
	{
		SCmdSendUnitModeToUnit(ptClient, S2C_UNIT_MODE_POS3, UNIT_PLAYER, UnitGetId(hUnit), (BYTE)sgatSendModes[nMode].nClientTargetMode, (BYTE)UnitGetType(hTarget), UnitGetId(hTarget), (WORD)UnitReadX(hUnit), (WORD)UnitReadY(hUnit));
		return;
	}
	ptPath = hUnit->ptPath;
	SCmdSendUnitModeToPoint(ptClient, S2C_UNIT_MODE_POS2, UNIT_PLAYER, UnitGetId(hUnit), (BYTE)sgatSendModes[nMode].nClientMode, PathGetTargetX(ptPath), PathGetTargetY(ptPath), 0, (WORD)UnitReadX(hUnit), (WORD)UnitReadY(hUnit));
}

void __fastcall PlrMsgSendModePath(GAME *ptGame, UNIT *hUnit, CLIENT *ptClient, int nMode)
{
	BYTE bHitClass;
	void *ptPath;

	ptPath = hUnit->ptPath;
	bHitClass = (BYTE)hUnit->dwHitClass;
	SCmdSendUnitModeToPoint(ptClient, S2C_UNIT_MODE_POS2, UNIT_PLAYER, UnitGetId(hUnit), (BYTE)sgatSendModes[nMode].nClientMode, PathGetTargetX(ptPath), PathGetTargetY(ptPath), bHitClass, (WORD)UnitReadX(hUnit), (WORD)UnitReadY(hUnit));
}

void __fastcall PlrMsgSendModeLife(GAME *ptGame, UNIT *hUnit, CLIENT *ptClient, int nMode)
{
	BYTE bHitClass;
	BYTE bLife;
	int nSentMode;

	nSentMode = sgatSendModes[nMode].nClientMode;
	bHitClass = (BYTE)hUnit->dwHitClass;
	bLife = (BYTE)UnitCalcLifePercent(hUnit);
	SCmdSendUnitModeAt(ptClient, S2C_UNIT_MODE_POS, UNIT_PLAYER, UnitGetId(hUnit), (BYTE)nSentMode, (WORD)UnitReadX(hUnit), (WORD)UnitReadY(hUnit), bHitClass, bLife);
}

void __fastcall PlrMsgSendModeDeath(GAME *ptGame, UNIT *hUnit, CLIENT *ptClient, int nMode)
{
	BYTE bHitClass;
	BYTE bLife;
	int nSentMode;

	nSentMode = sgatSendModes[nMode].nClientMode;
	bHitClass = (BYTE)hUnit->dwHitClass;
	bLife = (BYTE)UnitCalcLifePercent(hUnit);
	SCmdSendUnitModeAt(ptClient, S2C_UNIT_MODE_POS, UNIT_PLAYER, UnitGetId(hUnit), (BYTE)nSentMode, (WORD)UnitReadX(hUnit), (WORD)UnitReadY(hUnit), bHitClass, bLife);
	if (hUnit == ClientGetPlayerUnit(ptClient, FALSE))
		PlrMsgStatChanged(hUnit, STATS_GOLDLOST, StatsUnitGetValue(hUnit, STATS_GOLDLOST, 0), hUnit);
}

void __fastcall PlrMsgSendModeOther(GAME *ptGame, UNIT *hUnit, CLIENT *ptClient, int nMode)
{
	BYTE bLife;
	int nClientMode;

	if (hUnit == ClientGetPlayerUnit(ptClient, FALSE))
		return;
	bLife = (BYTE)UnitCalcLifePercent(hUnit);
	nClientMode = sgatSendModes[nMode].nClientMode;
	SCmdSendUnitModeAt(ptClient, S2C_UNIT_MODE_POS, UNIT_PLAYER, UnitGetId(hUnit), nClientMode, (WORD)UnitReadX(hUnit), (WORD)UnitReadY(hUnit), 0, bLife);
}

void __fastcall PlrMsgSendMode(GAME *ptGame, UNIT *hUnit, CLIENT *ptClient)
{
	int nMode;
	PFNSENDMODE pfnSendMode;

	nMode = UnitGetMode(hUnit);
	pfnSendMode = sgatSendModes[nMode].pfnSendMode;
	if (pfnSendMode)
	{
#line 317
		D2ASSERTCODE(pfnSendMode);
		pfnSendMode(ptGame, hUnit, ptClient, nMode);
	}
}

void __fastcall PlrMsgStatChanged(UNIT *hUnit, int nStat, int nValue, UNIT *hPlayer)
{
	CLIENT *hClient;

#line 328
	hClient = SUnitGetClient(hPlayer, D2_THIS_FILE, __LINE__);
#line 329
	D2ASSERT(hClient);
	if (hUnit == hPlayer)
		SCmdSendOwnStat(hClient, (WORD)nStat, nValue);
	else
		SCmdSendStat(hClient, 32, UnitGetId(hUnit), (WORD)nStat, nValue);
}

static __inline BYTE PlrMsgManaPercent(UNIT *hUnit)
{
	CHARSTATSTXT *ptPlayerInitStats;
	void *ptStatList;
	GAME *ptGame;
	int nMana, nMaxMana;
	int nFrames, nRegen, nRecovery;
	BYTE bMana;

	nMana = StatsUnitGetValue(hUnit, STATS_MANA, 0);
	nMaxMana = StatsUnitCalcMaxMana(hUnit);
	ptStatList = StatsFindListByState(hUnit, STATE_MANAPOT);
	if (ptStatList == NULL || !nMaxMana)
		return 0;
	ptPlayerInitStats = CharStatsGetRec(UnitGetClass(hUnit));
	if (ptPlayerInitStats == NULL)
		return 0;
	nFrames = ptPlayerInitStats->ManaRegen * 25;
	if (!nFrames)
		nFrames = 7500;
	if (nMaxMana / nFrames < 1)
		nRegen = 1;
	else
		nRegen = nMaxMana / nFrames;
	nRecovery = StatsUnitGetValue(hUnit, STATS_MANARECOVERYBONUS, 0);
	nRecovery = (nRecovery + 100) * nRegen / 100 + StatsUnitGetValue(hUnit, STATS_MANARECOVERY, 0);
	ptGame = SUnitGetGame(hUnit);
	bMana = (BYTE)(((StatsGetListEndFrame(ptStatList) - ptGame->nFrame) * nRecovery + nMana) * 100 / nMaxMana);
	if (bMana > 100)
		return 100;
	return bMana;
}

static inline BYTE PlrMsgLifePercent(UNIT *hUnit)
{
	void *ptStatList;
	GAME *ptGame;
	int nLife, nMaxLife;
	int nFrames, nNewLife;
	BYTE bLife;

	nLife = StatsUnitGetValue(hUnit, STATS_HITPOINTS, 0);
	nMaxLife = StatsUnitCalcMaxHp(hUnit) >> 8;
	ptStatList = StatsFindListByState(hUnit, STATE_HEALTHPOT);
	if (ptStatList == NULL || !nMaxLife)
		return 0;
	ptGame = SUnitGetGame(hUnit);
	nFrames = StatsGetListEndFrame(ptStatList) - ptGame->nFrame;
	nNewLife = StatsListGetValueA(ptStatList, STATS_HPREGEN, 0) * nFrames + nLife;
	bLife = (BYTE)((nNewLife >> 8) * 100 / nMaxLife);
	if (bLife > 100)
		return 100;
	return bLife;
}

BOOL __fastcall PlrMsgSendLifeMana(UNIT *hPlayer, UNIT *hClientUnit, BOOL fForce)
{
	CLIENT *hClient;
	CLIENTSENTSTATS *ptSent;
	void *ptPath;
	int nX, nY;
	BYTE bDeltaX, bDeltaY;
	int nLife, nMaxLife, nMana, nStamina, nDiff;
	DWORD dwGold, dwExperience;
	BYTE bMana, bLife;
	BOOL fSent;

	if (hClientUnit == NULL || hPlayer == NULL)
		return FALSE;
#line 421
	hClient = SUnitGetClient(hClientUnit, D2_THIS_FILE, __LINE__);
	if (hClient == NULL)
		return FALSE;
	ptSent = ClientGetSentStats(hClient);
	if (ptSent == NULL)
		return FALSE;

	nLife = StatsUnitGetValue(hPlayer, STATS_HITPOINTS, 0) >> 8;
	nMaxLife = StatsUnitCalcMaxHp(hPlayer) >> 8;
	if (nMaxLife <= 0)
		return FALSE;
	nDiff = ptSent->wLife - nLife;
	if (nDiff < 0)
		nDiff = -nDiff;
	if (!fForce)
	{
		if (nDiff * 100 / nMaxLife < 10)
			return FALSE;
		if (!nLife && ptSent->wLife)
			return FALSE;
	}

	nX = UnitReadX(hPlayer);
	nY = UnitReadY(hPlayer);
	ptPath = hPlayer->ptPath;
	bDeltaX = 0;
	bDeltaY = 0;
	if (ptPath)
	{
		bDeltaX = nX - PathGetTargetX(ptPath);
		bDeltaY = nY - PathGetTargetY(ptPath);
	}
	nMana = StatsUnitGetValue(hPlayer, STATS_MANA, 0) >> 8;
	nStamina = StatsUnitGetValue(hPlayer, STATS_STAMINA, 0) >> 8;
	dwGold = StatsUnitGetValue(hPlayer, STATS_GOLD, 0);
	dwExperience = StatsUnitGetValue(hPlayer, STATS_EXPERIENCE, 0);
	bLife = PlrMsgLifePercent(hPlayer);
	bMana = PlrMsgManaPercent(hPlayer);

	fSent = TRUE;
	if (ptSent->bLifeRegen != bLife || ptSent->bManaRegen != bMana)
		SCmdSendPlayerStatsPacked(hClient, (WORD)nLife, (WORD)nMana, (WORD)nStamina, bLife, bMana, (WORD)nX, (WORD)nY, bDeltaX, bDeltaY);
	else if (ptSent->wLife != (WORD)nLife || ptSent->wMana != (WORD)nMana)
		SCmdSendLifeManaStamina(hClient, (WORD)nLife, (WORD)nMana, (WORD)nStamina, (WORD)nX, (WORD)nY, bDeltaX, bDeltaY);
	else if (ptSent->wStamina != (WORD)nStamina || (ptSent->nCount > 3 && (PlrMsgAbs(ptSent->wX - (WORD)nX) >= 2 || PlrMsgAbs(ptSent->wY - (WORD)nY) >= 2)))
		SCmdSendStamina(hClient, (WORD)nStamina, (WORD)nX, (WORD)nY, bDeltaX, bDeltaY);
	else
		fSent = FALSE;

	if (fSent)
	{
		ptSent->wX = (WORD)nX;
		ptSent->wY = (WORD)nY;
		ptSent->wDeltaX = bDeltaX;
		ptSent->wDeltaY = bDeltaY;
		ptSent->nCount = 0;
	}
	else
		ptSent->nCount++;
	if (dwGold != ptSent->dwGold)
	{
		SCmdSendGold(hClient, dwGold, ptSent->dwGold);
		ptSent->dwGold = dwGold;
	}
	if (dwExperience != ptSent->dwExperience)
	{
		SCmdSendExperience(hClient, dwExperience, ptSent->dwExperience);
		ptSent->dwExperience = dwExperience;
	}
	ptSent->wLife = (WORD)nLife;
	ptSent->wMana = (WORD)nMana;
	ptSent->wStamina = (WORD)nStamina;
	ptSent->bLifeRegen = bLife;
	ptSent->bManaRegen = bMana;
	return TRUE;
}

void __fastcall PlrMsgSendStats(UNIT *hUnit, CLIENT *ptClient)
{
	UNIT *hPlayer;
	int i, nStat;

	hPlayer = ClientGetPlayerUnit(ptClient, FALSE);
	if (hPlayer == hUnit)
		return;
	for (i = 0; sganSentStats[i] != -1; i++)
	{
		nStat = sganSentStats[i];
		PlrMsgStatChanged(hUnit, nStat, StatsUnitGetBaseValue(hUnit, nStat, 0), hPlayer);
	}
}

/* STAND-IN: dead function: no caller in 1.10, dropped by the link; 1.14d still has it here (00548ac0) */
BOOL __fastcall PlrMsgIsOtherAct(UNIT *hUnit, UNIT *hOther)
{
	return PlrMsgCheckAct(hUnit, hOther) != 0;
}

__inline void PlrMsgMoveToUnit(GAME *ptGame, UNIT *hPlayer, int nAction, DWORD dwUnitType, DWORD dwUnitId)
{
	PlrModeStartID(ptGame, hPlayer, NULL, 3, dwUnitType, dwUnitId, FALSE);
	UnitUtilSetTestCallback(hPlayer, (void *)nAction, dwUnitType, dwUnitId);
}

int __fastcall PlrMsgInteract(UNIT *hPlayer, DWORD dwUnitType, DWORD dwUnitId, BOOL bFlag, GAME *ptGame)
{
	UNIT *hUnit;
	OBJECTSTXT *ptObjectData;
	MONSTATS *ptMonStats;
	int nDistance;
	int nMode;

	switch (dwUnitType)
	{
	case UNIT_OBJECT:
		hUnit = SUnitFind(ptGame, UNIT_OBJECT, dwUnitId);
		if (hUnit == NULL)
			return 1;
		ptObjectData = ObjTblsGetObject(UnitGetClass(hUnit));
#line 638
		D2ASSERT(ptObjectData);
		nDistance = UnitCalcEdgeDistance(hPlayer, hUnit);
		if (nDistance > 50)
			return 1;
		if (UnitIsNearObject(hPlayer, hUnit) && !UnitTestLineBlockedIgnoring(hPlayer, hUnit, 2052))
		{
			PathClearSteps(hPlayer->ptPath);
			if (!((BOOL (__fastcall *)(GAME *, UNIT *, DWORD, DWORD))ObjectModeOperateInRange)(ptGame, hPlayer, UNIT_OBJECT, dwUnitId))
				return 3;
		}
		else
			PlrMsgMoveToUnit(ptGame, hPlayer, bFlag ? -2 : -1, UNIT_OBJECT, dwUnitId);
		return 0;

	case UNIT_ROOMTILE:
		hUnit = SUnitFind(ptGame, UNIT_ROOMTILE, dwUnitId);
		if (hUnit == NULL)
			return 1;
		nDistance = UnitCalcEdgeDistance(hPlayer, hUnit);
		if (nDistance > 50)
			return 1;
		if (nDistance > 4)
			PlrMsgMoveToUnit(ptGame, hPlayer, bFlag ? -2 : -1, UNIT_ROOMTILE, dwUnitId);
		else
			SUnitWarp(ptGame, hPlayer, hUnit);
		return 0;

	case UNIT_ITEM:
		hUnit = SUnitFind(ptGame, UNIT_ITEM, dwUnitId);
		nMode = UnitGetMode(hUnit);
		if (hUnit == NULL)
			return 1;
		if (nMode != ITEMMODE_ONGROUND)
			return 1;
		nDistance = UnitCalcEdgeDistance(hPlayer, hUnit);
		if (nDistance > 50)
			return 1;
		if (nDistance <= 4 && !UnitTestLineBlockedIgnoring(hPlayer, hUnit, 2052))
		{
			int nResult;

			if (bFlag)
				ITEMSModePickupToCursor(ptGame, hPlayer, dwUnitId, &nResult);
			else
				ITEMSModePickupToInventory(ptGame, hPlayer, dwUnitId, &nResult);
			if (nResult)
				return 3;
		}
		else
			PlrMsgMoveToUnit(ptGame, hPlayer, bFlag ? -2 : -1, UNIT_ITEM, dwUnitId);
		return 0;

	case UNIT_MONSTER:
		hUnit = SUnitFind(ptGame, UNIT_MONSTER, dwUnitId);
		if (hUnit == NULL)
			return 1;
		nDistance = UnitCalcEdgeDistance(hPlayer, hUnit);
		if (nDistance > 50)
			return 1;
		ptMonStats = MonStatsGetRec(UnitGetClass(hUnit));
		if (ptMonStats && (ptMonStats->abFlags[1] & gdwBitMasks[1]) && (ptMonStats->abFlags[1] & gdwBitMasks[0]))
		{
			PathClearSteps(hUnit->ptPath);
			AiSetParam(hUnit, 1, 40);
			EventRemoveByType(ptGame, hUnit, EVENT_RUN_AI, 0);
			EventAdd(ptGame, hUnit, EVENT_RUN_AI, ptGame->nFrame + 1, 0, 0);
		}
		if (nDistance > 6)
		{
			if (nDistance >= 9)
				break;
			PlrMsgMoveToUnit(ptGame, hPlayer, bFlag ? -2 : -1, UNIT_MONSTER, dwUnitId);
		}
		else if (!PlayerIsBusy(hPlayer))
		{
			PathClearSteps(hPlayer->ptPath);
			MonsterAIAddThreat(ptGame, hPlayer, hUnit, MonsterReadThreats(hUnit), 0);
		}
		return 0;

	case UNIT_PLAYER:
		hUnit = SUnitFind(ptGame, UNIT_PLAYER, dwUnitId);
		if (hUnit == NULL)
			return 1;
		nDistance = UnitCalcEdgeDistance(hPlayer, hUnit);
		if ((DWORD)nDistance > 50)
			return 1;
		if ((DWORD)nDistance > 8)
		{
			PlrMsgMoveToUnit(ptGame, hPlayer, bFlag ? -2 : -1, UNIT_PLAYER, dwUnitId);
			return 0;
		}
		if (UnitGetMode(hUnit) == PLRMODE_DEAD && !PlrTradeIsTrading(ptGame, hPlayer) && !PlrTradeIsTrading(ptGame, hUnit))
		{
			PlrModePickupCorpse(ptGame, hPlayer, hUnit);
			return 0;
		}
		PlrSaveRequestTrade(ptGame, hPlayer, hUnit);
		break;

	default:
		return 1;
	}
	return 0;
}

static __inline BOOL PlrMsgIsCursorItem(GAME *ptGame, UNIT *hPlayer, DWORD dwItemId)
{
	UNIT *hItem;

#line 1016
	D2ASSERT(ptGame);
	hItem = SUnitFind(ptGame, UNIT_ITEM, dwItemId);
	if (hItem == NULL || UnitGetMode(hItem) != ITEMMODE_CURSOR || INVENTORYGetCursorItem(hPlayer->ptInventory) != hItem)
		return FALSE;
	return TRUE;
}

static __inline BOOL PlrMsgIsStoredItem(GAME *ptGame, UNIT *hPlayer, DWORD dwItemId)
{
	UNIT *hItem;

#line 1039
	D2ASSERT(ptGame);
	hItem = SUnitFind(ptGame, UNIT_ITEM, dwItemId);
	if (hItem == NULL || UnitGetMode(hItem) != ITEMMODE_STORED || !INVENTORYTestHasItem(hPlayer->ptInventory, hItem))
		return FALSE;
	return TRUE;
}

static __inline BOOL PlrMsgIsOwnItem(GAME *ptGame, UNIT *hPlayer, DWORD dwItemId)
{
	UNIT *hItem;

#line 1085
	D2ASSERT(ptGame);
	hItem = SUnitFind(ptGame, UNIT_ITEM, dwItemId);
	if (hItem == NULL)
		return FALSE;
	if (!INVENTORYTestHasItem(hPlayer->ptInventory, hItem) && INVENTORYGetCursorItem(hPlayer->ptInventory) != hItem)
		return FALSE;
	return TRUE;
}

static __inline BOOL PlrMsgIsBeltItem(GAME *ptGame, UNIT *hPlayer, DWORD dwItemId)
{
	UNIT *hItem;

#line 1149
	D2ASSERT(ptGame);
	hItem = SUnitFind(ptGame, UNIT_ITEM, dwItemId);
	if (hItem == NULL || UnitGetMode(hItem) != ITEMMODE_BELT || !INVENTORYTestHasItem(hPlayer->ptInventory, hItem))
		return FALSE;
	return TRUE;
}

static inline int PlrMsgCheckActLevels(UNIT *hUnit, UNIT *hOther)
{
	GAMEROOM *hRoom;
	int nLevelId;
	BYTE bAct;

	hRoom = UnitGetPathRoom(hUnit);
	nLevelId = DungeonRoomGetLevelId(hRoom);
	bAct = DrlgGetActNum(nLevelId);
	hRoom = UnitGetPathRoom(hOther);
	nLevelId = DungeonRoomGetLevelId(hRoom);
	if (bAct != DrlgGetActNum(nLevelId))
		return 2;
	else
		return 0;
}

static int __fastcall PlrMsgCheckItem(GAME *ptGame, UNIT *hPlayer, DWORD dwItemId)
{
	UNIT *hItem;
	WORD wX, wY;

#line 1176
	D2ASSERT(ptGame);
	hItem = SUnitFind(ptGame, UNIT_ITEM, dwItemId);
	if (hItem == NULL)
		return 1;
	switch (UnitGetMode(hItem))
	{
	case ITEMMODE_ONGROUND:
		if (PlrMsgCheckActLevels(hPlayer, hItem))
			return 2;
		wX = (WORD)UnitReadX(hItem);
		wY = (WORD)UnitReadY(hItem);
		if (PlrMsgOutOfRange(hPlayer, wX, wY, PLRMSG_ITEMRANGE))
			return 1;
		break;
	case ITEMMODE_STORED:
	case 1:
	case ITEMMODE_BELT:
	case ITEMMODE_CURSOR:
		if (!PlrMsgIsOwnItem(ptGame, hPlayer, dwItemId))
			return 1;
		break;
	default:
		return 1;
	}
	return 0;
}

static __inline int PlrMsgCheckWaypoint(GAME *ptGame, UNIT *hPlayer, DWORD dwObjectId, WORD wLevelId)
{
	UNIT *hObject;
	PLRINFO *ptPlayerInfo;
	WORD wX, wY;
	WORD wWaypoint;
	int nRange;

	hObject = SUnitFind(ptGame, UNIT_OBJECT, dwObjectId);
	if (hObject == NULL)
		return 1;
	if (PlrMsgCheckAct(hPlayer, hObject))
		return 2;
	wX = (WORD)UnitReadX(hObject);
	wY = (WORD)UnitReadY(hObject);
	nRange = PLRMSG_OPERATERANGE;
	if (hPlayer && UnitGetClass(hPlayer) == PLRCLASS_SORCERESS)
		nRange = 22;
	if (PlrMsgOutOfRange(hPlayer, wX, wY, nRange))
		return 1;
	if (!wLevelId)
		return 0;
	if (wLevelId < sgptDataTables->nLevelData)
	{
		ptPlayerInfo = UnitGetPlrInfo(hPlayer);
#line 1447
		D2ASSERT(ptPlayerInfo);
		if (!WaypointGetLevelIndex(wLevelId, &wWaypoint))
			return 3;
		if (!WaypointTestField(PlayerReadWaypoints(ptGame, hPlayer), wWaypoint))
			return 2;
		return 0;
	}
	return 3;
}

static int __fastcall PlrMsgReadSpot(GAME *ptGame, UNIT *hPlayer, BYTE *pMsg, int nSize, WORD *pwX, WORD *pwY)
{
	PLRINFO *ptInfo;
	CLIENT *hClient;
	WORD wX, wY;
	int nResult;

	*pwX = 0;
	*pwY = 0;
	if (nSize != sizeof(PLRMSGXY))
		return 3;
	ptInfo = UnitGetPlrInfo(hPlayer);
	if (ptInfo == NULL)
		return 2;
	wX = ((PLRMSGXY *)pMsg)->wX;
	wY = ((PLRMSGXY *)pMsg)->wY;
	nResult = PlrMsgOutOfRange(hPlayer, wX, wY, PLRMSG_RANGE);
	if (nResult)
	{
		if ((ptGame->nFrame - ptInfo->nLastSpotFrame) > 25)
		{
#line 1500
			hClient = SUnitGetClient(hPlayer, D2_THIS_FILE, __LINE__);
			if (hClient != NULL)
				SCmdSendUnit(hClient, S2C_UNIT_WARP, 0, UnitGetId(hPlayer), (WORD)UnitReadX(hPlayer), (WORD)UnitReadY(hPlayer), 1);
		}
		return nResult;
	}
	ptInfo->nLastSpotFrame = ptGame->nFrame;
	*pwX = wX;
	*pwY = wY;
	return 0;
}

int __fastcall PlrMsgOnWalkToXY(GAME *ptGame, UNIT *hPlayer, BYTE *pMsg, int nSize)
{
	WORD wX, wY;
	int nResult;

	nResult = PlrMsgReadSpot(ptGame, hPlayer, pMsg, nSize, &wX, &wY);
	if (nResult)
		return nResult;
	PlrModeStartXY(ptGame, hPlayer, NULL, 2, wX, wY, FALSE);
	return 0;
}

int __fastcall PlrMsgOnWalkToUnit(GAME *ptGame, UNIT *hPlayer, BYTE *pMsg, int nSize)
{
	DWORD dwUnitType = 0, dwUnitId = 0;
	int nResult;

	nResult = PlrMsgCheckUnitMsg(ptGame, hPlayer, pMsg, nSize, &dwUnitType, &dwUnitId);
	if (nResult)
		return nResult;
	PlrModeStartID(ptGame, hPlayer, NULL, 2, dwUnitType, dwUnitId, FALSE);
	return 0;
}

int __fastcall PlrMsgOnRunToXY(GAME *ptGame, UNIT *hPlayer, BYTE *pMsg, int nSize)
{
	WORD wX, wY;
	int nResult;

	nResult = PlrMsgReadSpot(ptGame, hPlayer, pMsg, nSize, &wX, &wY);
	if (nResult)
		return nResult;
	PlrModeStartXY(ptGame, hPlayer, NULL, 3, wX, wY, FALSE);
	return 0;
}

int __fastcall PlrMsgOnRunToUnit(GAME *ptGame, UNIT *hPlayer, BYTE *pMsg, int nSize)
{
	DWORD dwUnitType = 0, dwUnitId = 0;
	int nResult;

	nResult = PlrMsgCheckUnitMsg(ptGame, hPlayer, pMsg, nSize, &dwUnitType, &dwUnitId);
	if (nResult)
		return nResult;
	PlrModeStartID(ptGame, hPlayer, NULL, 3, dwUnitType, dwUnitId, FALSE);
	return 0;
}

void PlrMsgSendEvent14(UNIT *hPlayer)
{
	GAMEPLAYERMSG tMsg;

	memset(&tMsg, 0, sizeof(tMsg));
	tMsg.bCmd = S2C_ROSTER_EVENT;
	tMsg.bColor = 1;
	tMsg.dwArg = 0;
	tMsg.bEvent = 14;
#line 1713
	SCmdSendSystemMsg(SUnitGetClient(hPlayer, D2_THIS_FILE, __LINE__), &tMsg);
}

int __fastcall PlrMsgOnLeftSkillAtXY(GAME *ptGame, UNIT *hPlayer, BYTE *pMsg, int nSize)
{
	WORD wX, wY;
	int nResult;

	nResult = PlrMsgReadSpot(ptGame, hPlayer, pMsg, nSize, &wX, &wY);
	if (nResult)
		return nResult;
	nResult = PlrMsgNeedLeftSkill(hPlayer);
	if (nResult)
		return nResult;
	StatsUnitSetValue(hPlayer, STATS_PIERCE_IDX, StatsUnitGetBaseValue(hPlayer, STATS_PIERCE_IDX, 0) + 1, 0);
	PlrMsgSkillAtXY(ptGame, hPlayer, UnitGetLeftSkill(hPlayer), wX, wY);
	return 0;
}

static int __fastcall PlrMsgSkillAtXY(GAME *ptGame, UNIT *hPlayer, void *ptSkill, int nX, int nY)
{
	SKILLSTXT *ptSkillsTxt;
	int nCost;
	int nMode;

	if (hPlayer == NULL || UnitGetMode(hPlayer) == PLRMODE_DEATH || UnitGetMode(hPlayer) == PLRMODE_DEAD)
		return 2;
	if (UnitIsBarbarian(hPlayer))
		ptSkill = PlrMsgSwapSkill(hPlayer, ptSkill);
	nCost = SkillsTestUsable(hPlayer, ptSkill);
	ptSkillsTxt = SkillsGetNodeTypeRecord(ptSkill);
	if (ptSkillsTxt == NULL)
		return 2;
	switch (nCost)
	{
	case 1:
	case 2:
	case 4:
		if (ptSkillsTxt->abFlags[3] & gdwBitMasks[4])
		{
			ptSkill = SkillsFindByKey(hPlayer, 0, -1);
			nCost = SkillsTestUsable(hPlayer, ptSkill);
		}
		break;
	}
	nMode = SkillsGetNodeModeIfAny(hPlayer, ptSkill);
	if (!nMode)
		return 2;
	if (nCost)
	{
		if (nCost == 1)
			PlrMsgSendEvent14(hPlayer);
		return 2;
	}
	PlrModeStartXY(ptGame, hPlayer, ptSkill, nMode, nX, nY, FALSE);
	return 0;
}

static void * __fastcall PlrMsgSwapSkill(UNIT *hUnit, void *ptSkill)
{
	void *hSwapSkill;
	void *ptInventory;
	UNIT *hRight, *hLeft;

	hSwapSkill = ptSkill;
#line 1665
	if (!SkillsGetNodeType(ptSkill, D2_THIS_FILE, __LINE__))
	{
		ptInventory = hUnit->ptInventory;
		hRight = INVENTORYGetLocSlot(ptInventory, BODYLOC_RARM);
		if (hRight && (!ITEMSTestEffectsActive(hRight) || ITEMSGetType(hRight) == ITEMTYPE_THROWNPOTION))
			hRight = NULL;
		hLeft = INVENTORYGetLocSlot(ptInventory, BODYLOC_LARM);
		if (hLeft && (!ITEMSTestEffectsActive(hLeft) || ITEMSGetType(hLeft) == ITEMTYPE_THROWNPOTION))
			hLeft = NULL;
		if (hRight && hLeft && ITEMSIsA(hRight, ITEMTYPE_WEAPON) && ITEMSIsA(hLeft, ITEMTYPE_WEAPON))
		{
			if (!SkillsGetNodeScratchF(ptSkill))
			{
				hSwapSkill = SkillsFindByKey(hUnit, 5, -1);
#line 1690
				D2ASSERT(hSwapSkill);
				SkillsSetNodeScratchF(ptSkill, 5);
			}
			else
				SkillsSetNodeScratchF(ptSkill, 0);
		}
	}
	return hSwapSkill;
}

int __fastcall PlrMsgOnLeftSkillAtUnitGo(GAME *ptGame, UNIT *hPlayer, BYTE *pMsg, int nSize)
{
	DWORD dwUnitType, dwUnitId;
	int nResult;

	nResult = PlrMsgCheckUnitMsg(ptGame, hPlayer, pMsg, nSize, &dwUnitType, &dwUnitId);
	if (nResult)
		return nResult;
	nResult = PlrMsgNeedLeftSkill(hPlayer);
	if (nResult)
		return nResult;
	StatsUnitSetValue(hPlayer, STATS_PIERCE_IDX, StatsUnitGetBaseValue(hPlayer, STATS_PIERCE_IDX, 0) + 1, 0);
	PlrMsgSkillAtUnit(ptGame, hPlayer, UnitGetLeftSkill(hPlayer), dwUnitType, dwUnitId, TRUE);
	return 0;
}

static int __fastcall PlrMsgSkillAtUnit(GAME *ptGame, UNIT *hPlayer, void *ptSkill, DWORD dwUnitType, DWORD dwUnitId, BOOL bFlag)
{
	SKILLSTXT *ptSkillsTxt;
	UNIT *hUnit, *hOwner;
	int nCost;
	int nDistance;
	int nMode;

	if (UnitIsBarbarian(hPlayer))
		ptSkill = PlrMsgSwapSkill(hPlayer, ptSkill);
	nCost = SkillsTestUsable(hPlayer, ptSkill);
	ptSkillsTxt = SkillsGetNodeTypeRecord(ptSkill);
	if (ptSkillsTxt == NULL)
		return 2;
	switch (nCost)
	{
	case 1:
	case 2:
	case 4:
		if (ptSkillsTxt->abFlags[3] & gdwBitMasks[4])
		{
			ptSkill = SkillsFindByKey(hPlayer, 0, -1);
			nCost = SkillsTestUsable(hPlayer, ptSkill);
		}
		break;
	}
	if (nCost)
		return 2;
	nMode = SkillsGetNodeModeIfAny(hPlayer, ptSkill);
	if (!nMode)
		return 2;
	if (!(ptSkillsTxt->abFlags[3] & gdwBitMasks[3]))
	{
		switch ((int)dwUnitType)
		{
		case UNIT_PLAYER:
		case UNIT_MONSTER:
		case UNIT_MISSILE:
			break;
		default:
			return 2;
		}
	}

	hUnit = SUnitFind(ptGame, dwUnitType, dwUnitId);
	if (hUnit != NULL && StatsGetState(hUnit, STATE_ATTACHED))
	{
		hOwner = SUnitGetOwner(ptGame, hUnit);
		if (hOwner != NULL)
		{
			dwUnitType = UnitGetType(hOwner);
			dwUnitId = UnitGetId(hOwner);
			hUnit = hOwner;
		}
	}
	if (bFlag && hUnit != NULL)
	{
		switch (SkillsGetNodeRangeForUnit(hPlayer, ptSkill))
		{
		case 1:
			nDistance = UnitGetThreeIfInModeGroup(hUnit);
			if (UnitTestPositionClear(hPlayer, hUnit, nDistance))
				break;
		case 4:
#line 1874
			PlrMsgMoveToUnit(ptGame, hPlayer, SkillsGetNodeType(ptSkill, D2_THIS_FILE, __LINE__), dwUnitType, dwUnitId);
			return 0;
		}
	}
	PlrModeStartID(ptGame, hPlayer, ptSkill, nMode, dwUnitType, dwUnitId, FALSE);
	return 0;
}

int __fastcall PlrMsgOnLeftSkillAtUnit(GAME *ptGame, UNIT *hPlayer, BYTE *pMsg, int nSize)
{
	DWORD dwUnitType, dwUnitId;
	int nResult;

	nResult = PlrMsgCheckUnitMsg(ptGame, hPlayer, pMsg, nSize, &dwUnitType, &dwUnitId);
	if (nResult)
		return nResult;
	nResult = PlrMsgNeedLeftSkill(hPlayer);
	if (nResult)
		return nResult;
	StatsUnitSetValue(hPlayer, STATS_PIERCE_IDX, StatsUnitGetBaseValue(hPlayer, STATS_PIERCE_IDX, 0) + 1, 0);
	PlrMsgSkillAtUnit(ptGame, hPlayer, UnitGetLeftSkill(hPlayer), dwUnitType, dwUnitId, FALSE);
	return 0;
}

int __fastcall PlrMsgOnLeftSkillAtXYAgain(GAME *ptGame, UNIT *hPlayer, BYTE *pMsg, int nSize)
{
	WORD wX, wY;
	int nResult;

	nResult = PlrMsgReadSpot(ptGame, hPlayer, pMsg, nSize, &wX, &wY);
	if (nResult)
		return nResult;
	nResult = PlrMsgNeedLeftSkill(hPlayer);
	if (nResult)
		return nResult;
	PlrMsgOnLeftSkillAtXY(ptGame, hPlayer, pMsg, nSize);
	return 0;
}

int __fastcall PlrMsgOnLeftSkillAtUnitGoAgain(GAME *ptGame, UNIT *hPlayer, BYTE *pMsg, int nSize)
{
	DWORD dwUnitType, dwUnitId;
	int nResult;

	nResult = PlrMsgCheckUnitMsg(ptGame, hPlayer, pMsg, nSize, &dwUnitType, &dwUnitId);
	if (nResult)
		return nResult;
	nResult = PlrMsgNeedLeftSkill(hPlayer);
	if (nResult)
		return nResult;
	PlrMsgOnLeftSkillAtUnitGo(ptGame, hPlayer, pMsg, nSize);
	return 0;
}

static BOOL __fastcall PlrMsgOutOfRange(UNIT *hUnit, WORD wX, WORD wY, int nRange)
{
	int nX, nY;

	nX = UnitReadX(hUnit);
	nY = UnitReadY(hUnit);
	if (ABS(nX - wX) > nRange || ABS(nY - wY) > nRange)
		return TRUE;
	return FALSE;
}

static int __fastcall PlrMsgCheckAct(UNIT *hUnit, UNIT *hOther)
{
	GAMEROOM *hRoom;
	int nLevelId;
	BYTE bAct;
	BYTE bOtherAct;

	hRoom = UnitGetPathRoom(hUnit);
	nLevelId = DungeonRoomGetLevelId(hRoom);
	bAct = DrlgGetActNum(nLevelId);
	hRoom = UnitGetPathRoom(hOther);
	nLevelId = DungeonRoomGetLevelId(hRoom);
	bOtherAct = DrlgGetActNum(nLevelId);
	if (bAct != bOtherAct)
		return 2;
	return 0;
}

static int __fastcall PlrMsgCheckUnit(GAME *ptGame, UNIT *hPlayer, DWORD dwUnitType, DWORD dwUnitId, int nRange)
{
	UNIT *hUnit;
	int nX, nY;
	int nResult;

	hUnit = SUnitFind(ptGame, dwUnitType, dwUnitId);
	if (hUnit == NULL)
		return 1;
	if (dwUnitType == UNIT_ITEM && ITEMSIsInInventory(hPlayer, hUnit, NULL))
		return 0;
	nResult = PlrMsgCheckAct(hPlayer, hUnit);
	if (nResult)
		return nResult;
	nX = UnitReadX(hUnit);
	nY = UnitReadY(hUnit);
	nResult = PlrMsgOutOfRange(hPlayer, (WORD)nX, (WORD)nY, nRange);
	return nResult;
}

int __fastcall PlrMsgOnLeftSkillAtUnitAgain(GAME *ptGame, UNIT *hPlayer, BYTE *pMsg, int nSize)
{
	DWORD dwUnitType, dwUnitId;
	int nResult;

	nResult = PlrMsgCheckUnitMsg(ptGame, hPlayer, pMsg, nSize, &dwUnitType, &dwUnitId);
	if (nResult)
		return nResult;
	nResult = PlrMsgNeedLeftSkill(hPlayer);
	if (nResult)
		return nResult;
	PlrMsgOnLeftSkillAtUnit(ptGame, hPlayer, pMsg, nSize);
	return 0;
}

int __fastcall PlrMsgOnEmpty(GAME *ptGame, UNIT *hPlayer, BYTE *pMsg, int nSize)
{
	return nSize != 1 ? 3 : 0;
}

int __fastcall PlrMsgOnRightSkillAtXY(GAME *ptGame, UNIT *hPlayer, BYTE *pMsg, int nSize)
{
	WORD wX, wY;
	int nResult;

	nResult = PlrMsgReadSpot(ptGame, hPlayer, pMsg, nSize, &wX, &wY);
	if (nResult)
		return nResult;
	nResult = PlrMsgNeedRightSkill(hPlayer);
	if (nResult)
		return nResult;
	StatsUnitSetValue(hPlayer, STATS_PIERCE_IDX, StatsUnitGetBaseValue(hPlayer, STATS_PIERCE_IDX, 0) + 1, 0);
	PlrMsgSkillAtXY(ptGame, hPlayer, UnitGetRightSkill(hPlayer), wX, wY);
	return 0;
}

int __fastcall PlrMsgOnRightSkillAtUnitGo(GAME *ptGame, UNIT *hPlayer, BYTE *pMsg, int nSize)
{
	DWORD dwUnitType, dwUnitId;
	int nResult;

	nResult = PlrMsgCheckUnitMsg(ptGame, hPlayer, pMsg, nSize, &dwUnitType, &dwUnitId);
	if (nResult)
		return nResult;
	nResult = PlrMsgNeedRightSkill(hPlayer);
	if (nResult)
		return nResult;
	StatsUnitSetValue(hPlayer, STATS_PIERCE_IDX, StatsUnitGetBaseValue(hPlayer, STATS_PIERCE_IDX, 0) + 1, 0);
	PlrMsgSkillAtUnit(ptGame, hPlayer, UnitGetRightSkill(hPlayer), dwUnitType, dwUnitId, TRUE);
	return 0;
}

int __fastcall PlrMsgOnRightSkillAtUnit(GAME *ptGame, UNIT *hPlayer, BYTE *pMsg, int nSize)
{
	DWORD dwUnitType, dwUnitId;
	int nResult;

	nResult = PlrMsgCheckUnitMsg(ptGame, hPlayer, pMsg, nSize, &dwUnitType, &dwUnitId);
	if (nResult)
		return nResult;
	nResult = PlrMsgNeedRightSkill(hPlayer);
	if (nResult)
		return nResult;
	StatsUnitSetValue(hPlayer, STATS_PIERCE_IDX, StatsUnitGetBaseValue(hPlayer, STATS_PIERCE_IDX, 0) + 1, 0);
	PlrMsgSkillAtUnit(ptGame, hPlayer, UnitGetRightSkill(hPlayer), dwUnitType, dwUnitId, FALSE);
	return 0;
}

int __fastcall PlrMsgOnRightSkillAtXYAgain(GAME *ptGame, UNIT *hPlayer, BYTE *pMsg, int nSize)
{
	WORD wX, wY;
	int nResult;

	nResult = PlrMsgReadSpot(ptGame, hPlayer, pMsg, nSize, &wX, &wY);
	if (nResult)
		return nResult;
	nResult = PlrMsgNeedRightSkill(hPlayer);
	if (nResult)
		return nResult;
	PlrMsgOnRightSkillAtXY(ptGame, hPlayer, pMsg, nSize);
	return 0;
}

int __fastcall PlrMsgOnRightSkillAtUnitGoAgain(GAME *ptGame, UNIT *hPlayer, BYTE *pMsg, int nSize)
{
	DWORD dwUnitType, dwUnitId;
	int nResult;

	nResult = PlrMsgCheckUnitMsg(ptGame, hPlayer, pMsg, nSize, &dwUnitType, &dwUnitId);
	if (nResult)
		return nResult;
	nResult = PlrMsgNeedRightSkill(hPlayer);
	if (nResult)
		return nResult;
	PlrMsgOnRightSkillAtUnitGo(ptGame, hPlayer, pMsg, nSize);
	return 0;
}

int __fastcall PlrMsgOnRightSkillAtUnitAgain(GAME *ptGame, UNIT *hPlayer, BYTE *pMsg, int nSize)
{
	DWORD dwUnitType, dwUnitId;
	int nResult;

	nResult = PlrMsgCheckUnitMsg(ptGame, hPlayer, pMsg, nSize, &dwUnitType, &dwUnitId);
	if (nResult)
		return nResult;
	nResult = PlrMsgNeedRightSkill(hPlayer);
	if (nResult)
		return nResult;
	PlrMsgOnRightSkillAtUnit(ptGame, hPlayer, pMsg, nSize);
	return 0;
}

int __fastcall PlrMsgOnClearStateBit(GAME *ptGame, UNIT *hPlayer, BYTE *pMsg, int nSize)
{
	if (!PlrMsgCheckSize(nSize, 1))
		return 3;
	StatsUnitSetActiveStateBit(hPlayer, STATE_INFERNO, 0);
	return 0;
}

int __fastcall PlrMsgOnUnitText(GAME *ptGame, UNIT *hPlayer, BYTE *pMsg, int nSize)
{
	PLRMSGCHAT *ptMsg;
	BYTE *ptNode;
	int nFrame;
	int nNext;
	int nLength;
	char szText[256];
	char szName[16];

	if ((DWORD)nSize < 4 || nSize > sizeof(PLRMSGCHAT))
		return 3;
	ptMsg = (PLRMSGCHAT *)pMsg;
	SStrCopy(szText, (const char *)(pMsg + 3), sizeof(szText));
	nLength = SStrLen((const char *)(pMsg + 3));
	if (nLength >= 256)
		return 2;
	SStrCopy(szName, (const char *)(pMsg + nLength + 4), sizeof(szName));
	if (hPlayer != NULL && hPlayer->ptChatNode)
		ChatNodeFree(ptGame->pMemPool, hPlayer->ptChatNode);
	ptNode = (BYTE *)ChatNodeNew(ptGame->pMemPool, szText, ptGame->nFrame);
	if (ptNode)
	{
		WaypointSetChatNodeMessageByte(ptNode, ptMsg->field_02);
		if (hPlayer != NULL)
			hPlayer->ptChatNode = ptNode;
		UnitRoomAddToChangedList(hPlayer);
		UnitSetFlag0(hPlayer, 256);
		nNext = ptGame->nFrame + 1;
		nFrame = ChatNodeGetEndFrame(ptNode);
		if (nNext > nFrame)
			nFrame = nNext;
		EventAdd(ptGame, hPlayer, EVENT_CHAT, nFrame, 0, 0);
	}
	return 0;
}

static BOOL PlrMsgInteractsWithOther(GAME *ptGame, UNIT *hUnit, UNIT *hListener)
{
	DWORD dwType, dwUnitId;
	UNIT *hOther;

	if (SUnitGetInteract(hUnit, &dwType, &dwUnitId) && dwType == UNIT_PLAYER)
	{
		hOther = SUnitFind(ptGame, UNIT_PLAYER, dwUnitId);
		if (hOther && hOther != hListener)
			return TRUE;
	}
	return FALSE;
}

void __fastcall PlrMsgChatEach(CLIENT *ptClient, void *pArg)
{
	PLRMSGWHISPER *ptWhisper;
	SCMDCHATDATA *pChatData;
	GAME *ptGame;
	UNIT *hSpeaker, *hPlayer;

	ptWhisper = (PLRMSGWHISPER *)pArg;
	ptGame = ClientGetGame(ptClient);
	pChatData = ptWhisper->pChatData;
	if (ptWhisper->dwSpeakerId != -1)
	{
		hSpeaker = SUnitFind(ptGame, UNIT_PLAYER, ptWhisper->dwSpeakerId);
		hPlayer = ClientGetPlayerUnit(ptClient, FALSE);
		if (hSpeaker && hPlayer && hSpeaker != hPlayer)
		{
			if (PlayerListTestFlag(hPlayer, hSpeaker, 4) || PlayerListTestFlag(hSpeaker, hPlayer, 2))
				return;
			if (PlrMsgInteractsWithOther(ptGame, hSpeaker, hPlayer) || PlrMsgInteractsWithOther(ptGame, hPlayer, hSpeaker))
				return;
		}
	}
	SCmdSendChat(ptClient, pChatData);
}

void __fastcall PlrMsgWhisperEach(CLIENT *ptClient, void *pArg)
{
	PLRMSGWHISPER *ptWhisper;
	SCMDCHATDATA *pChatData;
	GAME *ptGame;
	UNIT *hSpeaker, *hPlayer;
	char *pszName;

	ptWhisper = (PLRMSGWHISPER *)pArg;
	ptGame = ClientGetGame(ptClient);
	pChatData = ptWhisper->pChatData;
	pszName = ClientGetName(ptClient);
	if (SStrCmpI(pszName, ptWhisper->ptMsg->szName, 2147483647))
		return;
	if (ptWhisper->dwSpeakerId != -1)
	{
		hSpeaker = SUnitFind(ptGame, UNIT_PLAYER, ptWhisper->dwSpeakerId);
		hPlayer = ClientGetPlayerUnit(ptClient, FALSE);
		if (hSpeaker && hPlayer)
		{
			if (PlayerListTestFlag(hPlayer, hSpeaker, 4))
			{
				sgbWhisperRefused = TRUE;
				return;
			}
			if (PlayerListTestFlag(hSpeaker, hPlayer, 2))
			{
				sgbWhisperRefused = TRUE;
				return;
			}
		}
	}
	sgbWhisperSent = TRUE;
	SCmdSendChat(ptClient, pChatData);
}

void __fastcall PlrMsgSendChatEach(CLIENT *ptClient, void *pArg)
{
	SCmdSendChat(ptClient, (SCMDCHATDATA *)pArg);
}

int __fastcall PlrMsgOnChat(GAME *ptGame, UNIT *hPlayer, BYTE *pMsg, int nSize)
{
	PLRMSGCHAT tMsg;
	SCMDCHATDATA tChatData;
	SCMDCHATDATA tEcho;
	GAMEPLAYERMSG tSystemMsg;
	PLRMSGWHISPER tWhisper;
	char *pszName;
	char *pszText;
	int nLength;
	BOOL bWhisper;
	PFNCLIENTCALLBACK pfnEach;

	memset(&tMsg, 0, sizeof(tMsg));
	tMsg.bCmd = ((PLRMSGCHAT *)pMsg)->bCmd;
	tMsg.bKind = ((PLRMSGCHAT *)pMsg)->bKind;
	tMsg.field_02 = ((PLRMSGCHAT *)pMsg)->field_02;
	pszText = (char *)pMsg + 3;
	SStrCopy(tMsg.szText, pszText, sizeof(tMsg.szText));
	nLength = SStrLen(pszText);
	if (nLength >= 256 || nLength + 4 >= nSize)
		return 2;
	pszText += nLength + 1;
	SStrCopy(tMsg.szName, pszText, sizeof(tMsg.szName));
	SStrLen(pszText);
#line 2380
	pszName = ClientGetName(SUnitGetClient(hPlayer, D2_THIS_FILE, __LINE__));
	if (SStrLen(pszName) > 0)
		SStrCopy(tChatData.szName, pszName, 2147483647);
	else
		tChatData.szName[0] = 0;
	nLength = SStrLen(tMsg.szName);
	if (nLength > 0 && nLength < 16)
		bWhisper = TRUE;
	else
		bWhisper = FALSE;
	tChatData.bLevel = (BYTE)StatsUnitGetValue(hPlayer, STATS_LEVEL, 0);
	tMsg.szName[15] = 0;
	if (tMsg.szText[255])
		return 2;
	memcpy(tChatData.bCustomText, tMsg.szText, sizeof(tChatData.bCustomText));
	tChatData.field_02 = tMsg.field_02;
	tChatData.bColor = 0;
	tChatData.bCmd = S2C_CHAT_MESSAGE;
	tChatData.dwId = 0;
	tChatData.bType = 2;
	if (bWhisper)
	{
		tChatData.bKind = 2;
		pfnEach = PlrMsgWhisperEach;
	}
	else
	{
		tChatData.bKind = 1;
		pfnEach = PlrMsgChatEach;
	}
	sgbWhisperSent = FALSE;
	sgbWhisperRefused = FALSE;
	tWhisper.pChatData = &tChatData;
	tWhisper.ptMsg = &tMsg;
	if (UnitGetType(hPlayer) == UNIT_PLAYER)
		tWhisper.dwSpeakerId = UnitGetId(hPlayer);
	else
		tWhisper.dwSpeakerId = -1;
	GameForEachClient(ptGame, pfnEach, &tWhisper);
	if (tChatData.bKind == 2)
	{
		if (sgbWhisperRefused)
		{
			memset(&tSystemMsg, 0, sizeof(tSystemMsg));
			tSystemMsg.bCmd = S2C_ROSTER_EVENT;
			tSystemMsg.bColor = 0;
			tSystemMsg.dwArg = 0;
			SStrCopy((char *)tSystemMsg.bPlayerName, tMsg.szName, 2147483647);
			tSystemMsg.bPlayerName[15] = 0;
			tSystemMsg.bEvent = 13;
#line 2447
			SCmdSendSystemMsg(SUnitGetClient(hPlayer, D2_THIS_FILE, __LINE__), &tSystemMsg);
		}
		else if (!sgbWhisperSent)
		{
			memset(&tSystemMsg, 0, sizeof(tSystemMsg));
			tSystemMsg.bCmd = S2C_ROSTER_EVENT;
			tSystemMsg.bColor = 0;
			tSystemMsg.dwArg = 0;
			SStrCopy((char *)tSystemMsg.bPlayerName, tMsg.szName, 2147483647);
			tSystemMsg.bPlayerName[15] = 0;
			tSystemMsg.bEvent = 4;
#line 2459
			SCmdSendSystemMsg(SUnitGetClient(hPlayer, D2_THIS_FILE, __LINE__), &tSystemMsg);
		}
		else
		{
			tEcho.bCmd = S2C_CHAT_MESSAGE;
			tEcho.bKind = 6;
			tEcho.dwId = 0;
			tEcho.bType = 2;
			tEcho.bColor = 0;
			SStrCopy(tEcho.szName, tMsg.szName, 2147483647);
			tEcho.szName[15] = 0;
			tEcho.field_02 = 0;
			memcpy(tEcho.bCustomText, tMsg.szText, sizeof(tEcho.bCustomText));
#line 2473
			SCmdSendChat(SUnitGetClient(hPlayer, D2_THIS_FILE, __LINE__), &tEcho);
		}
	}
	return 0;
}

void __fastcall PlrMsgSendChatAll(GAME *ptGame, const char *szText, BYTE bColor)
{
	SCMDCHATDATA tChatData;

	tChatData.dwId = 0;
	tChatData.szName[0] = 0;
	tChatData.bCmd = S2C_CHAT_MESSAGE;
	tChatData.bKind = 1;
	tChatData.bType = 2;
	tChatData.bColor = bColor;
	tChatData.field_02 = 0;
	memcpy(tChatData.bCustomText, szText, sizeof(tChatData.bCustomText));
	GameForEachClient(ptGame, PlrMsgSendChatEach, &tChatData);
}

void __fastcall PlrMsgSendTextAll(GAME *ptGame, char *szText, BYTE bColor)
{
	SCMDCHATDATA tChatData;

	tChatData.bColor = bColor;
	tChatData.bCmd = S2C_CHAT_MESSAGE;
	tChatData.bKind = 4;
	tChatData.dwId = 0;
	tChatData.bType = 0;
	memcpy(tChatData.bCustomText, szText, sizeof(tChatData.bCustomText));
	tChatData.field_02 = 0;
	GameForEachClient(ptGame, PlrMsgSendChatEach, &tChatData);
}

void __fastcall PlrMsgSendSystemMsgEach(CLIENT *ptClient, void *pArg)
{
	SCmdSendSystemMsg(ptClient, (const GAMEPLAYERMSG *)pArg);
}

void __fastcall PlrMsgSendSystemMsgAll(GAME *ptGame, GAMEPLAYERMSG *ptMsg)
{
	int i;
	char *pszName;

	pszName = (char *)ptMsg->bPlayerName;
	for (i = 0; i < 16; i++)
	{
		if (pszName[i] == NULL)
			break;
	}
	if (i < 16)
		GameForEachClient(ptGame, PlrMsgSendSystemMsgEach, ptMsg);
}

int __fastcall PlrMsgOnInteract(GAME *ptGame, UNIT *hPlayer, BYTE *pMsg, int nSize)
{
	PLRMSGUNIT *ptMsg;
	DWORD dwUnitType = 0, dwUnitId = 0;

	if (!PlrMsgCheckSize(nSize, sizeof(PLRMSGUNIT)))
		return 3;
	ptMsg = (PLRMSGUNIT *)pMsg;
	dwUnitType = ptMsg->dwUnitType;
	dwUnitId = ptMsg->dwUnitId;
	if (dwUnitType >= NUM_UNIT_TYPES)
		return 2;
	return PlrMsgInteract(hPlayer, dwUnitType, dwUnitId, FALSE, ptGame);
}

int __fastcall PlrMsgOnInteractWithFlag(GAME *ptGame, UNIT *hPlayer, BYTE *pMsg, int nSize)
{
	PLRMSGINTERACT *ptMsg;
	DWORD dwUnitType, dwUnitId, dwFlag;

	if (!PlrMsgCheckSize(nSize, sizeof(PLRMSGINTERACT)))
		return 3;
	ptMsg = (PLRMSGINTERACT *)pMsg;
	dwUnitType = ptMsg->dwUnitType;
	dwUnitId = ptMsg->dwUnitId;
	dwFlag = ptMsg->dwFlag;
	if (dwUnitType >= NUM_UNIT_TYPES)
		return 2;
	if (UnitGetId(hPlayer) == dwUnitId && dwUnitType == UNIT_PLAYER)
		return 3;
	return PlrMsgInteract(hPlayer, dwUnitType, dwUnitId, dwFlag, ptGame);
}

int __fastcall PlrMsgOnDropCursorItem(GAME *ptGame, UNIT *hPlayer, BYTE *pMsg, int nSize)
{
	DWORD dwItemId;

	if (!PlrMsgCheckSize(nSize, sizeof(PLRMSGITEM)))
		return 3;
	dwItemId = ((PLRMSGITEM *)pMsg)->dwItemId;
	if (!PlrMsgIsCursorItem(ptGame, hPlayer, dwItemId))
		return 1;
	if (PlayerIsBusy(hPlayer) && PlrTradeIsTrading(ptGame, hPlayer))
	{
		return 3;
	}
	ITEMSModeDropCursorItem(ptGame, hPlayer, dwItemId);
	return 0;
}

int __fastcall sInsertItemGrid(GAME *ptGame, UNIT *hPlayer, BYTE *pMsg, int nSize)
{
	PLRMSGITEMGRID *ptMsg;
	DWORD dwItemId, dwPage;
	int nX, nY;
	void *hRoom;
	UNIT *hItem;
	char szItem[32];

	if (!PlrMsgCheckSize(nSize, sizeof(PLRMSGITEMGRID)))
	{
		ErrorManagerLog("svalidatemessage failed for sInsertItemGrid()\n");
		return 3;
	}
	ptMsg = (PLRMSGITEMGRID *)pMsg;
	nX = ptMsg->dwX;
	nY = ptMsg->dwY;
	dwItemId = ptMsg->dwItemId;
	dwPage = ptMsg->dwPage;
	if (!PlrMsgIsCursorItem(ptGame, hPlayer, dwItemId))
		return 1;
	if (UnitGetType(hPlayer) == UNIT_PLAYER)
	{
		if (!PlayerIsBusy(hPlayer) && dwPage)
		{
#line 2824
			ErrorManagerLogTo("", " tell jon and steve about error at line %d of file %s\n", __LINE__, D2_THIS_FILE);
			return 2;
		}
		if (dwPage == 4)
		{
			hRoom = UnitGetPathRoom(hPlayer);
			if (hRoom == NULL || !DungeonRoomIsTown(hRoom))
			{

				ErrorManagerLogTo("", " Player %s insert itemgrid error #1\n", (UnitGetPlrInfo(hPlayer))->szName);
				return 3;
			}
		}
		else if (dwPage != 3 && dwPage != 2 && dwPage != 0)
			return 2;
		if (dwPage == 2 && !PlrTradeIsTrading(ptGame, hPlayer))
			return 3;
	}
	else if (dwPage >= 5)
		return 2;
	hItem = SUnitFind(ptGame, UNIT_ITEM, dwItemId);
	if (hItem) {
		ITEMSDataSetPage(hItem, dwPage);
#line 2870
		if (!ITEMSModePlaceCursorItem(D2_THIS_FILE, __LINE__, ptGame, hPlayer, dwItemId, nX, nY, FALSE, TRUE, NULL))
		{

			GameLog(3, "[sInsertItemGrid] ITEMSInsertInventoryGrid err for player %s and item %s", (UnitGetPlrInfo(hPlayer))->szName, DataTblsGetUnitName(hItem, szItem));
			return 3;
		}
		return 0;

	}
	return 2;
}

int __fastcall sRemoveItemGrid(GAME *ptGame, UNIT *hPlayer, BYTE *pMsg, int nSize)
{
	DWORD dwItemId;
	int nResult;
	UNIT *hItem;

	if (!PlrMsgCheckSize(nSize, sizeof(PLRMSGITEM)))
	{
		GameLog(3, "[sRemoveItemGrid] sValidateMessageSize err %d", 3);
		return 3;
	}
	dwItemId = ((PLRMSGITEM *)pMsg)->dwItemId;
	if (!PlrMsgIsStoredItem(ptGame, hPlayer, dwItemId))
		return 1;
	if (INVENTORYGetCursorItem(hPlayer->ptInventory))
	{
		PlrMsgSendEvent14(hPlayer);
		return 2;
	}
	hItem = SUnitFind(ptGame, UNIT_ITEM, dwItemId);
	if (hItem == NULL)
		return 2;
	if (ITEMSDataGetPage(hItem) == 1)
	{
		GameLog(3, "[sRemoveItemGrid] Tried to remove item from page 1");
		return 3;
	}
	if (!PlayerInteract(ptGame, hPlayer, (DWORD)hItem))
		return 0;
	nResult = 0;
	if (!ITEMSModeTakeToCursor(ptGame, hPlayer, dwItemId, &nResult, 1, FALSE, NULL, FALSE) && nResult)
	{
		char szItem[32];

		GameLog(3, "[sRemoveItemGrid] error #2 item '%s' from player %s", DataTblsGetUnitName(hItem, szItem), (UnitGetPlrInfo(hPlayer))->szName);
		return 3;
	}
	return 0;
}

static BOOL PlrMsgIsBodyLoc(int nBodyLoc)
{
	if (nBodyLoc <= 0 || nBodyLoc >= NUM_BODYLOCS)
		return FALSE;
	return TRUE;
}

int __fastcall sinsertitembody(GAME *ptGame, UNIT *hPlayer, BYTE *pMsg, int nSize)
{
	PLRMSGITEMBODY *ptMsg;
	DWORD dwItemId;
	BYTE bBodyLoc;
	int nResult;
	UNIT *hItem;
	char szItem[32];

	if (!PlrMsgCheckSize(nSize, sizeof(PLRMSGITEMBODY)))
		return 3;
	ptMsg = (PLRMSGITEMBODY *)pMsg;
	dwItemId = ptMsg->dwItemId;
	bBodyLoc = ptMsg->bBodyLoc;
	if (!PlrMsgIsCursorItem(ptGame, hPlayer, dwItemId))
		return 1;
	if (!PlrMsgIsBodyLoc(bBodyLoc))
		return 2;
	nResult = 0;
	if (!ITEMSModeEquipCursorItem(ptGame, hPlayer, dwItemId, bBodyLoc, FALSE, &nResult) && nResult)
	{
		hItem = SUnitFind(ptGame, UNIT_ITEM, dwItemId);
		if (hItem)
		{
			ErrorManagerLog("sinsertitembody cheat detected for item %s player %s\n", DataTblsGetUnitName(hItem, szItem), (UnitGetPlrInfo(hPlayer))->szName);
		}
		else
			ErrorManagerLog("sinsertitembody cheat detected for player %s\n", (UnitGetPlrInfo(hPlayer))->szName);
		return 3;
	}
	return 0;
}

int __fastcall sInsertItemBodyRmvOpp(GAME *ptGame, UNIT *hPlayer, BYTE *pMsg, int nSize)
{
	PLRMSGITEMBODY *ptMsg;
	DWORD dwItemId;
	BYTE bBodyLoc;
	int nResult;

	if (!PlrMsgCheckSize(nSize, sizeof(PLRMSGITEMBODY)))
		return 3;
	ptMsg = (PLRMSGITEMBODY *)pMsg;
	dwItemId = ptMsg->dwItemId;
	bBodyLoc = ptMsg->bBodyLoc;
	if (!PlrMsgIsCursorItem(ptGame, hPlayer, dwItemId))
		return 1;
	if (!PlrMsgIsBodyLoc(bBodyLoc))
		return 2;
	nResult = 0;
	if (!ITEMSModeSwapHands(ptGame, hPlayer, dwItemId, bBodyLoc, FALSE, &nResult) && nResult)
	{
		GameLog(3, "[sInsertItemBodyRmvOpp] error #1 for player %s", (UnitGetPlrInfo(hPlayer))->szName);
		return 3;
	}
	return 0;
}

int __fastcall PlrMsgOnRemoveItemBodyLoc(GAME *ptGame, UNIT *hPlayer, BYTE *pMsg, int nSize)
{
	int nBodyLoc;
	int nResult;

	if (!PlrMsgCheckSize(nSize, sizeof(PLRMSGBODYLOC)))
		return 3;
	nBodyLoc = ((PLRMSGBODYLOC *)pMsg)->wBodyLoc;
	if (!PlrMsgIsBodyLoc(nBodyLoc))
		return 2;
	if (!PlayerInteract(ptGame, hPlayer, (DWORD)(INVENTORYGetLocSlot(hPlayer->ptInventory, nBodyLoc))))
		return 0;
	if (nBodyLoc == BODYLOC_BELT && !PlrTradeIsFree(ptGame, hPlayer))
		return 0;
	nResult = 0;
	if (!ITEMSModeUnequipToCursor(ptGame, hPlayer, nBodyLoc, FALSE, &nResult) && nResult)
		return 3;
	return 0;
}

int __fastcall sSwapItemBody(GAME *ptGame, UNIT *hPlayer, BYTE *pMsg, int nSize)
{
	PLRMSGITEMBODY *ptMsg;
	DWORD dwItemId;
	BYTE bBodyLoc;
	int nResult;

	if (!PlrMsgCheckSize(nSize, sizeof(PLRMSGITEMBODY)))
		return 3;
	ptMsg = (PLRMSGITEMBODY *)pMsg;
	dwItemId = ptMsg->dwItemId;
	bBodyLoc = ptMsg->bBodyLoc;
	if (!PlrMsgIsCursorItem(ptGame, hPlayer, dwItemId))
		return 1;
	if (!PlrMsgIsBodyLoc(bBodyLoc))
		return 2;
	if (!INVENTORYGetLocSlot(hPlayer->ptInventory, bBodyLoc))
		return 1;
	if (bBodyLoc == BODYLOC_BELT && !PlrTradeIsFree(ptGame, hPlayer))
		return 0;
	if (!PlayerInteract(ptGame, hPlayer, (DWORD)(INVENTORYGetLocSlot(hPlayer->ptInventory, bBodyLoc))))
		return 0;
	nResult = 0;
	if (!ITEMSModeSwapBodyItem(ptGame, hPlayer, dwItemId, bBodyLoc, FALSE, &nResult) && nResult)
	{
		ErrorManagerLog("sSwapItemBody Cheat detected for player %s\n", (UnitGetPlrInfo(hPlayer))->szName);
		return 3;
	}
	return 0;
}

static int PlrMsgCheckWorn(UNIT *hPlayer, int nBodyLoc)
{
	if (!INVENTORYGetLocSlot(hPlayer->ptInventory, nBodyLoc))
		return 1;
	return 0;
}

static int PlrMsgCheckArm(UNIT *hPlayer, int nBodyLoc)
{
	if (nBodyLoc != BODYLOC_RARM && nBodyLoc != BODYLOC_LARM)
		return 3;
	return PlrMsgCheckWorn(hPlayer, nBodyLoc);
}

int __fastcall sDoubleSwapItemBody(GAME *ptGame, UNIT *hPlayer, BYTE *pMsg, int nSize)
{
	PLRMSGITEMBODY *ptMsg;
	DWORD dwItemId;
	BYTE bBodyLoc;
	int nResult;
	int nStatus;

	if (!PlrMsgCheckSize(nSize, sizeof(PLRMSGITEMBODY)))
		return 3;
	ptMsg = (PLRMSGITEMBODY *)pMsg;
	dwItemId = ptMsg->dwItemId;
	bBodyLoc = ptMsg->bBodyLoc;
	if (!PlrMsgIsCursorItem(ptGame, hPlayer, dwItemId))
		return 1;
	if (!PlrMsgIsBodyLoc(bBodyLoc))
		return 2;
	nStatus = PlrMsgCheckArm(hPlayer, bBodyLoc);
	if (nStatus)
		return nStatus;
	if (!PlayerInteract(ptGame, hPlayer, (DWORD)(INVENTORYGetLocSlot(hPlayer->ptInventory, bBodyLoc))))
		return 0;
	if (!ITEMSModeEquipTwoHands(ptGame, hPlayer, dwItemId, bBodyLoc, &nResult) && nResult)
	{
		ErrorManagerLog("sDoubleSwapItemBody Cheat detected for player %s\n", (UnitGetPlrInfo(hPlayer))->szName);
		return 3;
	}
	return 0;
}

int __fastcall sSwapItemGrid(GAME *ptGame, UNIT *hPlayer, BYTE *pMsg, int nSize)
{
	PLRMSGSWAPGRID *ptMsg;
	DWORD dwItemId, dwGridItemId;
	int nX, nY;
	int nResult;
	UNIT *hItem, *hGridItem;

	if (!PlrMsgCheckSize(nSize, sizeof(PLRMSGSWAPGRID)))
		return 3;
	ptMsg = (PLRMSGSWAPGRID *)pMsg;
	dwItemId = ptMsg->dwItemId;
	dwGridItemId = ptMsg->dwGridItemId;
	nX = ptMsg->dwX;
	nY = ptMsg->dwY;
	if (!PlrMsgIsCursorItem(ptGame, hPlayer, dwItemId))
		return 1;
	if (!PlrMsgIsStoredItem(ptGame, hPlayer, dwGridItemId))
		return 1;
	hGridItem = SUnitFind(ptGame, UNIT_ITEM, dwGridItemId);
	if (hGridItem == NULL)
		return 2;
	if (ITEMSDataGetPage(hGridItem) == 1)
	{
		ErrorManagerLog("Tried to swap item from page 1\n");
		return 3;
	}
	if (ITEMSDataGetPage(hGridItem) == 2)
	{
		ErrorManagerLog("Tried to swap item from page 2\n");
		return 3;
	}
	if (!PlayerInteract(ptGame, hPlayer, (DWORD)hGridItem))
		return 0;
	if (!ITEMSModeSwapGridItem(ptGame, hPlayer, dwItemId, dwGridItemId, nX, nY, &nResult) && nResult)
	{
		char szItem[32], szGridItem[32];

		hItem = SUnitFind(ptGame, UNIT_ITEM, dwItemId);
		ErrorManagerLog("sSwapItemGrid Cheat detected of item in hand of %s and item inv %s for player %s\n", DataTblsGetUnitName(hItem, szItem), DataTblsGetUnitName(hGridItem, szGridItem), (UnitGetPlrInfo(hPlayer))->szName);
		return 3;
	}
	return 0;
}

int __fastcall sUseItemGridXY(GAME *ptGame, UNIT *hPlayer, BYTE *pMsg, int nSize)
{
	PLRMSGITEMXY *ptMsg;
	DWORD dwItemId, dwX, dwY;
	int nResult;
	UNIT *hItem;
	char szItem[32];

	if (!PlrMsgCheckSize(nSize, sizeof(PLRMSGITEMXY)))
		return 3;
	ptMsg = (PLRMSGITEMXY *)pMsg;
	dwX = ptMsg->dwX;
	dwY = ptMsg->dwY;
	dwItemId = ptMsg->dwItemId;
	if (!PlrMsgIsStoredItem(ptGame, hPlayer, dwItemId))
		return 1;
	if (PlrMsgOutOfRange(hPlayer, (WORD)dwX, (WORD)dwY, PLRMSG_RANGE))
		return 1;
	nResult = 0;
	if (!ITEMSModeUseItem(ptGame, hPlayer, dwItemId, dwX, dwY, &nResult) && nResult)
	{
		hItem = SUnitFind(ptGame, UNIT_ITEM, dwItemId);
		if (hItem)
		{
			ErrorManagerLog("sUseItemGridXY Cheat detected for item %s player %s\n", DataTblsGetUnitName(hItem, szItem), (UnitGetPlrInfo(hPlayer))->szName);
		}
		else
			ErrorManagerLog("sUseItemGridXY Cheat detected for player %s\n", (UnitGetPlrInfo(hPlayer))->szName);
		return 3;
	}
	return 0;
}

int __fastcall sUseItemAction(GAME *ptGame, UNIT *hPlayer, BYTE *pMsg, int nSize)
{
	PLRMSGTWOIDS *ptMsg;
	DWORD dwItemId, dwTargetId;
	int nResult;

	if (!PlrMsgCheckSize(nSize, sizeof(PLRMSGTWOIDS)))
		return 3;
	ptMsg = (PLRMSGTWOIDS *)pMsg;
	dwItemId = ptMsg->dwItemId;
	dwTargetId = ptMsg->dwOtherId;
	if (!PlrMsgIsOwnItem(ptGame, hPlayer, dwItemId))
		return 1;
	if (!PlrMsgIsOwnItem(ptGame, hPlayer, dwTargetId))
		return 1;
	nResult = 0;
	if (!ITEMSModeUseItemOnItem(ptGame, hPlayer, dwItemId, dwTargetId, &nResult) && nResult)
	{
		ErrorManagerLog("sUseItemAction Cheat detected for player %s\n", (UnitGetPlrInfo(hPlayer))->szName);
		return 3;
	}
	return 0;
}

int __fastcall PlrMsgOnItemStack(GAME *ptGame, UNIT *hPlayer, BYTE *pMsg, int nSize)
{
	PLRMSGTWOIDS *ptMsg;
	DWORD dwItemId, dwTargetId;
	int nResult;

	if (!PlrMsgCheckSize(nSize, sizeof(PLRMSGTWOIDS)))
		return 3;
	ptMsg = (PLRMSGTWOIDS *)pMsg;
	dwItemId = ptMsg->dwItemId;
	dwTargetId = ptMsg->dwOtherId;
	if (!PlrMsgIsOwnItem(ptGame, hPlayer, dwItemId))
		return 1;
	if (!PlrMsgIsOwnItem(ptGame, hPlayer, dwTargetId))
		return 1;
	if (dwItemId == dwTargetId)
		return 3;
	if (!ITEMSModeStackCursorItem(ptGame, hPlayer, dwItemId, dwTargetId, &nResult) && nResult)
		return 3;
	return 0;
}

int __fastcall sRemoveStackItem(GAME *ptGame, UNIT *hPlayer, BYTE *pMsg, int nSize)
{
	DWORD dwItemId;

	if (!PlrMsgCheckSize(nSize, sizeof(PLRMSGITEM)))
		return 3;
	dwItemId = ((PLRMSGITEM *)pMsg)->dwItemId;
	if (!PlrMsgIsOwnItem(ptGame, hPlayer, dwItemId))
		return 1;
	if (!ITEMSModeNone(ptGame, hPlayer, dwItemId, (DWORD)&nSize) && nSize)
	{
		ErrorManagerLog("sRemoveStackItem Cheat detected for player %s\n", (UnitGetPlrInfo(hPlayer))->szName);
		return 3;
	}
	return 0;
}

int __fastcall sInsertItemBelt(GAME *ptGame, UNIT *hPlayer, BYTE *pMsg, int nSize)
{
	PLRMSGTWOIDS *ptMsg;
	DWORD dwItemId, dwSlot;
	int nResult;

	if (!PlrMsgCheckSize(nSize, sizeof(PLRMSGTWOIDS)))
		return 3;
	ptMsg = (PLRMSGTWOIDS *)pMsg;
	dwItemId = ptMsg->dwItemId;
	dwSlot = ptMsg->dwOtherId;
	if (!PlrMsgIsCursorItem(ptGame, hPlayer, dwItemId))
		return 1;
	nResult = 0;
	if (!ITEMSModePutInBelt(ptGame, hPlayer, dwItemId, dwSlot, FALSE, &nResult) && nResult)
	{
		ErrorManagerLog("sInsertItemBelt cheat detected %s\n", (UnitGetPlrInfo(hPlayer))->szName);
		return 3;
	}
	return 0;
}

static __inline BOOL PlrMsgIsBeltItem(GAME *ptGame, UNIT *hPlayer, DWORD dwItemId);

int __fastcall sRemoveItemBelt(GAME *ptGame, UNIT *hPlayer, BYTE *pMsg, int nSize)
{
	DWORD dwItemId;
	int nResult;

	if (!PlrMsgCheckSize(nSize, sizeof(PLRMSGITEM)))
		return 3;
	dwItemId = ((PLRMSGITEM *)pMsg)->dwItemId;
	if (!PlrMsgIsBeltItem(ptGame, hPlayer, dwItemId))
		return 1;
	if (!PlayerInteract(ptGame, hPlayer, 0))
		return 0;
	if (INVENTORYGetCursorItem(hPlayer->ptInventory))
		return 2;
	nResult = 0;
	if (!ITEMSModeTakeFromBelt(ptGame, hPlayer, dwItemId, &nResult) && nResult)
	{
		ErrorManagerLog("sRemoveItemBelt cheat detected%s\n", (UnitGetPlrInfo(hPlayer))->szName);
		return 3;
	}
	return 0;
}

int __fastcall sSwapItemBelt(GAME *ptGame, UNIT *hPlayer, BYTE *pMsg, int nSize)
{
	PLRMSGTWOIDS *ptMsg;
	DWORD dwItemId, dwBeltItemId;
	int nResult;

	if (!PlrMsgCheckSize(nSize, sizeof(PLRMSGTWOIDS)))
		return 3;
	ptMsg = (PLRMSGTWOIDS *)pMsg;
	dwItemId = ptMsg->dwItemId;
	dwBeltItemId = ptMsg->dwOtherId;
	if (!PlrMsgIsCursorItem(ptGame, hPlayer, dwItemId))
		return 1;
	if (!PlrMsgIsBeltItem(ptGame, hPlayer, dwBeltItemId))
		return 1;
	nResult = 0;
	if (!ITEMSModeSwapBeltItem(ptGame, hPlayer, dwItemId, dwBeltItemId, &nResult) && nResult)
	{
		ErrorManagerLog("sSwapItemBelt cheat detected for player %s\n", (UnitGetPlrInfo(hPlayer))->szName);
		return 3;
	}
	return 0;
}

int __fastcall sUseItemBeltXY(GAME *ptGame, UNIT *hPlayer, BYTE *pMsg, int nSize)
{
	PLRMSGITEMXY *ptMsg;
	DWORD dwItemId, dwX, dwY;
	BOOL fToMerc;
	int nResult;

	if (!PlrMsgCheckSize(nSize, sizeof(PLRMSGITEMXY)))
		return 3;
	ptMsg = (PLRMSGITEMXY *)pMsg;
	dwItemId = ptMsg->dwItemId;
	fToMerc = ptMsg->dwX;
	dwX = UnitReadX(hPlayer);
	dwY = UnitReadY(hPlayer);
	if (!PlrMsgIsBeltItem(ptGame, hPlayer, dwItemId))
		return 1;
	if (PlrMsgOutOfRange(hPlayer, (WORD)dwX, (WORD)dwY, PLRMSG_RANGE))
		return 1;
	nResult = 0;
	if (!ITEMSModeUseBeltItem(ptGame, hPlayer, dwItemId, dwX, dwY, &nResult, fToMerc) && nResult)
	{
		return 3;
	}
	return 0;
}

static __inline BOOL PlrMsgIsInventoryItem(GAME *ptGame, UNIT *hPlayer, DWORD dwItemId)
{
	UNIT *hItem;

	hItem = SUnitFind(ptGame, UNIT_ITEM, dwItemId);
	if (hItem == NULL || UnitGetMode(hItem) != ITEMMODE_STORED && UnitGetMode(hItem) != ITEMMODE_EQUIPPED || !INVENTORYTestHasItem(hPlayer->ptInventory, hItem))
		return FALSE;
	return TRUE;
}

int __fastcall PlrMsgOnInsertItemItemInventory(GAME *ptGame, UNIT *hPlayer, BYTE *pMsg, int nSize)
{
	PLRMSGTWOIDS *ptMsg;
	DWORD dwItemId, dwTargetId;
	DWORD dwType, dwUnitId;
	UNIT *hUnit;
	int nResult;

	if (!PlrMsgCheckSize(nSize, sizeof(PLRMSGTWOIDS)))
		return 3;
	ptMsg = (PLRMSGTWOIDS *)pMsg;
	dwItemId = ptMsg->dwItemId;
	dwTargetId = ptMsg->dwOtherId;
	if (!PlrMsgIsCursorItem(ptGame, hPlayer, dwItemId))
		return 1;
	if (!PlrMsgIsInventoryItem(ptGame, hPlayer, dwTargetId))
		return 1;
	if (SUnitGetInteract(hPlayer, &dwType, &dwUnitId))
	{
		hUnit = SUnitFind(ptGame, dwType, dwUnitId);
		if (UnitGetType(hUnit) == UNIT_PLAYER)
			return 0;
	}
	nResult = 0;
	if (!ITEMSModeSocketGem(ptGame, hPlayer, dwItemId, dwTargetId, &nResult, TRUE, TRUE, TRUE) && nResult)
		return 3;
	return 0;
}

int __fastcall PlrMsgOnAddScrollToBook(GAME *ptGame, UNIT *hPlayer, BYTE *pMsg, int nSize)
{
	PLRMSGTWOIDS *ptMsg;
	DWORD dwItemId, dwBookId;
	int nRet;
	int nResult;

	if (!PlrMsgCheckSize(nSize, sizeof(PLRMSGTWOIDS)))
		return 3;
	ptMsg = (PLRMSGTWOIDS *)pMsg;
	dwItemId = ptMsg->dwItemId;
	dwBookId = ptMsg->dwOtherId;
	nRet = PlrMsgCheckItem(ptGame, hPlayer, dwItemId);
	if (nRet)
		return nRet;
	if (!PlrMsgIsStoredItem(ptGame, hPlayer, dwBookId))
		return 1;
	nResult = 0;
	if (!ITEMSModeScrollToTome(ptGame, hPlayer, dwItemId, dwBookId, &nResult) && nResult)
		return 3;
	return 0;
}

int __fastcall PlrMsgOnAddTransmogrifyBox(GAME *ptGame, UNIT *hPlayer, BYTE *pMsg, int nSize)
{
	PLRMSGTWOIDS *ptMsg;
	DWORD dwItemId, dwCubeId;
	int nRet;
	int nResult;

	if (!PlrMsgCheckSize(nSize, sizeof(PLRMSGTWOIDS)))
		return 3;
	ptMsg = (PLRMSGTWOIDS *)pMsg;
	dwItemId = ptMsg->dwItemId;
	dwCubeId = ptMsg->dwOtherId;
	nRet = PlrMsgCheckItem(ptGame, hPlayer, dwItemId);
	if (nRet)
		return nRet;
	if (!PlrMsgIsStoredItem(ptGame, hPlayer, dwCubeId))
		return 1;
	nResult = 0;
	if (!ITEMSModePutInCube(ptGame, hPlayer, dwItemId, dwCubeId, &nResult) && nResult)
		return 3;
	return 0;
}

int __fastcall PlrMsgOnConvert(GAME *ptGame, UNIT *hPlayer, BYTE *pMsg, int nSize)
{
	if (!PlrMsgCheckSize(nSize, sizeof(PLRMSGID)))
		return 3;
	return 3;
}

int __fastcall PlrMsgOnInvalid(GAME *ptGame, UNIT *hPlayer, BYTE *pMsg, int nSize)
{
	return 3;
}

int __fastcall PlrMsgOnInvalidUnselectUnit(GAME *ptGame, UNIT *hPlayer, BYTE *pMsg, int nSize)
{
	return 3;
}

void __fastcall PlrMsgWarpToLevel(GAME *ptGame, UNIT *hUnit, DWORD dwLevelId, DWORD dwArg)
{
	BYTE bAct, bUnitAct;
	GAMEROOM *hRoom;
	int nX, nY;
	DWORD dwTown;
	DWORD dwCurLevelId;

	bAct = DrlgGetActNum(dwLevelId);
	hRoom = UnitGetPathRoom(hUnit);
	dwCurLevelId = DungeonRoomGetLevelId(hRoom);
	bUnitAct = DrlgGetActNum(dwCurLevelId);
	if (dwLevelId == LEVEL_ID_NONE)
	{
		dwTown = DungeonActGetTownLevelId(bUnitAct);
		LevelWarpUnit(ptGame, hUnit, dwTown, dwArg);
		return;
	}
	if (bAct == bUnitAct)
	{
		nX = UnitReadX(hUnit) - 5;
		nY = UnitReadY(hUnit);
		SkillsOpenPortal(ptGame, hUnit, hRoom, nX, nY, dwLevelId, 0, 59, 0);
		return;
	}
	LevelWarpUnit(ptGame, hUnit, dwLevelId, dwArg);
}

static int __fastcall PlrMsgOnIgnored(GAME *ptGame, UNIT *hPlayer, BYTE *pMsg, int nSize)
{
	return 0;
}

static int PlrMsgCheckTalker(GAME *ptGame, UNIT *hPlayer, DWORD dwMonsterId, UNIT **phMonster, BOOL bInRange)
{
	UNIT *hMonster;
	int nX, nY;
	int nRet;

	hMonster = SUnitFind(ptGame, UNIT_MONSTER, dwMonsterId);
	*phMonster = hMonster;
	if (hMonster == NULL)
		return 1;
	if (!MonsterReadThreats(hMonster))
		return 3;
	nRet = PlrMsgCheckAct(hPlayer, hMonster);
	if (nRet)
		return nRet;
	if (bInRange)
	{
		nX = UnitReadX(hMonster);
		nY = UnitReadY(hMonster);
		nRet = PlrMsgOutOfRange(hPlayer, (WORD)nX, (WORD)nY, PLRMSG_ITEMRANGE);
		if (nRet)
			return nRet;
	}
	return 0;
}

int __fastcall PlrMsgOnThreatTell(GAME *ptGame, UNIT *hPlayer, BYTE *pMsg, int nSize)
{
	UNIT *hMonster;
	int nRet;

	if (nSize != sizeof(PLRMSGTWOIDS))
		return 3;
	nRet = PlrMsgCheckTalker(ptGame, hPlayer, ((PLRMSGTWOIDS *)pMsg)->dwOtherId, &hMonster, TRUE);
	if (nRet)
		return nRet;
	MonsterAITellThreat(ptGame, hPlayer, hMonster, MonsterReadThreats(hMonster));
	return 0;
}

int __fastcall PlrMsgOnThreatDrop(GAME *ptGame, UNIT *hPlayer, BYTE *pMsg, int nSize)
{
	UNIT *hMonster;
	int nRet;

	if (nSize != sizeof(PLRMSGTWOIDS))
		return 3;
	nRet = PlrMsgCheckTalker(ptGame, hPlayer, ((PLRMSGTWOIDS *)pMsg)->dwOtherId, &hMonster, FALSE);
	if (nRet)
		return nRet;
	MonsterAIDropThreat(ptGame, hPlayer, hMonster, MonsterReadThreats(hMonster));
	return 0;
}

int __fastcall PlrMsgOnQuestMonsterMessage(GAME *ptGame, UNIT *hPlayer, BYTE *pMsg, int nSize)
{
	PLRMSGIDCODE *ptMsg;

	if (!PlrMsgCheckSize(nSize, sizeof(PLRMSGIDCODE)))
		return 3;
	ptMsg = (PLRMSGIDCODE *)pMsg;
	QuestsMonsterMessage(ptGame, hPlayer, ptMsg->dwId, ptMsg->wCode);
	return 0;
}

int __fastcall PlrMsgOnNpcBuy(GAME *ptGame, UNIT *hPlayer, BYTE *pMsg, int nSize)
{
	PLRMSGNPC *ptMsg;
	DWORD dwNpcId, dwItemId, dwMode, dwPrice;
	DWORD fFill;

	if (nSize != sizeof(PLRMSGNPC))
		return 3;
	ptMsg = (PLRMSGNPC *)pMsg;
	dwNpcId = ptMsg->dwNpcId;
	dwItemId = ptMsg->dwItemId;
	dwMode = ptMsg->dwField09;
	dwPrice = ptMsg->dwField0d;
	fFill = dwMode & 0x80000000;
	dwMode &= 2147483647;
	return SUnitNpcBuy(ptGame, hPlayer, dwNpcId, dwItemId, dwMode >> 16, dwMode, dwPrice, fFill);
}

int __fastcall PlrMsgOnNpcSell(GAME *ptGame, UNIT *hPlayer, BYTE *pMsg, int nSize)
{
	PLRMSGNPC *ptMsg;
	DWORD dwNpcId, dwItemId, dwPrice;
	WORD wMode;

	if (nSize != sizeof(PLRMSGNPC))
		return 3;
	ptMsg = (PLRMSGNPC *)pMsg;
	dwNpcId = ptMsg->dwNpcId;
	dwItemId = ptMsg->dwItemId;
	wMode = (WORD)ptMsg->dwField09;
	dwPrice = ptMsg->dwField0d;
	return SUnitNpcSell(ptGame, hPlayer, dwNpcId, dwItemId, wMode, dwPrice);
}

int __fastcall PlrMsgOnNpcRepairItem(GAME *ptGame, UNIT *hPlayer, BYTE *pMsg, int nSize)
{
	PLRMSGNPC *ptMsg;

	if (!PlrMsgCheckSize(nSize, sizeof(PLRMSGNPC)))
		return 3;
	ptMsg = (PLRMSGNPC *)pMsg;
	SUnitNpcRepairItem(ptGame, hPlayer, ptMsg->dwNpcId, ptMsg->dwItemId, (WORD)ptMsg->dwField09, ptMsg->dwField0d);
	return 0;
}

int __fastcall PlrMsgOnNpcRepairAll(GAME *ptGame, UNIT *hPlayer, BYTE *pMsg, int nSize)
{
	if (!PlrMsgCheckSize(nSize, sizeof(PLRMSGID)))
		return 3;
	SUnitNpcRepairAll(ptGame, hPlayer, ((PLRMSGID *)pMsg)->dwId);
	return 0;
}

int __fastcall PlrMsgOnNpcHire(GAME *ptGame, UNIT *hPlayer, BYTE *pMsg, int nSize)
{
	PLRMSGIDCODE *ptMsg;

	if (!PlrMsgCheckSize(nSize, sizeof(PLRMSGIDCODE)))
		return 3;
	ptMsg = (PLRMSGIDCODE *)pMsg;
	SUnitNpcHire(ptGame, hPlayer, ptMsg->dwId, ptMsg->wCode);
	return 0;
}

int __fastcall PlrMsgOnReviveHireling(GAME *ptGame, UNIT *hPlayer, BYTE *pMsg, int nSize)
{
	if (!ptGame->fExpansion)
		return 3;
	if (!PlrMsgCheckSize(nSize, sizeof(PLRMSGID)))
		return 3;
	SUnitNpcReviveHireling(ptGame, hPlayer, ((PLRMSGID *)pMsg)->dwId);
	return 0;
}

int __fastcall PlrMsgOnIdentify(GAME *ptGame, UNIT *hPlayer, BYTE *pMsg, int nSize)
{
	DWORD dwItemId;

	if (!PlrMsgCheckSize(nSize, sizeof(PLRMSGITEM)))
		return 3;
	dwItemId = ((PLRMSGITEM *)pMsg)->dwItemId;
	if (!SUnitFind(ptGame, UNIT_ITEM, dwItemId))
		return 2;
	if ((UnitGetPlrInfo(hPlayer))->dwBoughtItemId != dwItemId)
	{
		ErrorManagerLog("identify cheat detected for player %s\n", (UnitGetPlrInfo(hPlayer))->szName);
		return 3;
	}
	SUnitNpcMarkBought(ptGame, hPlayer, dwItemId);
	return 0;
}

int __fastcall PlrMsgOnNpcInteract(GAME *ptGame, UNIT *hPlayer, BYTE *pMsg, int nSize)
{
	PLRMSGNPC38 *ptMsg;
	DWORD dwAction, dwNpcId, dwItemId;
	int nRet;

	if (nSize != sizeof(PLRMSGNPC38))
		return 3;
	ptMsg = (PLRMSGNPC38 *)pMsg;
	dwAction = ptMsg->dwAction;
	dwNpcId = ptMsg->dwNpcId;
	dwItemId = ptMsg->dwField09;
	nRet = PlrMsgCheckUnit(ptGame, hPlayer, UNIT_MONSTER, dwNpcId, PLRMSG_RANGE);
	if (nRet)
		return nRet;
	return SUnitNpcInteract(ptGame, hPlayer, dwAction, dwNpcId, dwItemId);
}

int __fastcall PlrMsgOnNpcBuyHeal(GAME *ptGame, UNIT *hPlayer, BYTE *pMsg, int nSize)
{
	if (!PlrMsgCheckSize(nSize, sizeof(PLRMSGID)))
		return 3;
	SUnitNpcBuyHeal(ptGame, hPlayer, ((PLRMSGID *)pMsg)->dwId);
	return 0;
}

int __fastcall PlrMsgOnAddStatPoint(GAME *ptGame, UNIT *hPlayer, BYTE *pMsg, int nSize)
{
	WORD dwValue;
	int nStat, nPoints;

	if (nSize != sizeof(PLRMSGWORD))
		return 3;
	dwValue = ((PLRMSGWORD *)pMsg)->wValue;
	nPoints = (dwValue >> 8) + 1;
	nStat = dwValue & 255;
	if (nStat > -1 && nStat < NUM_PLAYER_STATS && nPoints >= 1 && nPoints <= 100)
	{
		while (nPoints)
		{
			nPoints--;
			if (!PlrEvalAddStatPoint(hPlayer, nStat))
				return 2;
		}
		return 0;
	}
	return 3;
}

static __inline int PlrMsgCheckSkillPoint(UNIT *hPlayer, int nSkill)
{
	void *ptSkillsTxt;

	if (nSkill < 0 || nSkill >= sgptDataTables->nNumSkills)
		return 2;
	if (!SkillsIsClassSkill(hPlayer, nSkill))
		return 3;
	ptSkillsTxt = SkillsGetRec(nSkill);
	if (!SkillsTestPrerequisites(hPlayer, nSkill))
		return 3;
	if (!SkillsTestStatRequirements(hPlayer, nSkill))
		return 3;
	return 0;
}

static __inline int PlrMsgGetMaxSkillLevel(int nSkill)
{
	int nMax;

	if (nSkill >= 0 && nSkill < sgptDataTables->nNumSkills)
	{
		nMax = sgptDataTables->ptSkillsTxt[nSkill].maxlvl;
		if (nMax > 0)
			return nMax;
	}
	return PLRMSG_MAXSKILLLEVEL;
}

int __fastcall PlrMsgOnAddSkillPoint(GAME *ptGame, UNIT *hPlayer, BYTE *pMsg, int nSize)
{
	int nSkill, nRet;
	void *ptSkill;

	if (nSize != sizeof(PLRMSGWORD))
		return 3;
	nSkill = ((PLRMSGWORD *)pMsg)->wValue;
	nRet = PlrMsgCheckSkillPoint(hPlayer, nSkill);
	if (nRet)
	{
		if (nRet == 2)
#line 4164
			SCmdSendSkill(SUnitGetClient(hPlayer, D2_THIS_FILE, __LINE__), hPlayer, SKILL_ATTACK, 1, 0);
		return nRet;
	}
	ptSkill = SkillsFindByKey(hPlayer, nSkill, -1);
	if (ptSkill && SkillsCalcNodeLevel(hPlayer, ptSkill, 0) >= PlrMsgGetMaxSkillLevel(nSkill))
	{
#line 4174
		SCmdSendSkill(SUnitGetClient(hPlayer, D2_THIS_FILE, __LINE__), hPlayer, SKILL_ATTACK, 1, 0);
		return 2;
	}
	if (!SkillsAdd(hPlayer, nSkill))
		return 2;
	ITEMSModeRefreshItems(ptGame, hPlayer, TRUE);
	SkillsRefreshUnit(hPlayer);
	return 0;
}

static int PlrMsgCheckSelectSkill(UNIT *hPlayer, int nSkill, DWORD dwItemId);
static int PlrMsgCheckSelectSkill(UNIT *hPlayer, int nSkill, DWORD dwItemId)
{
	void *ptSkill;

	if (nSkill < 0 || nSkill >= sgptDataTables->nNumSkills)
		return 3;
	ptSkill = SkillsFindByKey(hPlayer, nSkill, dwItemId);
	if (ptSkill == NULL)
		return 3;
	if (!SkillsCalcNodeLevel(hPlayer, ptSkill, 1))
		return 3;
	return 0;
}

int __fastcall PlrMsgOnSelectSkill(GAME *ptGame, UNIT *hPlayer, BYTE *pMsg, int nSize)
{
	PLRMSGSELECTSKILL *ptMsg;
	int nSkill;
	BOOL bLeft;
	int nResult;
	DWORD dwSkill;
	DWORD dwItemId;

	if (!PlrMsgCheckSize(nSize, sizeof(PLRMSGSELECTSKILL)))
		return 3;
	ptMsg = (PLRMSGSELECTSKILL *)pMsg;
	dwSkill = ptMsg->dwSkill;
	dwItemId = ptMsg->dwItemId;
	bLeft = dwSkill >> 31;
	nSkill = dwSkill & 2147483647;
	nResult = PlrMsgCheckSelectSkill(hPlayer, nSkill, dwItemId);
	if (nResult)
		return nResult;
	SkillsSetCurrent(hPlayer, bLeft, nSkill, dwItemId);
	if (bLeft)
		UnitSyncPlayerLeftSkill(hPlayer);
	else
		UnitSyncPlayerRightSkill(hPlayer);
	return 0;
}

int __fastcall PlrMsgOnCloseDoor(GAME *ptGame, UNIT *hPlayer, BYTE *pMsg, int nSize)
{
	DWORD dwObjectId;
	int nRet;

	if (!PlrMsgCheckSize(nSize, sizeof(PLRMSGID)))
		return 3;
	dwObjectId = ((PLRMSGID *)pMsg)->dwId;
	nRet = PlrMsgCheckUnit(ptGame, hPlayer, UNIT_OBJECT, dwObjectId, PLRMSG_OPERATERANGE);
	if (nRet)
		return nRet;
	ObjectModeDoorUpdate(ptGame, hPlayer, dwObjectId);
	return 0;
}

int __fastcall PlrMsgOnQuestUseItem(GAME *ptGame, UNIT *hPlayer, BYTE *pMsg, int nSize)
{
	DWORD dwItemId;
	int nRet;

	if (!PlrMsgCheckSize(nSize, sizeof(PLRMSGID)))
		return 3;
	dwItemId = ((PLRMSGID *)pMsg)->dwId;
	nRet = PlrMsgCheckUnit(ptGame, hPlayer, UNIT_ITEM, dwItemId, PLRMSG_OPERATERANGE);
	if (nRet)
		return nRet;
	QuestsUseItem(ptGame, hPlayer, dwItemId);
	return 0;
}

int __fastcall PlrMsgOnChatSound(GAME *ptGame, UNIT *hPlayer, BYTE *pMsg, int nSize)
{
	int nSound;

	if (nSize != sizeof(PLRMSGWORD))
		return 3;
	nSound = ((PLRMSGWORD *)pMsg)->wValue;
	if (nSound < PLRMSG_FIRSTSOUND || nSound > PLRMSG_LASTSOUND)
		return 0;
	if (!UnitReadFlag0(hPlayer, 1024))
	{
		SUnitSetEvent(hPlayer, nSound, NULL);
		return 0;
	}
	return 1;
}

int __fastcall PlrMsgOnQuestsRequest(GAME *ptGame, UNIT *hPlayer, BYTE *pMsg, int nSize)
{
	if (!PlrMsgCheckSize(nSize, 1))
		return 3;
	QuestsSendAllStatus(ptGame, hPlayer);
	return 0;
}

int __fastcall PlrMsgOnRestartInTown(GAME *ptGame, UNIT *hPlayer, BYTE *pMsg, int nSize)
{
	CLIENT *hClient;
	void *ptSkill;
	DWORD dwArg;
	int nLife, nMana, nStamina;

	if (nSize != 1)
		return 3;
	if (hPlayer == NULL || UnitGetMode(hPlayer) != PLRMODE_DEAD)
		return 0;
#line 4312
	hClient = SUnitGetClient(hPlayer, D2_THIS_FILE, __LINE__);
	if (ClientTestFlags(hClient, 4))
	{
		GameLeaveClient(ptGame, hClient, 3);
		return 0;
	}
	dwArg = ArenaUnitAlwaysFalse(ptGame, hPlayer);
	SkillsRestorePassives(hPlayer);
	nLife = StatsUnitCalcMaxHp(hPlayer);
	nMana = StatsUnitCalcMaxMana(hPlayer);
	nStamina = StatsUnitCalcMaxStamina(hPlayer);
	StatsUnitSetValue(hPlayer, STATS_HITPOINTS, nLife, 0);
	StatsUnitSetValue(hPlayer, STATS_MANA, nMana, 0);
	StatsUnitSetValue(hPlayer, STATS_STAMINA, nStamina, 0);
	PlrMsgStatChanged(hPlayer, STATS_HITPOINTS, nLife, hPlayer);
	PlrMsgStatChanged(hPlayer, STATS_MANA, nMana, hPlayer);
	PlrMsgStatChanged(hPlayer, STATS_STAMINA, nStamina, hPlayer);
	hPlayer->dwFlags0 |= 2;
	StatsUnitSetActiveStateBit(hPlayer, STATE_UNINTERRUPTABLE, TRUE);
	StatsUnitSetActiveStateBit(hPlayer, STATE_UNINTERRUPTABLE, FALSE);
	PlrMsgWarpToLevel(ptGame, hPlayer, LEVEL_ID_NONE, dwArg);
	PlrModeStartXY(ptGame, hPlayer, NULL, PLRMODE_NEUTRAL, 0, 0, TRUE);
	ptSkill = UnitGetLeftSkill(hPlayer);
	if (ptSkill)
#line 4350
		SkillsSetCurrent(hPlayer, TRUE, SkillsGetNodeType(ptSkill, D2_THIS_FILE, __LINE__), SkillsGetNodeItemId(ptSkill));
	ptSkill = UnitGetRightSkill(hPlayer);
	if (ptSkill)
#line 4355
		SkillsSetCurrent(hPlayer, FALSE, SkillsGetNodeType(ptSkill, D2_THIS_FILE, __LINE__), SkillsGetNodeItemId(ptSkill));
	return 0;
}

int __fastcall PlrMsgOnPartyCmdWithByte(GAME *ptGame, UNIT *hPlayer, BYTE *pMsg, int nSize)
{
	PLRMSGPARTY *ptMsg;
	DWORD dwUnitId;

	if (!PlrMsgCheckSize(nSize, sizeof(PLRMSGPARTY)))
		return 3;
	if (ArenaHasGuild(ptGame))
		return 3;
	ptMsg = (PLRMSGPARTY *)pMsg;
	dwUnitId = ptMsg->dwUnitId;
	if (ptMsg->bCommand > PLRMSG_NUMPARTYCMDS)
		return 2;
	return PartyScreenCommand(ptGame, hPlayer, ptMsg->bCommand, dwUnitId, ptMsg->bArg);
}

int __fastcall PlrMsgOnPartyCmd(GAME *ptGame, UNIT *hPlayer, BYTE *pMsg, int nSize)
{
	PLRMSGPARTYID *ptMsg;

	if (!PlrMsgCheckSize(nSize, sizeof(PLRMSGPARTYID)))
		return 3;
	if (ArenaHasGuild(ptGame))
		return 3;
	ptMsg = (PLRMSGPARTYID *)pMsg;
	if (ptMsg->bCommand > PLRMSG_NUMPARTYCMDS)
		return 2;
	PartyScreenCommand(ptGame, hPlayer, ptMsg->bCommand, ptMsg->dwUnitId, 0);
	return 0;
}

static __inline int PlrMsgCheckObeliskUse(GAME *ptGame, UNIT *hPlayer, DWORD dwObjectId, DWORD dwItemId, WORD wCall)
{
	int nRet;

	nRet = PlrMsgCheckUnit(ptGame, hPlayer, UNIT_OBJECT, dwObjectId, PLRMSG_RANGE);
	if (nRet)
		return nRet;
	switch (wCall)
	{
	case 2:
		return 0;
	case 3:
		if (!PlrMsgIsCursorItem(ptGame, hPlayer, dwItemId))
			return 1;
		return 0;
	default:
		return 2;
	}
}

static int __fastcall PlrMsgOnStaffInOrificeA(GAME *ptGame, UNIT *hPlayer, BYTE *pMsg, int nSize)
{
	return 0;
}

static int __fastcall PlrMsgOnStaffInOrificeB(GAME *ptGame, UNIT *hPlayer, BYTE *pMsg, int nSize)
{
	return 0;
}

int __fastcall PlrMsgOnUseObject(GAME *ptGame, UNIT *hPlayer, BYTE *pMsg, int nSize)
{
	PLRMSGOBJECTITEM *ptMsg;
	DWORD dwObjectId, dwItemId;
	WORD wCall;
	int nRet;

	if (nSize != sizeof(PLRMSGOBJECTITEM))
		return 3;
	ptMsg = (PLRMSGOBJECTITEM *)pMsg;
	dwObjectId = ptMsg->dwObjectId;
	dwItemId = ptMsg->dwItemId;
	wCall = ptMsg->wCall;
	if (PlayerIsBusy(hPlayer) && PlrTradeIsTrading(ptGame, hPlayer))
		return 3;
	nRet = PlrMsgCheckObeliskUse(ptGame, hPlayer, dwObjectId, dwItemId, wCall);
	if (!nRet)
		ObjectModeObeliskUse(ptGame, UnitGetId(hPlayer), dwObjectId, dwItemId, wCall);
	return nRet;
}

static __inline int PlrMsgCheckPortal(GAME *ptGame, UNIT *hPlayer, DWORD dwObjectId, WORD wLevelId)
{
	UNIT *hObject;
	DWORD dwLevelBit;
	WORD wX, wY;

	hObject = SUnitFind(ptGame, UNIT_OBJECT, dwObjectId);
	if (hObject == NULL)
		return 1;
	if (UnitGetClass(hObject) != OBJECT_PORTAL)
		return 3;
	if (wLevelId >= sgptDataTables->nLevelData || wLevelId <= 0)
		return 3;
	dwLevelBit = DungeonGetPortalLevelBit(wLevelId);
	if (!(dwLevelBit & UnitGetPlayerLevelBits(hPlayer)))
		return 2;
	if (PlrMsgCheckActLevels(hPlayer, hObject))
		return 2;
	wX = (WORD)UnitReadX(hObject);
	wY = (WORD)UnitReadY(hObject);
	if (PlrMsgOutOfRange(hPlayer, wX, wY, PLRMSG_OPERATERANGE))
		return 1;
	return 0;
}

int __fastcall PlrMsgOnSetWarp(GAME *ptGame, UNIT *hPlayer, BYTE *pMsg, int nSize)
{
	PLRMSGWARP *ptMsg;
	DWORD dwObjectId;
	WORD wLevelId;
	int nRet;

	if (!PlrMsgCheckSize(nSize, sizeof(PLRMSGWARP)))
		return 3;
	ptMsg = (PLRMSGWARP *)pMsg;
	dwObjectId = ptMsg->dwObjectId;
	wLevelId = ptMsg->wLevelId;
	nRet = PlrMsgCheckPortal(ptGame, hPlayer, dwObjectId, wLevelId);
	if (nRet)
		return nRet;
	ObjectModeTownPortalLink(ptGame, hPlayer, dwObjectId, wLevelId);
	return 0;
}

static inline BOOL PlrMsgCommandHireling(GAME *ptGame, UNIT *hPlayer, DWORD dwPetId, int nCommand, DWORD dwArg1, DWORD dwArg2)
{
	UNIT *hPet;
	AICOMMAND tCommand;

	hPet = SUnitFind(ptGame, UNIT_MONSTER, dwPetId);
	if (hPet == NULL || PlayerPetsFind(ptGame, hPlayer, PETTYPE_HIREABLE, 0) != hPet)
		return FALSE;
	AiClearCommands(ptGame, hPet);
	tCommand.nCommand = nCommand;
	tCommand.nArg1 = dwArg1;
	tCommand.nArg2 = dwArg2;
	AiPushCommand(ptGame, hPet, &tCommand);
	SUnitSetEvent(hPet, 15, hPlayer);
	return TRUE;
}

int __fastcall PlrMsgOnHirelingAttack(GAME *ptGame, UNIT *hPlayer, BYTE *pMsg, int nSize)
{
	PLRMSGPETTARGET *ptMsg;
	DWORD dwPetId, dwUnitId, dwUnitType;
	int nRet;

	if (!PlrMsgCheckSize(nSize, sizeof(PLRMSGPETTARGET)))
		return 3;
	ptMsg = (PLRMSGPETTARGET *)pMsg;
	dwPetId = ptMsg->dwPetId;
	dwUnitId = ptMsg->dwUnitId;
	dwUnitType = ptMsg->dwUnitType;
	if (ptMsg->dwUnitType >= NUM_UNIT_TYPES)
		return 2;
	nRet = PlrMsgCheckUnit(ptGame, hPlayer, dwUnitType, dwUnitId, PLRMSG_RANGE);
	if (nRet)
		return nRet;
	if (!PlrMsgCommandHireling(ptGame, hPlayer, dwPetId, 12, dwUnitId, dwUnitType))
		return 1;
	return 0;
}

int __fastcall PlrMsgOnHirelingMove(GAME *ptGame, UNIT *hPlayer, BYTE *pMsg, int nSize)
{
	PLRMSGPETMOVE *ptMsg;
	DWORD dwPetId;
	WORD wX, wY;

	if (!PlrMsgCheckSize(nSize, sizeof(PLRMSGPETMOVE)))
		return 3;
	ptMsg = (PLRMSGPETMOVE *)pMsg;
	dwPetId = ptMsg->dwPetId;
	wX = ptMsg->wX;
	wY = ptMsg->wY;
	if (PlrMsgOutOfRange(hPlayer, wX, wY, PLRMSG_RANGE))
		return 1;
	PlrMsgCommandHireling(ptGame, hPlayer, dwPetId, 13, wX, wY);
	return 0;
}

int __fastcall PlrMsgOnClearBusy(GAME *ptGame, UNIT *hPlayer, BYTE *pMsg, int nSize)
{
	if (!PlrMsgCheckSize(nSize, 1))
		return 3;
	if (!(UnitGetPlrInfo(hPlayer))->bBusy)
		return 2;
	PlayerClearBusy(hPlayer);
	return 0;
}

int __fastcall PlrMsgOnWaypointTravel(GAME *ptGame, UNIT *hPlayer, BYTE *pMsg, int nSize)
{
	PLRMSGWARP *ptMsg;
	UNIT *hInteract, *hObject;
	DWORD dwObjectId;
	WORD wLevelId;
	int nRet;

	if (!PlrMsgCheckSize(nSize, sizeof(PLRMSGWARP)))
		return 3;
	ptMsg = (PLRMSGWARP *)pMsg;
	dwObjectId = ptMsg->dwObjectId;
	wLevelId = ptMsg->wLevelId;
	nRet = PlrMsgCheckWaypoint(ptGame, hPlayer, dwObjectId, wLevelId);
	if (nRet)
	{
		hInteract = SUnitGetInteractUnit(ptGame, hPlayer);
		hObject = SUnitFind(ptGame, UNIT_OBJECT, dwObjectId);
		if (hObject && hObject == hInteract)
			SUnitResetInteract(hPlayer);
		return nRet;
	}
	ObjectModeWaypointTravel(ptGame, hPlayer, dwObjectId, wLevelId);
	return 0;
}

int __fastcall PlrMsgOnClearIntroduced(GAME *ptGame, UNIT *hPlayer, BYTE *pMsg, int nSize)
{
	int nClass;

	if (nSize != sizeof(PLRMSGWORD))
		return 3;
	nClass = ((PLRMSGWORD *)pMsg)->wValue;
	if (nClass >= sgptDataTables->nMonsterStats)
		return 2;
	PlrIntroClearIntroduced(ptGame, hPlayer, nClass);
	return 0;
}

int __fastcall PlrMsgOnMarkUnitChanged(GAME *ptGame, UNIT *hPlayer, BYTE *pMsg, int nSize)
{
	PLRMSGUNIT *ptMsg;
	DWORD dwUnitType = 0, dwUnitId = 0;
	UNIT *hUnit;

	if (!PlrMsgCheckSize(nSize, sizeof(PLRMSGUNIT)))
		return 3;
	ptMsg = (PLRMSGUNIT *)pMsg;
	dwUnitType = ptMsg->dwUnitType;
	dwUnitId = ptMsg->dwUnitId;
	if (dwUnitType >= NUM_UNIT_TYPES)
		return 2;
	hUnit = SUnitFind(ptGame, dwUnitType, dwUnitId);
	if (hUnit == NULL)
		return 1;
	if (!UnitFindsTestRoomsNear(hPlayer, hUnit))
		return 1;
	UnitRoomAddToChangedList(hUnit);
	hUnit->dwFlags |= 65536;
	return 0;
}

int __fastcall PlrMsgOnTransmogrify(GAME *ptGame, UNIT *hPlayer, BYTE *pMsg, int nSize)
{
	DWORD dwItemId;
	UNIT *hItem;

	if (!PlrMsgCheckSize(nSize, sizeof(PLRMSGID)))
		return 3;
	dwItemId = ((PLRMSGID *)pMsg)->dwId;
	hItem = SUnitFind(ptGame, UNIT_ITEM, dwItemId);
	if (hItem == NULL && dwItemId != -1)
		return 1;
	SkillsTransmogrify(ptGame, hPlayer, hItem);
	return 0;
}

int __fastcall PlrMsgOnTradeCommand(GAME *ptGame, UNIT *hPlayer, BYTE *pMsg, int nSize)
{
	PLRMSGTRADE *ptMsg;
	WORD wHigh, wCmd, wLow;

	if (!PlrMsgCheckSize(nSize, sizeof(PLRMSGTRADE)))
		return 3;
	ptMsg = (PLRMSGTRADE *)pMsg;
	wHigh = ptMsg->wArgHigh;
	wCmd = ptMsg->wCmd;
	wLow = ptMsg->wArgLow;
	return PlrTradeCommand(ptGame, hPlayer, wCmd, (wHigh << 16) | wLow);
}

int __fastcall PlrMsgOnDropGold(GAME *ptGame, UNIT *hPlayer, BYTE *pMsg, int nSize)
{
	PLRMSGGOLD *ptMsg;
	DWORD dwId, dwAmount;

	if (!PlrMsgCheckSize(nSize, sizeof(PLRMSGGOLD)))
		return 3;
	ptMsg = (PLRMSGGOLD *)pMsg;
	dwId = ptMsg->dwUnitId;
	dwAmount = ptMsg->dwAmount;
	if (PlayerIsBusy(hPlayer) && PlrTradeIsTrading(ptGame, hPlayer))
	{
		ErrorManagerLog("Player %s should be banned for attempting to drop gold\n", (UnitGetPlrInfo(hPlayer))->szName);
		return 3;
	}
	if (!PlayerDropGold(ptGame, hPlayer, dwId, dwAmount))
		return 3;
	return 0;
}

int __fastcall PlrMsgOnSetHotkey(GAME *ptGame, UNIT *hPlayer, BYTE *pMsg, int nSize)
{
	PLRMSGHOTKEY *ptMsg;
	int nHotKey, nSkill, nLeft;
	DWORD dwKey;
	DWORD dwItemId;

	if (!PlrMsgCheckSize(nSize, sizeof(PLRMSGHOTKEY)))
		return 3;
	ptMsg = (PLRMSGHOTKEY *)pMsg;
	dwKey = ptMsg->dwKey;
	dwItemId = ptMsg->dwItemId;
	nHotKey = dwKey >> 16;
	if (nHotKey < 0 || nHotKey >= PLRMSG_NUMHOTKEYS)
		return 3;
	nSkill = dwKey & 32767;
	if (nSkill > sgptDataTables->nNumSkills)
		nSkill = -1;
	if (nSkill != -1)
	{
		if (nSkill < 0 || nSkill >= sgptDataTables->nNumSkills)
			return 3;
		if (!SkillsFindByKey(hPlayer, nSkill, dwItemId))
			return 3;
	}
	nLeft = (dwKey >> 15) & 1;
	if (!PlayerSetClientPair(ptGame, hPlayer, nHotKey, nSkill, nLeft, dwItemId))
		return 3;
	return 0;
}

int __fastcall PlrMsgOnStartRunning(GAME *ptGame, UNIT *hPlayer, BYTE *pMsg, int nSize)
{
	if (!PlrMsgCheckSize(nSize, 1))
		return 3;
	if (UnitGetType(hPlayer) == UNIT_PLAYER && UnitGetMode(hPlayer) == PLRMODE_WALK && StatsUnitGetValue(hPlayer, STATS_STAMINA, 0))
		UnitSetMode(hPlayer, PLRMODE_RUN);
	return 0;
}

int __fastcall PlrMsgOnStopRunning(GAME *ptGame, UNIT *hPlayer, BYTE *pMsg, int nSize)
{
	if (!PlrMsgCheckSize(nSize, 1))
		return 3;
	if (UnitGetType(hPlayer) == UNIT_PLAYER && UnitGetMode(hPlayer) == PLRMODE_RUN)
		UnitSetMode(hPlayer, PLRMODE_WALK);
	return 0;
}

int __fastcall PlrMsgOnSetQuestFlag(GAME *ptGame, UNIT *hPlayer, BYTE *pMsg, int nSize)
{
	int nQuest;
	void *ptRecord;

	if (!PlrMsgCheckSize(nSize, sizeof(PLRMSGWORD)))
		return 3;
	nQuest = ((PLRMSGWORD *)pMsg)->wValue;
	if (nQuest < PLRMSG_NUMQUESTFLAGS)
	{
		ptRecord = PlayerReadQuestRecord(ptGame, hPlayer);
		QuestRecordSetBit(ptRecord, nQuest, 12);
		return 0;
	}
	return 2;
}

int __fastcall PlrMsgOnStopNpc(GAME *ptGame, UNIT *hPlayer, BYTE *pMsg, int nSize)
{
	PLRMSGNPCINTERACT *ptMsg;
	DWORD dwUnitType, dwUnitId, dwUnitX, dwUnitY;
	UNIT *hUnit;
	MONSTATS *ptMonStats;

	if (nSize != sizeof(PLRMSGNPCINTERACT))
		return 3;
	ptMsg = (PLRMSGNPCINTERACT *)pMsg;
	dwUnitType = ptMsg->dwUnitType;
	dwUnitId = ptMsg->dwUnitId;
	dwUnitX = ptMsg->dwUnitX;
	dwUnitY = ptMsg->dwUnitY;
	if (dwUnitType >= NUM_UNIT_TYPES)
		return 2;
	hUnit = SUnitFind(ptGame, dwUnitType, dwUnitId);
	if (hUnit == NULL)
		return 1;
	if ((int)UnitCalcEdgeDistance(hPlayer, hUnit) > PLRMSG_RANGE)
		return 1;
	ptMonStats = MonStatsGetRec(UnitGetClass(hUnit));
	if (ptMonStats == NULL || !(ptMonStats->abFlags[1] & gdwBitMasks[1]) || !(ptMonStats->abFlags[1] & gdwBitMasks[0]))
		return 1;
	if (hUnit->ptPath)
		PathClearSteps(hUnit->ptPath);
	EventRemoveByType(ptGame, hUnit, EVENT_RUN_AI, 0);
	EventAdd(ptGame, hUnit, EVENT_RUN_AI, ptGame->nFrame + 1, 0, 0);
	AiSetParam(hUnit, 1, 40);
	AiSetParam(hUnit, 2, dwUnitX);
	AiSetParam(hUnit, 3, dwUnitY);
	return 0;
}

static const struct { int nChance; int nDelay; } sgatLongMoveDelays[3] = { { 50, 1500 }, { 25, 3000 }, { 25, 4500 } };
extern const int gnLongMoveDelays = sizeof(sgatLongMoveDelays) / sizeof(sgatLongMoveDelays[0]);

static __inline BOOL PlrMsgTestLongPath(GAME *ptGame, UNIT *hPlayer, int nX, int nY)
{
	void *ptPath;
	DWORD dwCollisionMask, dwType, dwTargetX, dwTargetY;
	BYTE bDistMax;
	UNIT *hTarget;
	BOOL bReached;
	GAMEROOM *hRoom;

	hRoom = UnitGetPathRoom(hPlayer);
	if (!RoomFindAt(hRoom, nX, nY))
		return FALSE;
	if (StatsGetState(hPlayer, STATE_UNINTERRUPTABLE))
		return FALSE;
	if (StatsGetState(hPlayer, STATE_SYNC_WARPED))
		return FALSE;
	ptPath = hPlayer->ptPath;
	dwCollisionMask = PathGetCollisionTestMask(ptPath);
	dwType = PathGetType(ptPath);
	bDistMax = PathGetDistMax(ptPath);
	hTarget = SUnitGetTarget(ptGame, hPlayer);
	dwTargetX = PathGetTargetX(ptPath);
	dwTargetY = PathGetTargetY(ptPath);
	PathSetCollisionTestMask(ptPath, 1033);
	PathSetType(ptPath, 15);
	PathSetDistMax(ptPath, 77);
	PathSetTargetCoord(ptPath, nX, nY);
	bReached = PathCompute(ptPath, hPlayer, 0);
	if (bReached)
		bReached = (DWORD)nX == PathGetStepX(ptPath)
			&& (DWORD)nY == PathGetStepY(ptPath);
	PathSetCollisionTestMask(ptPath, dwCollisionMask);
	PathSetType(ptPath, dwType);
	PathSetDistMax(ptPath, bDistMax);
	if (hTarget)
		PathSetTarget(ptPath, hTarget);
	else
		PathSetTargetCoord(ptPath, dwTargetX, dwTargetY);
	return bReached;
}

static __inline BOOL PlrMsgDoLongMove(GAME *ptGame, UNIT *hPlayer, int nX, int nY)
{
	int nFrame;
	void *hStatList;
	int nDelay, nRoll, i;

	if (!SUnitMoveToRoom(ptGame, hPlayer, NULL, nX, nY, 0, 1))
		return FALSE;
	ClientMarkLongMove(ptGame, hPlayer);
	nDelay = 125;
	if (ClientLongMovesFull(ptGame, hPlayer) && !ptGame->bGameType)
	{
		nRoll = SeedRoll(&hPlayer->tSeed, 100);
		for (i = 0; i < gnLongMoveDelays; i++)
		{
			if (nRoll < sgatLongMoveDelays[i].nChance)
			{
				nDelay = sgatLongMoveDelays[i].nDelay;
				break;
			}
			nRoll -= sgatLongMoveDelays[i].nChance;
		}
	}
	nFrame = ptGame->nFrame + nDelay;
	StatsUnitSetActiveStateBit(hPlayer, STATE_SYNC_WARPED, TRUE);
	hStatList = StatsAllocList(ptGame->pMemPool, 2, nFrame, UnitGetType(hPlayer), UnitGetId(hPlayer));
	StatsSetListState(hStatList, STATE_SYNC_WARPED);
	StatsSetListRemoveCallback(hStatList, PlrMsgStateEnd);
	StatsUnitLinkList(hPlayer, hStatList, TRUE);
	EventAdd(ptGame, hPlayer, EVENT_STATEEND, nFrame, 0, 0);
	return TRUE;
}

int __fastcall PlrMsgOnLongMove(GAME *ptGame, UNIT *hPlayer, BYTE *pMsg, int nSize)
{
	PLRMSGXY *ptMsg;
	int nX, nY, nDistance;
	CLIENT *hClient;

	if (!PlrMsgCheckSize(nSize, sizeof(PLRMSGXY)))
		return 3;
	ptMsg = (PLRMSGXY *)pMsg;
	nX = ptMsg->wX;
	nY = ptMsg->wY;
#line 5297
	hClient = SUnitGetClient(hPlayer, D2_THIS_FILE, __LINE__);
	D2ASSERT(hClient);
	if (UnitGetSkillThirdCached(hPlayer) || SUnitIsDead(hPlayer))
		return 0;
	nDistance = UnitUtilGetDistance(hPlayer, nX, nY);
	if (nDistance < PLRMSG_MINRANGE)
		return 0;
	if (StatsGetState(hPlayer, STATE_SYNC_WARPED) || nDistance < PLRMSG_RUNRANGE || nDistance > PLRMSG_MAXRANGE)
	{
		if (SUnitGetTarget(ptGame, hPlayer))
			return 0;
		PlrModeStartXY(ptGame, hPlayer, NULL, UnitGetMode(hPlayer) == PLRMODE_RUN ? PLRMODE_RUN : PLRMODE_WALK, nX, nY, FALSE);
		return 0;
	}
	if (PlrMsgTestLongPath(ptGame, hPlayer, nX, nY) && PlrMsgDoLongMove(ptGame, hPlayer, nX, nY))
		return 0;
	PlrModeSendPosition(hPlayer, hClient, 0);
	return 0;
}

static void __fastcall PlrMsgStateEnd(UNIT *hUnit, DWORD dwState, STATLIST *ptList)
{
	StatsUnitSetActiveStateBit(hUnit, dwState, 0);
}

int __fastcall PlrMsgOnSwitchWeapons(GAME *ptGame, UNIT *hPlayer, BYTE *pMsg, int nSize)
{
	int nResult;

	if (!PlrMsgCheckSize(nSize, 1))
		return 3;
	if (!ptGame->fExpansion)
		return 3;
	if (UnitGetSkillThirdCached(hPlayer) || SUnitIsDead(hPlayer))
		return 0;
	nResult = 0;
	if (!ITEMSModeSwitchWeapons(ptGame, hPlayer, &nResult) && nResult)
	{
		ErrorManagerLog("sWeaponSwap Cheat detected for player %s\n", (UnitGetPlrInfo(hPlayer))->szName);
		return 3;
	}
	return 0;
}

int __fastcall PlrMsgHirelingEquip(GAME *ptGame, UNIT *hPlayer, UNIT *hHireling, UNIT *hItem);

static inline int PlrMsgHirelingUnequip(GAME *ptGame, UNIT *hPlayer, UNIT *hHireling, int nLoc)
{
	void *pInventory;
	UNIT *hItem;
	UNIT *hCopy;

	pInventory = hPlayer->ptInventory;
	if (!ptGame->fExpansion || hHireling->ptInventory == NULL || nLoc <= 0 || nLoc >= 11)
		return 3;
	hItem = INVENTORYGetLocSlot(hHireling->ptInventory, nLoc);
	if (hItem == NULL)
		return 2;
	if (UnitGetMode(hItem) != ITEMMODE_EQUIPPED)
		return 2;
	if (hItem != INVENTORYRemoveItem(hHireling->ptInventory, hItem))
		return 2;
	INVENTORYClearLocSlot(hHireling->ptInventory, nLoc);
	ITEMSModeRemoveEffects(ptGame, hItem, hHireling, FALSE, FALSE);
	ITEMSDataSetCmdFlags(hItem, 16, 1);
	(void)INVENTORYAddDeltaNode(hHireling->ptInventory, hItem);
	UnitSetChanged(hHireling, 1);
	hCopy = ITEMSDuplicate(ptGame, hItem, hPlayer, TRUE);
	INVENTORYSetCursorItem(pInventory, hCopy);
	ITEMSModeSetHandItem(ptGame, hPlayer, hCopy);
	ITEMSDataSetFlags(hItem, 32, 1);
	ITEMSModeCheckEquipment(ptGame, hHireling, FALSE, FALSE);
	ITEMSModeRefreshItems(ptGame, hHireling, FALSE);
	return 0;
}

int __fastcall PlrMsgOnHirelingItem(GAME *ptGame, UNIT *hPlayer, BYTE *pMsg, int nSize)
{
	WORD wLoc;
	UNIT *hHireling;
	UNIT *hItem;
	void *pInventory;
	BOOL fUsable;

	if (!PlrMsgCheckSize(nSize, 3))
		return 3;
	if (!ptGame->fExpansion)
		return 3;
	wLoc = ((PLRMSGWORD *)pMsg)->wValue;
	if (PlayerIsBusy(hPlayer) && PlrTradeIsTrading(ptGame, hPlayer))
	{
		ErrorManagerLog("Player %s should be banned\n", (UnitGetPlrInfo(hPlayer))->szName);
		return 3;
	}
	if (UnitGetSkillThirdCached(hPlayer) || SUnitIsDead(hPlayer))
		return 0;
	hHireling = PlayerPetsFind(ptGame, hPlayer, 7, FALSE);
	if (hHireling == NULL || SUnitIsDead(hHireling) || !UnitFindsTestRoomsNear(hHireling, hPlayer))
		return 0;
	if (hPlayer->ptInventory == NULL)
		return 3;
	hItem = INVENTORYGetCursorItem(hPlayer->ptInventory);
	if (hItem == NULL)
	{
		if (wLoc <= 0)
			return 0;
		return PlrMsgHirelingUnequip(ptGame, hPlayer, hHireling, wLoc);
	}
	if (ITEMSGetTypeQuest(hItem))
		return 0;
	pInventory = hPlayer->ptInventory;
	if (ptGame->fExpansion)
	{
#line 5552
		if (!ITEMSDataTestFlagsDebug(hItem, ITEMFLAG_IDENTIFIED, __LINE__, D2_THIS_FILE))
			return 0;
#line 5555
		if (ITEMSDataTestFlagsDebug(hItem, ITEMFLAG_BROKEN, __LINE__, D2_THIS_FILE))
			return 0;
		if (ITEMSIsA(hItem, ITEMTYPE_HEALINGPOTION) || ITEMSIsA(hItem, ITEMTYPE_THAWINGPOTION) || ITEMSIsA(hItem, ITEMTYPE_ANTIDOTEPOTION))
		{
			SkillsItemUseSpell(ptGame, hHireling, hItem, hItem, 0, 0);
			ITEMSModeFreeCursorItem(ptGame, hPlayer, hItem);
			INVENTORYSetCursorItem(pInventory, 0);
		}
		else
		{
			fUsable = FALSE;
			if (ITEMSIsA(hItem, ITEMTYPE_BODYARMOR) || ITEMSIsA(hItem, ITEMTYPE_HELM))
				fUsable = TRUE;
			switch (hHireling->dwClassId)
			{
			case 271:
				if (ITEMSIsA(hItem, ITEMTYPE_BOW))
					fUsable = TRUE;
				break;
			case 338:
				if (ITEMSIsA(hItem, ITEMTYPE_SPEAR) || ITEMSIsA(hItem, ITEMTYPE_POLEARM))
					fUsable = TRUE;
				break;
			case 359:
				if (ITEMSIsA(hItem, ITEMTYPE_SHIELD))
					fUsable = TRUE;
				else if (ITEMSIsA(hItem, ITEMTYPE_SWORD) && !ITEMSGetTypeTwoHanded(hItem))
					fUsable = TRUE;
				break;
			case 560:
				if (ITEMSIsA(hItem, ITEMTYPE_AXE) && !ITEMSGetTypeTwoHanded(hItem))
					fUsable = TRUE;
				if (ITEMSIsA(hItem, ITEMTYPE_PRIMALHELM))
					fUsable = TRUE;
				break;
			case 561:
				if (ITEMSIsA(hItem, ITEMTYPE_SWORD))
					fUsable = TRUE;
				if (ITEMSIsA(hItem, ITEMTYPE_PRIMALHELM))
					fUsable = TRUE;
				break;
			}
			if (fUsable)
				fUsable = ITEMSTestFitsInventorySpace(hItem, hHireling, 0, 0, 0, 0);
			if (fUsable)
			{
				if (PlrMsgHirelingEquip(ptGame, hPlayer, hHireling, hItem))
					SUnitSetEvent(hHireling, 87, hPlayer);
				else
				{
					SUnitSetEvent(hHireling, 86, hPlayer);
					return 0;
				}
			}
			else
			{
				SUnitSetEvent(hHireling, 85, hPlayer);
				return 0;
			}
		}
	}
	return 0;
}

int __fastcall PlrMsgHirelingEquip(GAME *ptGame, UNIT *hPlayer, UNIT *hHireling, UNIT *hItem)
{
	void *ptInventory, *ptHireInventory;
	UNIT *hWorn, *hOther, *hCopy;
	BYTE bLoc2, bLoc1;
	int nLoc;
	int nResult;

	if (!ptGame->fExpansion)
		return 3;
	ptInventory = hPlayer->ptInventory;
	if (ptInventory == NULL)
		return 0;
	if (hHireling->ptInventory == NULL)
		INVENTORYCreate(NULL, hHireling);
	ptHireInventory = hHireling->ptInventory;
	if (ptHireInventory == NULL)
		return 0;

	ITEMSGetTypeBodyLocs(hItem, &bLoc1, &bLoc2);
	hWorn = INVENTORYGetLocSlot(ptHireInventory, bLoc1);
	hOther = INVENTORYGetLocSlot(ptHireInventory, bLoc2);
	if (hHireling->dwClassId == 359 && ITEMSIsA(hItem, ITEMTYPE_SHIELD))
	{
		hWorn = hOther;
		nLoc = bLoc2;
	}
	else
		nLoc = bLoc1;
	if (hWorn)
	{
		if (hWorn != INVENTORYRemoveItem(ptHireInventory, hWorn))
			return 0;
		INVENTORYClearLocSlot(ptHireInventory, nLoc);
		ITEMSModeRemoveEffects(ptGame, hWorn, hHireling, FALSE, FALSE);
		ITEMSModeCheckEquipment(ptGame, hHireling, FALSE, FALSE);
		if (!ITEMSTestFitsInventorySpace(hItem, hHireling, 0, 0, 0, 0))
		{
			INVENTORYSetLocSlot(ptHireInventory, hWorn, nLoc);
			INVENTORYAddItem(ptHireInventory, hWorn, 3);
			ITEMSSetCategory(hWorn, nLoc);
			UnitSetMode(hWorn, ITEMMODE_EQUIPPED);
			ITEMSDataSetPage(hWorn, 255);
			ITEMSModeApplyHirelingEffects(ptGame, hWorn, hHireling, FALSE);
			ITEMSModeRefreshItems(ptGame, hHireling, FALSE);
			return 0;
		}
		ITEMSDataSetCmdFlags(hWorn, 16, 1);
		(void)INVENTORYAddDeltaNode(ptHireInventory, hWorn);
		ITEMSDataSetFlags(hWorn, 32, 1);
		UnitSetChanged(hHireling, 1);
	}

	hCopy = ITEMSDuplicate(ptGame, hItem, hHireling, TRUE);
	UnitSetMode(hCopy, ITEMMODE_CURSOR);
	ITEMSModeEquipCursorItem(ptGame, hHireling, UnitGetId(hCopy), (BYTE)nLoc, TRUE, &nResult);
	ITEMSModeFreeCursorItem(ptGame, hPlayer, hItem);
	INVENTORYSetCursorItem(ptInventory, 0);
	if (hWorn)
	{
		hWorn = ITEMSDuplicate(ptGame, hWorn, hPlayer, TRUE);
		INVENTORYSetCursorItem(ptInventory, hWorn);
		ITEMSModeSetHandItem(ptGame, hPlayer, hWorn);
	}
	ITEMSModeCheckEquipment(ptGame, hHireling, FALSE, FALSE);
	ITEMSModeRefreshItems(ptGame, hHireling, FALSE);
	EventRemoveByType(ptGame, hHireling, EVENT_REGENERATE, 0);
	EventAdd(ptGame, hHireling, EVENT_REGENERATE, ptGame->nFrame + 1, 0, 0);
	return 1;
}

int __fastcall sGridToBelt(GAME *ptGame, UNIT *hPlayer, BYTE *pMsg, int nSize)
{
	DWORD dwItemId;
	UNIT *hItem;
	int nSlot;
	void *hInventory;
	UNIT *hRemove;
	BYTE bPage;
	int nRecord;
	BYTE bWidth;
	BYTE bHeight;

	if (!PlrMsgCheckSize(nSize, sizeof(PLRMSGITEM)))
	{
		ErrorManagerLog("svalidatemessage failed for sGridToBelt()\n");
		return 3;
	}
	dwItemId = ((PLRMSGITEM *)pMsg)->dwItemId;
	if (!PlrMsgIsStoredItem(ptGame, hPlayer, dwItemId))
		return 1;
	if (INVENTORYGetCursorItem(hPlayer->ptInventory))
	{
		PlrMsgSendEvent14(hPlayer);
		return 2;
	}
	hItem = SUnitFind(ptGame, UNIT_ITEM, dwItemId);
	if (hItem == NULL)
		return 2;
	if (!ITEMSGetTypeBelt(hItem))
		return 2;
	if (ITEMSDataGetPage(hItem))
	{
		ErrorManagerLog("Tried to remove item from non-main page\n");
		return 3;
	}
	nSlot = 0;
	if (!INVENTORYFindBeltSlot(hPlayer->ptInventory, hItem, &nSlot) || nSlot < 0)
		return 0;
	if (!PlayerInteract(ptGame, hPlayer, (DWORD)hItem))
		return 0;
	hInventory = hPlayer->ptInventory;
#line 5793
	D2ASSERT(hInventory);
	if (ITEMSDataGetPage(hItem))
		return 2;
	if (UnitGetMode(hItem))
		return 2;
	hRemove = INVENTORYRemoveItem(hInventory, hItem);
#line 5802
	D2ASSERT(hRemove);
	D2ASSERT(hItem == hRemove);
	bPage = ITEMSDataGetPage(hItem);
	nRecord = UnitGetInvRecordIndex(hPlayer, bPage, ptGame->fExpansion);
#line 5808
	INVENTORYRemoveItemAt((DWORD)D2_THIS_FILE, __LINE__, hInventory, UnitReadX(hItem), UnitReadY(hItem), nRecord, 0, bPage);
	ITEMSDataSetPreviousPage(hItem, bPage);
	ITEMSDataSetPage(hItem, 255);
#line 5812
	SCmdSendItemFromGrid(SUnitGetClient(hPlayer, D2_THIS_FILE, __LINE__), hPlayer, hItem, 0);
	UnitSetMode(hItem, ITEMMODE_CURSOR);
	hItem->dwFlags0 &= ~2;
#line 5819
	ITEMSGetTypeInvWidthHeight(hItem, &bWidth, &bHeight, D2_THIS_FILE, __LINE__);
	if (INVENTORYPlaceBeltItem(hInventory, hItem, nSlot))
	{
		ITEMSDataSetPage(hItem, 255);
		if (INVENTORYAddItem(hInventory, hItem, 2))
		{
			UnitSetMode(hItem, ITEMMODE_BELT);
			SCmdSendItemToBelt(SUnitGetClient(hPlayer, D2_THIS_FILE, __LINE__), hPlayer, hItem, 0);
		}
	}
	UnitSetChanged(hPlayer, 1);
	return 0;
}

static int __fastcall PlrMsgCmdNone(GAME *ptGame, UNIT *hPlayer, BYTE *pMsg, int nSize)
{
	return 0;
}

static const PLRMSGCHART sgcptIncomingMessageChart[PLRMSG_NUMCOMMANDS] =
{
	{ NULL, 0 },
	{ PlrMsgOnWalkToXY, 0 },
	{ PlrMsgOnWalkToUnit, 0 },
	{ PlrMsgOnRunToXY, 0 },
	{ PlrMsgOnRunToUnit, 0 },
	{ PlrMsgOnLeftSkillAtXY, 0 },
	{ PlrMsgOnLeftSkillAtUnitGo, 0 },
	{ PlrMsgOnLeftSkillAtUnit, 0 },
	{ PlrMsgOnLeftSkillAtXYAgain, 0 },
	{ PlrMsgOnLeftSkillAtUnitGoAgain, 0 },
	{ PlrMsgOnLeftSkillAtUnitAgain, 0 },
	{ PlrMsgOnEmpty, 0 },
	{ PlrMsgOnRightSkillAtXY, 0 },
	{ PlrMsgOnRightSkillAtUnitGo, 0 },
	{ PlrMsgOnRightSkillAtUnit, 0 },
	{ PlrMsgOnRightSkillAtXYAgain, 0 },
	{ PlrMsgOnRightSkillAtUnitGoAgain, 0 },
	{ PlrMsgOnRightSkillAtUnitAgain, 0 },
	{ PlrMsgOnClearStateBit, 0 },
	{ PlrMsgOnInteract, 1 },
	{ PlrMsgOnUnitText, 0 },
	{ PlrMsgOnChat, 0 },
	{ PlrMsgOnInteractWithFlag, 1 },
	{ PlrMsgOnDropCursorItem, 1 },
	{ sInsertItemGrid, 1 },
	{ sRemoveItemGrid, 1 },
	{ sinsertitembody, 1 },
	{ sInsertItemBodyRmvOpp, 1 },
	{ PlrMsgOnRemoveItemBodyLoc, 1 },
	{ sSwapItemBody, 1 },
	{ sDoubleSwapItemBody, 1 },
	{ sSwapItemGrid, 1 },
	{ sUseItemGridXY, 1 },
	{ PlrMsgOnItemStack, 1 },
	{ sRemoveStackItem, 1 },
	{ sInsertItemBelt, 1 },
	{ sRemoveItemBelt, 1 },
	{ sSwapItemBelt, 1 },
	{ sUseItemBeltXY, 1 },
	{ sUseItemAction, 1 },
	{ PlrMsgOnInsertItemItemInventory, 1 },
	{ PlrMsgOnAddScrollToBook, 1 },
	{ PlrMsgOnAddTransmogrifyBox, 1 },
	{ NULL, 0 },
	{ PlrMsgOnInvalid, 0 },
	{ PlrMsgOnInvalidUnselectUnit, 0 },
	{ PlrMsgOnIgnored, 1 },
	{ PlrMsgOnThreatTell, 1 },
	{ PlrMsgOnThreatDrop, 0 },
	{ PlrMsgOnQuestMonsterMessage, 0 },
	{ PlrMsgOnNpcBuy, 1 },
	{ PlrMsgOnNpcSell, 1 },
	{ PlrMsgOnNpcRepairAll, 1 },
	{ PlrMsgOnNpcRepairItem, 1 },
	{ PlrMsgOnNpcHire, 1 },
	{ PlrMsgOnIdentify, 1 },
	{ PlrMsgOnNpcInteract, 1 },
	{ PlrMsgOnNpcBuyHeal, 0 },
	{ PlrMsgOnAddStatPoint, 0 },
	{ PlrMsgOnAddSkillPoint, 0 },
	{ PlrMsgOnSelectSkill, 0 },
	{ PlrMsgOnCloseDoor, 1 },
	{ PlrMsgOnQuestUseItem, 0 },
	{ PlrMsgOnChatSound, 0 },
	{ PlrMsgOnQuestsRequest, 0 },
	{ PlrMsgOnRestartInTown, 1 },
	{ PlrMsgOnStaffInOrificeA, 1 },
	{ PlrMsgOnStaffInOrificeB, 1 },
	{ PlrMsgOnUseObject, 1 },
	{ PlrMsgOnSetWarp, 1 },
	{ PlrMsgOnHirelingAttack, 0 },
	{ PlrMsgOnHirelingMove, 0 },
	{ PlrMsgOnClearBusy, 1 },
	{ PlrMsgOnWaypointTravel, 0 },
	{ NULL, 1 },
	{ PlrMsgOnMarkUnitChanged, 0 },
	{ PlrMsgOnTransmogrify, 1 },
	{ PlrMsgOnClearIntroduced, 0 },
	{ NULL, 1 },
	{ PlrMsgOnTradeCommand, 1 },
	{ PlrMsgOnDropGold, 1 },
	{ PlrMsgOnSetHotkey, 0 },
	{ PlrMsgOnConvert, 1 },
	{ PlrMsgOnStartRunning, 0 },
	{ PlrMsgOnStopRunning, 0 },
	{ NULL, 1 },
	{ NULL, 1 },
	{ NULL, 1 },
	{ PlrMsgOnSetQuestFlag, 0 },
	{ PlrMsgOnStopNpc, 0 },
	{ NULL, 1 },
	{ NULL, 1 },
	{ NULL, 1 },
	{ PlrMsgOnPartyCmdWithByte, 0 },
	{ PlrMsgOnPartyCmd, 0 },
	{ PlrMsgOnLongMove, 0 },
	{ PlrMsgOnSwitchWeapons, 1 },
	{ PlrMsgOnHirelingItem, 1 },
	{ PlrMsgOnReviveHireling, 1 },
	{ sGridToBelt, 1 },
	{ PlrMsgCmdNone, 0 },
	{ PlrMsgCmdNone, 0 },
};

int __fastcall PlrMsgHandleCommand(GAME *ptGame, UNIT *hPlayer, BYTE *pMsg, int nSize)
{
	BYTE bCmd;
	BOOL bRefused;

	bCmd = pMsg[0];
	if (!bCmd || bCmd >= PLRMSG_NUMCOMMANDS)
		return 3;
	if (!sgcptIncomingMessageChart[bCmd].pfnProcess)
		return 3;
	switch (bCmd)
	{
	case 20:
	case 21:
	case 60:
	case 67:
		bRefused = FALSE;
		break;
	case 65:
		bRefused = TRUE;
		if (hPlayer && UnitGetMode(hPlayer) == PLRMODE_DEAD)
			bRefused = FALSE;
		break;
	case 32:
	case 38:
		bRefused = !PlrCanBeInterrupted(ptGame, hPlayer, 1, FALSE, NULL);
		break;
	default:
		bRefused = !PlrCanBeInterrupted(ptGame, hPlayer, 1, FALSE, NULL);
		break;
	}
	if (!bRefused)
	{
		if (ptGame->dwMessageTick > 1)
			ptGame->dwMessageTick = AsyncDataGetTime();
#line 6209
		D2ASSERTCODE(sgcptIncomingMessageChart[bCmd].pfnProcess);
		return sgcptIncomingMessageChart[bCmd].pfnProcess(ptGame, hPlayer, pMsg, nSize);
	}
	return 0;
}

void __fastcall PlrMsgSendKilled(GAME *ptGame, UNIT *hKiller, UNIT *hDead)
{
	GAMEPLAYERMSG tMsg;
	char szKiller[16];
	UNIT *hOwner;
	char *szName;

#line 6225
	D2ASSERT(UnitGetType (hDead) == UNIT_PLAYER);
	if (UnitGetType(hKiller) == UNIT_MONSTER)
	{
		hOwner = AiGetOwner(hKiller);
		if (UnitGetType(hOwner) == UNIT_PLAYER)
			hKiller = hOwner;
	}
	memset(&tMsg, 0, sizeof(tMsg));
	tMsg.bCmd = S2C_ROSTER_EVENT;
	tMsg.bEvent = 6;
	tMsg.bColor = 4;
	tMsg.dwArg = UnitGetClass(hKiller);
	tMsg.bSubKind = (BYTE)UnitGetType(hKiller);
	tMsg.szAccount[0] = 0;
#line 6246
	szName = ClientGetName(SUnitGetClient(hDead, D2_THIS_FILE, __LINE__));
	if (SStrLen(szName))
		SStrCopy((char *)tMsg.bPlayerName, szName, sizeof(tMsg.bPlayerName));
	else
		tMsg.bPlayerName[0] = 0;
	switch (UnitGetType(hKiller))
	{
	case UNIT_PLAYER:
#line 6264
		SStrCopy(szKiller, ClientGetName(SUnitGetClient(hKiller, D2_THIS_FILE, __LINE__)), sizeof(szKiller));
		if (SStrLen(szKiller))
			SStrCopy(tMsg.szAccount, szKiller, sizeof(tMsg.szAccount));
		break;
	case UNIT_MONSTER:
		if (MonsterUniqueTestFlags(hKiller, 2))
			tMsg.wSuperUnique = MonsterUnitGetSuperUnique(hKiller);
		break;
	}
	PlrMsgSendSystemMsgAll(ptGame, &tMsg);
}
