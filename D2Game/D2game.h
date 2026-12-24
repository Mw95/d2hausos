#ifndef D2RE_D2GAME_H
#define D2RE_D2GAME_H

#define _WIN32_WINNT 1280	/* FIT: no text proves it, the numbering does: SkillsFingerMageSpider needs about 640 names more in front of UnitReadX, and 0x0400 opens five rows */
#include <windows.h>
#include "GameData.h"
#include "D2Common.imports.h"
#include "Fog.h"
#include "Storm.h"
#include "D2Net.h"

extern "C" __declspec(dllimport) DWORD gdwBitMasks[];
extern "C" __declspec(dllimport) DWORD gdwInvBitMasks[];

struct PATH;

#include "StormTables.h"
#include "Linklist.h"
#include "DataTbls.h"

#define NUM_ACTS	5

struct D2SEED
{
 	DWORD		dwLow;
 	DWORD		dwHigh;
};

struct GAME;
struct EVENT;
struct PLAYERLIST;
struct ITEMDATA
{
	BYTE unobserved_00[36];
	int nRemoveFrame;
};
typedef struct ITEMDATA ITEMDATA;

struct UNIT
{
 	int		eType;
 	DWORD		dwClassId;
 	D2POOLSYSTEM	*pMemPool;
 	DWORD		dwId;
 	DWORD		dwMode;
 	union
	{
		struct PLRINFO	*ptPlrInfo;
		struct MONSTERDATA	*ptMonsterData;
		struct OBJECTDATA	*ptObjectData;
		struct ITEMDATA	*ptItemData;
	}			uTypeData;
 	BYTE		bAct;
 	BYTE		unobserved_15[24 - 21];
 	struct ACT	*ptAct;
 	D2SEED		tSeed;
 	DWORD		dwInitSeed;
 	PATH		*ptPath;
 	void		*hAnimSequence;
 	int			nSeqLength;
 	int			nSeqPos;
 	int			nSeqRate;
 	BYTE		unobserved_48[76 - 72];
 	int			nAnimPos;
 	int			nAnimLength;
 	short			nAnimRate;
 	BYTE		bAnimEvent;
	BYTE		unobserved_4f[1];
 	struct UNITANIMREC	*ptAnimRecord;
 	BYTE		unobserved_60[104 - 96];
 	void		*hStats;
 	struct INVENTORY	*ptInventory;
 	DWORD		dwInteractId;
 	DWORD		dwInteractType;
 	BYTE		bInteract;
 	BYTE		unobserved_8d;
 	WORD		wEvent;
 	struct UNIT	*hEventUnit;
 	struct QUESTLINK	*pQuestLinks;
 	BYTE		bObjectFlags;
 	BYTE		unobserved_99[160 - 153];
 	struct GAME	*ptGame;
	BYTE		unobserved_84[144 - 132];
	struct SUNITEVENT	*ptEventHandlers;
 	DWORD		dwLinkedUnitType;
 	DWORD		dwLinkedUnitId;
 	DWORD		dwLastAttackerType;
 	DWORD		dwLastAttackerId;
 	void		*ptChatNode;
 	void		*ptSkills;
 	struct DAMAGEHOLD	*ptDamageHold;
 	DWORD		dwHitClass;
 	BYTE		unobserved_d4[216 - 212];
 	DWORD		dwDropItemCode;
 	BYTE		unobserved_dc[228 - 220];
 	DWORD		dwFlags0;
 	DWORD		dwFlags;
 	BYTE		unobserved_ec[240 - 236];
 	int			nTargetListNo;
 	DWORD		dwOperateTick;
 	BYTE		unobserved_f8[252 - 248];
 	struct EVENT	*hUnitEvents;
 	struct UNIT	*ptChangedNext;
 	struct UNIT	*ptListNext;
 	struct UNIT	*ptRoomNext;
 	struct UNITMSG	*ptMsgFirst;
 	struct UNITMSG	*ptMsgLast;
};
typedef struct UNIT UNIT, *PTUNIT, *HUNIT;

struct CLIENT;
struct GAMERECT
{
 	int		nX;
 	int		nY;
 	int		nWidth;
 	int		nHeight;
};
struct GAMEROOM
{
 	GAMERECT	tRect;
 	GAMERECT	tRect2;
 	BYTE		unobserved_20[44 - 32];
 	UNIT		*ptUnitFirst;
 	UNIT		*ptUnitChanged;
 	BYTE		unobserved_34[60 - 52];
 	D2SEED		tSeed;
 	BYTE		unobserved_44[72 - 68];
 	DWORD		dwFlags;
 	struct CLIENT	**phClients;
 	DWORD		nNumClients;
 	BYTE		unobserved_54[100 - 84];
 	BYTE		bRingIndex;
 	BYTE		unobserved_65[104 - 101];
 	DWORD		adwRing[4];
 	BYTE		unobserved_78[124 - 120];
 	struct GAMEROOM	*ptActNext;
};

struct BITBUFFER
{
 	BYTE		*pbData;
 	BYTE		unobserved_04[20 - 4];
};

struct PLRINTRO
{
 	BITBUFFER	*ptBits0;
 	BITBUFFER	*ptBits1;
};

struct ARENAUNIT
{
 	int		nScore;
 	DWORD		fSendScore;
};

#define PLR_TRAIL_POINTS	20
struct PLRTRAILPOINT
{
 	int		nX;
 	int		nY;
};
typedef struct PLRTRAILPOINT PLRTRAILPOINT;

struct PLRINFO
{
 	char		szName[16];
 	struct QUESTBITARRAY	*apQuestRecords[3];
 	WORD		*apwWaypoints[3];
 	BYTE		unobserved_028[52 - 40];
 	ARENAUNIT	*ptArenaUnit;
 	struct PLAYERLIST	*ptPlayerList;
 	BYTE		unobserved_934[2360 - 2356];
 	DWORD		dwPetId;
 	struct PLAYERPETS	*ptPets;
 	DWORD		dwPortalId;
 	BOOL		bBusy;
 	DWORD		dwTradeState;
 	DWORD		dwTradeMsgTick;
 	DWORD		dwTradeEndTick;
 	struct PLRTRADE	*hTrade;
 	PLRINTRO	*ptIntro[3];
 	DWORD		dwBoughtItemId;
 	DWORD		dwRightSkillId;
 	DWORD		dwLeftSkillId;
 	DWORD		dwRightItemIdx;
 	DWORD		dwLeftItemIdx;
 	DWORD		dwSwapRightSkillId;
 	DWORD		dwSwapLeftSkillId;
 	DWORD		dwSwapRightItemIdx;
 	DWORD		dwSwapLeftItemIdx;
 	BYTE		unobserved_988[2448 - 2440];
 	struct HPTRACK	*ptHpTrack;
 	struct CLIENT	*ptClient;
 	BYTE		bTrail;
 	BYTE		unobserved_999[2460 - 2457];
 	DWORD		dwTrailTick;
 	PLRTRAILPOINT	atTrail[PLR_TRAIL_POINTS];
 	PLRTRAILPOINT	tWarp;
	DWORD dwKeptCmdPending;
	int nKeptCmd;
	DWORD dwKeptTargetType;
	DWORD dwKeptTargetId;
	DWORD dwLastHostileTick;
	DWORD field_164;
	int nLastSpotFrame;
};
typedef struct PLRINFO PLRINFO, *PTPLRINFO;

struct ARENA
{
 	DWORD		dwLevelId;
 	DWORD		dwScoreType;
 	DWORD		dwFlags;
 	BYTE		bType;
 	BYTE		unobserved_09[3];
};

struct CLIENT;
typedef void (__fastcall *PFNLEAVEGAME)(DWORD *pdwDatabase, DWORD dwGameId, WORD wClass, DWORD dwLevel, __int64 nExperience, WORD wFlags, const char *pszName, BYTE *pbSummary, DWORD dwUnlock, DWORD dwUnused1, DWORD dwUnused2, const char *pszAccount, DWORD dwTokenResult, DWORD *pdwField158);
typedef void (__cdecl *PFNSERVERLOGMESSAGE)(int nLevel, const char *pszFormat, ...);
typedef void (__fastcall *PFNSAVEDATABASEGUILD)(const char *pszTag, const BYTE *pbData, int nLength);
struct WATCHERINFO
{
 	DWORD		adwStats[10];
 	char		szDescription[128];
 	DWORD		adwCounts[7];
 	DWORD		dwInfo0BC;
 	DWORD		dwInfo0C0;
 	DWORD		dwInfo0C4;
 	DWORD		dwInfo0C8;
 	WORD		wInfo0CC;
 	BYTE		abInfo0CE[20];
 	DWORD		dwCount5;
 	DWORD		adwField0C0New[8];
 	DWORD		dwField0E0New;
};
typedef void (__fastcall *PFNGETWATCHERINFO)(struct WATCHERINFO *ptInfo);
struct EVENTCALLBACKTABLE
{
 	void		*fpCloseGame;
 	PFNLEAVEGAME	fpLeaveGame;
 	void		*fpGetDatabaseCharacter;
 	void		*fpSaveDatabaseCharacter;
 	PFNSERVERLOGMESSAGE	fpServerLogMessage;
 	void		*fpEnterGame;
 	void		*fpFindPlayerToken;
 	PFNSAVEDATABASEGUILD	fpSaveDatabaseGuild;
 	void		*fpUnlockDatabaseCharacter;
 	void		*pfnGuildEvent;
 	void		*pfnReportPlayer;
 	void		*pfnLevelUp;
 	PFNGETWATCHERINFO	pfnGetWatcherInfo;
 	void		*fpNewDatabaseGame;
 	void		*fpRelockDatabaseCharacter;
 	void		*fpCommonHook;
 	void		*pfnUnknown40;
 	void		*pfnUnknown44;
};

#pragma pack(push, 1)
struct SAVEHEADER
{
 	DWORD		dwMagic;
 	DWORD		dwVersion;
 	char		szName[16];
 	DWORD		dwFlags;
 	WORD		wField1c;
 	WORD		wField1e;
 	WORD		wSize;
 	WORD		wClass;
 	WORD		wLevel;
 	BYTE		abComponentGfx[16];
 	BYTE		abComponentColors[16];
 	BYTE		abHotkeys[8][2];
 	BYTE		bLeftSkillId;
 	BYTE		bRightSkillId;
 	BYTE		bAct;
 	WORD		wGuildFlags;
 	DWORD		dwGuildTag;
 	char		szGuildName[28];
 	BYTE		abGuildEmblem[3];
 	DWORD		dwSeed;
};
#pragma pack(pop)

#pragma pack(push, 1)
struct CLIENTSUMMARY
{
 	BYTE		abField00[2];
 	BYTE		abGfx[16];
 	BYTE		bClass;
 	BYTE		abColors[16];
 	BYTE		bLevel;
 	BYTE		abFlags[2];
 	BYTE		abGuildFlags[2];
 	BYTE		abGuildEmblem[3];
 	DWORD		dwGuildTag;
};
#pragma pack(pop)

#pragma pack(push, 1)
struct SRVPACKETCREATE
{
 	BYTE		bCmd;
 	char		szGameName[16];
 	BYTE		bGameType;
 	BYTE		bClass;
 	BYTE		bArenaType;
 	BYTE		bDifficulty;
 	char		szPlrName[16];
 	WORD		wArena;
 	DWORD		dwFlags;
 	BYTE		bField2b;
 	BYTE		bField2c;
 	BYTE		bLocale;
};
struct SRVPACKETJOIN
{
 	BYTE		bCmd;
 	DWORD		dwToken;
 	WORD		wGameId;
 	BYTE		bClass;
 	DWORD		dwVersion;
 	BYTE		bLocale;
 	char		szName[16];
};
struct SRVPACKET6
{
 	BYTE		bCmd;
 	DWORD		dwTick;
 	DWORD		dwDelay;
};
struct SRVPACKET5
{
 	BYTE		bCmd;
 	BYTE		bLength;
 	DWORD		dwTotalSize;
 	BYTE		abData[1];
};
union SRVPACKET
{
	BYTE			bCmd;
	SRVPACKETCREATE	tCreate;
	SRVPACKETJOIN	tJoin;
	SRVPACKET5		t5;
	SRVPACKET6		t6;
};
struct SRVMSG
{
 	DWORD		dwClientId;
 	SRVPACKET	uPacket;
};
#pragma pack(pop)

#pragma pack(push, 1)
struct CLIENTNEARUNIT
{
 	BYTE		bType;
 	DWORD		dwUnitId;
 	WORD		wX;
 	WORD		wY;
};
#pragma pack(pop)

struct CLIENTNODE178
{
 	int			nUsed;
 	BYTE		abData[512];
 	struct CLIENTNODE178	*ptNext;
};

struct CLIENTSENTSTATS
{
 	int			nCount;
 	WORD		wLife;
 	WORD		wMana;
 	WORD		wStamina;
 	BYTE		bLifeRegen;
 	BYTE		bManaRegen;
 	WORD		wX;
 	WORD		wY;
 	WORD		wDeltaX;
 	WORD		wDeltaY;
 	DWORD		dwGold;
 	DWORD		dwExperience;
};

#pragma pack(push, 1)
struct CLIENTHOTKEY
{
 	short		nSkill;
 	BYTE		bHand;
 	BYTE		unobserved_03;
 	DWORD		dwItemId;
};
struct CLIENT
{
 	DWORD		dwClientId;
 	DWORD		dwState;
 	BYTE		bClass;
 	BYTE		unobserved_09;
 	WORD		wFlags;
 	BYTE		bCharTemplate;
 	char		szName[16];
 	char		szAccount[64];
 	BYTE		unobserved_05d[3];
 	DWORD		dwTokenResult;
 	DWORD		unobserved_064;
 	DWORD		dwDatabase;
 	union
		{
			BYTE		abSummary[256];
			CLIENTSUMMARY	tSummary;
		}		uSummary;
 	DWORD		dwUnitType;
 	DWORD		dwUnitId;
 	UNIT		*hPlayerUnit;
 	DWORD		dwDataRequested;
 	BYTE		*pbBuffer;
 	int			nOpenSize;
 	DWORD		dwSendDelay;
 	DWORD		dwBufferSent;
 	DWORD		dwChecksum;
 	DWORD		adwField158New[2];
 	DWORD		dwField150Type;
 	DWORD		dwField150Id;
 	DWORD		dwSentLife;
 	DWORD		dwSentMaxLife;
 	struct GAME	*ptGame;
 	BYTE		bAct;
 	BYTE		bSaveAct;
 	BYTE		unobserved_166[2];
 	DWORD		dwUpdateFrames;
 	struct GAMEROOM	*hRoom;
 	DWORD		dwQueueHead;
 	DWORD		dwQueueTail;
 	CLIENTNODE178	*ptFreeNodes;
 	int			nSendErrors;
 	DWORD		unobserved_180;
 	CLIENTNEARUNIT	atNear[55];
 	BYTE		unobserved_36f;
 	DWORD		nNear;
 	DWORD		adwField380New[5];
 	DWORD		dwFlags;
 	DWORD		dwTick;
 	CLIENTHOTKEY	atHotkeys[16];
 	BYTE		bWeaponSwitch;
 	BYTE		unobserved_405;
 	WORD		wGuildFlags;
 	DWORD		dwGuildTag;
 	char		szGuildName[28];
 	BYTE		abGuildEmblem[3];
 	BYTE		unobserved_42b;
 	DWORD		dwField42cNew;
 	DWORD		dwSaveField2c;
 	CLIENTSENTSTATS	tSent;
 	struct CLIENT	*ptNextInGame;
 	struct CLIENT	*ptSrvNext;
 	struct CLIENT	*ptSrvByNameNext;
 	DWORD		adwPing[16];
 	DWORD		unobserved_4f4;
 	__int64		nPingAverage;
 	DWORD		nPings;
 	int		nExpLoss;
 	DWORD		dwLocale;
 	BOOL		fLoadComplete;
};
#pragma pack(pop)
typedef struct CLIENT CLIENT, *PTCLIENT;

#define CLIENT_NUMBUCKETS	256
typedef CLIENT *CLIENTBUCKETS[CLIENT_NUMBUCKETS];

#define TASK_PROCESSGAME	0

struct TASK
{
 	DWORD		dwTime;
 	DWORD		eType;
 	DWORD		dwGameId;
 	LINK		tLink;
};
typedef struct TASK TASK;

#define MAX_UNIQUE_ITEMS	4096

struct GAME : TSHashObject<GAME, HASHKEY_NONE>
{
 	CRITICAL_SECTION	*_ptLock;
 	D2POOLSYSTEM	*pMemPool;
 	DWORD		dwDatabase;
 	DWORD		field_20;
 	WORD		wGameId;
 	char		szGameName[16];
 	char		szField36[16];
 	char		szField46New[32];
 	BYTE		bGameType;
 	BYTE		bField47;
 	BYTE		bField48;
 	BYTE		bDifficultyLevel;
 	BYTE		bField4a;
 	BYTE		unobserved_04b;
 	BOOL		fExpansion;
 	BOOL		fLadder;
 	WORD		wField50New;
 	BYTE		unobserved_07a[2];
 	DWORD		dwSeed;
 	DWORD		dwObjRegionSeed;
 	DWORD		dwSeedFixed;
 	CLIENT		*ptClientList;
 	int			nNumClients;
 	DWORD		adwUnitIds[6];
 	int			nFrame;
 	DWORD		dwFramesPerSecond;
 	DWORD		dwFrames;
 	DWORD		dwSecondTick;
 	void		*hEvents;
 	struct ACT	*ptAct[NUM_ACTS];
 	D2SEED		tSeed;
 	struct INACTIVENODE	*ptInactive[NUM_ACTS];
 	DWORD		dwMonRegionSeed;
 	struct MONREGION	*aptMonRegions[1024];
 	struct OBJREGION	*ptObjRegion;
 	struct QUESTHEAD	*pQuestHead;
  	struct TARGET	*aptTargetList[10];
 	UNIT		*pUnitList[5][128];
 	UNIT		*ptRoomTileList;
 	DWORD		adwUniqueItems[MAX_UNIQUE_ITEMS / 32];
 	struct SUNITPROXY	*ptProxy;
 	ARENA		*ptArena;
 	struct PARTYSYSTEM	*hParty;
 	BYTE		abSuperUniques[64];
 	DWORD		adwStats[18];
  	DWORD		dwRateTick;
 	DWORD		dwRate;
 	DWORD		dwEmptyTick;
 	DWORD		dwMessageTick;
 	TASK		tTask;
 	DWORD		dwAbendTest;
};
typedef struct GAME GAME, *PTGAME;

struct ACT
{
 	BYTE		unobserved_00[32];
 	DWORD		dwRoomsAdded;
 	DWORD		dwRoomNodesAdded;
 	DWORD		dwUnitsChanged;
 	BYTE		unobserved_2c[48 - 44];
};
typedef struct ACT ACT, *PTACT;

struct HPTRACK
{
 	DWORD		dwUnitId;
 	int			nLife;
 	int			nLevelId;
 	BYTE		bSkipped;
 	BYTE		unobserved_0d[3];
 	struct HPTRACK	*ptNext;
};

typedef TSExportTableSync<GAME, HASHKEY_NONE> GAMEDATATBL;

typedef void (__fastcall *PFNCLOSEGAME)(DWORD dwGameId, DWORD dwProduct, DWORD nPlayers, DWORD dwSeconds);
typedef void (__fastcall *PFNGETDATABASECHARACTER)(DWORD *pdwDatabase, char *szName, DWORD dwClientId, char *szAccount);
typedef void (__fastcall *PFNSAVEDATABASECHARACTER)(DWORD *pdwDatabase, const char *pszName, const char *pszAccount, BYTE *pbData, int nLength, DWORD dwTokenResult);
typedef void (__fastcall *PFNENTERGAME)(DWORD dwGameId, char *szName, WORD wClass, DWORD dwLevel, WORD wFlags);
typedef BOOL (__fastcall *PFNFINDPLAYERTOKEN)(char *szName, DWORD dwToken, WORD wGameId, char *szAccount, DWORD *pdwResult);
typedef void (__fastcall *PFNUNLOCKDATABASECHARACTER)(DWORD *pdwDatabase, char *szName, char *szAccount);
typedef DWORD (__fastcall *PFNNEWDATABASEGAME)(void);
typedef void (__fastcall *PFNCALLBACK28)(char *szName, WORD wClass, DWORD dwLevel, __int64 nExperience, DWORD dwFlags, DWORD *pdwField158);

#pragma pack(push, 1)
struct GAMEPLAYERMSG
{
 	BYTE		bCmd;
 	BYTE		bEvent;
 	BYTE		bColor;
 	DWORD		dwArg;
 	BYTE		bSubKind;
 	BYTE		bPlayerName[16];
	union
	{
		char	szAccount[16];
		WORD	wSuperUnique;
	};
};
#pragma pack(pop)

#pragma pack(push, 1)
struct GAMEDATAPIECE
{
 	BYTE		bCmd;
 	BYTE		bLength;
 	BYTE		bFirst;
 	DWORD		dwTotal;
 	BYTE		abData[256];
};
#pragma pack(pop)

struct GAMEINFO
{
 	DWORD		dwGameId;
 	DWORD		dwSeed;
 	int			nNumClients;
 	int			anUnits[5];
 	BYTE		unobserved_20[8];
 	DWORD		dwNextPlayerId;
 	DWORD		adwField2c[5];
 	DWORD		adwPercent[5];
 	DWORD		dwStatBase;
 	int			nFrames100;
 	DWORD		dwMinutes;
 	DWORD		dwFramesPerSecond;
 	char		szGameName[16];
 	char		szField36[16];
 	char		szField84New[32];
 	BYTE		bField47;
 	BYTE		bField48;
 	BYTE		bField4a;
 	BYTE		unobserved_87;
 	DWORD		dwArenaFlags;
 	D2POOLSYSTEM	*pMemPool;
};

struct GAMEUNITINFO
{
 	DWORD		eType;
 	DWORD		dwClassId;
 	DWORD		dwUnitId;
 	DWORD		dwMode;
 	DWORD		dwX;
 	DWORD		dwY;
 	DWORD		dwLinkedUnitType;
 	DWORD		dwLinkedUnitId;
 	BYTE		unobserved_20[36 - 32];
 	char		szDesc[16];
};

struct GAMEUNITCLASS
{
 	DWORD		dwClassId;
 	int			nCount;
 	DWORD		field_08;
 	char		szDesc[128];
 	struct GAMEUNITCLASS	*ptNext;
};

struct GAMECENSUS
{
 	int			nGames;
 	int			nMonsters;
 	int			field_08;
 	int			nPlayers;
};

#define ITEM_CMDFLAG_SETHANDITEM	1048576

struct GAMECOORD
{
 	DWORD		dwX;
 	DWORD		dwY;
};

struct MONSTERUNIQUE;
struct MONSTERDATA
{
 	struct MONSTATS	*ptMonStats;
	BYTE abComponentVariations[16];
	WORD wNameSeed;
	WORD wTypeFlags;
	int nBurstFrame;
	BYTE abUniqueMods[9];
	BYTE unobserved_25;
	WORD wSuperUnique;
 	struct AIGENERAL	*ptAi;
 	struct MONMODEDATA	*ptModeData;
 	struct THREATNODE	**pptThreats;
 	DWORD		dwTargetCmdArg;
 	int			eTargetCmd;
 	HPTRACK		tHpTrack;
	struct DRLGLOGICNODE *ptArea;
	int nPrevMode;
	int nLevelId;
	WORD wFlags5c;
	BYTE unobserved_5e[2];
};
typedef struct MONSTERDATA MONSTERDATA;

struct ITEMSTATSDATATBLDESC
{
 	int			nSize;
 	ITEMSTXT	*ptItemStats;
 	ITEMSTXT	*ptWeaponsStart;
 	int			nWeapons;
 	ITEMSTXT	*ptArmorStart;
 	int			nArmor;
 	ITEMSTXT	*ptMiscStart;
 	int			nMisc;
};

struct RAREITEMMODSDATATBLDESC
{
 	int			nSize;
 	RAREAFFIXTXT	*ptItemMods;
 	RAREAFFIXTXT	*ptSuffixes;
 	RAREAFFIXTXT	*ptPrefixes;
};

struct QUALITYITEMSTXT;
struct HIQUALITYITEMMODSDATATBLDESC
{
 	int			nSize;
 	struct QUALITYITEMSTXT	*ptItemMods;
};
struct LOWQUALITYITEMMODSDATATBLDESC
{
 	int			nSize;
 	void		*ptItemMods;
};

struct BOOKITEMMODSDATATBLDESC
{
 	DWORD		nSize;
 	BOOKSTXT	*ptItemMods;
};

struct COLPOINT
{
 	int			nX;
 	int			nY;
};

struct ITEMCREATE
{
 	UNIT		*hSpawner;
 	D2SEED		*ptSeed;
 	GAME		*ptGame;
 	int			nLevel;
 	DWORD		field_10;
 	DWORD		dwClassId;
 	DWORD		dwMode;
 	int			nX;
 	int			nY;
 	GAMEROOM	*hRoom;
 	WORD		wCreateFlags;
 	WORD		wVersion;
 	DWORD		dwRecreate;
 	DWORD		dwQuality;
 	int			nQuantity;
 	int			nDurability;
 	int			nMaxDurability;
 	DWORD		dwFileIndex;
 	DWORD		dwFlags;
 	DWORD		dwSeed;
 	DWORD		dwItemSeed;
 	BYTE		bEarLevel;
 	int			nForceQuantity;
 	char		szName[16];
 	int			anPrefix[3];
 	int			anSuffix[3];
 	DWORD		dwRollFlags;
};
typedef struct ITEMCREATE ITEMCREATE;

typedef void (__fastcall *PFNMISSILEMODIFY)(UNIT *hMissile, DWORD dwArg);
struct MISSILECREATE
{
 	DWORD		dwFlags;
 	UNIT		*hSource;
 	UNIT		*hSpawnLocation;
 	UNIT		*hTarget;
 	int			eMissile;
 	int			nX;
 	int			nY;
 	int			nDX;
 	int			nDY;
 	DWORD		field_24;
 	int			nVelocity;
 	int			nSkill;
 	int			nLevel;
 	int			nSubLoops;
 	DWORD		field_34;
 	DWORD		field_38;
 	int			nRangeDec;
 	int			nActivate;
 	int			nToHit;
 	int			nRange;
 	DWORD		dwField4cNew;
 	PFNMISSILEMODIFY	pfnModify;
 	DWORD		dwModifyArg;
};
typedef struct MISSILECREATE MISSILECREATE;

struct MISSILECOLLIDE
{
 	GAME		*ptGame;
 	UNIT		*hMissile;
 	UNIT		*hOwner;
 	MISSILESTXT	*ptTxt;
};
typedef struct MISSILECOLLIDE MISSILECOLLIDE;
typedef BOOL (__fastcall *PFNMISSILECOLLIDE)(UNIT *hUnit, MISSILECOLLIDE *ptArg);

struct DAMAGE
{
 	DWORD		dwFlags0;
 	WORD		wFlags;
 	BYTE		unobserved_06[2];
 	int			nPhysicalDamage;
 	DWORD		dwDamagePercent;
 	int			nFireDamage;
 	int			nBurnDamage;
 	int			nBurnLength;
 	int			nLightningDamage;
 	int			nMagicDamage;
 	int			nColdDamage;
 	int			nPoisonDamage;
 	int			nPoisonLength;
 	int			nColdLength;
 	int			nFreezeLength;
 	int			nLifeDrain;
 	int			nManaDrain;
 	int			nStaminaDrain;
 	int			nStunLength;
 	int			nAbsorbLife;
 	int			nTotalDamage;
 	BYTE		unobserved_48[76 - 72];
 	int			nStat327;
 	DWORD		dwField58New;
 	DWORD		dwWeaponId;
 	DWORD		dwHitClass;
 	BYTE		bFixedHitClass;
 	BYTE		bConvType;
 	BYTE		unobserved_66[2];
 	int			nConvPercent;
 	int			nOverlayId;
};
typedef struct DAMAGE DAMAGE;

struct MISSILEMODECHART
{
 	PFNMISSILECOLLIDE	pfnUnitTest;
 	DWORD		dwPattern;
};
typedef struct MISSILEMODECHART MISSILEMODECHART;

struct PATHPOINT
{
 	WORD		wX;
 	WORD		wY;
};

struct UNITFINDARGS
{
 	DWORD		dwFlags;
 	DWORD		field_04;
 	UNIT		*hExcluded;
 	int			nX;
 	int			nY;
 	int			nDistance;
 	int			nMaxMatches;
 	int			nMatches;
 	void		*pFieldPair;
 	void		*pfnFind;
 	BYTE		unobserved_28[56 - 40];
};
struct UNITFINDDATA
{
 	void		*pPool;
 	UNIT		**phUnitsArray;
 	void		*hRoom;
 	void		*pfnUnitTest;
 	DWORD		dwData;
 	DWORD		dwFlags;
 	int			nNumUnits;
 	DWORD		nMaxUnits;
 	int			nX;
 	int			nY;
 	int			nRadius;
};

struct SKILLFINDTARGET
{
 	DWORD		dwFlags;
 	UNIT		*hUnit;
 	DWORD		dwUnitId;
 	DWORD		field_0c;
 	DWORD		dwCollisionMask;
 	int			nRange;
 	int			nX;
 	int			nY;
};

struct SKILLSUMMON
{
 	DWORD		dwFlags;
 	UNIT		*hOwner;
 	DWORD		dwClassId;
 	DWORD		dwAiKind;
 	DWORD		dwMode;
 	int			nX;
 	int			nY;
 	DWORD		dwPetType;
 	int			nMaxPets;
};

struct SKILLNODE
{
 	BYTE		unobserved_00[56];
 	int			nCharges;
};
typedef struct SKILLNODE SKILLNODE;

struct SKILLSTATE
{
 	UNIT		*hSource;
 	UNIT		*hTarget;
 	int			nSkill;
 	int			nLevel;
 	int			nDuration;
 	DWORD		dwStatId;
 	int			nStatValue;
 	DWORD		dwState;
 	PFNSTATLISTREMOVED		pfnRemove;
};

struct OBJOPERATE
{
 	GAME		*ptGame;
 	UNIT		*hObject;
 	UNIT		*hPlayer;
 	D2SEED		*ptSeed;
 	DWORD		dwClassId;
};

struct MONSTERREGIONREF
{
 	DWORD		dwPrevMode;
 	DWORD		dwLevelId;
 	DWORD		dwFlags;
};
typedef struct MONSTERREGIONREF MONSTERREGIONREF;

struct MONMODECHANGE
{
 	int			eMode;
 	UNIT		*hUnit;
 	UNIT		*hTarget;
 	int			nX;
 	int			nY;
 	BYTE		bDirection;
 	BYTE		bPathType;
 	BYTE		unobserved_16[2];
 	DWORD		nVelocity;
 	BYTE		bDistMax;
 	BYTE		unobserved_1d[3];
};
typedef struct MONMODECHANGE MONMODECHANGE;

struct MONSTERSCALE
{
 	int			nLifePlayers;
 	int			nExpPlayers;
 	int			nSkillBonus;
 	int			nDifficulty;
 	int			nPlayers;
};

struct MONSTERLEVELSTATS
{
	int nMinHP;
	int nMaxHP;
	int nAC;
	int nTH;
	int nExp;
	int nA1MinD;
	int nA1MaxD;
	int nA2MinD;
	int nA2MaxD;
	int nS1MinD;
	int nS1MaxD;
	int nElMinD;
	int nElMaxD;
	int nElDur;
};
typedef struct MONSTERLEVELSTATS MONSTERLEVELSTATS;

struct MONPOPSLOT
{
 	short		nClass;
 	BYTE		bRarity;
 	BYTE		bNumSets;
 	BYTE		abVariations[3][16];
};
typedef struct MONPOPSLOT MONPOPSLOT;

struct THREATNODE
{
 	UNIT		*hUnit;
 	int			nState;
 	struct THREATNODE	*ptNext;
};
typedef struct THREATNODE THREATNODE;

struct MONMODEDATA
{
 	BYTE		field_00;
 	BYTE		field_01;
 	BYTE		unobserved_02[2];
 	DWORD		dwTargetUnit;
 	DWORD		dwTargetX;
 	DWORD		dwTargetY;
 	DWORD		nVelocity;
 	int			nPathStat;
 	DWORD		dwPathTypeNext;
 	DWORD		nVelocityNext;
 	BYTE		bDistMaxNext;
 	BYTE		unobserved_21[3];
};
typedef struct MONMODEDATA MONMODEDATA;

struct MONREGION
{
 	BYTE		bAct;
 	BYTE		unobserved_01[3];
 	DWORD		dwRoomsPopulated;
 	DWORD		dwRoomsWithMonsters;
 	int			nRooms;
 	BYTE		bNumLevelSlots;
 	BYTE		bRarity;
 	BYTE		bNumSpawnSlots;
 	BYTE		unobserved_13;
 	MONPOPSLOT	atSlots[13];
 	DWORD		dwMonDen;
 	BYTE		bMonUMin;
 	BYTE		bMonUMax;
 	BYTE		bMonWndr;
 	BYTE		unobserved_2bf;
 	int			nLevelId;
 	int			nCritters;
 	int			nUniques;
 	int			nMonsters;
 	int			nMonstersKilled;
 	int			nTrapRoll;
 	BYTE		bQuest;
 	BYTE		unobserved_2d9[3];
 	int			nMonLvl;
 	int			nMonLvl2;
};
typedef struct MONREGION MONREGION;

struct FORMATIONPOINT
{
 	int			nX;
 	int			nY;
 	int			nKind;
};
typedef struct FORMATIONPOINT FORMATIONPOINT;

struct MONSPAWNCTX
{
 	GAME		*ptGame;
 	GAMEROOM	*hRoom;
 	struct DRLGLOGICNODE	*ptArea;
 	int			nClass;
 	DWORD		dwMode;
 	DWORD		dwUnitId;
 	int			nX;
 	int			nY;
 	int			nRadius;
 	WORD		wFlags;
 	BYTE		unobserved_26[2];
};
typedef struct MONSPAWNCTX MONSPAWNCTX;

struct OBJECTDATA
{
 	OBJECTSTXT	*ptTypeData;
 	BYTE		bKind;
 	BYTE		bFlags;
 	BYTE		unobserved_06[2];
 	void		*pShrineData;
 	DWORD		dwShrineUser;
 	BYTE		unobserved_10[24 - 16];
 	int			nTargetX;
 	int			nTargetY;
 	int			nLinkedX;
 	int			nLinkedY;
 	BYTE		unobserved_28[56 - 40];
};
typedef struct OBJECTDATA OBJECTDATA;

struct OBJLINKNODE
{
 	DWORD		dwUnitId;
 	struct OBJLINKNODE	*ptNext;
};
typedef struct OBJLINKNODE OBJLINKNODE;
struct OBJLINKS
{
 	OBJLINKNODE	*ptFirst;
 	int			nValue;
};
typedef struct OBJLINKS OBJLINKS;

#define OBJRGN_NUM_LEVELS	1024

struct SHRINEPOP
{
 	int			NumShrineSubTypes[8];
 	int			*apnShrineIds[8];
};
typedef struct SHRINEPOP SHRINEPOP;

struct OBJRGNSPOT
{
 	int			nX;
 	int			nY;
};
typedef struct OBJRGNSPOT OBJRGNSPOT;

struct OBJRGNLEVEL
{
 	BYTE		bAct;
 	BYTE		unobserved_01[3];
 	int			nRoomsPopulated;
 	int			nRooms;
 	int			field_0c;
 	int			nHealthShrines;
 	int			nSpots2;
 	int			nSpots;
 	int			nMonClass;
 	OBJRGNSPOT	atSpots[4];
 	OBJRGNSPOT	atSpots2[10];
};
typedef struct OBJRGNLEVEL OBJRGNLEVEL;

struct OBJRGNNODE
{
 	GAMEROOM	*hRoom;
 	int			nX;
 	int			nY;
 	struct OBJRGNNODE	*ptNext;
};
typedef struct OBJRGNNODE OBJRGNNODE;

struct OBJREGION
{
 	D2SEED		tSeed;
 	SHRINEPOP	tShrinePop;
 	OBJRGNLEVEL	*ptLevels[OBJRGN_NUM_LEVELS];
 	WORD		awTypes[100];
 	OBJRGNNODE	*ptNodes;
};
typedef struct OBJREGION OBJREGION;

struct OBJINIT
{
 	GAME		*ptGame;
 	UNIT		*hObject;
 	GAMEROOM	*hRoom;
 	D2SEED		*ptSeed;
 	struct OBJECTSTXT	*ptTypeData;
 	int			nX;
 	int			nY;
};
typedef struct OBJINIT OBJINIT;

struct INITITEM
{
 	DWORD		dwCode;
 	BYTE		bLoc;
 	BYTE		bCount;
 	BYTE		unobserved_06[2];
};
typedef struct INITITEM INITITEM;

#define NUM_PET_TYPES		(sgptDataTables->nNumPetTypes)

struct PETDATA
{
 	DWORD		dwSeed;
 	DWORD		dwHireId;
 	DWORD		dwField08New;
};
typedef struct PETDATA PETDATA;

struct PETNODE
{
 	DWORD		dwField00New;
 	DWORD		dwUnitId;
 	PETDATA		tData;
 	struct PETNODE	*ptNext;
};
typedef struct PETNODE PETNODE;

struct PETSET
{
 	PETNODE		*ptHead;
 	int			nCurrent;
 	int			nMax;
};
typedef struct PETSET PETSET;

struct PLAYERPETS
{
 	PETSET		*ptSets;
};
typedef struct PLAYERPETS PLAYERPETS;

#pragma pack(push, 1)
struct ITEMSAVE
{
 	BYTE		bLocation;
 	BYTE		bNumItemsAttached;
 	int			nLevelId;
 	DWORD		nId;
 	BYTE		bMode;
 	BYTE		bSpecMods;
 	DWORD		nValue;
 	DWORD		dwDurability;
 	DWORD		dwMaxDurability;
 	DWORD		dwX;
 	DWORD		dwY;
 	int			nModClass;
 	DWORD		dwFlags;
 	DWORD		dwInitSeed;
 	DWORD		dwItemSeed;
 	BYTE		bPage;
 	BYTE		bEarLevel;
 	char		szPlayerName[16];
 	WORD		wVersion;
 	DWORD		dwItemCode;
};
#pragma pack(pop)
typedef struct ITEMSAVE ITEMSAVE;

struct ITEMSAVELIST
{
 	ITEMSAVE	atItem[22752 / 72];
 	BYTE		unobserved_58e0[22800 - 22752];
 	int			nCount;
};
typedef struct ITEMSAVELIST ITEMSAVELIST;

struct PLRTRADEITEM
{
 	DWORD		dwItemId;
 	DWORD		dwCopyId;
 	struct PLRTRADEITEM	*pNext;
};
typedef struct PLRTRADEITEM PLRTRADEITEM;
struct PLRTRADE
{
 	int			nSaveLen;
 	BYTE		*pbData;
 	PLRTRADEITEM	*ptItems;
 	DWORD		dwGoldOffered;
 	DWORD		dwStartGold;
 	DWORD		dwChangeTick;
};
typedef struct PLRTRADE PLRTRADE;

#define MAX_QUEST_STATUS	41

#define QUESTCALLBACK_CHANGEDLEVEL				3
#define QUESTCALLBACK_PLAYERDROPPEDWITHQUESTITEM	9
#define QUESTCALLBACK_PLAYERSTARTEDGAME			13
#define QUESTCALLBACK_PLAYERJOINEDGAME			14
#define NUM_QUESTCALLBACKS		15

struct QUEST;

struct QUESTPARAM
{
 	GAME		*ptGame;
 	int			eCallback;
 	UNIT		*hEventUnit;
 	UNIT		*hPlayer;
 	DWORD		field_10;
	union
	{
		void	*pTextList;
		DWORD	dwLevelOld;
		DWORD	dwNpcClass;
	};
	union
	{
		DWORD	dwLevelNew;
		DWORD	dwMessage;
	};
};
typedef struct QUESTPARAM QUESTPARAM;

typedef void (__fastcall *PFNQUESTCALLBACK)(struct QUEST *pQuest, QUESTPARAM *pqParam);
typedef BYTE (__fastcall *PFNQUESTSTATUSFILTER)(struct QUEST *pQuest, UNIT *hPlayer, void *pGameRecord, void *pPlayerRecord, BYTE *pbStatus);
typedef BYTE (__fastcall *PFNQUESTACTIVEFILTER)(struct QUEST *pQuest, int nNpcClass, UNIT *hPlayer, void *pPlayerRecord, DWORD dwUnused);
typedef BYTE (__fastcall *PFNQUESTSEQUENCE)(struct QUEST *pQuest);
typedef BYTE (__fastcall *PFNQUESTTIMER)(GAME *ptGame, struct QUEST *pQuest);
typedef void (__fastcall *PFNQUESTINIT)(struct QUEST *pQuest);

typedef BOOL (__fastcall *PFNSUNITITERATE)(GAME *ptGame, UNIT *hUnit, void *pArg);

struct QUESTNPCENTRY
{
 	int			nNpcClass;
 	WORD		wArg;
 	BYTE		unobserved_06[2];
 	DWORD		dwFlag;
};
struct QUESTNPCTABLE
{
 	struct QUESTNPCENTRY	tEntry[16];
 	int			nCount;
};
typedef struct QUESTNPCTABLE QUESTNPCTABLE;

struct QUESTPLAYERS
{
 	DWORD		adwUnitIds[32];
 	WORD		wCount;
 	BYTE		unobserved_82[2];
};
typedef struct QUESTPLAYERS QUESTPLAYERS;

struct QUEST
{
 	int			Id;
 	GAME		*ptGame;
 	BYTE		bAct;
 	BYTE		bActive;
 	BYTE		bCallbacksEnabled;
 	BYTE		bStatus;
 	BYTE		bState;
 	BYTE		bDoneStateMin;
 	BYTE		unobserved_0e[2];
 	DWORD		dwNextQuestId;
 	BYTE		bStatusFlags;
 	BYTE		unobserved_15[3];
 	void		*pQuestRecord;
 	QUESTPLAYERS	tPlayers;
 	PFNQUESTCALLBACK	pCallback[NUM_QUESTCALLBACKS];
 	const QUESTNPCTABLE	*ptNpcTables;
 	int			eFilter;
 	PFNQUESTSTATUSFILTER	pStatusFilter;
 	PFNQUESTACTIVEFILTER	pActiveFilter;
 	PFNQUESTSEQUENCE	pSequence;
 	struct QUEST	*pNext;
};
typedef struct QUEST QUEST;

struct QUESTLINK
{
 	QUEST		*pQuest;
 	struct QUESTLINK	*pNext;
};
typedef struct QUESTLINK QUESTLINK;
struct QUESTTIMER
{
 	PFNQUESTTIMER	pCallback;
 	QUEST		*pQuest;
 	DWORD		dwDue;
 	DWORD		dwInterval;
 	struct QUESTTIMER	*pNext;
};
typedef struct QUESTTIMER QUESTTIMER;
struct QUESTHEAD
{
 	QUEST		*pQuestList;
 	BOOL		bExecuting;
 	BOOL		bPickedSet;
 	void		*pQuestRecord;
 	QUESTTIMER	*pTimers;
 	DWORD		dwTick;
 	D2SEED		tSeed;
 	BYTE		bTrigger;
 	BYTE		unobserved_21[3];
};
typedef struct QUESTHEAD QUESTHEAD;

struct AICOMMAND
{
 	struct AICOMMAND	*ptNext;
 	struct AICOMMAND	*ptPrev;
 	int			nCommand;
 	int			nArg1;
 	int			nArg2;
 	int			nArg3;
 	int			nArg4;
};
typedef struct AICOMMAND AICOMMAND;

struct A2Q2RECORD
{
 	BYTE		unobserved_00[20];
 	int			nDropCount;
 	int			nShaftCount;
 	int			nStaffCount;
 	int			nCubeCount;
 	int			nAmuletCount;
 	BYTE		bShaftDropped;
 	BYTE		bCubeDropped;
 	BYTE		bStaffMade;
 	BYTE		bMissingReported;
 	DWORD		dwStaffMakerId;
};
typedef struct A2Q2RECORD A2Q2RECORD;

struct A2Q6RECORD
{
 	BYTE		field_00;
 	BYTE		bDurielKilled;
 	BYTE		field_02;
 	BYTE		bPortalTimerPending;
 	BYTE		bOrificePresent;
 	BYTE		bTyraelDoorPresent;
 	BYTE		bRecordedObjectPresent;
 	BYTE		unobserved_07;
 	BYTE		bStatus1Pending;
 	BYTE		bStatus4Pending;
 	BYTE		bStatus6Pending;
 	BYTE		bObjectsFound;
 	BYTE		bQuest10Finished;
 	BYTE		bOpenPending;
 	BYTE		bStaffPlaced;
 	BYTE		bTownPortalOpened;
 	BYTE		bForcedStatus;
 	BYTE		unobserved_11[3];
 	int			nForcedStatus;
 	DWORD		dwTyraelDoorMode;
 	DWORD		field_1c;
 	DWORD		dwOrificeId;
 	BYTE		unobserved_24[4];
 	DWORD		dwRecordedObjectId;
 	DWORD		dwTyraelDoorId;
 	BYTE		unobserved_30[4];
 	DWORD		dwDrawnLevelId;
 	BYTE		bClassesFilled;
 	BYTE		unobserved_39;
 	WORD		wClassIndex;
 	BYTE		bPortalSpotWanted;
 	BYTE		bFinishedPlayerSeen;
 	BYTE		unobserved_3e[2];
 	UNIT		*hTyrael;
 	BYTE		bPlayerNear;
 	BYTE		unobserved_45[3];
 	DWORD		adwClasses[6];
 	GAMEROOM	*hDurielRoom;
 	DWORD		dwField64New;
};
typedef struct A2Q6RECORD A2Q6RECORD;

struct A2Q3RECORD
{
 	BYTE		unobserved_00;
 	BYTE		bTimerPending;
 	BYTE		bAltCycleOn;
 	BYTE		bAltCyclePending;
 	BYTE		bObjectOperated;
 	BYTE		bObjectKnown;
 	BYTE		field_06;
 	BYTE		unobserved_07;
 	DWORD		dwObjectMode;
 	DWORD		dwObjectId;
 	struct GAMEROOM	*hObjectRoom;
 	QUESTPLAYERS	tPlayers;
 	DWORD		dwObjectLevelId;
 	int			nDropCount;
};
typedef struct A2Q3RECORD A2Q3RECORD;
struct A2Q4RECORD
{
 	BYTE		field_00;
 	BYTE		field_01;
 	BYTE		field_02;
 	BYTE		field_03;
 	BYTE		bStatus2Pending;
 	BYTE		unobserved_05[3];
 	GAMEROOM	*hTomeRoom;
 	BYTE		bFirstJerhynOut;
 	BYTE		bJerhynSpawned;
 	BYTE		bBlockerMode2Set;
 	BYTE		bJerhynArrived;
 	BYTE		bArrivalTaken;
 	BYTE		bBlockerCreated;
 	BYTE		bQuest13State1Seen;
 	BYTE		bJerhynWalking;
 	BYTE		bJerhynPlaced;
 	BYTE		bJerhynSpawnSpotSet;
 	BYTE		bPortalToLevel46Opened;
 	BYTE		unobserved_17;
 	BYTE		bKaelanSpotSet;
 	BYTE		bKaelanWalking;
 	BYTE		bPlayerNear;
 	BYTE		unobserved_1b;
 	DWORD		dwNearPlayerId;
 	int			nBlockerX;
 	int			nBlockerY;
 	int			nJerhynSpawnX;
 	int			nJerhynSpawnY;
 	GAMECOORD	tKaelanSpot;
 	DWORD		dwBlockerId;
 	DWORD		dwFirstJerhynId;
 	WORD		wBlockerMode;
 	WORD		wArcanePortalMode;
 	WORD		wBasementPortalMode;
 	BYTE		bBlockerMode0To2;
 	BYTE		unobserved_47;
};
typedef struct A2Q4RECORD A2Q4RECORD;

struct A2Q8RECORD
{
 	BYTE		field_00;
 	BYTE		field_01;
};
typedef struct A2Q8RECORD A2Q8RECORD;

struct A3Q0RECORD
{
 	BYTE		bHratliSpawned;
 	BYTE		bSpotHratliSpawned;
 	BYTE		bSpotSet;
 	BYTE		bHratliFound;
 	int			nSpotX;
 	int			nSpotY;
 	DWORD		dwHratliId;
 	BYTE		bPathGiven;
 	BYTE		unobserved_11[24 - 17];
 	struct PRESETFILELIST		*pPathInfo;
};
typedef struct A3Q0RECORD A3Q0RECORD;

struct A3Q1RECORD
{
 	BYTE		bRewardPending;
 	BYTE		bObjectOperated;
 	BYTE		bBookInGame;
 	BYTE		unobserved_03;
 	BYTE		bPartyHasBook;
 	BYTE		bBookLost;
 	BYTE		unobserved_06[2];
 	int			nBookCount;
 	BYTE		bBookHandedIn;
 	BYTE		unobserved_0d[3];
 	DWORD		dwHandedInById;
 	DWORD		dwObjectId;
 	DWORD		dwObjectMode;
 	QUESTPLAYERS	tPlayers;
};
typedef struct A3Q1RECORD A3Q1RECORD;

struct A3Q2RECORD
{
 	BYTE		bStairsPresent;
 	BYTE		bStatus1Pending;
 	BYTE		unobserved_02[2];
 	DWORD		dwStairsId;
 	DWORD		dwStairsMode;
 	int			nDropCount;
 	int			nEyeCount;
 	int			nBrainCount;
 	int			nHeartCount;
 	int			nFlail1Count;
 	int			nFlail2Count;
 	BYTE		bEyeDropped;
 	BYTE		bBrainDropped;
 	BYTE		bHeartDropped;
 	BYTE		bFlail1Dropped;
 	BYTE		bPartsMissing;
 	BYTE		unobserved_29[3];
 	QUESTPLAYERS	tPlayers;
};
typedef struct A3Q2RECORD A3Q2RECORD;

struct A3Q5RECORD
{
 	DWORD		dwField00New;
 	BYTE		bStatus2Pending;
 	BYTE		bMonsterAdded;
 	BYTE		unobserved_02[2];
 	DWORD		dwStarterDone;
 	BYTE		bFlailPlaced;
 	BYTE		bFlail1Dropped;
 	BYTE		bCubeDropped;
 	BYTE		unobserved_0b;
 	DWORD		adwMonsterIds[6];
 	BYTE		bOrbSpawned;
 	BYTE		unobserved_25[3];
 	DWORD		dwOrbId;
 	int			nMonsterCount;
 	int			nMonstersLeft;
 	int			nFlailOperations;
 	int			nFlail1DropCount;
 	int			nCubeDropCount;
 	BYTE		bPartsMissingTold;
 	BYTE		unobserved_41[76 - 65];
};
typedef struct A3Q5RECORD A3Q5RECORD;

struct A3Q3RECORD
{
 	BYTE		bItemDropped;
 	BYTE		bStatus2Pending;
 	BYTE		bBossSpawned;
 	BYTE		bObjectOperated;
 	BYTE		bSpawningBoss;
 	BYTE		bTimerPending;
 	BYTE		bOpenGatePending;
 	BYTE		bItemHandedIn;
 	int			nDecoyX;
 	int			nDecoyY;
 	int			nAltarX;
 	int			nAltarY;
 	BYTE		bDecoyPresent;
 	BYTE		unobserved_19[3];
 	int			nItemCount;
 	BYTE		bItemLost;
 	BYTE		unobserved_21[3];
 	DWORD		dwBossId;
 	DWORD		dwAltarId;
 	DWORD		dwAltarMode;
};
typedef struct A3Q3RECORD A3Q3RECORD;

struct A3Q4RECORD
{
 	BYTE		bNpcSkillPending;
 	BYTE		bPickAllowed;
 	BYTE		bMonsterPicked;
 	BYTE		unobserved_03;
 	DWORD		dwPickedMonsterId;
 	BYTE		bStatus5Pending;
 	BYTE		bStatus2Pending;
 	BYTE		bStatus4Pending;
 	BYTE		bStatus3Pending;
 	BYTE		bFigurinePending;
 	BYTE		unobserved_0d[3];
 	int			nItemCount;
 	BYTE		bFigurineDropped;
 	BYTE		bItemLost;
 	BYTE		unobserved_16[2];
 	DWORD		dwRecordBit;
};
typedef struct A3Q4RECORD A3Q4RECORD;

struct A3Q6RECORD
{
 	BYTE		bTimerPending;
 	BYTE		bHellgatePresent;
 	BYTE		bBridgePresent;
 	BYTE		bStatus2Pending;
 	DWORD		dwHellgateId;
 	DWORD		dwBridgeId;
 	DWORD		dwHellgateMode;
 	DWORD		dwBridgeMode;
 	int			nMssDropped;
 	BYTE		bMssDropped;
 	BYTE		unobserved_19[3];
 	int			nCreditedPlayers;
 	BYTE		bNatalyaSpawned;
 	BYTE		unobserved_21[3];
 	struct PRESETFILELIST		*pPathInfo;
 	DWORD		dwSavedStatus;
 	DWORD		dwNatalyaId;
 	BYTE		bPathGiven;
};
typedef struct A3Q6RECORD A3Q6RECORD;

struct A3Q7RECORD
{
 	BYTE		bSpotSet;
 	BYTE		bDarkWandererPending;
 	BYTE		bSpotMoved;
 	BYTE		unobserved_03;
 	GAMECOORD	tSpot;
 	BYTE		bTimerDone;
 	BYTE		bTimerPending;
 	BYTE		unobserved_0e[2];
 	DWORD		dwMonsterId;
};
typedef struct A3Q7RECORD A3Q7RECORD;

struct A4Q1RECORD
{
 	BYTE		unobserved_00[4];
 	GAMECOORD	tDeathSpot;
 	BYTE		bIzualKilled;
 	BYTE		bTimerPending;
 	BYTE		unobserved_0e;
 	BYTE		field_0f;
 	BYTE		bSpawnPending;
 	BYTE		bTyraelMessageDone;
 	BYTE		bIzualMessageDone;
 	BYTE		unobserved_13;
 	UNIT		*hMonster;
 	BYTE		bPlayerNear;
 	BYTE		unobserved_19[3];
};
typedef struct A4Q1RECORD A4Q1RECORD;

struct PARTYMEMBER
{
 	DWORD		dwUnitId;
 	struct PARTYMEMBER	*pNext;
};
typedef struct PARTYMEMBER PARTYMEMBER;

struct PARTY
{
 	WORD		wId;
 	BYTE		unobserved_02[2];
 	PARTYMEMBER	*pMembers;
 	struct PARTY	*pNext;
};
typedef struct PARTY PARTY;

struct PARTYSYSTEM
{
 	WORD		wNextId;
 	BYTE		unobserved_02[2];
 	PARTY		*pFirst;
};
typedef struct PARTYSYSTEM PARTYSYSTEM;

struct A4Q2RECORD
{
 	BYTE		bTyraelMessageDone;
 	BYTE		bTimerPending;
 	BYTE		bSpawnPhase;
 	BYTE		bEndPhase;
 	BYTE		bDropHostPending;
 	BYTE		bWarpPending;
 	BYTE		bSpawnObjectKnown;
 	BYTE		unobserved_07;
 	DWORD		dwSpawnObjectId;
 	BYTE		abSealsOperated[5];
 	BYTE		bDiabloSpawned;
 	BYTE		unobserved_12;
 	BYTE		bMonstersReleased;
 	BYTE		bDiabloKilled;
 	BYTE		bClientsFlushed;
 	BYTE		unobserved_16[2];
	union
	{
		DWORD	dwSpawnTicks;
		DWORD	dwEndTick;
	};
 	int			nPlayersCredited;
 	UNIT		*hLastWarpedPlayer;
 	struct GAMECOORD	tFirstSpawnSpot;
 	struct GAMECOORD	tSecondSpawnSpot;
 	struct GAMECOORD	tThirdSpawnSpot;
 	GAMEROOM	*hDiabloDeathRoom;
 	int			nPortalMode;
 	BYTE		bPortalPending;
 	BYTE		bPortalMade;
 	BYTE		unobserved_46[2];
 	int			nOtherKills;
};
typedef struct A4Q2RECORD A4Q2RECORD;

struct A4Q3RECORD
{
 	WORD		wHellforgeMode;
 	BYTE		bCainMessageDone;
 	BYTE		bGemsPending;
 	BYTE		bFinished;
 	BYTE		unobserved_05[3];
 	int			nDropsLeft;
 	int			nOperations;
 	int			nHammers;
 	int			nGemsPerDrop;
 	BYTE		unobserved_18[4];
 	BYTE		bStoneGiven;
};
typedef struct A4Q3RECORD A4Q3RECORD;

struct PLAYERLIST
{
 	DWORD		dwUnitId;
 	DWORD		dwFlags;
 	DWORD		dwField08New;
 	DWORD		dwState;
 	struct PLAYERLIST	*pNext;
};
typedef struct PLAYERLIST PLAYERLIST;

struct UNITANIMREC
{
 	BYTE		unobserved_00[8];
 	DWORD		dwFrames;
 	BYTE		unobserved_0c[4];
 	BYTE		abFrameEvents[1];
};

struct PRESETUNIT
{
 	int			nUnitType;
 	int			nClassId;
 	int			nMode;
 	int			nX;
 	int			nY;
 	DWORD		dwFlags;
 	struct PRESETFILELIST	*ptPath;
 	struct PRESETUNIT	*ptNext;
};
typedef struct PRESETUNIT PRESETUNIT;

struct DAMAGEHOLD
{
 	GAME		*ptGame;
 	DWORD		eType;
 	DWORD		dwUnitId;
 	DWORD		eTargetType;
 	DWORD		dwTargetId;
 	DAMAGE		tDamage;
 	struct DAMAGEHOLD	*ptNext;
};
typedef struct DAMAGEHOLD DAMAGEHOLD;

struct NPCITEMSTAT
{
 	BYTE		Min;
 	BYTE		Max;
 	BYTE		MagicMin;
 	BYTE		MagicMax;
 	DWORD		dwClassId;
 	BYTE		MagicLvl;
 	BYTE		unobserved_11[3];
};
typedef struct NPCITEMSTAT NPCITEMSTAT;

struct NPCITEMLIST
{
 	NPCITEMSTAT	*pItemStats;
 	int			nItemStats;
 	int			*pnPermItems;
 	int			nPermItems;
};
typedef struct NPCITEMLIST NPCITEMLIST;

struct NPCPLAYERINV
{
 	void		*ptInventory;
 	DWORD		dwUnitId;
 	struct NPCPLAYERINV	*ptNext;
};
typedef struct NPCPLAYERINV NPCPLAYERINV;

struct NPCORDER
{
	union
	{
		UNIT	*hItem;
		int		nLevel;
	};
 	DWORD		dwQuality;
 	DWORD		dwNew;
 	DWORD		dwHoldsItem;
 	struct NPCORDER	*ptNext;
};
typedef struct NPCORDER NPCORDER;

struct NPCVISIT
{
 	DWORD		dwUnitId;
 	BYTE		bOwnStock;
 	BYTE		unobserved_05[3];
 	struct NPCVISIT	*ptNext;
};
typedef struct NPCVISIT NPCVISIT;

struct NPCSOLD
{
 	DWORD		dwClassId;
 	DWORD		field_04;
 	DWORD		field_08;
 	DWORD		dwUnitId;
 	DWORD		dwTick;
 	struct NPCSOLD	*ptNext;
};
typedef struct NPCSOLD NPCSOLD;

struct NPCSTATE
{
 	BYTE		bStockFilled;
 	BYTE		bHiresDrawn;
 	BYTE		bAct;
 	BYTE		bVendor;
 	BYTE		field_04;
 	BYTE		field_05;
 	BYTE		field_06;
 	BYTE		bRenewPending;
 	DWORD		dwTick;
 	NPCITEMLIST	tStock;
};
typedef struct NPCSTATE NPCSTATE;

struct NPCPROXY
{
 	DWORD		dwClassId;
 	void		*ptInventory;
 	NPCPLAYERINV	*ptPlayerInvs;
 	DWORD		dwGambler;
 	struct MONPETDESC	*ptHires;
 	NPCORDER	*ptOrders;
 	NPCVISIT	*ptVisits;
 	DWORD		dwTradeOpened;
 	NPCSTATE	ItemList;
 	BYTE		abSoldCounts[4];
 	DWORD		dwUnitId;
};
typedef struct NPCPROXY NPCPROXY;

struct MONPETDESC
{
 	WORD		wHireId;
 	BYTE		unobserved_02[2];
 	DWORD		dwSeed;
 	DWORD		dwHired;
 	DWORD		dwOffered;
};
typedef struct MONPETDESC MONPETDESC;
#define NPCHIRE_COUNT	41

#define MAX_NPC		64

struct SUNITPROXY
{
 	int			nNpcs;
 	NPCPROXY	*ptNpcs;
 	D2SEED		tSeed;
 	DWORD		nInteract;
};
typedef struct SUNITPROXY SUNITPROXY;

#define AIFLAG_01			1
#define AIFLAG_02			2
#define AIFLAG_08			8
#define AIFLAG_20			32
#define AIFLAG_40			64

struct AIMINION
{
 	DWORD		dwUnitId;
 	struct AIMINION	*ptNext;
};
typedef struct AIMINION AIMINION;

struct AIPARMS;
typedef void (__fastcall *PFNAITHINK)(struct GAME *ptGame, struct UNIT *hUnit, struct AIPARMS *ptParms);

struct AIGENERAL
{
 	int			nThinkKind;
 	PFNAITHINK	pfnAi;
 	WORD		wFlags;
 	BYTE		unobserved_0a[2];
 	DWORD		dwRefUnitId;
 	DWORD		dwRefUnitType;
 	int			anParam[3];
 	AICOMMAND	*ptCommand;
 	AICOMMAND	*ptCommandLast;
 	struct GAME	*ptGame;
 	DWORD		dwOwnerId;
 	DWORD		dwOwnerType;
 	AIMINION	*ptMinions;
 	struct PRESETFILELIST	*pCell;
 	int			nSpawnClass;
};
typedef struct AIGENERAL AIGENERAL;

typedef void (__fastcall *PFNAIMINIONFN)(UNIT *hMinion, DWORD dwArg1, DWORD dwArg2);

struct DRLGLOGICNODE
{
 	BYTE		unobserved_00[16];
 	RECT		tRect;
 	BOOL		field_20;
 	BOOL		fSkipTargetCheck;

 	int			nLogic;
 	struct DRLGLOGICNODE	*ptNext;
};
typedef struct DRLGLOGICNODE DRLGLOGICNODE;

struct AIPARMS
{
 	AIGENERAL	*ptAi;
 	PFNAITHINK	pfnAi;
 	UNIT		*hTarget;
 	DWORD		field_08;
 	DWORD		field_0c;
 	int			nDist;
 	BOOL		fTargetInReach;
 	MONSTATS	*ptMonStats;
 	struct MONSTATS2TXT	*ptMonStats2;
};
typedef struct AIPARMS AIPARMS;

struct PRESETPATHNODE
{
 	int			nAction;
 	int			nX;
 	int			nY;
};
typedef struct PRESETPATHNODE PRESETPATHNODE;
struct PRESETFILELIST
{
 	int			nNodes;
 	PRESETPATHNODE	*pArray;
};
typedef struct PRESETFILELIST PRESETFILELIST;

typedef struct SKILLFINDTARGET SKILLFINDTARGET;
typedef struct SKILLSUMMON SKILLSUMMON;

typedef void (__fastcall *PFNAREAAFFECT)(GAME *ptGame, UNIT *hUnit, UNIT *hTarget, int nLevel, DWORD dwArg);
struct SKILLEFFECT
{
 	DWORD		dwFlags;
 	UNIT		*hUnit;
 	int			nSkill;
 	int			nX;
 	int			nY;
 	int			nRange;
 	int			nLevel;
 	DWORD		dwAffectArg;
 	PFNAREAAFFECT	pfnAreaAffect;
};
typedef struct SKILLEFFECT SKILLEFFECT;

void __stdcall GameGetMemoryInfo(DWORD *pdwPoolSize, DWORD *pdwMaxPoolSize);

struct SUNITEVENT
{
	BYTE bEvent;
	BYTE unobserved_1[3];
	DWORD field_04;
	DWORD field_08;
	DWORD field_0c;
	DWORD field_10;
	DWORD field_14;
	struct SUNITEVENT *ptPrev;
	struct SUNITEVENT *ptNext;
};

#include "UnitRead.h"
#include "D2CommonInline.h"

#endif
