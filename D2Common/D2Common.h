#ifndef D2RE_D2COMMON_H
#define D2RE_D2COMMON_H

#include <windows.h>

struct D2SEED
{
 	DWORD		dwLow;
 	DWORD		dwHigh;
};

struct SKILL;
struct SKILLHEAD;
struct SKILLSTXT;
struct D2POOLSYSTEM;
struct INVENTORY;
typedef struct INVENTORY *PTINVENTORY;

typedef struct UNIT *PTINVLISTNODE;
#define UNIT_PLAYER	0
#define UNIT_MONSTER	1
#define UNIT_OBJECT	2
#define UNIT_MISSILE	3
#define UNIT_ITEM	4
#define UNIT_ROOMTILE	5

struct OBJECTCLASSINFO;
struct OBJECTUNITDATA
{
 	struct OBJECTCLASSINFO	*ptClassInfo;
 	BYTE		field_04;
 	BYTE		bFlags;
 	BYTE		unobserved_6[2];
 	DWORD		dwShrineData;
};
typedef struct OBJECTUNITDATA OBJECTUNITDATA, *PTOBJECTUNITDATA;
struct OBJECTCLASSINFO
{
	BYTE unobserved_0[208];
	int SizeX;
	int SizeY;
	int FrameCnt0;
	BYTE unobserved_dc[28];
	WORD FrameDelta[8];
	BYTE unobserved_108[24];
	BYTE HasCollision0;
	BYTE unobserved_121[8];
	BYTE Start[8];
	BYTE unobserved_131[9];
	BYTE IsDoor;
	BYTE BlocksVis;
	BYTE Orientation;
	BYTE unobserved_13d[42];
	BYTE SubClass;
	int NameOffset;
	BYTE unobserved_16c[9];
	BYTE Sync;
	BYTE unobserved_176[64];
	BYTE BlockMissile;
	BYTE unobserved_1b7[9];
};
typedef struct OBJECTCLASSINFO OBJECTCLASSINFO, *PTOBJECTCLASSINFO;

struct PLRINFO
{
 	char		szName[16];
 	struct BITBUFFER	*apQuestRecords[3];
 	WORD		*apwWaypoints[3];
	BYTE unobserved_28[44 - 40];
 	DWORD		dwPortalLevelBits;
	BYTE unobserved_30[76 - 48];
 	DWORD		bBusy;
	BYTE unobserved_50[112 - 80];
 	DWORD		dwRightSkillId;
 	DWORD		dwLeftSkillId;
	int nRightSkillItem;
	int nLeftSkillItem;
	DWORD dwSwapRightSkillId;
	DWORD dwSwapLeftSkillId;
	int nSwapRightSkillItem;
	int nSwapLeftSkillItem;
 	DWORD		dwWeaponId;
	DWORD field_98c;
	BYTE unobserved_98[336 - 152];
	DWORD dwKeptCmdPending;
	DWORD nKeptCmd;
	DWORD dwKeptTargetType;
	DWORD dwKeptTargetId;
	DWORD dwLastHostileTick;
	BYTE unobserved_164[364 - 356];
};
typedef struct PLRINFO PLRINFO, *PTPLRINFO;
#define MAX_FRAMES	144
#define NUM_OBJECTMODES	8
#define MAX_WAYPOINT_FIELDS	112
#define NUM_MONSTERCLASS	575
struct UNIT
{
 	DWORD		eType;
 	DWORD		dwClassId;
 	struct D2POOLSYSTEM		*pMemPool;
 	DWORD		dwId;
 	DWORD		dwMode;
 	union
	{
		struct PLRINFO	*ptPlrInfo;
		struct MONSTERDATA	*ptMonsterData;
		struct OBJECTUNITDATA	*ptObjectData;
		struct MISSILEDATA	*hMissileData;
		struct ITEMDATA	*ptItemData;
	}				uTypeData;
	BYTE bAct;
	BYTE unobserved_15[3];
	DWORD hAct;
 	D2SEED		tSeed;
 	DWORD		dwInitSeed;
	union
	{
		struct PATH	*ptPath;
		struct UNITAUXBLOCK	*ptStaticPath;
	};
 	struct MONSEQTXT	*hAnimSequence;
 	DWORD		nSeqLength;
 	DWORD		nSeqPos;
 	DWORD		nSeqRate;
 	DWORD		dwSeqMode;
 	int			nAnimPos;
 	int		nAnimLength;
 	short		nAnimRate;
 	BYTE		bAnimEvent;
	BYTE		unobserved_4f[1];
	BYTE *ptAnimRecord;
 	union
	{
		DWORD	hGFX;
	}			uGfx;
 	DWORD		dwDrawColorCount;
 	struct STATS_STRUCT	*ptStats;
 	struct INVENTORY	*ptInventory;
 	DWORD		field_84;
 	DWORD		field_88;
 	WORD		field_8e;
 	BYTE		field_8c;
 	BYTE		field_98;
 	DWORD		field_90;
 	DWORD		field_94;
	BYTE unobserved_9c[4];
	DWORD field_9c;
 	DWORD		field_a0;
 	DWORD		dwLastStepTick;
 	DWORD		dwSoundsPaused;
	WORD		wServerX;
	WORD		wServerY;
	void *ptEventHandlers;
 	DWORD		dwLinkedUnitType;
 	DWORD		dwLinkedUnitId;
 	DWORD		dwLastAttackerType;
 	DWORD		dwLastAttackerId;
 	DWORD		ptChatNode;
 	struct SKILLHEAD	*field_c8;
 	BYTE		unobserved_5[4];
 	DWORD		dwHitClass;
 	BYTE		unobserved_6[4];
 	DWORD		dwDropItemCode;
 	BYTE		unobserved_7[8];
 	DWORD		dwFlags0;
 	DWORD		dwFlags;
 	BYTE		unobserved_8[4];
 	DWORD		nTargetListNo;
 	DWORD		field_f4;
 	DWORD		dwUnitPackets;
 	DWORD		hUnitEvents;
 	struct UNIT	*ptChangedNext;
 	DWORD		ptListNext;
 	struct UNIT	*ptRoomNext;
	void *ptMsgFirst;
	void *ptMsgLast;
};
typedef struct UNIT UNIT, *PTUNIT;
typedef UNIT *HUNIT;

#define UnitGetStats(hUnit)	((hUnit)->ptStats)

struct INVITEMNODE
{
	struct INVENTORY *ptInventory;
	struct UNIT *ptPrev;
	struct UNIT *ptNext;
	char nGrid;
	char nCategory;
	BYTE unobserved_e[2];
	struct UNIT *ptGridPrev;
	struct UNIT *ptGridNext;
};
typedef struct INVITEMNODE INVITEMNODE, *PTINVITEMNODE;

struct INVENTORYGRID
{
	struct UNIT *ptFirst;
	struct UNIT *ptLast;
	BYTE bCols;
	BYTE bRows;
	BYTE unobserved_a[2];
	struct UNIT **pptCells;
};
typedef struct INVENTORYGRID INVENTORYGRID, *PTINVENTORYGRID;

#define INVENTORY_MAGIC 0x1020304

struct INVENTORY
{
	DWORD dwMagic;
	struct D2POOLSYSTEM *pPool;
	struct UNIT *ptOwner;
	struct UNIT *ptFirstItem;
	struct UNIT *ptLastItem;
	PTINVENTORYGRID ptGrids;
	int nGrids;
	DWORD dwWeaponItemId;
	struct UNIT *ptCursorItem;
	DWORD dwOwnerId;
	int nItems;
	struct INVFREECHAINB *ptFirstDeltaNode;
	struct INVFREECHAINB *ptLastDeltaNode;
	struct INVFREECHAINC *ptFirstTrackedNode;
	struct INVFREECHAINC *ptLastTrackedNode;
	int nTracked;
};
typedef struct INVENTORY INVENTORY, *PTINVENTORY;

struct ITEMDATA
{
 	DWORD		dwModType;
 	struct D2SEED	tSeed;
 	DWORD		dwOwnerId;
 	DWORD		dwSeedValue;
 	DWORD		dwCmdFlags;
 	DWORD		dwFlags;
	DWORD adwRealmData[2];
	int nDespawnFrame;
 	DWORD		dwUniqueOrSetRow;
 	DWORD		nLevelId;
 	WORD		wVersion;
	WORD wRarePrefix;
	WORD wRareSuffix;
	WORD wAutoAffix;
	WORD awMagicPrefixes[3];
	WORD awMagicSuffixes[3];
 	BYTE		bCategory;
 	BYTE		bPage;
 	BYTE		bSwapPage;
 	BYTE		bPreviousPage;
 	BYTE		bEarLevel;
 	BYTE		bGfxIndex;
 	char		achBuf[18];
	INVITEMNODE tNode;
};
typedef struct ITEMDATA ITEMDATA, *PTITEMDATA;
struct ITEMSTXT;
#define NUM_ITEM_TRANSLATE_ENTRIES	57
struct SKILL
{
 	struct SKILLSTXT	*ptType;

 	struct SKILL	*ptNext;
 	DWORD		dwAnimMode;
 	DWORD		dwFlags;
 	DWORD		dwScratchA;
 	DWORD		dwScratchB;
 	DWORD		dwScratchC;
 	DWORD		dwScratchD;
 	DWORD		dwScratchE;
 	DWORD		dwScratchF;
 	DWORD		dwSkillLevel;
 	DWORD		dwSkillBonus;
 	DWORD		dwCount;
	int nItemId;
	int nCharges;
};
typedef struct SKILL SKILL, *PTSKILL;
typedef SKILL *HSKILL;
struct SKILLHEAD
{
 	struct D2POOLSYSTEM	*pPool;
 	struct SKILL	*ptFirst;
 	struct SKILL	*ptLeftSkill;
 	struct SKILL	*ptRightSkill;
 	struct SKILL	*ptUsedSkill;
 	struct SKILL	*ptSelected;
};
typedef struct SKILLHEAD SKILLHEAD, *PTSKILLHEAD;
struct GAMECOORD
{
 	DWORD		dwX;
 	DWORD		dwY;
};
struct TARGETCOORD
{
 	WORD		wX;
 	WORD		wY;
};
#define PATH_TYPE_MISSILE	4
#define PATH_TYPE_TOWARD	2
#define PATH_TYPE_IDASTAR	0
#define PATH_TYPE_KNOCKBACK_SERVER	8
#define PATH_TYPE_KNOCKBACK_CLIENT	11
#define MAXPATHLEN	78
#define MAX_STEP_LEN	10
#define PATH_TEST_FLAG(ptPath, mask)	((ptPath)->dwFlags & (mask))
#define PATH_SAVE_STEPS_MASK	131072
#define UNIT_MONSTER	1
struct UNITAUXBLOCK
{
	struct GAMEROOM *hRoom;
	struct GAMECOORD tGameCoord;
	struct GAMECOORD tRoomTileCoord;
	struct GAMECOORD tTargetCoord;
	BYTE bPathFlag;
	BYTE bRoomChanged;
	BYTE unobserved_1e[2];
};
typedef struct UNITAUXBLOCK UNITAUXBLOCK, *PTUNITAUXBLOCK;
#pragma pack(push, 1)
struct PATHVECTOR
{
 	int			nX;
 	int			nY;
};

struct PATH
{
 	struct GAMECOORD	tGameCoord;
 	struct GAMECOORD	tRoomTileCoord;
 	struct TARGETCOORD	tTargetCoord;
 	WORD		wKeptTargetX;
 	WORD		wKeptTargetY;
 	struct TARGETCOORD	tEndCoord;
 	struct GAMEROOM	*hRoom;
 	struct GAMEROOM	*hPrevRoom;
 	int			dwStepIndex;
 	int			dwNumSteps;
 	BYTE		unobserved_2c[4];
 	HUNIT		hUnit;
 	DWORD		dwFlags;
 	DWORD		dwRecalcCounter;
 	int			eType;
 	DWORD		ePrevType;
 	DWORD		dwUnitSize;
 	DWORD		dwCollisionPattern;
 	DWORD		dwCollisionMask;
 	DWORD		dwCollisionTestMask;
 	WORD		wLastCollision;
 	BYTE		unobserved_56[2];
 	HUNIT		hTarget;
 	DWORD		dwTargetType;
 	DWORD		dwTargetId;
 	BYTE		bFacing;
 	BYTE		bTargetFacing;
 	BYTE		bTurnRate;
 	BYTE		field_67;
 	BYTE		bTargetOffset;
 	BYTE		unobserved_69;
 	struct PATHVECTOR	tStepVector;
 	struct PATHVECTOR	tVelocity;
 	BYTE		unobserved_7a[2];
 	int			dwVelocity;
 	DWORD		dwSavedVelocity;
 	int			dwMaxVelocity;
 	int			dwAccel;
 	int			nAccelCounter;
 	BYTE		bDistLeft;
 	BYTE		bDistMax;
 	BYTE		bSearchReach;
 	BYTE		bStopDist;
 	BYTE		bRecalcDist;
 	BYTE		unobserved_95[3];
 	int			nTurn;
 	struct TARGETCOORD atSteps[MAXPATHLEN];
 	int			nSteps;
 	struct TARGETCOORD atSavedSteps[MAX_STEP_LEN];
};
#pragma pack(pop)
typedef struct PATH PATH, *PTPATH;
struct PATHINFO
{
 	struct TARGETCOORD	tStartCoord;
 	struct TARGETCOORD	tTargetCoord;
 	struct GAMEROOM	*hRoomStart;
 	struct GAMEROOM	*hRoomTarget;
 	DWORD		field_10;
 	BYTE		bTargetRange;
 	BYTE		unobserved_15[3];
 	DWORD		dwDistMax;
 	BYTE		bSearchReach;
 	BYTE		unobserved_1d[3];
 	DWORD		ePathType;
 	DWORD		dwUnitSize;
 	DWORD		dwCollisionPattern;
 	DWORD		dwCollisionTestMask;
 	PTPATH		ptPath;
};
typedef struct PATHINFO PATHINFO, *PTPATHINFO;
struct STATENTRY
{
	union
	{
		struct
		{
			WORD wLayer;
			WORD wStatId;
		};
		int nKey;
	};
	int nValue;
};
typedef struct STATENTRY STATENTRY, *PTSTATENTRY;
struct STATARRAY
{
	PTSTATENTRY ptEntries;
	short nEntries;
	short nMaxEntries;
};
typedef struct STATARRAY STATARRAY, *PTSTATARRAY;
struct STATKEYARRAY
{
	int *pnKeys;
	short nKeys;
	short nMaxKeys;
};
typedef struct STATKEYARRAY STATKEYARRAY, *PTSTATKEYARRAY;
struct STATS_STRUCT;

typedef void (__fastcall *PFNSTATLISTREMOVED)(HUNIT hUnit, DWORD dwState, struct STATLIST *ptList);
typedef void (__fastcall *PFNSTATCHANGED)(void *pContext, HUNIT hOwner, HUNIT hUnit, int nKey, int nOld, int nNew);

#define STATLIST_FLAG_EXPIRES 2
#define STATLIST_FLAG_SECOND 0x2000
#define STATLIST_FLAG_OPS 0x20000000
#define STATLIST_FLAG_OFF 0x40000000
#define STATLIST_FLAG_OWNER 0x80000000

struct STATLIST
{
	struct D2POOLSYSTEM *pMemPool;
	HUNIT hUnit;
	DWORD dwSourceType;
	DWORD dwSourceId;
	DWORD dwFlags;
	DWORD dwState;
	DWORD dwExpiry;
	DWORD dwSkill;
	DWORD dwSkillLevel;
	STATARRAY tStats;
	struct STATLIST *ptNext;
	struct STATLIST *ptPrev;
	struct STATS_STRUCT *ptStats;
	PFNSTATLISTREMOVED pfnRemoveCallback;
};
typedef struct STATLIST STATLIST, *PTSTATLIST;
struct STATS_STRUCT
{
	struct STATLIST tGlobalList;
	struct STATLIST *ptList;
	struct STATLIST *ptListsEx;
	HUNIT hOwner;
	STATARRAY tFullStats;
	STATKEYARRAY tChangedStats;
	DWORD *pdwStates;
	PFNSTATCHANGED pfnChanged;
	void *pContext;
};
typedef struct STATS_STRUCT STATS_STRUCT, *PTSTATS;

int __stdcall EnvGetCycleValue(struct ACT *ptAct, int *pnTime);
int __stdcall ITEMSUnpackByTime(int nPacked, int nPeriod, int nTime, int *pnPeriod, int *pnMin, int *pnMax);
void __stdcall StatsUnitSetStateBit(HUNIT hUnit, int nState, BOOL fSet);
DWORD __stdcall StatsUnitTestStateBit(HUNIT hUnit, int nState);
DWORD *__stdcall StatsUnitGetStateRow(HUNIT hUnit);
DWORD *__stdcall StatsUnitGetChangedStateRow(HUNIT hUnit);
DWORD __stdcall StatsUnitGetAlignment(HUNIT hUnit);
BOOL __stdcall StatsUnitTestStateFlag(HUNIT hUnit, int nFlag);
#define UNIT_STATE_NUM_STATES	160
#define UNIT_STATE_BLOCKS	5
#define UNIT_STATE_UNINTERRUPTABLE	54
#define STATS_EXPORT_MASK	1
#define STATS_MODIFYING_MASK	64
#define STATS_NONE		(-1)
#define STATS_MAXHP		7
#define STATS_MAXMANA		9
#define STATS_STAMINA		10
#define STATS_MAXSTAMINA	11
#define STATS_MAXDURABILITY	73
struct DRLGTILEBLOCK;
struct DRLGLOGICINFO;
struct DRLGLEVEL;
struct DRLGROOMLINK;
struct DRLGROOMWARP;
struct PRESETINFO;
struct GAMEROOM;
struct DRLGCOORDS
{
 	int			nTileX;
 	int			nTileY;
 	int			nSizeTileX;
 	int			nSizeTileY;
};
typedef struct DRLGCOORDS DRLGCOORDS, *PTDRLGCOORDS;
struct DRLGGRID
{
 	int			*pnCells;
 	int			*pnRowStarts;
 	int			nWidth;
 	int			nHeight;
 	DWORD		dwIsView;
};
typedef struct DRLGGRID DRLGGRID, *PTDRLGGRID;

struct OUTROOMINFO
{
 	DRLGGRID	tOrientations;
 	DRLGGRID	tWalls;
 	DRLGGRID	tFloors;
 	DRLGGRID	tPaths;
 	struct DRLGVERTEX	*field_50;
 	int			nCellFlags;
 	int			field_58;
 	BYTE		unobserved_5c[100 - 92];
 	int			nSubType;
 	int			nSubTheme;
 	DWORD		dwSubPicks;
};
typedef struct OUTROOMINFO OUTROOMINFO, *PTOUTROOMINFO;

struct ROOM
{
 	struct DRLGLEVEL	*ptDrlgLevel;
 	DRLGCOORDS	tCoords;
 	DWORD		dwFlags;
 	DWORD		dwGameRoomFlags;
 	DWORD		dwKind;
 	union
	{
		struct PRESETINFO	*ptPreset;
		struct OUTROOMINFO	*ptOutdoor;
	}				field_20;
 	DWORD		dwDt1Mask;
 	struct D2FINDTILEKEY		**apTileProjects[32];
 	struct DRLGTILEBLOCK	*ptDrlgTiles;
 	BYTE		bRing;
 	BYTE		unobserved_ad[1];
 	WORD		awHoldCounts[5];
 	struct ROOM	*ptRingNext;
 	struct ROOM	*ptRingPrev;
 	struct ROOM	**pptVisibleRooms;
 	int			nNumNear;
 	struct DRLGROOMWARP	*ptWarps;
 	struct PRESETUNIT	*ptPresetUnits;
 	struct DRLGROOMLINK	*ptLinks;
 	D2SEED		tSeed;
 	DWORD		dwInitSeed;
 	struct DRLGLOGICINFO	*ptLogic;
 	struct GAMEROOM	*ptGameRoom;
 	struct ROOM	*ptLevelNext;
};

struct DRLGTILE;
struct DRLGTILEGROUP;
struct DRLGTILEANIM;

struct DRLGTILEARRAYS
{
 	struct DRLGTILE	*ptWalls;
 	int			nNumWalls;
 	struct DRLGTILE	*ptFloors;
 	int			nNumFloors;
 	struct DRLGTILE	*ptShadows;
 	int			nNumShadows;
};
typedef struct DRLGTILEARRAYS DRLGTILEARRAYS, *PTDRLGTILEARRAYS;

struct DRLGTILEBLOCK
{
 	struct DRLGTILEGROUP	*ptFirstGroup;
 	struct DRLGTILEANIM	*ptFirstAnim;
 	int			nWallCount;
 	int			nFloorCount;
 	DWORD		dwShadowCount;
 	DRLGTILEARRAYS	tTileArrays;
};
typedef struct DRLGTILEBLOCK DRLGTILEBLOCK, *PTDRLGTILEBLOCK;

struct DRLGTILE
{
 	int			nScreenX;
 	int			nScreenY;
 	int			nX;
 	int			nY;
 	struct DRLGLOGICNODE	*ptLogicNode;
 	DWORD		dwFlags;
 	struct D2TILE		*pTile;
 	int			nOrientation;
 	struct DRLGTILE	*ptNext;
 	DWORD		dwFadeFlags;
 	BYTE		bAlpha;
 	BYTE		bFadeFromAlpha;
 	BYTE		bFadeToAlpha;
 	BYTE		unobserved_2b[1];
 	DWORD		dwFadeEndTick;
};
typedef struct DRLGTILE DRLGTILE, *PTDRLGTILE;
struct DRLGTILEGROUP
{
 	int			nFloorGroup;
 	struct DRLGTILE	*ptTiles;
 	struct DRLGTILEGROUP	*ptNext;
};
typedef struct DRLGTILEGROUP DRLGTILEGROUP, *PTDRLGTILEGROUP;
struct DRLGTILEANIM
{
 	struct DRLGTILE	**pptFrames;
 	int			nNumFrames;
 	int			nAnimPos;
 	int			nAnimRate;
 	struct DRLGTILEANIM	*ptNext;
};
typedef struct DRLGTILEANIM DRLGTILEANIM, *PTDRLGTILEANIM;

struct DRLGLOGICNODE;
struct DRLGLOGICINFO
{
 	DWORD		dwFlags;
 	int			nNumNodes;
 	DRLGGRID	tLogicGrid;
 	DRLGGRID	tNodeGrid;
 	struct DRLGLOGICNODE	*ptNodes;
};
typedef struct DRLGLOGICINFO DRLGLOGICINFO, *PTDRLGLOGICINFO;

struct DRLGLOGICNODE
{
 	int			nLeft;
 	int			nTop;
 	int			nRight;
 	int			nBottom;
 	int			tRect;
 	int			nRectTop;
 	int			nRectRight;
 	int			nRectBottom;
 	BOOL		field_20;
 	BYTE		unobserved_24[4];
 	int			nLogic;
 	struct DRLGLOGICNODE	*ptNext;
};
typedef struct DRLGLOGICNODE DRLGLOGICNODE, *PTDRLGLOGICNODE;

#define NUM_ACTS	5

#define NUM_CYCLES	6

struct ENV
{
 	int			nCycleIndex;
 	int			nCycleValue;
 	int			nAngle;
 	int			nIntensity;
 	DWORD		dwCreateTick;
 	DWORD		field_14;
 	BYTE		bRed;
 	BYTE		bGreen;
 	BYTE		bBlue;
 	BYTE		unobserved_1b[1];
 	float		flSunX;
 	float		flSunY;
 	float		flSunZ;
 	int			nCycleTime;
 	int			nCycleTimeIndex;
 	BOOL		fAltCycle;
	int nLastPosition;
};
typedef struct ENV ENV, *PTENV;

struct ACT
{
 	BYTE		bActIndex;
 	BYTE		unobserved_1[3];
 	struct GAMEROOM	*ptFirstRoom;
 	struct DRLGACTCTX	*ptDrlgAct;
 	DWORD		dwMapSeed;
 	DWORD		dwInitLevelId;
 	struct ENV	*ptEnv;
 	DWORD		dwRoomMadeCallback;
 	DWORD		dwIsClientAct;
 	DWORD		dwRoomsAdded;
 	DWORD		dwRoomNodesAdded;
 	DWORD		fUnitsChanged;
	struct DRLGTILE tTile;
 	struct D2POOLSYSTEM		*pMemPool;
};
typedef struct ACT ACT, *PTACT;

struct GAMERECT
{
 	int		nX;
 	int		nY;
 	int		nWidth;
 	int		nHeight;
};

struct GAMERECTLTRB
{
 	int		left;
 	int		top;
 	int		right;
 	int		bottom;
};
typedef struct GAMERECTLTRB GAMERECTLTRB, *PTGAMERECTLTRB;
struct DUNGEONTILEINFO
{
 	DWORD		dwWalls;
 	DWORD		dwNumWalls;
 	DWORD		dwFloors;
 	DWORD		dwNumFloors;
 	DWORD		dwShadows;
 	DWORD		dwNumShadows;
};
typedef struct DUNGEONTILEINFO DUNGEONTILEINFO, *PTDUNGEONTILEINFO;
struct DUNGEONROOMNODE
{
 	DWORD		dwType;
 	DWORD		dwUnitId;
 	struct DUNGEONROOMNODE	*pNext;
};
typedef struct DUNGEONROOMNODE DUNGEONROOMNODE, *PTDUNGEONROOMNODE;

struct COLCOORDS
{
 	int		nMinX;
 	int		nMinY;
 	int		nSizeGameX;
 	int		nSizeGameY;
};
typedef struct COLCOORDS COLCOORDS, *PTCOLCOORDS;
struct COL
{
 	struct COLCOORDS	tCoords;
 	struct COLCOORDS	tTileCoords;
 	WORD		*pwGrid;
};
typedef struct COL COL, *PTCOL;
struct GAMEROOM
{
 	struct GAMERECT	tRect;
 	struct GAMERECT	tRect2;
 	struct DUNGEONTILEINFO	*ptTiles;
 	struct GAMEROOM	**pptVisibleRooms;
 	DWORD		dwNumNear;
 	struct UNIT	*ptUnitFirst;
 	struct UNIT	*ptUnitChanged;
 	struct COL	*ptCol;
 	struct ROOM	*ptDrlgRoom;
 	D2SEED		tSeed;
 	PTDUNGEONROOMNODE	ptUnitNodes;
 	DWORD		dwFlags;
 	struct GAMEROOM	**phClients;
 	DWORD		nNumClients;
 	DWORD		nMaxClients;
 	DWORD		dwEmptyCount;
 	int		nPlayerUnits;
 	BYTE		unobserved_60[100 - 96];
 	BYTE		bRingIndex;
 	BYTE		unobserved_65[104 - 101];
 	DWORD		adwRing[4];
 	PTACT		ptAct;
 	struct GAMEROOM	*ptActNext;
};
typedef struct GAMEROOM GAMEROOM, *PTGAMEROOM;
GAMEROOM * __stdcall DungeonFindRoomGame(GAMEROOM *hRoomDest, int nX, int nY);
struct COL * __fastcall DungeonRoomGetCollision(GAMEROOM *ptRoom);
void __stdcall DungeonRoomGetNear(GAMEROOM *ptRoom, GAMEROOM ***pppNear, int *pnNumNear);
void __fastcall DungeonRoomSetCollision(GAMEROOM *ptRoom, struct COL *ptCol);
PTENV __fastcall EnvNew(struct D2POOLSYSTEM *pPool);
DWORD __fastcall EnvFree(struct D2POOLSYSTEM *pPool, PTENV ptEnv);
PTENV __fastcall DungeonActGetEnv(PTACT ptAct);
DWORD __stdcall DungeonRoomGetLevelId(struct GAMEROOM *ptRoom);
void __fastcall CollisnFree(struct D2POOLSYSTEM *pPool, GAMEROOM *ptRoom);
void __fastcall CollisnNew(struct D2POOLSYSTEM *pPool, GAMEROOM *ptRoom);
void __fastcall CollisnReplaceTile(struct GAMEROOM *ptRoom, struct DRLGTILE *ptTile, struct D2TILE *hNewTile);
BOOL __fastcall DungeonCoordsContain(PTCOLCOORDS ptCoords, int nX, int nY);
DWORD __stdcall DungeonRoomGetFirstTileArray(GAMEROOM *ptRoom, DWORD *pdwOut);
DWORD __stdcall DungeonRoomGetSecondTileArray(GAMEROOM *ptRoom, DWORD *pdwOut);
DWORD __stdcall DungeonRoomGetThirdTileArray(GAMEROOM *ptRoom, DWORD *pdwOut);
WORD __fastcall CollisnMoveSizeRooms(GAMEROOM *hRoom, int nX, int nY, GAMEROOM *hRoomNew, int nNewX, int nNewY, int nSize, DWORD dwPattern, DWORD dwTestPattern);
WORD __fastcall CollisnPlaceSizeRooms(GAMEROOM *hRoom, int nX, int nY, GAMEROOM *hRoomNew, int nNewX, int nNewY, int nSize, DWORD dwPattern);
DWORD __fastcall CollisnMovePatternRooms(GAMEROOM *hRoom, int nX, int nY, GAMEROOM *hRoomNew, int nNewX, int nNewY, int ePattern, DWORD dwPattern, DWORD dwTestPattern);
void __fastcall PathUtilClampStep(int *pnX, int *pnY);

void __fastcall PathUtilOffsetTarget(PTPATH ptPath);
void __fastcall PathUtilGetTargetCoord(struct TARGETCOORD *ptCoord, PTPATH ptPath);
BOOL __fastcall UnitDoorOpensAlongY(HUNIT hUnit);
BOOL __fastcall MonsterRegionMayEnterTown(HUNIT hUnit);
int __stdcall StepGetDirection(struct GAMECOORD tFrom, struct GAMECOORD tTo);
BOOL __fastcall StepAimAtStep(PTPATH ptPath, BOOL fFaceOnArrive, BOOL fFace);
void __fastcall PathSetFacing(PTPATH ptPath, BYTE bDir);
void __stdcall DungeonRoomCopyRects(GAMEROOM *ptRoom, void *ptCoords);
struct COLPOINT * __fastcall FieldTblsAllocPair(void);
void __stdcall FieldTblsFreePair(struct COLPOINT *tField);
void __stdcall FieldTblsSetPair(struct COLPOINT *tField, int nX, int nY);
BOOL __stdcall FieldTblsFindCandidate(struct COLPOINT *tField, PTGAMEROOM hRoom, int nX, int nY, DWORD dwPattern);

PTUNIT * __fastcall DungeonRoomGetUnitListHead(PTGAMEROOM ptRoom);
PTUNIT * __fastcall DungeonRoomGetChangedListHead(PTGAMEROOM ptRoom, DWORD fMarkDirty);

struct MONSTATS
{
	short Id;
	short nBaseId;
	short NextInClass;
	WORD NameStr;
	WORD DescStr;
	BYTE unobserved_a[2];
	BYTE abFlags[4];
	DWORD Code;
	short MonSound;
	short UMonSound;
	short MonStatsEx;
	short MonProp;
	short MonType;
	short AI;
	short spawn;
	char spawnx;
	char spawny;
	char spawnmode;
	BYTE unobserved_25[1];
	short minion[2];
	short wMonEquipRow;
	BYTE PartyMin;
	BYTE PartyMax;
	BYTE Rarity;
	BYTE bMinGrp;
	BYTE bMaxGrp;
	BYTE SparsePopulate;
	short nVelocity;
	short Run;
	short nWalkAnimSpeed;
	short nRunAnimSpeed;
	short MissA1;
	short MissA2;
	short MissS[4];
	short MissC;
	short MissSQ;
	BYTE bChainLength;
	BYTE bChainIndex;
	BYTE bAlign;
	BYTE TransLvl;
	BYTE threat;
	BYTE aidel[3];
	BYTE aidist[3];
	BYTE unobserved_55[1];
	short aip1[3];
	short aip2[3];
	short aip3[3];
	short aip4[3];
	short aip5[3];
	short aip6[3];
	short aip7[3];
	short aip8[3];
	short TreasureClass[3][4];
	BYTE TCQuestId;
	BYTE TCQuestCP;
	BYTE Drain[3];
	BYTE ToBlock[3];
	BYTE Crit;
	BYTE unobserved_a7[1];
	short SkillDamage;
	short Level[3];
	short MinHP[3];
	short MaxHP[3];
	short AC[3];
	short A1TH[3];
	short A2TH[3];
	short S1TH[3];
	short Exp[3];
	short A1MinD[3];
	short A1MaxD[3];
	short A2MinD[3];
	short A2MaxD[3];
	short S1MinD[3];
	short S1MaxD[3];
	char El1Mode;
	char El2Mode;
	char El3Mode;
	char El1Type;
	char El2Type;
	char El3Type;
	BYTE El1Pct[3];
	BYTE El2Pct[3];
	BYTE El3Pct[3];
	BYTE unobserved_10d[1];
	short El1MinD[3];
	short El2MinD[3];
	short El3MinD[3];
	short El1MaxD[3];
	short El2MaxD[3];
	short El3MaxD[3];
	short El1Dur[3];
	short El2Dur[3];
	short El3Dur[3];
	short ResDm[3];
	short ResMa[3];
	short ResFi[3];
	short ResLi[3];
	short ResCo[3];
	short ResPo[3];
	char ColdEffect[3];
	BYTE unobserved_16b[1];
	int SendSkills;
	short Skill[8];
	char Skmode[8];
	short anSkSequence[8];
	char Sklvl[8];
	int nDamageRegen;
	BYTE SplEndDeath;
	BYTE SplGetModeChart;
	BYTE SplEndGeneric;
	BYTE SplClientEnd;
};
typedef struct MONSTATS MONSTATS, *PTMONSTATS;
#define MONSTATS_FLAG_enabled 25
#define MONSTATS_FLAG_rangedtype 28
#define MONSTATS_FLAG_placespawn 23
#define MONSTATS_FLAG_isSpawn 0
#define MONSTATS_FLAG_isMelee 1
#define MONSTATS_FLAG_noRatio 2
#define MONSTATS_FLAG_SetBoss 4
#define MONSTATS_FLAG_BossXfer 5
#define MONSTATS_FLAG_boss 6
#define MONSTATS_FLAG_primeevil 7
#define MONSTATS_FLAG_opendoors 3
#define MONSTATS_FLAG_npc 8
#define MONSTATS_FLAG_interact 9
#define MONSTATS_FLAG_inventory 24
#define MONSTATS_FLAG_inTown 10
#define MONSTATS_FLAG_lUndead 11
#define MONSTATS_FLAG_hUndead 12
#define MONSTATS_FLAG_demon 13
#define MONSTATS_FLAG_flying 14
#define MONSTATS_FLAG_killable 15
#define MONSTATS_FLAG_switchai 16
#define MONSTATS_FLAG_noaura 27
#define MONSTATS_FLAG_nomultishot 17
#define MONSTATS_FLAG_neverCount 18
#define MONSTATS_FLAG_petIgnore 19
#define MONSTATS_FLAG_deathDmg 20
#define MONSTATS_FLAG_genericSpawn 21
#define MONSTATS_FLAG_zoo 22
#define MONSTATS_FLAG_NoShldBlock 26

#define MONSTERS_MAX_COMPOSITE	3

struct BITBUFFER
{
	BYTE *pbData;
	int nLength;
	int nCurByte;
	int nCurBit;
	BOOL fOverflow;
};
typedef struct BITBUFFER BITBUFFER;

typedef int (*FORMULAPROC)(int nParam1, int nParam2, int nParam3, void *pUser);
struct FORMULAFUNCTION
{
	FORMULAPROC pfn;
	int nParams;
};
#define NUM_QUEST_WORDS	48

struct TEXTNODE

{
 	union
	{
		struct D2POOLSYSTEM	*pPool;
		WORD	wId;
	} uHead;
 	union
	{
		WORD	wCount;
		DWORD	dwTag;
	} uCount;
 	struct TEXTNODE	*pNext;
};
typedef struct TEXTNODE TEXTNODE, *PTTEXTNODE;
#define MAX_TEXT_LIST_NODES	8
struct TEXTLISTMSG
{
 	BYTE	bCount;
 	BYTE	unobserved_1;
 	struct
	{
 	BYTE	bTag;
 	BYTE	unobserved_1;
 	WORD	wId;
	} aEntry[MAX_TEXT_LIST_NODES];
};
typedef struct TEXTLISTMSG TEXTLISTMSG, *PTTEXTLISTMSG;
struct PROFZONE
{
 	char	szName[104];
 	__int64	qwTime;
 	int	nCount;
 	BYTE	unobserved_1[4];
};
typedef struct PROFZONE PROFZONE, *PTPROFZONE;
#define NUM_PROF_ZONES	23
struct CHATNODE
{
 	DWORD		dwDuration;
 	DWORD		dwEndFrame;
 	BYTE		field_08;
 	BYTE		unobserved_9[3];
 	DWORD		dwTextBox;
 	char		szBuf[256];
};
typedef struct CHATNODE CHATNODE, *PTCHATNODE;
struct ITEMMODSENTRY
{
 	BYTE		bFlag;
 	DWORD		dwId;
};
struct DRLGACTCTX;
struct LVLMAZETXT;
struct PRESETLEVEL;
struct PRESETSUBINFO;
struct VISINFO
{
 	int			eLevelId;
 	int			anVis[8];
 	int			anWarp[8];
 	struct VISINFO	*ptNext;
};
typedef struct VISINFO VISINFO, *PTVISINFO;
#define LEVEL_ID_NONE		0
#define LEVEL_VIS_MAX		8

typedef void (__stdcall *PFNDRLGROOMBUILT)(struct GAMEROOM *ptRoom);
typedef void (__stdcall *PFNDRLGTOWNPLACED)(int nLevelId, int nFile, int nX, int nY);

struct DRLGROOMWARP
{
 	struct ROOM	*ptDestRoom;
	struct LVLWARPTXT	*ptDef;
 	int			nDefAllowed;
 	struct DRLGTILE	*ptLitTiles;
 	struct DRLGTILE	*ptRoomTiles;
 	struct DRLGROOMWARP	*ptNext;
};
typedef struct DRLGROOMWARP DRLGROOMWARP, *PTDRLGROOMWARP;

struct DRLGROOMLINK
{
 	struct ROOM	*ptOtherRoom;
 	int			nDirection;
 	BYTE		unobserved_8[4];
 	int			nKind;
 	DRLGCOORDS	*ptCoords;
 	struct DRLGROOMLINK	*ptNext;
};
typedef struct DRLGROOMLINK DRLGROOMLINK, *PTDRLGROOMLINK;

struct DRLGFILECYCLE
{
 	int			nDef;
 	int			nFiles;
 	int			nLastFile;
 	struct DRLGFILECYCLE	*ptNext;
};
typedef struct DRLGFILECYCLE DRLGFILECYCLE, *PTDRLGFILECYCLE;

struct DRLGPRESETMARK
{
 	int			nX;
 	int			nY;
 	int			nKind;
};
typedef struct DRLGPRESETMARK DRLGPRESETMARK, *PTDRLGPRESETMARK;

struct DRLGLEVELLINK
{
 	struct DRLGLEVEL	*ptDrlgLevel;
 	int			nDirection;
 	int			nPresetNeighbour;
 	int			field_0c;
 	DRLGCOORDS	*ptCoords;
 	struct DRLGLEVELLINK	*ptNext;
};
typedef struct DRLGLEVELLINK DRLGLEVELLINK, *PTDRLGLEVELLINK;

struct DRLGVERTEX
{
 	int			nX;
 	int			nY;
 	BYTE		bConcaveRun;
 	BYTE		unobserved_9[3];
 	DWORD		dwFlags;
 	struct DRLGVERTEX	*ptNext;
};
typedef struct DRLGVERTEX DRLGVERTEX, *PTDRLGVERTEX;

typedef BOOL (__fastcall *PFNTILESUBTEST)(struct DRLGLEVEL *ptLevel, int nX, int nY);
typedef BOOL (__fastcall *PFNTILESUBFIT)(struct DRLGLEVEL *ptLevel, int nX, int nY, int nDef, int nGrow, int bSides);
typedef BOOL (__fastcall *PFNTILESUBCHECK)(struct DRLGLEVEL *ptLevel, int nX, int nY, int nDest, int nMask, int nCell);
typedef int (__fastcall *PFNTILESUBDEF)(struct DRLGLEVEL *ptLevel, int nStyle, int nSequence);
typedef void (__fastcall *PFNTILESUBCELL)(struct DRLGLEVEL *ptLevel, int nX, int nY);
typedef void (__fastcall *PFNTILESUBSTAMP)(struct DRLGLEVEL *ptLevel, int nX, int nY, int nDef, int nFile, BOOL fBorder);
struct TILESUBCTX
{
 	struct DRLGLEVEL	*ptDrlgLevel;
 	DRLGCOORDS	*ptCellRect;
 	DRLGGRID	*ptDefGrid;
 	DRLGGRID	*ptCellFlagGrid;
 	int			nDefBase;
 	int			nWildcardIndex;
 	int			nType;
 	PFNTILESUBTEST	pfnCellTestOpen;
 	PFNTILESUBFIT	pfnTryPlacePreset;
 	PFNTILESUBCHECK	pfnCheckCell;
 	PFNTILESUBDEF	pfnGetDef;
 	PFNTILESUBCELL	pfnCellClear;
 	PFNTILESUBCELL	pfnCellBlock;
 	PFNTILESUBSTAMP	pfnStampPreset;
};
typedef struct TILESUBCTX TILESUBCTX, *PTTILESUBCTX;

struct OUTDOORENTRY
{
 	int			nX;
 	int			nY;
 	BYTE		bDirection;
 	BYTE		unobserved_9[20 - 9];
};
typedef struct OUTDOORENTRY OUTDOORENTRY, *PTOUTDOORENTRY;

struct OUTDOORINFO
{
 	DWORD		dwFlags;
 	DRLGGRID	tDefGrid;
 	DRLGGRID	tExitGrid;
 	DRLGGRID	tCellFlagGrid;
 	DRLGGRID	field_40;
 	DRLGCOORDS	tCellRect;
 	struct DRLGVERTEX	*ptOutline;
 	struct DRLGVERTEX	*aptEntryPaths[6];
 	OUTDOORENTRY	atEntries[6];
 	OUTDOORENTRY	atEntryEdges[6];
 	OUTDOORENTRY	atMeetingEdges[6];
 	OUTDOORENTRY	atMeetingPoints[6];
 	int			nEntries;
 	struct DRLGLEVELLINK	*ptLevelLinks;
};
typedef struct OUTDOORINFO OUTDOORINFO, *PTOUTDOORINFO;
struct DRLGACTCTX
{
 	struct DRLGLEVEL	*ptFirstLevel;
 	struct D2POOLSYSTEM		*pMemPool;
 	struct HD2ARCHIVE__	*hArchive;
 	struct ACT	*ptOwnerAct;
 	BYTE		bAct;
 	BYTE		unobserved_11[3];
 	D2SEED		tSeed;
 	DWORD		dwDungeonSeed;
 	DWORD		dwMapSeed;
 	DWORD		dwFlags;
 	struct ROOM	atRings[4];
 	struct ROOM	*ptRingCursor;
 	BYTE		bNumTickBuilds;
 	BYTE		bTicksToUpdate;
 	BYTE		unobserved_3de[2];
 	DWORD		dwNumRoomsBuilt;
 	DWORD		dwNumRoomsUnloaded;
 	DWORD		field_3e8;
	BYTE bDifficulty;
	BYTE unobserved_3ed[3];
 	PFNDRLGROOMBUILT	pfnRoomBuilt;
 	PFNDRLGTOWNPLACED	pfnTownPlaced;
 	int			nTombLevelIdA;
	int nTombLevelIdB;
	struct D2FINDTILEKEY **apTileProjects[32];
 	DWORD		dwKurastBorderSide;
 	PTVISINFO	ptVisInfo;
};

struct DRLGLEVEL
{
 	struct DRLGACTCTX	*ptDrlg;
 	DWORD		eLevelId;
 	DWORD		dwLevelType;
 	DWORD		dwDrlgType;
 	DWORD		dwFlags;
 	D2SEED		tSeed;
 	BYTE		unobserved_1c[4];
 	DRLGCOORDS	tCoords;
 	struct ROOM	*ptRoomFirst;
 	int			nNumRooms;
 	union
	{
		struct LVLMAZETXT	*ptMazeDef;
		struct PRESETLEVEL	*ptPreset;
		struct OUTDOORINFO	*pOutdoor;
	}				field_38;
 	struct PRESETSUBINFO	*ptRegionFirst;
 	int			nNextLogic;
 	DRLGPRESETMARK	atPresetMarks[32];
 	int			nNumPresetMarks;
 	int			anWarpRoomX[9];
 	int			anWarpRoomY[9];
 	int			nNumWarpRooms;
 	int			*pnJungleDefs;
 	int			nNumClearings;
 	struct DRLGFILECYCLE	*ptFileCycleFirst;
 	int			nNumClients;
 	int			nFreeCountdown;
 	DWORD		*pdwSavedRoomFlags;
 	struct DRLGLEVEL	*ptNext;
};
typedef struct DRLGLEVEL DRLGLEVEL, *PTDRLGLEVEL;
typedef struct DRLGACTCTX DRLGACTCTX, *PTDRLGACTCTX;
typedef struct ROOM ROOM, *PTROOM;
struct LEVELSREC
{
	int QuestFlag;
	int QuestFlagEx;
	int Layer;
	int SizeX[3];
	int SizeY[3];
	int OffsetX;
	int OffsetY;
	int Depend;
	int DrlgType;
	int LevelType;
	int SubType;
	int SubTheme;
	int SubWaypoint;
	int SubShrine;
	int Vis[8];
	int Warp[8];
	BYTE Intensity;
	BYTE Red;
	BYTE Green;
	BYTE Blue;
	int Portal;
	int Position;
	int SaveMonsters;
	int LOSDraw;
};
typedef struct LEVELSREC LEVELSREC, *PTLEVELSREC;
struct LEVELDATAREC
{
	BYTE Id;
	BYTE unobserved_1[1];
	BYTE Pal;
	BYTE Act;
	BYTE Teleport;
	BYTE Rain;
	BYTE Mud;
	BYTE NoPer;
	BYTE IsInside;
	BYTE DrawEdges;
	BYTE unobserved_a[2];
	int WarpDist;
	short MonLvl[3];
	short MonLvlEx[3];
	int MonDen[3];
	BYTE MonUMin[3];
	BYTE MonUMax[3];
	BYTE MonWndr;
	BYTE MonSpcWalk;
	BYTE Quest;
	BYTE rangedspawn;
	BYTE NumMon;
	BYTE bNumMon;
	BYTE bNumNMon;
	BYTE bNumUMon;
	short mon[25];
	short nmon[25];
	short umon[25];
	short cmon[4];
	WORD cpct[4];
	WORD camt[4];
	BYTE Waypoint;
	BYTE ObjGrp[8];
	BYTE ObjPrb[8];
	char LevelName[40];
	char LevelWarp[40];
	char EntryFile[40];
	BYTE unobserved_16d[1];
	WORD wszLevelName[40];
	WORD wszLevelWarp[40];
	BYTE unobserved_20e[2];
	int Themes;
	int FloorFilter;
	int BlankScreen;
	BYTE SoundEnv;
	BYTE unobserved_21d[3];
};
typedef struct LEVELDATAREC LEVELDATAREC, *PTLEVELDATAREC;
struct PRESETDS1;
struct PRESETUNIT;
struct LVLPRESTTXT;
struct PRESETSUBINFO
{
 	int			nDef;
 	DWORD		nIndex;
 	struct LVLPRESTTXT	*pRecord;
 	struct PRESETDS1	*ptFile;
 	DRLGCOORDS	tCoords;
 	struct DRLGVERTEX	*field_20;
 	struct DRLGGRID	tLinks;
 	struct PRESETUNIT	*ptUnits;
 	DWORD		dwDefUnitsPending;
 	int			nNumPops;
 	int			*pnPopIds;
 	int			*pnPopSubs;
 	int			*pnPopTicks;
 	DRLGCOORDS	*ptPopCoords;
 	struct PRESETSUBINFO	*ptNext;
};
typedef struct PRESETSUBINFO PRESETSUBINFO, *PTPRESETSUBINFO;
struct PRESETLINK
{
 	BYTE		unobserved_0[12];
 	DWORD		dwFlags;
};
typedef struct PRESETLINK PRESETLINK, *PTPRESETLINK;
struct PRESETINFO
{
 	DWORD		dwDef;
 	int			nIndex;
 	PTPRESETSUBINFO	pSubInfo;
 	DWORD		dwFlags;
 	DRLGGRID	atWalls[4];
 	DRLGGRID	atOrientations[4];
 	DRLGGRID	atFloors[2];
 	DRLGGRID	tShadows;
 	PTPRESETLINK	ptLink;
 	struct GAMECOORD	*ptPoints;
 	int			nPoints;
};
typedef struct PRESETINFO PRESETINFO, *PTPRESETINFO;
struct PRESETLEVEL
{
 	PTPRESETSUBINFO	ptRegion;
 	int			nFile;
};
typedef struct PRESETLEVEL PRESETLEVEL, *PTPRESETLEVEL;
struct PRESETROOM
{
 	BYTE		unobserved_0[32];
 	PTPRESETINFO	pInfo;
};
typedef struct PRESETROOM PRESETROOM, *PTPRESETROOM;
struct PRESETFILELIST
{
 	DWORD		nNodes;
 	BYTE		*pArray;
};
typedef struct PRESETFILELIST PRESETFILELIST, *PTPRESETFILELIST;

struct PRESETPATHNODE
{
 	int			nAction;
 	int			nX;
 	int			nY;
};
typedef struct PRESETPATHNODE PRESETPATHNODE, *PTPRESETPATHNODE;

struct PRESETUNIT
{
 	int			nUnitType;
 	int			nClassId;
 	int			nMode;
 	int			nX;
 	int			nY;
 	DWORD		dwFlags;
 	PTPRESETFILELIST	ptPath;
 	struct PRESETUNIT	*ptNext;
};
typedef struct PRESETUNIT PRESETUNIT, *PTPRESETUNIT;

PTPRESETUNIT __fastcall DrlgRoomNewPresetUnit(ROOM *ptRoom, struct D2POOLSYSTEM *pPool, int nType, int nId, int nMode, int nX, int nY);

struct PRESETCLUSTER
{
 	int			nX;
 	int			nY;
 	int			nWidth;
 	int			nHeight;
 	BYTE		unobserved_10[4];
 	int			nAlternates;
};
typedef struct PRESETCLUSTER PRESETCLUSTER, *PTPRESETCLUSTER;

struct PRESETDS1
{
 	int			field_00;
 	int			*pnBuffer;
 	BYTE		unobserved_8[4];
 	int			nSizeX;
 	int			nSizeY;
 	int			nWallLayers;
 	int			nFloorLayers;
 	int			*apnOrientations[4];
 	int			*apnWalls[4];
 	int			*apnFloors[2];
 	int			*pnShadows;
 	int			*field_48;
 	int			nClusters;
 	PTPRESETCLUSTER	ptClusters;
 	PTPRESETUNIT	ptUnits;
 	BYTE		unobserved_58[4];
};
typedef struct PRESETDS1 PRESETDS1, *PTPRESETDS1;

void __fastcall PresetLoadFile(PTPRESETDS1 *pptFile, struct HD2ARCHIVE__ *hArchive, const char *pszFileName);
void __fastcall PresetFreeFile(PTPRESETDS1 *pptFile);

#define GUILD_POST_BUFFER_SIZE	1024
struct MISSILEDATA
{
	BYTE unobserved_0[4];
	short nSpawnClass;
	short nSpawnRadius;
	short nActivateAt;
	short nSkill;
	short nLevel;
	short nRange;
	short nRangeLeft;
	BYTE unobserved_12[2];
	DWORD dwFlags;
	DWORD dwLastCollideType;
	DWORD dwLastCollideId;
	DWORD field_0c;
	DWORD field_10;
	DWORD field_1c;
	DWORD field_20;
	void *ptStream;
};
typedef struct MISSILEDATA MISSILEDATA, *PTMISSILEDATA;

DWORD __stdcall INVENTORYTestItemFits(PTINVENTORY ptInventory, HUNIT hItem);
DWORD __stdcall ITEMSTestTypeGroupMatch(HUNIT hItem1, HUNIT hItem2);

DWORD __stdcall ITEMSDataGetModType(HUNIT hItem);
DWORD __stdcall ITEMSDataGetUniqueOrSetRow(HUNIT hItem);
DWORD __stdcall ITEMSGetType(HUNIT hItem);
BYTE __stdcall ITEMSDataGetPage(HUNIT hItem);
DWORD __stdcall ITEMSGetTypeTwoHanded(HUNIT hItem);
BOOL __stdcall ITEMSTestOneOrTwoHanded(HUNIT hPlayer, HUNIT hItem);
WORD __stdcall ITEMSDataGetVersion(HUNIT hItem);
void __stdcall ITEMSDataSetVersion(HUNIT hItem, WORD wVersion);
BOOL __stdcall ITEMSIsA(HUNIT hItem, int nType);
BOOL __stdcall ITEMSIsAByIndex(DWORD dwItemClassIndex, int nType);
#define ITEMTYPE_WEAPON_TYPE 45
BYTE __stdcall ITEMSGetCategory(HUNIT hItem);
PTINVLISTNODE __stdcall INVENTORYListFindNode(void *ptContainer, HUNIT hItem);

void __stdcall ITEMSGetTypeInvWidthHeight(HUNIT hItem, BYTE *pbInvWidth, BYTE *pbInvHeight, const char *pszFile, int nLine);
BYTE __stdcall ITEMSGetTypeComponent(HUNIT hItem);
DWORD __stdcall ITEMSTestTypeBodyLocEqual(HUNIT hItem, DWORD dwValue);
DWORD __stdcall ITEMSTestFitsInventorySpace(HUNIT hItem, HUNIT hOwner, BOOL fSockets, int *pnFitsWidth, int *pnFitsHeight, int *pnFitsCount);
BOOL __stdcall ITEMSTestEffectsActive(HUNIT hItem);
DWORD __stdcall ITEMSGetTypeBelt(HUNIT hItem);
void __stdcall UnitSetX(PTUNIT ptUnit, DWORD dwX);
void __stdcall UnitSetY(PTUNIT ptUnit, DWORD dwY);
int __stdcall UnitGetInvRecordIndex(HUNIT hUnit, BYTE bPage, BOOL fBigCube);
DWORD __stdcall UnitGetItemCodeValue(HUNIT hItem);
BOOL __stdcall COMPOSITTestSlotMember(int nSlot);
DWORD __stdcall COMPOSITGetUnitWeaponClass(PTUNIT hUnit, PTINVENTORY ptInventory, DWORD *pdwIndexOut, int nMode, DWORD dwTranslateMode);
PTINVLISTNODE __stdcall INVENTORYNodeGetNext(PTINVLISTNODE ptNode);
HUNIT __stdcall INVENTORYNodeGetKeyA(PTINVLISTNODE ptNode);

void __cdecl LoggingWrite(int nArg1, int nArg2, int nArg3, DWORD dwFlags, const char *pszFile, int nLine, const char *pszFormat, ...);

PTSKILL __fastcall SkillsHeadGetLeftSkill(PTSKILLHEAD ptInfo);
int __stdcall SkillsGetTypeReqLevel(int nSkillId);
PTSKILL __fastcall SkillsHeadGetRightSkill(PTSKILLHEAD ptInfo);
PTSKILL __fastcall SkillsHeadGetThirdCached(PTSKILLHEAD ptInfo);
void __fastcall SkillsHeadSetThirdCached(PTSKILLHEAD ptInfo, PTSKILL ptSkill);

BOOL __fastcall StatsUnitTestFormState(HUNIT hUnit);

void __stdcall StatsUnitSetActiveStateBit(HUNIT hUnit, int nShift, BOOL fSet);
void __stdcall StepLeaveRoom(PTPATH ptPath);

struct COLPOINT
{
	int nX;
	int nY;
};
typedef struct COLPOINT COLPOINT, *PTCOLPOINT;

struct MONSTERDATA
{
 	struct MONSTATS	*ptMonStats;
	BYTE abComponentVariations[16];
	WORD wNameSeed;
	WORD wTypeFlags;
	DWORD field_18;
	BYTE abUniqueMods[9];
	BYTE unobserved_25;
	WORD wSuperUnique;
 	struct AIGENERAL	*ptAi;
 	struct MONMODEDATA	*ptModeData;
 	struct THREATNODE	**pptThreats;
 	DWORD		dwTargetCmdArg;
 	int			eTargetCmd;
 	DWORD		adwHpTrack[5];
	void *field_50;
	int field_54;
	int nLevelId;
	WORD wFlags5c;
	BYTE unobserved_5e[2];
};
typedef struct MONSTERDATA MONSTERDATA, *PTMONSTERDATA;

int __stdcall DataTblsGetExpRatio(int nLevel);
DWORD __stdcall DataTblsGetCompCode(int nIndex);
HUNIT __stdcall UnitAlloc(struct D2POOLSYSTEM *pMemPool, DWORD eType);
void __stdcall UnitFree(HUNIT hUnit);
void __stdcall StatsSetListSkill(PTSTATLIST ptList, DWORD dwSkill);
DWORD __stdcall StatsGetListSkill(PTSTATLIST ptList);
void __stdcall StatsSetListSkillLevel(PTSTATLIST ptList, DWORD dwSkillLevel);
DWORD __stdcall StatsGetListSkillLevel(PTSTATLIST ptList);
int __stdcall StatsUnitGetFullEntries(HUNIT hUnit, PTSTATENTRY ptEntries, int nMax);
int __stdcall StatsListGetStatEntries(PTSTATLIST ptList, int nStat, PTSTATENTRY ptEntries, int nMax);
int __stdcall StatsUnitGetStatEntries(HUNIT hUnit, int nStat, PTSTATENTRY ptEntries, int nMax);
BOOL __stdcall StatsUnitTestRemovedByHit(HUNIT hUnit);
int __stdcall StatsUnitCalcValue(HUNIT hUnit, int nStat);
BOOL __stdcall StatsItemSwitchOn(HUNIT hUnit, HUNIT hItem);
BOOL __stdcall StatsItemSwitchOff(HUNIT hUnit, HUNIT hItem);
int __stdcall INVENTORYGetSlotIndex(PTINVENTORY ptInventory, HUNIT hItem);
BOOL __stdcall UnitRoomAddUnit(HUNIT hUnit, struct GAMEROOM *hRoom, BOOL fAssert);
DWORD __stdcall PathGetCollisionPattern(HUNIT hUnit, int nUnitSize);
DWORD __stdcall PathGetCollisionPatternOfClass(int nClass);
BYTE __stdcall MissileGetElemType(int nMissile);
void __stdcall PathSetStepCount(PTPATH ptPath, int nSteps);
BOOL __stdcall ITEMSGetCharges(HUNIT hItem, int nSkill, int nLevel, int *pnCharges, PTSTATLIST *pptStatList);
BOOL __stdcall StatsListSetValueForUnit(PTSTATLIST ptStatsList, int eStat, int nValue, WORD wLayer, HUNIT hUnit);
void __stdcall StatsListSetValueForUnitB(PTSTATLIST ptStatsList, int eStat, int nValue, WORD wLayer, HUNIT hUnit);
char *__stdcall DataTblsGetUnitName(HUNIT hUnit, char *pszOut);
char *__stdcall DataTblsGetUnitClassName(int nUnitType, short nClass, char *pszOut);
HUNIT __stdcall INVENTORYGetSecondWeapon(PTINVENTORY ptInventory);
int __stdcall StatsListGetCount(PTSTATLIST ptList);
int __stdcall StatsUnitGetFullCount(HUNIT hUnit);
HUNIT __stdcall INVENTORYFindGridItemByCode(PTINVENTORY ptInventory, DWORD dwCode, HUNIT hAfter);
int __stdcall StatsUnitGetBonusValue(HUNIT hUnit, int eStat, WORD wLayer);
int __stdcall DataTblsGetMaxLevel(int nClass);
BOOL __fastcall INVENTORYUnlinkItem(HUNIT hItem);
short __stdcall ITEMSGetTypeStrBonus(HUNIT hItem);
short __stdcall ITEMSGetTypeDexBonus(HUNIT hItem);
BOOL __stdcall CollisnTestLine(GAMEROOM *hRoom, PTCOLPOINT ptFrom, PTCOLPOINT ptTo, DWORD dwPattern);
int __stdcall SkillsCalcSkillsFormula(HUNIT hUnit, int nCalc, int nSkill, int nLevel);
BOOL __stdcall UnitIsNearObject(HUNIT hUnit, HUNIT hObject);

typedef BOOL (__fastcall *PFNUNITUTILTEST)(PTUNIT ptUnit, void *pParam);

typedef DWORD (__stdcall *PFNROOMCALLBACK)(GAMEROOM *ptNear, void *pContext);

struct ITEMMODSREC3
{
	BYTE ab[10];
};
typedef struct ITEMMODSREC3 ITEMMODSREC3, *PTITEMMODSREC3;

struct ITEMBRIEF
{
	int nClassId;
	WORD wX;
	WORD wY;
	BYTE bMode;
	DWORD dwFlags;
	BYTE bPage;
	BYTE bCategory;
	int nSocketed;
};
typedef struct ITEMBRIEF ITEMBRIEF;

typedef int(__fastcall *PFNSPAWNCLASS)(HUNIT);

struct MONKILLSRECORD
{
 	int			nKind;
 	DWORD		dwComponentTR;
 	DWORD		dwComponentHD;
 	DWORD		dwComponentLH;
 	DWORD		dwComponentSH;
 	DWORD		dwComponentRH;
 	int			nLife;
 	int			nDefense;
 	int			nLevel;
 	int			nDamageMin;
 	int			nDamageMax;
 	DWORD		nHireSpecial;
 	int			nSkillLevel;
 	int			nCost;
 	WORD		wFlags;
};
typedef struct MONKILLSRECORD MONKILLSRECORD, *PTMONKILLSRECORD;
struct HIREOFFER
{
	int nId;
	int nLevel;
	int nLife;
	int nStrength;
	int nDexterity;
	int nCost;
	int nExperience;
	int nDefense;
	int nDamageMin;
	int nDamageMax;
	int nShare;
	int nResist;
	int nDescription;
	BOOL fValid;
	WORD wFlags;
};
typedef struct HIREOFFER HIREOFFER, *PTHIREOFFER;

struct STATCONTAINER
{
 	BYTE	unobserved_0[76];
 	int	nNum;
};
typedef void (__fastcall *PFNSTATCHANGE)(HUNIT hUnit, int eStat, int nValue, DWORD dwArg);

typedef void (__fastcall *PFNMISSTREAMHIT)(HUNIT hMissile, HUNIT hUnit);
typedef HUNIT (__fastcall *PFNMISSTREAMCREATE)(void *pGame, HUNIT hUnit, int nX, int nY, int nRange, int nKind, BYTE bDirection);
typedef void (__fastcall *PFNMISSTREAMFREE)(HUNIT hUnit);

struct UNITFINDSRECORD
{
	struct D2POOLSYSTEM *pPool;
	void *phUnitsArray;
};
typedef struct UNITFINDSRECORD UNITFINDSRECORD, *PTUNITFINDSRECORD;
typedef BOOL(__fastcall *PFNUNITTEST)(PTUNIT, DWORD);
typedef BOOL(__fastcall *PFNUNITFIND)(PTUNIT, struct UNITFINDARGS *);
struct UNITFINDARGS
{
	DWORD dwFlags;
	BYTE unobserved_4[4];
	PTUNIT hExcluded;
	int nX;
	int nY;
	int nDistance;
	int nMaxMatches;
	int nMatches;
	PTCOLPOINT pFieldPair;
	PFNUNITFIND pfnFind;
};
typedef struct UNITFINDARGS UNITFINDARGS, *PTUNITFINDARGS;
struct UNITFINDDATA
{
	struct D2POOLSYSTEM *pPool;
	PTUNIT *phUnitsArray;
	PTGAMEROOM hRoom;
	PFNUNITTEST pfnUnitTest;
	DWORD dwData;
	DWORD dwFlags;
	DWORD nNumUnits;
	DWORD nMaxUnits;
	int nX;
	int nY;
	int nRadius;
};
typedef struct UNITFINDDATA UNITFINDDATA, *PTUNITFINDDATA;

WORD __fastcall CollisnMoveSize(GAMEROOM *hRoom, int nX, int nY, int nNewX, int nNewY, int nSize, DWORD dwPattern, DWORD dwTestPattern);
WORD __fastcall CollisnMovePattern(GAMEROOM *hRoom, int nX, int nY, int nNewX, int nNewY, int ePattern, DWORD dwPattern, DWORD dwTestPattern);
void __fastcall CollisnDualUpdate(PTGAMEROOM hFromRoom, DWORD dwFromX, DWORD dwFromY, PTGAMEROOM hToRoom, DWORD dwToX, DWORD dwToY, DWORD dwCollisionPattern, DWORD dwCollisionMask);
WORD __stdcall CollisnTestPoint(GAMEROOM *hRoom, int nX, int nY, DWORD dwPattern);
WORD __stdcall CollisnTestSize(GAMEROOM *hRoom, int nX, int nY, int nSize, DWORD dwPattern);
BOOL __stdcall CollisnTestPatternAny(GAMEROOM *hRoom, int nX, int nY, int ePattern, DWORD dwPattern);
void __stdcall CollisnClearSize(GAMEROOM *hRoom, int nX, int nY, int nSize, DWORD dwPattern);
void __stdcall CollisnClearArea(GAMEROOM *hRoom, int nX, int nY, int nWidth, int nHeight, DWORD dwPattern);
void __stdcall CollisnClearPattern(GAMEROOM *hRoom, int nX, int nY, int ePattern, DWORD dwPattern);
void __stdcall CollisnSetSize(GAMEROOM *hRoom, int nX, int nY, int nSize, DWORD dwPattern);
void __stdcall CollisnSetArea(GAMEROOM *hRoom, int nX, int nY, int nWidth, int nHeight, DWORD dwPattern);
void __stdcall CollisnSetPattern(GAMEROOM *hRoom, int nX, int nY, int ePattern, DWORD dwPattern);
GAMEROOM * __stdcall CollisnFindSpawnPointNear(GAMEROOM *hRoom, PTCOLPOINT ptSpawnPoint, int nSize, DWORD dwPattern, BOOL fFallback);
DWORD __fastcall CollisnGetZero(void);
void __stdcall CollisnSetPoint(GAMEROOM *hRoom, int nX, int nY, DWORD dwPattern);
void __stdcall CollisnClearPoint(GAMEROOM *hRoom, int nX, int nY, DWORD dwPattern);
WORD __stdcall CollisnTestArea(GAMEROOM *hRoom, int nX, int nY, int nWidth, int nHeight, DWORD dwPattern);
WORD __stdcall CollisnTestPattern(GAMEROOM *hRoom, int nX, int nY, int ePattern, DWORD dwPattern);
GAMEROOM * __stdcall CollisnFindSpawnPointRadius(GAMEROOM *hRoom, PTCOLPOINT ptSpawnPoint, int nSize, DWORD dwPattern, BOOL fFallback, int nMaxRadius);
GAMEROOM * __stdcall CollisnFindSpawnPointStep(GAMEROOM *hRoom, PTCOLPOINT ptSpawnPoint, int nSize, DWORD dwPattern, int nStep);
GAMEROOM * __stdcall CollisnFindSpawnPointField(GAMEROOM *hRoom, PTCOLPOINT ptSpawnPoint, PTCOLPOINT ptField, int nSize, DWORD dwPattern, DWORD dwFieldPattern, BOOL fFallback);
void __fastcall CollisnFindFreeArea(GAMEROOM *hRoom, PTCOLPOINT ptCoord, int nSize, DWORD dwPattern, GAMEROOM **pptRoom);

void __stdcall COMPOSITGetCofName(HUNIT hUnit, DWORD nClass, DWORD nMode, DWORD eTOU, PTINVENTORY ptInventory, char *pszOut, DWORD *pdwWeaponClass, BOOL fPath, BOOL fResolve);
void __stdcall COMPOSITGetCofNameForUnit(PTUNIT hUnit, char *pszOut, DWORD *pdwWeaponClass, DWORD dwFullPath, DWORD dwResolve, PTINVENTORY ptInventory, DWORD dwMode);
DWORD __stdcall COMPOSITGetWeaponClass(HUNIT hUnit, DWORD eTOU, DWORD nClass, DWORD nMode, PTINVENTORY ptInventory, DWORD *pdwIndex);
BOOL __stdcall COMPOSITIsRangedAttack(PTUNIT hUnit);
DWORD __stdcall COMPOSITGetComponentByte(int eComponent, BYTE *pbRecord);
DWORD __stdcall COMPOSITGetWeaponClassIndex(DWORD dwCode);

void __stdcall AnimTblsSetUnitAnimSpeed(PTUNIT hUnit, DWORD dwSpeed);
BOOL __stdcall AnimTblsGetAnimInfo(char *pszName, int *pnFrames, int *pnSpeed, int *pnFirstFrame);

void __stdcall FieldTblsGetCenter(int *pnX, int *pnY);
int __fastcall FieldTblsGetWidth(void);
int __fastcall FieldTblsGetHeight(void);
int __stdcall FieldTblsGetAt(PTCOLPOINT tField, int nX, int nY);
BOOL __stdcall FieldTblsStep(struct COLPOINT *tField, int *pnX, int *pnY);

DWORD __stdcall ItemTblsGetItemIndex(int nIndex);
int __stdcall ItemTblsFindItemIndexByCode(DWORD dwCode);
int * __fastcall ItemTblsGetGambleItems(void);

struct MONSEQTXT * __stdcall OverlayTblsGetAnimSequence(PTUNIT hUnit);
DWORD __stdcall SequenceGetLengthFixed(PTUNIT hUnit);
DWORD __stdcall SequenceGetFrameCount(PTUNIT hUnit);

PTACT __stdcall DungeonNewAct(BYTE bAct, DWORD dwMapSeed, DWORD dwClient, DWORD dwGame, BYTE bDifficulty, struct D2POOLSYSTEM *pPool, int nInitLevel, PFNDRLGROOMBUILT pfnRoomBuilt, PFNDRLGTOWNPLACED pfnTownPlaced);
DWORD __stdcall DungeonFreeAct(PTACT ptAct);
void __stdcall DungeonRoomSetWarpsDefAllowed(PTGAMEROOM ptRoom, int nValue);
struct DRLGTILE *__stdcall DungeonActGetTile(PTACT ptAct);
DWORD __stdcall DungeonRoomsOverlap(GAMEROOM *ptFirst, GAMEROOM *ptSecond);
DWORD __stdcall DungeonRoomTestPointInSecondRect(GAMEROOM *hRoom, int nX, int nY);
DWORD __stdcall DungeonRoomGetSecondRectShape(GAMEROOM *pPrimary, DWORD dwUnused);
GAMEROOM * __stdcall DungeonTestRoomGame(ACT *hRoom, int nX, int nY);
GAMEROOM * __stdcall DungeonRoomFindNearByPoint(GAMEROOM *ptRoom, int nX, int nY);
void __stdcall DungeonRoomForEachNear(GAMEROOM *ptRoom, PFNROOMCALLBACK pfnRoomCallback, void *pContext);
void __stdcall DungeonRoomGetScaledBounds(GAMEROOM *hRoom, GAMERECTLTRB *prc);
void __stdcall DungeonRoomGetRectLTRB(GAMEROOM *pRoom, GAMERECTLTRB *prc);
void __stdcall DungeonRoomGetLight(PTGAMEROOM ptRoom, BYTE *pbIntensity, BYTE *pbRed, BYTE *pbGreen, BYTE *pbBlue);
GAMEROOM * __stdcall DungeonActFindRoomByPoint(PTACT hAct, int nX, int nY);
GAMEROOM *__stdcall DungeonGetWarpRoom(PTACT ptAct, int nLevelId, DWORD dwArg, int *pnX, int *pnY);
GAMEROOM *__stdcall DungeonGetActStartRoom(PTACT ptAct, int nLevelId, DWORD dwArg, int *pnX, int *pnY, DWORD dwArg6);
HUNIT __stdcall DungeonRoomGetUnitList(PTGAMEROOM ptRoom);
void __stdcall DungeonRoomIncPlayerUnits(PTGAMEROOM ptRoom);
DWORD __stdcall DungeonRoomGetPlayerUnits(PTGAMEROOM ptRoom);
void __stdcall DungeonRoomDecPlayerUnits(PTGAMEROOM ptRoom);
PTPRESETUNIT __stdcall DungeonRoomGetPresetUnits(PTGAMEROOM ptRoom);
void __stdcall DungeonActFindRoomA(PTACT ptAct, DWORD dwLevelId, DWORD dwX, DWORD dwY, PTGAMEROOM ptRoom);
void __stdcall DungeonActFindRoomB(PTACT ptAct, DWORD dwLevelId, DWORD dwX, DWORD dwY, PTGAMEROOM ptRoom);
void __stdcall DungeonRoomSwitch(PTGAMEROOM ptFrom, PTGAMEROOM ptTo);
PTGAMEROOM __stdcall DungeonActGetLevelRoom(PTACT ptAct, DWORD dwX, DWORD dwY);
GAMEROOM * __stdcall DungeonActGetFirstRoom(PTACT ptAct);
int __stdcall DungeonRoomGetVisLevel(PTGAMEROOM ptRoom, int nIndex);
DWORD __stdcall DungeonRoomGetLevelIdChecked(PTGAMEROOM ptRoom);
BOOL __stdcall DungeonRoomHasExitFlags(PTGAMEROOM ptRoom);
const char *__stdcall DungeonRoomGetFileName(PTGAMEROOM ptRoom);
void __stdcall DungeonRoomAddNode(struct GAMEROOM *ptRoom, DWORD dwType, DWORD dwUnitId);
void __stdcall DungeonRoomFreeNodes(PTGAMEROOM ptRoom);
PTDUNGEONROOMNODE __stdcall DungeonRoomGetNodes(PTGAMEROOM ptRoom);
GAMEROOM *__stdcall DungeonActGetFirstActiveRoom(PTACT ptAct);
GAMEROOM *__stdcall DungeonActGetNextActiveRoom(PTACT ptAct, PTGAMEROOM ptRoom);
BOOL __stdcall DungeonRoomCanRelease(PTACT ptAct, PTGAMEROOM ptRoom);
BOOL __stdcall DungeonRoomIsIdle(PTGAMEROOM ptRoom);
BOOL __stdcall DungeonRoomNearAllFlagged(PTGAMEROOM ptRoom);
DWORD __stdcall DungeonRoomTestPopulated(PTGAMEROOM ptRoom);
void __stdcall DungeonRoomSetPopulated(PTGAMEROOM ptRoom, BOOL fSet);
void __stdcall DungeonRoomAddClient(PTGAMEROOM ptRoom, GAMEROOM *hClient);
void __stdcall DungeonRoomRemoveClient(PTGAMEROOM ptRoom, GAMEROOM *hClient);
DWORD __stdcall DungeonRoomTickEmptyCounter(PTGAMEROOM ptRoom);
void __stdcall DungeonActRemoveRoom(PTACT ptAct, PTGAMEROOM ptRoom);
void __stdcall DungeonRoomChangeLevel(PTGAMEROOM ptFrom, PTGAMEROOM ptTo);
void __stdcall DungeonActFreeIdleLevels(PTACT ptAct);
DWORD __stdcall DungeonRoomGetKindFlag(PTGAMEROOM ptRoom);
struct DRLGACTCTX * __stdcall DungeonActGetDrlgAct(PTACT ptAct);
DWORD __stdcall DungeonActGetMapSeed(PTACT ptAct);
struct ROOM * __fastcall DungeonRoomGetDrlgRoom(PTGAMEROOM ptRoom);
BOOL __stdcall DungeonLevelIsTown(int nLevelId);
BOOL __stdcall DungeonRoomIsTown(PTGAMEROOM ptRoom);
BOOL __stdcall DungeonRoomIsNone(PTGAMEROOM ptRoom);
DWORD __stdcall DungeonRoomTestSkipsChangedList(PTGAMEROOM ptRoom);
DWORD __stdcall DungeonActGetTownLevelId(BYTE bAct);
DWORD __stdcall DungeonRoomGetOutdoorFlag(PTGAMEROOM ptRoom);
int __stdcall DungeonActCountLevelRooms(PTACT ptAct, int nLevelId);
int *__stdcall DungeonRoomGetLevelWarpX(PTGAMEROOM ptRoom);
void __stdcall DungeonRoomShowWarpTiles(PTGAMEROOM ptRoom, int nExit);
void __stdcall DungeonRoomHideWarpTiles(PTGAMEROOM ptRoom, int nExit);
void __stdcall DungeonRoomUpdateDoors(PTGAMEROOM ptRoom, int nX, int nY, BOOL fReopen);
void __stdcall DungeonRoomGetPoints(PTGAMEROOM ptRoom, struct GAMECOORD **pptPoints, int *pnCount);
int __stdcall DungeonGetLogicValue(PTGAMEROOM ptRoom, int nX, int nY);
PTDRLGLOGICNODE __stdcall DungeonRoomGetLogicNode(PTGAMEROOM ptRoom, int nX, int nY);
PTDRLGLOGICNODE __stdcall DungeonRoomGetLogicList(PTGAMEROOM ptRoom);
void __stdcall DungeonGetPortalLevels(struct D2POOLSYSTEM *pPool, DWORD dwMask, int **ppnLevels, int *pnCount);
DWORD __stdcall DungeonGetPortalLevelBit(int nLevelId);
DWORD __stdcall DungeonActGetInitialLevelId(PTACT ptAct);
int __stdcall DungeonActGetDrawnLevel(PTACT ptAct);
void __stdcall DungeonRoomSetHold(PTGAMEROOM ptRoom, BOOL fClear);
void __stdcall DungeonRoomAnimateNear(PTGAMEROOM ptRoom);
void __stdcall DungeonActSyncAnimFrames(PTACT ptAct, PTGAMEROOM ptFrom, PTGAMEROOM ptTo);
void __stdcall DungeonActSetRoomMadeCallback(PTACT ptAct, DWORD dwValue);
void __stdcall DungeonRoomRingBufferPush(PTGAMEROOM hRoom, DWORD dwValue);

void __stdcall DungeonCalcSubtileToScreen(int *pnA, int *pnB);
void __stdcall DungeonCalcScaledSubtileToScreen(int *pnA, int *pnB);
void __stdcall DungeonCalcScreenToTile(int *pnA, int *pnB);
void __stdcall DungeonCalcTileToScreen(int *pnA, int *pnB);
void __stdcall DungeonCalcScreenToTileFloor(int nA, int nB, int *pnOut1, int *pnOut2);
void __stdcall DungeonCalcTileToScreenOffset(int nA, int nB, int *pnOut1, int *pnOut2);
void __stdcall EnvComputeTileBoundsPair(int nA, int nB, int *pnOutC, int *pnOutD);
void __stdcall EnvComputeScreenOriginPair(int nA, int nB, int *pnOutC, int *pnOutD);
void __stdcall EnvTileToSubtilePair(int nA, int nB, int *pnOutA, int *pnOutB);
void __stdcall EnvSubtileToTilePair(int nA, int nB, int *pnOutA, int *pnOutB);
void __stdcall EnvScreenToTilePair(int *pnA, int *pnB);
void __stdcall EnvScreenToTilePairRaw(int *pnA, int *pnB);
void __stdcall EnvTileToSubtile(int *pnA, int *pnB);

PTINVENTORY __stdcall INVENTORYCreate(struct D2POOLSYSTEM *pPool, HUNIT hOwner);
void __stdcall INVENTORYDestroy(PTINVENTORY ptInventory);
BOOL __stdcall INVENTORYTestHasItem(PTINVENTORY ptInventory, HUNIT hItemKey);
HUNIT __stdcall INVENTORYRemoveItem(PTINVENTORY ptInventory, HUNIT hItemKey);
BOOL __stdcall INVENTORYAddItem(PTINVENTORY ptInventory, HUNIT hItem, DWORD dwCategory);
PTINVLISTNODE __stdcall INVENTORYGetCategoryListHead(PTINVENTORY ptInventory);
void * __stdcall INVENTORYGetCategoryListHeadAlt(PTINVENTORY ptInventory);
BOOL __stdcall INVENTORYFindFreeSpace(PTINVENTORY ptInventory, HUNIT hItem, int nRecord, int *pnX, int *pnY, BYTE bPage);
BOOL __stdcall INVENTORYPlaceItem(PTINVENTORY ptInventory, HUNIT hItem, int nRecord, DWORD dwClient, BYTE bPage, const char *szFile, int nLine);
BOOL __stdcall INVENTORYTestPlaceAt(PTINVENTORY ptInventory, HUNIT hItem, int nX, int nY, int nRecord, HUNIT *phItemFound, int *pnCount, BYTE bPage);
BOOL __stdcall INVENTORYTestSwapAt(PTINVENTORY ptInventory, HUNIT hItem, int nX, int nY, int nRecord, HUNIT *phItemFound, BYTE bPage, BOOL fNoCube);
BOOL __stdcall INVENTORYPlaceItemAt(PTINVENTORY ptInventory, HUNIT hItem, int nX, int nY, int nRecord, DWORD dwClient, BYTE bPage);
void __stdcall INVENTORYRemoveItemAt(DWORD dwUnused1, DWORD dwUnused2, PTINVENTORY ptInventory, int nX, int nY, int nRecord, DWORD dwClient, BYTE bPage);
void __stdcall INVENTORYClearGrid(PTINVENTORY ptInventory);
HUNIT __stdcall INVENTORYGetItemAt(PTINVENTORY ptInventory, int nCurrRow, int nCurrCol, int *pnItemX, int *pnItemY, int nRecord, BYTE bPage);
BOOL __stdcall INVENTORYSetLocSlot(PTINVENTORY ptInventory, HUNIT hValue, int nIndex);
HUNIT __stdcall INVENTORYGetLocSlot(PTINVENTORY ptInventory, int nIndex);
void __stdcall INVENTORYClearLocSlot(PTINVENTORY ptInventory, int nIndex);
void __stdcall INVENTORYGetEquipField(HUNIT hUnit, PTINVENTORY ptInventory, HUNIT *phItem, DWORD dwSlotSel);
BOOL __stdcall INVENTORYTestEquipCompat(PTINVENTORY hInventory, DWORD dwWeaponClass);
HUNIT __stdcall INVENTORYFindEquippedMatch(PTINVENTORY ptInventory);
HUNIT __stdcall INVENTORYGetBodyLocItem(PTINVENTORY ptInventory, int nLoc);
int __stdcall INVENTORYFindSlotIndex(PTINVENTORY ptInventory, HUNIT hItem);
void __stdcall INVENTORYSetCursorItem(PTINVENTORY ptInventory, HUNIT hCursorItem);
HUNIT __stdcall INVENTORYGetCursorItem(PTINVENTORY ptInventory);
HUNIT __stdcall INVENTORYFindGridStack(PTINVENTORY ptInventory, HUNIT hItem, HUNIT hExclude);
HUNIT __stdcall INVENTORYFindEquippedStack(PTINVENTORY ptInventory, HUNIT hItem, HUNIT hExclude);
HUNIT __stdcall INVENTORYFindGridBook(PTINVENTORY ptInventory, HUNIT hItem2, HUNIT hExclude);
int __stdcall INVENTORYCountFreeCells(HUNIT hUnit);
BOOL __stdcall INVENTORYPlaceBeltItem(PTINVENTORY ptInventory, HUNIT hItem, int nSlot);
void __stdcall INVENTORYClearBeltSlot(PTINVENTORY ptInventory, int nSlot);
BOOL __stdcall INVENTORYFindBeltSlot(PTINVENTORY ptInventory, HUNIT hItem, int *pnSlot);
BOOL __stdcall INVENTORYAddBeltItem(PTINVENTORY ptInventory, HUNIT hItem);
HUNIT __stdcall INVENTORYGetBeltSlot(PTINVENTORY ptInventory, int nSlot);
BOOL __stdcall INVENTORYGetBeltSlotFor(PTINVENTORY ptInventory, HUNIT hItem, int nSlot, HUNIT *phItem);
BOOL __stdcall INVENTORYFindShieldInHands(PTINVENTORY ptInventory, HUNIT *phItem);
BOOL __stdcall INVENTORYGetWeapon(PTINVENTORY ptInventory, HUNIT *phItem, int *pnLoc, BOOL *pfPrimaryWeapon);
BOOL __stdcall INVENTORYTestTorsoArmorWorn(PTINVENTORY ptInventory);
BOOL __stdcall INVENTORYTestSlotFits(PTINVENTORY ptInventory, DWORD dwItem, int nSlotIndex, DWORD dwRecord);
void __stdcall INVENTORYClearCategoryList(PTINVENTORY ptInventory);
void * __stdcall INVENTORYGetDeltaListHead(PTINVENTORY ptInventory);
void __stdcall INVENTORYClearDeltaList(PTINVENTORY ptInventory);
BOOL __stdcall INVENTORYTestHasDeltaKey(PTINVENTORY ptInventory, DWORD dwItemId);
void __stdcall INVENTORYAddDeltaNode(PTINVENTORY ptInventory, HUNIT hItem);
HUNIT __stdcall INVENTORYNodeGetKeyB(PTINVLISTNODE ptNode);
DWORD __stdcall INVENTORYNodeGetDeltaItemId(PTINVLISTNODE ptNode);
DWORD __stdcall INVENTORYGetCategoryListCount(PTINVENTORY ptInventory);
HUNIT __stdcall INVENTORYFindGridItemByType(PTINVENTORY ptInventory, DWORD dwItemType, HUNIT hExclude);
HUNIT __stdcall INVENTORYFindEquippedByType(PTINVENTORY ptInventory, DWORD dwItemType, HUNIT hExclude);
HUNIT __stdcall INVENTORYFindEquippedByCode(PTINVENTORY ptInventory, DWORD dwCode, HUNIT hExclude);
DWORD __stdcall INVENTORYCountEquippedSetItems(PTINVENTORY ptInventory, DWORD dwSetRow);
void __stdcall INVENTORYOfferAddDelta(PTINVENTORY hInventory, HUNIT hAddItem);
void __stdcall INVENTORYOfferRemoveDelta(PTINVENTORY hInventory, HUNIT hRemoveItem);
int __stdcall INVENTORYTestCanEquipSlot(HUNIT hPlayer, PTINVENTORY ptInventory);
void __stdcall INVENTORYSetOwnerId(PTINVENTORY ptInventory, DWORD dwValue);
DWORD __stdcall INVENTORYGetOwnerId(PTINVENTORY ptInventory);
void __stdcall INVENTORYAppendTrackedNode(PTINVENTORY ptInventory, DWORD dwKey, DWORD dwHire, DWORD dwKind);
BOOL __stdcall INVENTORYRemoveTrackedNode(PTINVENTORY ptInventory, DWORD dwKey, DWORD dwKind);
void * __stdcall INVENTORYGetTrackedListHead(PTINVENTORY ptInventory);
DWORD __stdcall INVENTORYGetTrackedListCount(PTINVENTORY ptInventory);
DWORD __stdcall INVENTORYNodeGetTrackedNext(PTINVLISTNODE ptNode);
HUNIT __stdcall INVENTORYNodeGetTrackedKey(PTINVLISTNODE ptNode);
DWORD __stdcall INVENTORYNodeGetTrackedData(PTINVLISTNODE ptNode);
DWORD __stdcall INVENTORYNodeGetTrackedFlag(PTINVLISTNODE ptNode);
void __stdcall INVENTORYWriteSaveHeaderItems(HUNIT hUnit, BYTE *pbGfx, BYTE *pbColors);
void __stdcall INVENTORYNothing(DWORD dwUnused1, DWORD dwUnused2);
int __stdcall INVENTORYTestBodyLocPlace(HUNIT hUnit, int nLoc, HUNIT hItem, BOOL fNoFitTest);
DWORD __stdcall INVENTORYNodeGetItemId(PTINVLISTNODE ptNode);
DWORD __stdcall INVENTORYNodeGetCategory(PTINVLISTNODE ptNode);
void __stdcall INVENTORYNodeSetAcceptedIfWeapon(PTINVLISTNODE ptNode, DWORD dwValue);
DWORD __stdcall INVENTORYNodeGetAccepted(PTINVLISTNODE ptNode);
BOOL __stdcall INVENTORYSoftReset(PTINVENTORY ptInventory);
BOOL __stdcall INVENTORYTestTradeSpace(struct D2POOLSYSTEM *pPool, HUNIT hUnit1, HUNIT hUnit2, BOOL *pfFirstFits);

DWORD __stdcall SkillsLookupKeyAFromKeyB(DWORD nSkillId);
int __stdcall SkillsCalcFormulaValue(HUNIT hUnit, BYTE bValue, int nSkill, int nLevel);
int __stdcall SkillsCalcSkillDescFormula(HUNIT hUnit, int nCalc, int nSkill, int nLevel);
void __stdcall SkillsUpdatePassive(HUNIT hUnit, DWORD nSkillId);
void __stdcall SkillsRefreshPassives(HUNIT hUnit);
DWORD __stdcall SkillsGetNodeModeIfAny(DWORD dwUnit, PTSKILL ptSkill);
DWORD __stdcall SkillsGetNodeShiver(HSKILL hSkill);
int __stdcall SkillsCalcMaulValue(int nValue);
int __stdcall SkillsGetMaulBase(DWORD dwUnused);
DWORD __stdcall SkillsGetNodeRange(HSKILL hSkill);
PTSKILLHEAD __stdcall SkillsAllocNode(struct D2POOLSYSTEM *pPool);
void __stdcall SkillsRebuildCaches(HUNIT hUnit);
PTSKILL __stdcall SkillsNodeGetNext(PTSKILL ptSkill);
PTSKILL __stdcall SkillsHeadGetFirst(PTSKILLHEAD ptInfo);
PTSKILL __fastcall SkillsFindByKey(HUNIT hUnit, DWORD dwKey, int nItemId);
PTSKILL __fastcall SkillsFindByKeyAnyItem(HUNIT hUnit, DWORD dwKey);
void __stdcall SkillsDecrementSkill(HUNIT hUnit, DWORD nSkillId, const char *pszFile, int nLine);
PTSKILL __stdcall SkillsExchangeSelected(HUNIT hUnit, PTSKILL ptNewSelected);
PTSKILL __stdcall SkillsGetSelectedUnsafe(HUNIT hUnit);
void __stdcall SkillsFreeList(HUNIT hUnit);
PTSKILL __stdcall SkillsAddSkill(HUNIT hUnit, DWORD nSkillId);
void __stdcall SkillsSetSkillLevel(HUNIT hUnit, DWORD nSkillId, int nLevel, BOOL fRemove, const char *pszFile, int nLine);
void __stdcall SkillsUpdateItemSkills(HUNIT hUnit, int nItemId, int nSkill, int nLevel, int nCharges, BOOL fRemove);
int __stdcall SkillsGetNodeItemId(PTSKILL ptSkill);
BOOL __stdcall SkillsGetNodeItemData(HSKILL hSkill, int *pnItemId, DWORD *pnSkillId, DWORD *pnLevel, int *pnCharges);
BOOL __stdcall SkillsSetNodeCharges(HSKILL hSkill, int nCharges);
void __stdcall SkillsCacheLeftSkill(HUNIT hUnit, DWORD nSkillId, int nItemId);
void __stdcall SkillsCacheRightSkill(HUNIT hUnit, DWORD nSkillId, int nItemId);
DWORD __stdcall SkillsGetNodeType(PTSKILL ptSkill, const char *pszFile, int nLine);
DWORD __fastcall SkillsGetNodeSlot(HUNIT hUnit, PTSKILL ptSkill);
int __stdcall SkillsTestUsable(HUNIT hUnit, PTSKILL ptSkill);
struct SKILLSTXT * __fastcall SkillsGetNodeTypeRecord(PTSKILL ptSkill);
DWORD __stdcall SkillsGetComboFlags(HUNIT hUnit);
DWORD __stdcall SkillsCalcNodeLevel(HUNIT hUnit, HSKILL hSkill, DWORD fCombine);
DWORD __stdcall SkillsGetBonusByKey(HUNIT hUnit, DWORD dwKey);
void __stdcall SkillsSetSkillBonus(HUNIT hUnit, DWORD nSkillId, int nBonus);
void __stdcall SkillsAdjustBonusByKey(HUNIT hUnit, DWORD dwKey, int nDelta);
void __stdcall SkillsSetNodeMode(PTSKILL ptSkill, DWORD dwValue);
DWORD __stdcall SkillsGetNodeMode(PTSKILL ptSkill);
DWORD __stdcall SkillsGetNodeScratchA(PTSKILL ptSkill);
void __stdcall SkillsSetNodeScratchA(PTSKILL ptSkill, DWORD dwValue);
DWORD __stdcall SkillsGetNodeScratchB(PTSKILL ptSkill);
void __stdcall SkillsSetNodeScratchB(PTSKILL ptSkill, DWORD dwValue);
void __stdcall SkillsResetNode(PTSKILL ptSkill);
DWORD __stdcall SkillsGetNodeScratchC(PTSKILL ptSkill);
DWORD __stdcall SkillsGetNodeScratchD(PTSKILL ptSkill);
DWORD __stdcall SkillsGetNodeScratchE(PTSKILL ptSkill);
DWORD __stdcall SkillsGetNodeScratchF(PTSKILL ptSkill);
void __stdcall SkillsSetNodeScratchC(PTSKILL ptSkill, DWORD dwValue);
void __stdcall SkillsSetNodeScratchD(PTSKILL ptSkill, DWORD dwValue);
void __stdcall SkillsSetNodeScratchE(PTSKILL ptSkill, DWORD dwValue);
void __stdcall SkillsSetNodeScratchF(PTSKILL ptSkill, DWORD dwValue);
void __stdcall SkillsSetNodeFlags(PTSKILL ptSkill, DWORD dwValue);
DWORD __stdcall SkillsGetNodeFlags(HSKILL hSkill);
DWORD __stdcall SkillsCalcReqLevel(HUNIT hUnit, DWORD nSkillId);
BOOL __stdcall SkillsTestPrerequisites(HUNIT hUnit, DWORD nSkillId);
BOOL __stdcall SkillsTestStatRequirements(HUNIT hUnit, DWORD nSkillId);
int __stdcall SkillsCalcToHitByLevel(HUNIT hUnit, DWORD nSkillId, int nLevel);
DWORD __stdcall SkillsSumNodeBonus(HUNIT hUnit, DWORD dwKey);
int __stdcall SkillsCalcManaCost(DWORD nSkillId, int nLevel);
int __fastcall SkillsCalcLevelSteps(int nLevel, const int *pnSteps);
int __stdcall SkillsCalcValueA(HUNIT hUnit, DWORD nSkillId, int nLevel, BOOL fWeapon);
int __stdcall SkillsCalcValueB(HUNIT hUnit, DWORD nSkillId, int nLevel, BOOL fWeapon);
int __stdcall SkillsCalcEMinByLevel(HUNIT hUnit, DWORD nSkillId, int nLevel, BOOL fMastery);
int __stdcall SkillsCalcEMaxByLevel(HUNIT hUnit, DWORD nSkillId, int nLevel, BOOL fMastery);
int __stdcall SkillsCalcELenByLevel(HUNIT hUnit, DWORD nSkillId, int nLevel, BOOL fMastery);
DWORD __stdcall SkillsNothingZero(DWORD dwUnused);
int __stdcall SkillsGetFormLength(HUNIT hUnit);
int __stdcall SkillsGetFormLifePercent(HUNIT hUnit);
int __stdcall SkillsGetTypeCharClass(DWORD nSkillId);
BOOL __stdcall SkillsGetPlayerClass(DWORD nSkillId, int *pnPlayerClass);
DWORD __stdcall SkillsGetNodeCount(PTSKILL ptSkill);
void __stdcall SkillsSetNodeCount(PTSKILL ptSkill, DWORD dwValue);
int __stdcall SkillsGetModeOfPlayerMode(int nMode, int nClass);
void __stdcall SkillsClearFlagIfMatched(HUNIT hUnit, DWORD *peType, int *pnClass, int *pnMode, const char *pszFile, int nLine);
void __stdcall SkillsUpdateNodeSeed(HUNIT hUnit, DWORD dwMode, DWORD dwKey);
DWORD __stdcall SkillsGetNodeRangeForUnit(HUNIT hUnit, HSKILL hSkill);
BOOL __stdcall SkillsUnitTestGuardF(HUNIT hUnit, DWORD dwGate);
BOOL __stdcall SkillsUnitTestGuardD(HUNIT hUnit);
BOOL __stdcall SkillsUnitTestGuardE(HUNIT hUnit);
BOOL __stdcall SkillsUnitTestGuardA(HUNIT hUnit);
BOOL __stdcall SkillsUnitTestGuardB(HUNIT hUnit);
BOOL __stdcall SkillsUnitTestGuardC(HUNIT hUnit);
int __stdcall SkillsGetItemSkillValue(HUNIT hUnit, HUNIT hItem, PTSKILL ptSkill, int nKind, BOOL *pfFound);
int __stdcall SkillsGetItemSkillValueAny(HUNIT hUnit, HUNIT hItem, PTSKILL ptSkill, int nKind);
int __stdcall SkillsGetDifficultyTableEntry(HUNIT hUnit, int nSkill, int nLevel, int nKind);
BOOL __stdcall SkillsAddFieldA(int nX, int nY, int nTargetX, int nTargetY, GAMEROOM *hRoom, DWORD dwPattern);
BOOL __stdcall SkillsAddFieldB(int nX, int nY, HUNIT hTarget, DWORD dwPattern);
int __stdcall SkillsCalcManaPoints(DWORD nSkillId, int nLevel);
int __stdcall SkillsCalcCountPercent(int nCount);
int __stdcall SkillsCalcCurveValue(int nLevel, int nMin, int nMax);
int __stdcall SkillsCalcCurveParamOne(int nLevel, DWORD nSkillId);
int __stdcall SkillsCalcCurveParamThree(int nLevel, DWORD nSkillId);
int __stdcall SkillsCalcCurveParamFive(int nLevel, DWORD nSkillId);
BOOL __stdcall SkillsGetFieldPastTarget(HUNIT hUnit, HUNIT hTarget, int *pnX, int *pnY);
int __stdcall SkillsGetRangedAttackCost(HUNIT hUnit, int *pnLevel);
DWORD __stdcall SkillsTestIdFlag(DWORD nSkillId);
BOOL __stdcall SkillsEndWolfForm(HUNIT hUnit);
void __stdcall SkillsSetWolfForm(HUNIT hUnit, PTSTATLIST ptList, int nLevel);
void __stdcall SkillsSetBearForm(HUNIT hUnit, PTSTATLIST ptList, int nLevel);
void __stdcall SkillsSetLifeState(HUNIT hUnit, PTSTATLIST ptList, int nPercent);
void __stdcall SkillsEndBearForm(HUNIT hUnit);
void __stdcall SkillsEndLifeState(HUNIT hUnit);
int __stdcall SkillsGetFirstByClass(int eClass, int nIndex);
int __stdcall SkillsGetCountByClass(int eClass);
int __stdcall SkillsAdjustAttackRateToForm(HUNIT hUnit);
int __stdcall SkillsCalcStateDamage(HUNIT hUnit, int nSkill);
void __stdcall SkillsCalcKickDamage(HUNIT hUnit, int *pnMin, int *pnMax, int *pnPercent);

int __stdcall ITEMSCalcFormula(HUNIT hUnit, HUNIT hItem, DWORD nCalc);
void __stdcall ITEMSCreateItemData(struct D2POOLSYSTEM *pPool, HUNIT hItem);
void __stdcall ITEMSFreeItemData(struct D2POOLSYSTEM *pPool, HUNIT hItem);
void __stdcall ITEMSSetCategory(HUNIT hItem, BYTE bCategory);
struct D2SEED *__stdcall ITEMSGetItemSeed(HUNIT hItem);
void __stdcall ITEMSAdvanceItemSeed(HUNIT hItem);
DWORD __stdcall ITEMSGetItemSeedValue(HUNIT hItem);
void __stdcall ITEMSSetItemSeedValue(HUNIT hItem, DWORD dwSeedValue);
void __stdcall ITEMSDataSetModType(HUNIT hItem, DWORD dwValue);
WORD __stdcall ITEMSDataGetMagicPrefixAt(HUNIT hItem, int nIndex);
void __stdcall ITEMSDataSetMagicPrefixAt(HUNIT hItem, WORD wValue, int nIndex);
WORD __stdcall ITEMSDataGetAutoAffix(HUNIT hItem);
void __stdcall ITEMSDataSetAutoAffix(HUNIT hItem, WORD wValue);
WORD __stdcall ITEMSDataGetMagicSuffixAt(HUNIT hItem, int nIndex);
void __stdcall ITEMSDataSetMagicSuffixAt(HUNIT hItem, WORD wValue, int nIndex);
WORD __stdcall ITEMSDataGetRarePrefix(HUNIT hItem);
void __stdcall ITEMSDataSetRarePrefix(HUNIT hItem, WORD wValue);
WORD __stdcall ITEMSDataGetRareSuffix(HUNIT hItem);
void __stdcall ITEMSDataSetRareSuffix(HUNIT hItem, WORD wValue);
DWORD __stdcall ITEMSDataTestFlagsDebug(HUNIT hItem, DWORD dwMask, int nLine, const char *pszFile);
void __stdcall ITEMSDataSetFlags(HUNIT hItem, DWORD dwMask, DWORD fSet);
DWORD __stdcall ITEMSDataGetFlags(HUNIT hItem);
DWORD __stdcall ITEMSDataTestCmdFlags(HUNIT hItem, DWORD dwMask);
void __stdcall ITEMSDataSetCmdFlags(HUNIT hItem, DWORD dwMask, DWORD fSet);
DWORD __stdcall ITEMSDataGetCmdFlags(HUNIT hItem);
int __stdcall ITEMSGetLevelId(HUNIT hItem);
void __stdcall ITEMSSetLevelId(HUNIT hItem, DWORD nLevelId);
void __stdcall ITEMSDataSetPage(HUNIT hItem, BYTE bValue);
BYTE __stdcall ITEMSDataGetSwapPage(HUNIT hItem);
void __stdcall ITEMSDataSetSwapPage(HUNIT hItem, BYTE bValue);
BYTE __stdcall ITEMSDataGetPreviousPage(HUNIT hItem);
void __stdcall ITEMSDataSetPreviousPage(HUNIT hItem, BYTE bValue);
char * __stdcall ITEMSGetNameBuffer(HUNIT hItem);
void __stdcall ITEMSSetNameBuffer(HUNIT hItem, const char *pszSrc);
BYTE __stdcall ITEMSDataGetEarLevel(HUNIT hItem);
void __stdcall ITEMSDataSetEarLevel(HUNIT hItem, BYTE bValue);
BYTE __stdcall ITEMSDataGetGfxIndex(HUNIT hItem);
void __stdcall ITEMSDataSetGfxIndex(HUNIT hItem, BYTE bValue);
DWORD __stdcall ITEMSTestRepairable(HUNIT hItem);
BOOL __stdcall ITEMSTestHasCharges(HUNIT hItem, BOOL *pfFull);
int __stdcall ITEMSGetShootsByIndex(int eType);
int __stdcall ITEMSGetShoots(HUNIT hItem);
int __stdcall ITEMSGetQuiverByIndex(int eType);
int __stdcall ITEMSGetQuiver(HUNIT hItem);
BOOL __stdcall ITEMSAutoStacksByIndex(int eType);
BOOL __stdcall ITEMSAutoStacks(HUNIT hItem);
BOOL __stdcall ITEMSIsReload(HUNIT hItem);
BOOL __stdcall ITEMSIsReEquip(HUNIT hItem);
BYTE __stdcall ITEMSGetStorePage(HUNIT hItem);
BYTE __stdcall ITEMSGetVarInvGfx(HUNIT hItem);
const char * __stdcall ITEMSGetVarInvGfxFile(HUNIT hItem, int nVariant);
BOOL __stdcall ITEMSIsMagicOnly(HUNIT hItem);
BOOL __stdcall ITEMSIsNormalOnly(HUNIT hItem);
BOOL __stdcall ITEMSIsTypeNormal(HUNIT hItem);
DWORD __stdcall ITEMSGetTypeWClass(HUNIT hItem);
DWORD __stdcall ITEMSGetTypeTwoHandedWClass(HUNIT hItem);
DWORD __stdcall ITEMSGetTypeCode(HUNIT hItem);
DWORD __stdcall ITEMSGetTypeAlternateGfxOrCode(HUNIT hItem);
void __stdcall ITEMSGetTypeBodyLocs(HUNIT hItem, BYTE *pbBodyLoc1, BYTE *pbBodyLoc2);
DWORD __stdcall ITEMSGetTypeNoCheck(DWORD dwItemClassIndex);
BYTE __stdcall ITEMSGetTypeLevel(HUNIT hItem);
DWORD __stdcall ITEMSMaskFlags(DWORD dwFlagsA, DWORD dwFlagsB);
void __stdcall ITEMSSetOrClearFlags(DWORD *pdwFlags, DWORD dwMask, DWORD fSet);
BOOL __stdcall ITEMSTestUbercodeUnset(HUNIT hItem);
DWORD __stdcall ITEMSGetNormalCode(HUNIT hItem);
int __stdcall ITEMSGetRequiredLevel(HUNIT hItem, HUNIT hUnit);
DWORD __stdcall ITEMSGetTypeThrowableNoCheck(DWORD eType);
DWORD __stdcall ITEMSGetTypeThrowable(HUNIT hItem);
DWORD __stdcall ITEMSGetTypeMissileType(HUNIT hUnit);
BYTE __stdcall ITEMSGetTypeRangeAdder(HUNIT hUnit);
DWORD __stdcall ITEMSTestTypeWClassEqualNoCheck(DWORD dwItemClassIndex, DWORD dwValue);
DWORD __stdcall ITEMSTestTypeWClassEqual(HUNIT hItem, DWORD dwValue);
DWORD __stdcall ITEMSGetTypeTwoHandedNoCheck(DWORD dwItemClassIndex);
DWORD __stdcall ITEMSGetTypeStackable(HUNIT hItem);
DWORD __stdcall ITEMSTestAutobeltOrFits(PTINVENTORY ptInventory, HUNIT hItem);
DWORD __stdcall ITEMSGetTypeUseable(HUNIT hItem);
DWORD __stdcall ITEMSGetTypeUnique(HUNIT hItem);
DWORD __stdcall ITEMSGetTypeQuest(HUNIT hItem);
DWORD __stdcall ITEMSGetPrice(HUNIT hPlayer, HUNIT hItem, int nDifficulty, BITBUFFER *ptQuestRecord, int nVendor, int nMode);
DWORD __stdcall ITEMSGetTypeMaxStackNoCheck(DWORD dwItemClassIndex);
DWORD __stdcall ITEMSGetTypeMaxStack(HUNIT hItem);
DWORD __stdcall ITEMSGetTypeSpawnStackNoCheck(DWORD dwItemClassIndex);
DWORD __stdcall ITEMSGetTypeSpawnStack(HUNIT hItem);
DWORD __stdcall ITEMSGetTypeMinStackNoCheck(DWORD dwItemClassIndex);
DWORD __stdcall ITEMSGetTypeMinStack(HUNIT hItem);
DWORD __stdcall ITEMSTestTypeBitfieldFourthBit(HUNIT hItem);
int __stdcall ITEMSGetSpellIcon(HUNIT hItem);
BYTE __stdcall ITEMSGetTypeDurWarning(HUNIT hItem);
BYTE __stdcall ITEMSGetTypeQntWarning(HUNIT hItem);
DWORD __stdcall ITEMSGetTypeHasInvNoCheck(DWORD dwItemClassIndex);
DWORD __stdcall ITEMSGetTypeHasInv(HUNIT hItem);
BOOL __stdcall ITEMSTestTypeHasDurability(HUNIT hItem);
int __stdcall ITEMSGetStaffMods(HUNIT hItem);
BYTE __stdcall ITEMSGetTypeGemSocketsNoCheck(DWORD dwItemClassIndex);
BYTE __stdcall ITEMSGetTypeGemSockets(HUNIT hItem);
BYTE __stdcall ITEMSCurGemSockets(HUNIT hItem);
void __stdcall ITEMSAddGemSockets(HUNIT hItem, int nSockets);
void __stdcall ITEMSSetGemSockets(HUNIT hItem, int nSockets);
int __stdcall ITEMSGemApplyTypeByIndex(DWORD nIndex);
int __stdcall ITEMSGemApplyType(HUNIT hItem);
BOOL __stdcall ITEMSIsGem(HUNIT hItem);
struct RUNESTXT * __stdcall ITEMSGetRuneWord(HUNIT hItem);
BOOL __stdcall ITEMSTypeIsA(int eType, int nType);
DWORD __stdcall ITEMSTestTypeBitfieldFirstBit(DWORD dwItemClassIndex);
DWORD __stdcall ITEMSTestTypeBitfieldSecondBit(DWORD dwItemClassIndex);
DWORD __stdcall ITEMSTestTypeBitfieldThirdBit(DWORD dwItemClassIndex);
BOOL __stdcall ITEMSTestTypeSellableNoCheck(DWORD dwItemClassIndex);
void __stdcall ITEMSDataSetUniqueOrSetRow(HUNIT hItem, DWORD dwValue);
void __stdcall ITEMSDataGetRealmData(HUNIT hItem, DWORD *pdwLow, DWORD *pdwHigh);
void __stdcall ITEMSDataSetRealmData(HUNIT hItem, DWORD dwLow, DWORD dwHigh);
void __stdcall ITEMSDataSetOwnerId(HUNIT hItem, DWORD dwValue);
DWORD __stdcall ITEMSDataGetOwnerId(HUNIT hItem);
DWORD __stdcall ITEMSTestHasBodyLoc(HUNIT hItem);
BOOL __stdcall ITEMSIsClassSpecific(HUNIT hItem);
int __stdcall ITEMSGetClassSpecific(HUNIT hItem);
WORD __stdcall ITEMSGetWClassIndex(HUNIT hItem);
BOOL __stdcall ITEMSTestTypeTransmogrifyNoCheck(DWORD dwItemClassIndex);
BOOL __stdcall ITEMSTestTypeTransmogrify(HUNIT hItem);
BOOL __stdcall ITEMSTestModTypeMagicOrAbove(HUNIT hItem);
BOOL __stdcall ITEMSTestSellable(HUNIT hItem);
BYTE __stdcall ITEMSGetTypeHitClass(HUNIT hItem);
BYTE * __stdcall ITEMSGetColorTransform(HUNIT hUnit, HUNIT hItem, BYTE *pbTransform, BOOL fInventory);
BOOL __stdcall ITEMSTestModifiable(HUNIT hItem);
BOOL __stdcall ITEMSTestNameable(HUNIT hItem);
BOOL __stdcall ITEMSTestSocketable(HUNIT hItem);
DWORD __stdcall ITEMSGetAllRepairCosts(void *pGame, HUNIT hUnit, int nVendor, int nDifficulty, BITBUFFER *ptQuestRecord, void (__fastcall *pfnRepair)(void *pGame, HUNIT hItem, HUNIT hUnit));
BOOL __stdcall ITEMSTestCanStack(HUNIT hItem1, HUNIT hItem2);
BOOL __stdcall ITEMSValidateQuantity(HUNIT hUnit);
BOOL __stdcall ITEMSTestSetComplete(HUNIT hUnit, HUNIT hItem);
DWORD __stdcall ITEMSGetSetCompletionRecord(HUNIT hOwner, HUNIT hItem, DWORD dwArg3);
BOOL __stdcall ITEMSTestCharmActive(HUNIT hItem, HUNIT hUnit);
DWORD __stdcall ITEMSCountUnidentified(HUNIT hUnit);
DWORD __stdcall ITEMSScaleValueByPlayerClass(HUNIT hUnit, DWORD dwValue);
DWORD __stdcall ITEMSScaleValueByPlayerClassAlt(HUNIT hUnit, DWORD dwValue);
int __stdcall ITEMSGetAttackFrames(HUNIT hControlUnit, HUNIT hItem);
DWORD __stdcall ITEMSTestEthereal(HUNIT hItem);
BOOL __stdcall ITEMSUnpackBrief(BYTE *pbBuffer, int nSize, BOOL fSave, ITEMBRIEF *ptBrief);
int __stdcall ITEMSUnpackItem(HUNIT hItem, BYTE *pbBuffer, int nSize, BOOL fSave, int *pnSocketed, DWORD dwVersion, BOOL *pfError);
int __stdcall ITEMSPackItem(HUNIT hItem, BYTE *pbBuffer, int nSize, BOOL fSave, BOOL fSocketed, BOOL fBrief);
int __stdcall ITEMSGetIndexInSet(HUNIT hItem);

DWORD __stdcall MonsterRegionGetMissileField(HUNIT ptUnit, int nPosition);
BYTE __stdcall MonsterRegionLookupTableA(BYTE bIndex);
BYTE __stdcall MonsterRegionLookupTableB(BYTE bIndex);
BYTE __stdcall MonsterRegionLookupTableC(BYTE bIndex);
void __stdcall MonsterRegionGetOffsetPair(BYTE bIndex, int *pnOffsetA, int *pnOffsetB);
void __fastcall MonsterSetName(PTUNIT ptUnit, const struct Unicode *pwszName);
BOOL __stdcall MonsterUtilTestModeMove(PTUNIT ptUnit, DWORD dwParam2);
DWORD __stdcall MonsterRegionUnitIsDemon(HUNIT ptUnit);
BOOL __stdcall MonsterRegionUnitIsUndead(HUNIT ptUnit);
DWORD __stdcall MonsterRegionUnitIsBoss(PTMONSTATS ptOverride, HUNIT ptUnit);
BOOL __stdcall MonsterUnitTestFieldC(HUNIT ptUnit);
int __stdcall MonsterGetSummon(PTUNIT ptUnit, BOOL fSpawn, int nSkill, int nUnused, int *pnMode, int *pnX, int *pnY);
void __stdcall MonsterGetSpecialPosition(HUNIT hUnit, int *pnClass, int *pnX, int *pnY, int *pnMode, int nClassOffset, PFNSPAWNCLASS pfnSpawnClass);
void __stdcall MonsterUnitApplyChartEffects(HUNIT ptUnit, int nLevel);
BYTE __stdcall MonsterUnitGetBestSlotRank(HUNIT ptUnit);
int __stdcall MonsterResolvePopulationIndex(PTGAMEROOM hRoom, int nClass);
BOOL __stdcall MonsterUnitTestBoss(HUNIT ptUnit);
void __stdcall MonsterGetTypeDirection(HUNIT hMonster, int *pnX, int *pnY);
int __stdcall MonsterGetHirelingKind(HUNIT hUnit);
void __stdcall MonsterApplyDifficulty(HUNIT hMonster, BOOL fExpansion, BYTE bDifficulty);

BOOL __fastcall MonsterKillsLogRollHireling(BOOL bExpansion, HUNIT hPlayer, DWORD dwSeed, int nAct, int nDifficulty, PTHIREOFFER ptOffer);
BOOL __fastcall MonsterKillsLogRollRecord(DWORD dwSeed, PTMONKILLSRECORD ptRecord, BYTE bDifficulty);
struct Unicode *__fastcall MonsterKillsLogGetString(int nIndex);
int __fastcall MonsterKillsLogClassify(BOOL bExpansion, DWORD dwClassId, WORD wNameString);
int __stdcall MonsterKillsLogCalcExperience(int nLevel, int nFactor);
DWORD __stdcall MonsterKillsLogCalcReviveCost(HUNIT hUnit);
void __stdcall MonsterKillsLogSetFlags(DWORD dwPlayer, int eType);
void __stdcall MonsterKillsLogIncrement(DWORD dwPlayer, int eType);
DWORD __stdcall MonsterKillsLogGetCount(DWORD dwPlayer, int eType);
BOOL __stdcall MonsterKillsLogTestFlags(DWORD dwPlayer, int eType);
void __stdcall MonsterKillsLogClearRecord(HUNIT hPlayer);
void __fastcall MonsterKillsLogFreePlayer(HUNIT hUnit);

DWORD __stdcall MonsterRandGetComponentCode(PTUNIT hUnit, DWORD nComponent, DWORD nVariation);
DWORD __stdcall MonsterRandGetComponentTableByte(PTUNIT ptUnit, DWORD nComponent);
DWORD __stdcall MonsterRandGetClassComponentCode(DWORD nClass, DWORD nComponent, DWORD nVariation);

void __stdcall PathGetWaypointSquare(HUNIT hUnit, int *pnX, int *pnY);
void __stdcall PathSetCollisionByType(HUNIT hUnit);
BOOL __stdcall PathClearCollisionByType(HUNIT hUnit, BOOL fFlag);
void __fastcall PathNothingFirst(void);
DWORD __stdcall PathNothingZero(DWORD dwUnused1, DWORD dwUnused2);
DWORD __stdcall PathCompute(PTPATH ptPath, HUNIT hUnit, BOOL fMayEnterTown);
void __fastcall PathNothingThird(void);
void __fastcall PathNothingFourth(void);
void __stdcall PathFreePool(struct D2POOLSYSTEM *pPool, void *p);
void __stdcall PathResetCollisionPattern(HUNIT hUnit);
void __stdcall PathCreate(struct D2POOLSYSTEM *pPool, PTGAMEROOM hRoom, DWORD dwX, DWORD dwY, HUNIT hUnit, BOOL fFlag);
void __stdcall PathStepFacing(PTPATH ptPath);
void __stdcall PathTurnToSquare(PTPATH ptPath, DWORD nX, DWORD nY, BOOL fImmediate);
void __stdcall PathClearIfExists(HUNIT hUnit);
void __stdcall PathReplaceCollisionMask(HUNIT hUnit, BOOL fForce);
void __stdcall PathRestoreCollisionMask(HUNIT hUnit, BOOL fSkip);
void __stdcall PathSetVelocity(PTPATH ptPath, DWORD dwValue, char *pszFile, int nLine);
DWORD __stdcall PathGetVelocity(PTPATH ptPath);
void __stdcall PathSetMaxVelocity(PTPATH ptPath, DWORD dwValue);
DWORD __stdcall PathGetMaxVelocity(PTPATH ptPath);
void __stdcall PathSetAccel(PTPATH ptPath, DWORD dwValue);
DWORD __stdcall PathGetAccel(PTPATH ptPath);
void __stdcall PathClearSteps(PTPATH ptPath);
void __stdcall PathSetMoving(PTPATH ptPath, BOOL fSet);
DWORD __stdcall PathTestMoving(PTPATH ptPath);
DWORD __stdcall PathGetStepCount(PTPATH ptPath);
DWORD __stdcall PathGetStepIndex(PTPATH ptPath);
DWORD __stdcall PathGetSteps(PTPATH ptPath, struct TARGETCOORD **ppSteps);
BYTE __stdcall PathGetFacing(PTPATH ptPath);
BYTE __stdcall PathGetTargetFacing(PTPATH ptPath);
void __stdcall PathSetFacingSmoothed(PTPATH ptPath, BYTE bDir);
void __stdcall PathSetFacingImmediate(PTPATH ptPath, BYTE bDir);
DWORD __stdcall PathGetGameX(PTPATH hPath);
DWORD __stdcall PathGetGameY(PTPATH hPath);
DWORD __stdcall PathGetRawX(PTPATH hPath);
DWORD __stdcall PathGetRawY(PTPATH hPath);
void __stdcall PathSetRawX(PTPATH ptPath, DWORD dwValue);
void __stdcall PathSetRawY(PTPATH ptPath, DWORD dwValue);
DWORD __stdcall PathGetScreenX(PTPATH ptPath);
DWORD __stdcall PathGetScreenY(PTPATH ptPath);
void __fastcall PathSetScreenX(PTPATH ptPath, DWORD dwValue);
void __fastcall PathSetScreenY(PTPATH ptPath, DWORD dwValue);
DWORD __stdcall PathGetTargetX(PTPATH ptPath);
DWORD __stdcall PathGetTargetY(PTPATH ptPath);
DWORD __stdcall PathGetEndX(PTPATH ptPath);
DWORD __stdcall PathGetEndY(PTPATH ptPath);
DWORD __stdcall PathGetStepX(PTPATH ptPath);
DWORD __stdcall PathGetStepY(PTPATH ptPath);
PTGAMEROOM __stdcall PathGetRoom(PTPATH ptPath);
void __stdcall PathSetRoom(PTPATH ptPath, PTGAMEROOM hRoom);
PTGAMEROOM __stdcall PathGetPrevRoom(PTPATH ptPath);
void __stdcall PathClearPrevRoom(PTPATH ptPath);
void __stdcall PathSetTargetCoord(PTPATH ptPath, int nX, int nY);
DWORD __stdcall PathTestLeftRoom(PTPATH ptPath);
void __stdcall PathSetLeftRoom(PTPATH ptPath, BOOL fSet);
void __stdcall PathSetCollisionTracking(PTPATH ptPath, BOOL fSet);
DWORD __stdcall PathTestCollisionTracking(PTPATH ptPath);
void __stdcall PathSetTarget(PTPATH ptPath, HUNIT hTarget);
void __stdcall PathGetTargetSnapshot(PTPATH ptPath, DWORD *pdwTargetType, DWORD *pdwTargetId);
HUNIT __stdcall PathGetTarget(PTPATH ptPath);
DWORD __stdcall PathGetCollisionMask(PTPATH ptPath);
void __stdcall PathSetCollisionMask(PTPATH ptPath, DWORD dwValue);
DWORD __stdcall PathGetCollisionTestMask(PTPATH ptPath);
void __stdcall PathSetCollisionTestMask(PTPATH ptPath, DWORD dwValue);
void __stdcall PathSetType(PTPATH ptPath, DWORD eType);
void __stdcall PathRestoreType(PTPATH ptPath);
DWORD __stdcall PathGetType(PTPATH ptPath);
void __stdcall PathSetSquareCountdown(PTPATH ptPath, BYTE bValue);
BYTE __stdcall PathGetSquareCountdown(PTPATH ptPath);
void __stdcall PathSetDistMax(PTPATH ptPath, BYTE bDist);
BYTE __stdcall PathGetDistMax(PTPATH ptPath);
WORD __stdcall PathGetLineOfSight(PTPATH ptPath);
WORD __stdcall PathGetCachedCollision(PTPATH ptPath);
void __stdcall PathSetSearchReach(PTPATH ptPath, BYTE bValue);
DWORD __stdcall PathGetSavedSteps(PTPATH ptPath, struct TARGETCOORD **ppSteps2);
DWORD __stdcall PathGetSavedStepX(PTPATH ptPath);
DWORD __stdcall PathGetSavedStepY(PTPATH ptPath);
void __stdcall PathSetFacingFree(PTPATH ptPath, BOOL fFree);
void __stdcall PathClearKeptTarget(PTPATH ptPath);
void __stdcall PathSetStopDistance(PTPATH ptPath, BYTE bValue);
BYTE __stdcall PathGetStopDistance(PTPATH ptPath);
void __stdcall PathSetTargetOffset(PTPATH ptPath, BYTE bValue67, BYTE bValue68);
void __stdcall PathSetRecalcBudget(PTPATH ptPath, int nDist);
DWORD __stdcall PathGetRecalcBudget(PTPATH ptPath);
void __stdcall PathAddRecalcBudget(PTPATH ptPath, int nDelta);
DWORD __stdcall PathGetCollisionPatternByUnit(HUNIT hUnit);
void __stdcall PathSetCollisionPatternByUnit(HUNIT hUnit, DWORD dwValue);
void __stdcall PathUnitSetPeriodicRecalc(HUNIT hUnit, BOOL fSet);
void __stdcall PathUnitPeriodicRecalc(HUNIT hUnit);
int __stdcall PathDistanceSquared(int nX1, int nY1, int nX2, int nY2);
void __stdcall PathFreeIfSet(HUNIT hUnit);
BOOL __stdcall PathTestHasMoreSteps(HUNIT hUnit);

int __stdcall StepGetSquareDirection(DWORD nX1, DWORD nY1, DWORD nX2, DWORD nY2);
DWORD __stdcall StepUnitRecalcPath(HUNIT ptUnit, DWORD dwHasTarget);
BOOL __stdcall StepUnitWalk(HUNIT hUnit, int nSpeed);
BOOL __stdcall StepUnitTestAtTarget(HUNIT ptUnit);
BOOL __stdcall StepTeleportUnit(PTPATH ptPath, DWORD dwUnused, GAMEROOM *hRoomDest, DWORD nX, DWORD nY);
BOOL __stdcall StepPlaceUnit(PTPATH ptPath, DWORD dwUnused, GAMEROOM *hRoomDest, DWORD nX, DWORD nY);
BOOL __stdcall StepTeleportUnitForceRecalc(PTPATH ptPath, DWORD dwUnused, GAMEROOM *hRoomDest, DWORD nX, DWORD nY);
BOOL __stdcall StepMoveUnit(PTPATH ptPath, HUNIT hUnit, GAMEROOM *hRoomDest, DWORD nX, DWORD nY);
void __stdcall StepSnapToSquare(PTPATH ptPath);
DWORD __stdcall StepTestSquareCrossed(PTPATH ptPath);
void __stdcall StepRideHorse(HUNIT hRiderUnit, HUNIT hHorseUnit);

BOOL __stdcall StepTestGridBit(BITBUFFER *ptArray, DWORD nRow, DWORD nCol);
void __stdcall QuestRecordSetBit(BITBUFFER *hQuestRecord, DWORD nWord, DWORD nBit);
void __stdcall QuestRecordClearBit(BITBUFFER *hQuestRecord, DWORD nWord, DWORD nBit);
void __stdcall QuestRecordClearMidBits(BITBUFFER *hQuestRecord, DWORD nWord);
BITBUFFER *__stdcall QuestRecordNew(struct D2POOLSYSTEM *pPool);
void __stdcall QuestRecordFree(struct D2POOLSYSTEM *pPool, BITBUFFER *ptArray);
void __stdcall QuestRecordCopyAndSweep(BITBUFFER *hQuestRecord, void *pSrc, WORD wBufSize, DWORD fSweep);
void __stdcall QuestRecordCopyOut(BITBUFFER *hQuestRecord, void *pDst, WORD wBufSize, DWORD dwUnused);

DWORD __fastcall SeedInvent(DWORD nSalt);
void __fastcall SeedInit(D2SEED *ptSeed);
void __fastcall SeedSet(D2SEED *ptSeed, DWORD dwSeed);
DWORD __fastcall SeedGetLow(D2SEED *ptSeed);
void __fastcall SeedSetState(D2SEED *ptSeed, DWORD dwLow, DWORD dwHigh);
void __fastcall SeedGetState(D2SEED *ptSeed, DWORD *pdwLow, DWORD *pdwHigh);
DWORD __fastcall SeedGetHigh(D2SEED *ptSeed);
void __fastcall SeedNothing(void);
void __stdcall SkillsNothing(DWORD dwUnused1);
DWORD __fastcall RandomNothingZero(void);

DWORD __stdcall StatsGetState(HUNIT hUnit, DWORD dwShift);
void __stdcall StatsUnitSetActiveStateValue(HUNIT hUnit, int nShift, BOOL fSet);
DWORD __stdcall StatsUnitTestActiveStateBit(HUNIT hUnit, int nShift);
void __stdcall StatsUnitClearActiveStates(HUNIT hUnit);
BOOL __stdcall StatsUnitTestAnyActiveState(HUNIT hUnit);
DWORD *__stdcall StatsUnitGetChangedFlags(HUNIT hUnit);
void __stdcall StatsUnitCommitPendingFlags(HUNIT hUnit, DWORD dwBoss);
DWORD *__stdcall StatsUnitGetPendingFlags(HUNIT hUnit);
DWORD __fastcall StatsGetFive(void);
BOOL __stdcall StatsTestStateInOverlayGroup(int nShift);
BOOL __stdcall StatsUnitTestOverlayGroup(HUNIT hUnit);
BOOL __stdcall StatsTestStateLastSix(int nShift);
BOOL __stdcall StatsUnitTestLastSix(HUNIT hUnit);
void __stdcall StatsUnitClearLastSix(HUNIT hUnit);
BOOL __stdcall StatsTestStateGroupB(int nShift);
BOOL __stdcall StatsUnitTestStateGroupB(HUNIT hUnit);
BOOL __stdcall StatsUnitTestHasAction(HUNIT hUnit);
BOOL __stdcall StatsUnitTestDamageRaised(HUNIT hUnit);
BOOL __stdcall StatsUnitTestDamageLowered(HUNIT hUnit);
BOOL __stdcall StatsUnitTestToHitRaised(HUNIT hUnit);
BOOL __stdcall StatsUnitTestToHitLowered(HUNIT hUnit);
BOOL __stdcall StatsUnitTestMatchState(HUNIT hUnit);
BOOL __stdcall StatsTestStateSharedList(int nShift);
BOOL __stdcall StatsTestStateSharedListBase(int nShift);
BOOL __stdcall StatsUnitTestStateKept(HUNIT hUnit, int nShift);
BOOL __stdcall StatsUnitTestLightColor(HUNIT hUnit);
BOOL __stdcall StatsUnitTestArmorClassRaised(HUNIT hUnit);
BOOL __stdcall StatsUnitTestFireResistRaised(HUNIT hUnit);
BOOL __stdcall StatsUnitTestColdResistRaised(HUNIT hUnit);
BOOL __stdcall StatsUnitTestLightResistRaised(HUNIT hUnit);
BOOL __stdcall StatsUnitTestPoisonResistRaised(HUNIT hUnit);
BOOL __stdcall StatsUnitTestArmorClassLowered(HUNIT hUnit);
BOOL __stdcall StatsUnitTestFireResistLowered(HUNIT hUnit);
BOOL __stdcall StatsUnitTestColdResistLowered(HUNIT hUnit);
BOOL __stdcall StatsUnitTestLightResistLowered(HUNIT hUnit);
BOOL __stdcall StatsUnitTestPoisonResistLowered(HUNIT hUnit);
BOOL __stdcall StatsUnitTestOwnedState(HUNIT hUnit);
BOOL __stdcall StatsTestStateOwned(int nShift);
BOOL __stdcall StatsUnitTestStateGroupA(HUNIT hUnit);
BOOL __stdcall StatsTestStateGroupA(int nShift);
BOOL __stdcall StatsUnitTestRegenBaseOnly(HUNIT hUnit);
BOOL __stdcall StatsUnitTestStateGroupC(HUNIT hUnit);
BOOL __stdcall StatsUnitTestNoColors(HUNIT hUnit);
BOOL __stdcall StatsUnitsTestSameAlignment(HUNIT hUnitA, HUNIT hUnitB);

void __stdcall StatsListFree(PTSTATLIST ptList);
void __stdcall StatsUnitAllocStats(HUNIT hUnit, DWORD dwFlags, PFNSTATCHANGED pfnChanged, void *pContext);
void __stdcall StatsUnitFreeStats(HUNIT hUnit);
PTSTATLIST __stdcall StatsAllocList(struct D2POOLSYSTEM *pPool, DWORD dwFlags, DWORD dwExpiry, DWORD dwSourceType, DWORD dwSourceId);
DWORD __stdcall StatsGetListSourceType(PTSTATLIST ptList);
DWORD __stdcall StatsGetListSourceId(PTSTATLIST ptList);
void __stdcall StatsSetListState(PTSTATLIST ptList, DWORD dwValue);
DWORD __stdcall StatsGetListState(PTSTATLIST ptList);
void __stdcall StatsSetListEndFrameSecond(PTSTATLIST ptStatsList, DWORD dwValue);
void __stdcall StatsSetListEndFrame(PTSTATLIST ptStatsList, DWORD dwValue);
DWORD __stdcall StatsGetGlobalListEndFrame(PTSTATS ptStatsList);
DWORD __stdcall StatsGetListEndFrame(PTSTATLIST ptList);
void __stdcall StatsUnitLinkList(HUNIT hUnit, PTSTATLIST ptList, BOOL fActive);
void __stdcall StatsListAddValue(PTSTATLIST ptStatsList, int eStat, int nValue, WORD wLayer);
BOOL __stdcall StatsListSetValueA(PTSTATLIST ptStatsList, int eStat, int nValue, WORD wLayer);
void __stdcall StatsListSetValueB(PTSTATLIST ptStatsList, int eStat, int nValue, WORD wLayer);
void __stdcall StatsUnitSetValue(HUNIT hUnit, int eStat, int nValue, WORD wLayer);
void __stdcall StatsUnitAddValue(HUNIT hUnit, int eStat, int nValue, WORD wLayer);
int __stdcall StatsUnitGetBaseValue(HUNIT hUnit, int eStat, WORD wLayer);
int __stdcall StatsUnitGetValue(HUNIT hUnit, int eStat, WORD wLayer);
DWORD __stdcall StatsListGetValueA(PTSTATLIST ptStatsList, int nStat, WORD wLayer);
int __stdcall StatsGetTotalValue(HUNIT hUnit, int nStat, WORD wLayer);
void __stdcall StatsUnitFreeStateLists(HUNIT hUnit);
DWORD __stdcall StatsContainerGetEntry(STATCONTAINER *ptContainer, int nIndex);
void __stdcall StatsListReset(PTSTATLIST ptList);
PTSTATLIST __stdcall StatsFindListByState(HUNIT hUnit, DWORD dwKey);
PTSTATLIST __stdcall StatsGetNextListWithFlag(PTSTATLIST ptStatList, DWORD dwFlag);
PTSTATLIST __stdcall StatsFindListByMask(HUNIT hUnit, DWORD dwMask);
PTSTATLIST __stdcall StatsGetListWithStateOrFlag(HUNIT hUnit, DWORD dwState, DWORD dwFlag);
PTSTATLIST __stdcall StatsGetListWithStateAndFlag(HUNIT hUnit, DWORD dwState, DWORD dwFlag);
void __stdcall StatsUnitApplyDye(HUNIT hCloth, HUNIT hDye, BOOL fActive);
HUNIT __stdcall StatsTestModifying(HUNIT hUnit, BOOL *pfInUse);
void __stdcall StatsUnitCallChanged(HUNIT hUnit, DWORD dwArg, int eStat, PFNSTATCHANGE pfnChangeFunction);
void __stdcall StatsUnitCallChangedAll(HUNIT hUnit, DWORD dwArg, PFNSTATCHANGE pfnChangeFunction);
void __stdcall StatsUnitClearFieldEc(HUNIT hUnit);
void __stdcall StatsUnitSetHasOverlay(HUNIT hUnit);
BOOL __stdcall StatsTestHasOverlay(HUNIT hUnit);
DWORD __stdcall StatsListGetValueB(PTSTATLIST ptStatsList, int nStat);
void __stdcall StatsUnitClearHasOverlay(HUNIT hUnit);
void __stdcall StatsUnitExpireLists(HUNIT hUnit, int nFrame);
int __stdcall StatsListGetEntries(PTSTATLIST ptList, PTSTATENTRY ptEntries, int nMax);
void __stdcall StatsListAddToList(PTSTATLIST ptList, PTSTATLIST ptAddList);
void __stdcall StatsSetListRemoveCallback(PTSTATLIST ptStatsList, PFNSTATLISTREMOVED pfnRemove);
void __stdcall StatsUnitFreeLists(HUNIT hUnit);
void __stdcall StatsUnitClampToMax(HUNIT hUnit);
BOOL __stdcall StatsChangeSetInactiveFlag(HUNIT hUnit, DWORD dwState, BOOL fSet);
void __stdcall StatsUnitRebuildExport(HUNIT hUnit, HUNIT hItem);
void __stdcall StatsUnitUnlinkList(HUNIT hUnit, PTSTATLIST ptListVictim);
int __stdcall StatsUnitCalcMaxHp(HUNIT hUnit);
int __stdcall StatsUnitCalcMaxMana(HUNIT hUnit);
int __stdcall StatsUnitCalcMaxStamina(HUNIT hUnit);
int __stdcall StatsUnitCalcMaxDurability(HUNIT hUnit);
int __stdcall StatsUnitCalcMaxDamage(HUNIT hUnit, BOOL fTwoHand);
int __stdcall StatsUnitCalcMinDamage(HUNIT hUnit, BOOL fTwoHand);
int __stdcall StatsUnitCalcMaxThrowDamage(HUNIT hUnit);
int __stdcall StatsUnitCalcMinThrowDamage(HUNIT hUnit);
int __stdcall StatsUnitCalcArmorClass(HUNIT hUnit);
void __stdcall StatsUnitRemoveDye(HUNIT hCloth, HUNIT hDye);
void __stdcall StatsListSetValuePacked(PTSTATLIST ptStatsList, int eStat, int nVal1, int nVal2);
int __stdcall StatsUnitGetExportValue(HUNIT hOwner, HUNIT hUnit, int nStat);

void __stdcall AddUnitToRoom(PTUNIT ptUnit, PTGAMEROOM hRoom);
void __stdcall UnitRoomAddToChangedList(PTUNIT hUnit);
void __stdcall UnitRoomSortByTileY(PTGAMEROOM ptRoom);
void __stdcall UnitRoomLeave(PTUNIT ptUnit);
void __stdcall UnitRoomClearChangedList(PTGAMEROOM ptRoom);
void __stdcall UnitRoomRemoveUnit(PTUNIT hUnit);
void __stdcall UnitRoomRemoveFromChangedList(PTUNIT hUnit);
BOOL __stdcall UnitRoomTestUnitInRoom(PTGAMEROOM ptRoom, PTUNIT hUnit);

DWORD __stdcall UnitCalcEdgeDistance(HUNIT hUnitA, HUNIT hUnitB);
DWORD __stdcall UnitGetProximityMetric(HUNIT hUnitA, HUNIT hUnitB);
int __stdcall UnitUtilGetDistance(PTUNIT hUnit, int nX, int nY);
BOOL __stdcall UnitUtilIsWithinRange(PTUNIT hUnit, GAMECOORD *ptCoord, int nRange);
PTUNIT __stdcall UnitUtilFindOverlappingUnit(PTUNIT hUnit, PFNUNITUTILTEST pfnTest, void *pParam);
PTUNIT __stdcall UnitUtilFindUnitAtPoint(PTGAMEROOM hRoom, int nX, int nY, PFNUNITUTILTEST pfnTest, void *pParam, int nSize);
void __fastcall UnitUtilSetTestCallback(UNIT *ptUnit, void *pfnTest, DWORD dwKeptTargetType, DWORD dwKeptTargetId);

BYTE __stdcall UnitGetPathFlagByte(PTUNIT ptUnit);
PTSKILL __stdcall UnitGetFirstSkill(HUNIT hUnit);
PTSKILL __stdcall UnitGetLeftSkill(HUNIT hUnit);
PTSKILL __stdcall UnitGetRightSkill(HUNIT hUnit);
void __stdcall UnitSetSkillThirdCached(HUNIT hUnit, PTSKILL ptSkill);
PTSKILL __stdcall UnitGetSkillThirdCached(HUNIT hUnit);
DWORD __stdcall UnitGetXFixed(PTUNIT ptUnit);
DWORD __stdcall UnitGetYFixed(PTUNIT ptUnit);
DWORD __stdcall UnitGetSizeX(PTUNIT ptUnit);
DWORD __stdcall UnitGetSizeY(PTUNIT ptUnit);
DWORD __stdcall UnitGetScreenX(PTUNIT ptUnit);
DWORD __stdcall UnitGetScreenY(PTUNIT ptUnit);
DWORD __stdcall UnitGetDistanceX(HUNIT hUnitA, HUNIT hUnitB);
DWORD __stdcall UnitGetDistanceY(HUNIT hUnitA, HUNIT hUnitB);
void __stdcall UnitSetScreenX(PTUNIT ptUnit, DWORD dwValue);
void __stdcall UnitSetScreenY(PTUNIT ptUnit, DWORD dwValue);
void __stdcall UnitGetPosition(PTUNIT ptUnit, GAMECOORD *ptOut);
void __stdcall UnitGetScreenPosition(PTUNIT ptUnit, GAMECOORD *ptOut);
DWORD __fastcall UnitGetTypeFlags(PTUNIT ptUnit);
void __stdcall UnitClearCollision(HUNIT hUnit);
void __stdcall UnitSetCollision(HUNIT hUnit, GAMEROOM *hRoom, int nX, int nY);
void __stdcall UnitClearPathRoom(HUNIT hUnit);
PTGAMEROOM __stdcall UnitGetPathRoom(PTUNIT ptUnit);
void __stdcall UnitInitPosition(PTUNIT ptUnit, PTGAMEROOM hRoom, DWORD dwTileX, DWORD dwTileY);
void __stdcall UnitSetTarget(PTUNIT ptUnit, HUNIT hTarget);
DWORD __stdcall UnitGetTargetType(PTUNIT ptUnit);
DWORD __stdcall UnitGetTargetId(PTUNIT ptUnit);
void __stdcall UnitSetTargetStrict(PTUNIT ptUnit, HUNIT hTarget);
struct CHARSTATSTXT *__stdcall UnitGetLookupBytes(DWORD dwUnused, DWORD nClass, DWORD *pnWalkVelocity, DWORD *pnRunVelocity);
BOOL __stdcall UnitInitModeAnim(PTUNIT ptUnit);
BOOL __stdcall UnitSetMode(PTUNIT ptUnit, DWORD dwNewMode);
DWORD __stdcall UnitGetRoomChanged(PTUNIT ptUnit);
void __stdcall UnitSetRoomChanged(PTUNIT ptUnit, DWORD dwValue);
void __stdcall UnitSetChanged(HUNIT hUnit, DWORD fEnable);
DWORD __stdcall UnitTakeLight(PTUNIT ptUnit);
DWORD __stdcall UnitGetAnimMode(PTUNIT ptUnit);
void __stdcall UnitSetAnimMode(PTUNIT ptUnit, DWORD dwValue);
void __stdcall UnitInitAnimState(PTUNIT ptUnit);
void __stdcall UnitSetAnimSequencePos(PTUNIT ptUnit, DWORD dwFrame);
void __stdcall UnitStepAnimState(PTUNIT ptUnit);
void __stdcall UnitStepAnimPos(PTUNIT ptUnit);
void __stdcall UnitStepAnimPosTo(PTUNIT ptUnit, DWORD dwLoopFrame, DWORD dwFrameCount);
void __stdcall UnitUpdateAnimRate(PTUNIT ptUnit, const char *pszFile, int nLine);
void __stdcall UnitSetMissileAnimRate(HUNIT hUnit, int nRate);
BOOL __stdcall UnitTestAnimComplete(PTUNIT ptUnit);
void __stdcall UnitGetAnimFrameAndCount(PTUNIT ptUnit, DWORD *pdwFrame, DWORD *pdwCount);
void __stdcall UnitGetAnimPosAndLength(HUNIT hUnit, DWORD *pdwPos, DWORD *pdwLength);
void __stdcall UnitSetAnimEventFlagByte(PTUNIT ptUnit, int nFrame);
DWORD __stdcall UnitGetAnimFrameByte(PTUNIT ptUnit, int nFrame);
DWORD __stdcall UnitTestObjectHasCollision(HUNIT hUnit);
PTSKILL __stdcall UnitFindSkillByType(HUNIT hUnit, DWORD nSkillId);
int __stdcall UnitIsDoor(PTUNIT ptUnit);
DWORD __stdcall UnitTestObjectSubclassBitZero(HUNIT hUnit);
PTOBJECTCLASSINFO __stdcall UnitGetObjectClassInfoPtr(PTUNIT ptUnit);
DWORD __stdcall UnitGetObjectShrine(PTUNIT ptUnit);
void __stdcall UnitSetObjectShrine(PTUNIT ptUnit, DWORD dwValue);
void __stdcall UnitPathSetExtra(HUNIT hUnit, DWORD dwX, DWORD dwY);
BYTE __stdcall UnitSyncPosition(HUNIT hUnit);
void __stdcall UnitSetLinkedUnitIds(PTUNIT ptUnit, DWORD eType, DWORD dwId);
void __stdcall UnitSetLinkedUnit(PTUNIT ptUnit, PTUNIT ptOwner);
void __stdcall UnitSetSecondLinkedUnit(PTUNIT ptUnit, PTUNIT ptOwner);
BYTE __stdcall UnitSetPositionExtra(PTUNIT ptUnit, DWORD dwTargetX, DWORD dwTargetY);
void __stdcall UnitAddAnimOverlay(PTUNIT ptUnit, DWORD eOverlay, int nFrames);
int __stdcall UnitCalcLifePercent(HUNIT hUnit);
BOOL __stdcall UnitTestMonsterSoft(HUNIT hUnit);
void __stdcall UnitCreatePlrInfo(PTUNIT ptUnit);
void __stdcall UnitFreePlrInfo(struct D2POOLSYSTEM *pPool, PTUNIT ptUnit);
void __stdcall UnitSetPlayerName(PTUNIT ptUnit, const char *pszName);
char * __stdcall UnitGetPlayerName(PTUNIT ptUnit);
PTPLRINFO __stdcall UnitGetPlrInfo(PTUNIT ptUnit);
void __stdcall UnitSetPlayerLevelBits(PTUNIT ptUnit, DWORD dwValue);
DWORD __stdcall UnitGetPlayerLevelBits(PTUNIT ptUnit);
DWORD __stdcall UnitGetObjectNameOffset(PTUNIT ptUnit);
BYTE __stdcall UnitGetObjectFlags(PTUNIT ptUnit);
void __stdcall UnitSetObjectFlags(PTUNIT ptUnit, BYTE bValue);
BOOL __stdcall UnitTestObjectFlags(PTUNIT ptUnit, BYTE bMask);
DWORD __stdcall UnitGetOverlayHeightClass(HUNIT hUnit);
int __stdcall UnitCalcArmorClassWithBonus(HUNIT hUnit);
int __stdcall UnitGetAttackerIndexedValue(HUNIT hAttacker);
int __stdcall UnitCalcBlockChance(HUNIT hUnit, BOOL fDexterity);
HUNIT __stdcall UnitGetActiveWeapon(HUNIT hUnit, BOOL fSequence);
HUNIT __stdcall UnitGetMonsterAttackingWeapon(HUNIT hUnit);
DWORD __stdcall UnitGetWClassModeValue(PTUNIT ptUnit);
DWORD __stdcall UnitGetWeaponNumber(HUNIT hUnit);
BOOL __stdcall UnitTestLineBlockedToPoint(HUNIT hUnit, DWORD dwX, DWORD dwY, DWORD dwMask);
BOOL __stdcall UnitTestLineBlocked(HUNIT hUnit1, HUNIT hUnit2, DWORD dwMask);
BOOL __stdcall UnitTestLineBlockedIgnoring(HUNIT hUnit1, HUNIT hUnit2, DWORD dwMask);
BOOL __stdcall UnitTestPositionClear(HUNIT hUnitA, HUNIT hUnitB, DWORD nRangeAdd);
BOOL __stdcall UnitTestModeGroup(HUNIT hUnit);
DWORD __stdcall UnitGetThreeIfInModeGroup(HUNIT hUnit);
DWORD __fastcall UnitGetStateByte(HUNIT hUnit);
DWORD __fastcall UnitGetItemFlagsWord(HUNIT hUnit);
DWORD __stdcall UnitGetCombinedStatDelta(HUNIT hUnit);
DWORD __stdcall UnitCalcGoldLimit(HUNIT hUnit);
void __stdcall UnitApplyPrimaryWeaponSwap(HUNIT hUnit, BOOL fFlag);
void __stdcall UnitApplyEquipStatSwap(HUNIT hUnit, BOOL fFlag);
BYTE __stdcall UnitTestEquipSlotConflict(HUNIT hUnit, HUNIT hItem);
void __stdcall UnitSyncPlayerRightSkill(PTUNIT ptUnit);
void __stdcall UnitSyncPlayerLeftSkill(PTUNIT ptUnit);
void __stdcall UnitSyncPlayerSwapRightSkill(PTUNIT ptUnit);
void __stdcall UnitSyncPlayerSwapLeftSkill(PTUNIT ptUnit);
void __stdcall UnitGetPlayerRightSkill(PTUNIT ptUnit, DWORD *pdwSkillId, int *pnItemId);
void __stdcall UnitGetPlayerLeftSkill(PTUNIT ptUnit, DWORD *pdwSkillId, int *pnItemId);
void __stdcall UnitTakePlayerSwapRightSkill(PTUNIT ptUnit, DWORD *pdwSkillId, int *pnItemId);
void __stdcall UnitTakePlayerSwapLeftSkill(PTUNIT ptUnit, DWORD *pdwSkillId, int *pnItemId);
void __stdcall UnitGetPlayerSwapLeftSkill(PTUNIT ptUnit, DWORD *pdwSkillId, int *pnItemId);
void __stdcall UnitGetPlayerSwapRightSkill(PTUNIT ptUnit, DWORD *pdwSkillId, int *pnItemId);
void __stdcall UnitSetPlayerSwapLeftSkill(PTUNIT ptUnit, DWORD dwSkillId, int nItemId);
void __stdcall UnitSetPlayerSwapRightSkill(PTUNIT ptUnit, DWORD dwSkillId, int nItemId);
void __stdcall UnitSetPlayerWeaponId(PTUNIT ptUnit, PTUNIT hWeapon);
DWORD __stdcall UnitGetPlayerWeaponId(PTUNIT ptUnit);
DWORD __stdcall UnitCalcGoldBankLimit(HUNIT hUnit);
DWORD __fastcall UnitTestMonsterCombinedFlag(int nClass);
void __fastcall UnitSetObjectLinks(HUNIT hUnit, DWORD dwValue);
DWORD __fastcall UnitGetObjectLinks(HUNIT hUnit);
void __stdcall UnitAllocAuxBlock(HUNIT hUnit);
void __stdcall UnitFreeAuxBlock(HUNIT hUnit);
BOOL __stdcall UnitIsBarbarian(HUNIT hUnit);
BOOL __stdcall UnitTestCorpseUsable(HUNIT hUnit);
void __stdcall D2ComSetSlotHook(void *pfnHook);
void __stdcall D2ComSetQueryHook(DWORD dwUnused);

void __stdcall WaypointSetChatNodeMessageByte(BYTE *pRecord, BYTE bVal);
BOOL __stdcall WaypointFindLevelByIndex(WORD wIndex, DWORD *pdwOutLevelId);
BOOL __stdcall WaypointGetLevelIndex(int nLevelId, WORD *pwOut);
DWORD __stdcall WaypointTestField(WORD *pHistory, WORD wField);
void __stdcall WaypointSetField(WORD *pHistory, WORD wField);
WORD * __stdcall WaypointNewHistory(struct D2POOLSYSTEM *pPool);
void __stdcall WaypointFreeHistory(struct D2POOLSYSTEM *pPool, WORD *pHistory);
WORD * __stdcall WaypointCopyAndResetHistory(WORD *pHistory, WORD *pSrc);
void __stdcall WaypointExportHistory(WORD *pHistory, void *pOut);

int * __fastcall LvlTblsGetPortalLevels(int *pnCount);
BYTE __stdcall LvlTblsGetRain(int eLevelID);
BYTE __stdcall LvlTblsGetNoPer(int eLevelID);
BYTE __stdcall LvlTblsGetMud(int eLevelID);
DWORD __stdcall LvlTblsGetMonLvl(int eLevelID, BYTE bDifficultyLevel, BOOL fExpansion);
BOOL __stdcall LvlTblsTestLevelTypeAct(int nType, BYTE bAct);
void __stdcall LvlTblsGetLevelTypeFile(int nType, int nFile, char *pszFile);
int __fastcall LvlTblsGetAutomapCel(int eLevelType, int nTile, int nStyle, int nSequence);

BOOL __stdcall MonsterTblsGetRun(int nClass, int *pnRunCount, int *pnRunIndex);
void __stdcall MonsterTblsSetVelocity(int nClass, int nVelocity);
struct Unicode *__fastcall MonsterTblsGetRandomUniqueTitle(PTUNIT hUnit);
struct Unicode *__fastcall MonsterTblsGetRandomUniquePrefix(PTUNIT hUnit);
struct Unicode *__fastcall MonsterTblsRollUniqueSuffix(PTUNIT hUnit);
struct Unicode *__fastcall MonsterTblsRollUniqueAppellation(PTUNIT hUnit);
int __stdcall MonsterTblsGetTreasureClassName(int nIndex, char *pszName);
void *__fastcall MonsterTblsGetTreasureClassDesc(void);
int __stdcall MonsterTblsGetPresetId(int nType, int nIndex);

void __fastcall DrlgActInitRooms(DRLGACTCTX *ptAct);
void __fastcall DrlgGetBuiltCounts(DWORD *pdwClientBuilt, DWORD *pdwClientCount, DWORD *pdwServerBuilt, DWORD *pdwServerCount);
void __stdcall DrlgActUpdateRooms(DRLGACTCTX *ptAct);

int __fastcall PresetConvertOldCell(int nValue);
DWORD __fastcall RoomTileGetThirdArrayCount(PTGAMEROOM ptRoom);

void __stdcall LoggingUnpackDword(int nPacked, DWORD *pdwLow, int *pnHigh);
void __stdcall ITEMSUnpackCharges(int nPacked, int *pnSkill, int *pnLevel, int *pnCharges, int *pnMaxCharges);
BOOL __stdcall ITEMSSetCharges(HUNIT hItem, int nSkill, int nLevel, int nCharges);
int __stdcall ITEMSPackSkill(int nSkill, int nLevel);
void __stdcall ITEMSUnpackCastSkill(int nPacked, int *pnSkill, int *pnLevel, int *pnChance);
int __stdcall ITEMSPackCastSkill(int nSkill, int nLevel, int nChance);

void __stdcall ITEMSDecodeSkillTab(int nValue, int *pePlayer, int *pnTab, int *pnLevel);
int __stdcall ITEMSEncodeSkillTab(int ePlayer, int nTab, int nLevel);
void __stdcall ITEMSModsApply(int eMods, HUNIT hParent, HUNIT hItem, void *pMods, DWORD nType, BOOL fRemove);
void __stdcall ITEMSModsCalcEtherealMods(HUNIT hItem);
BOOL __stdcall ITEMSCalculateRuneItemMods(HUNIT hOwner, HUNIT hItem, DWORD dwArg3);
void __fastcall ITEMSModsApplySetBonuses(HUNIT hOwner, HUNIT hItem, DWORD nState);
BOOL __stdcall ITEMSModsTestQualityFits(HUNIT hItem, PTITEMMODSREC3 ptRec);
void __stdcall ITEMSRollElixirKind(HUNIT hItem);

void __fastcall LoggingToggle(DWORD fEnable);
void __fastcall LoggingSetMode(DWORD dwMode);
void __cdecl LoggingWriteGameRecord(int nGame, int nFrame, int nClient, int nType, int nSize, const char *pszFormat, ...);
DWORD __fastcall LoggingCloseNamed(void);

void __stdcall MissileCreateMissileData(HUNIT hMissile);
void __stdcall MissileFreeMissileData(HUNIT hMissile);
DWORD __stdcall MissileGetFlags(HUNIT hMissile);
void __stdcall MissileSetFlags(HUNIT hMissile, DWORD dwFlags);
void __stdcall MissileSetLevel(HUNIT hMissile, DWORD dwValue);
DWORD __stdcall MissileGetLevel(HUNIT hMissile);
void __stdcall MissileSetIndexedByte(HUNIT hMissile, int nSkill);
int __stdcall MissileGetIndexedByte(HUNIT hMissile);
void __stdcall MissileSetRange(HUNIT hMissile, DWORD dwValue);
DWORD __stdcall MissileGetRange(HUNIT hMissile);
void __stdcall MissileSetRangeLeft(HUNIT hMissile, DWORD dwValue);
DWORD __stdcall MissileGetRangeLeft(HUNIT hMissile);
DWORD __stdcall MissileCalcRangeUsed(HUNIT hMissile);
DWORD __stdcall MissileGetClassId(HUNIT hMissile);
void __stdcall MissileSetLastCollideUnit(HUNIT hMissile, HUNIT hUnit);
BOOL __stdcall MissileTestLastCollideUnit(HUNIT hMissile, HUNIT hUnit);
void __stdcall MissileSetSpawnClass(HUNIT hMissile, DWORD dwValue);
DWORD __stdcall MissileGetSpawnClass(HUNIT hMissile);
void __stdcall MissileSetSpawnRadius(HUNIT hMissile, DWORD dwValue);
DWORD __stdcall MissileGetSpawnRadius(HUNIT hMissile);
DWORD __stdcall MissileGetHitClass(HUNIT hMissile);
void __stdcall MissileSetActivateAt(HUNIT hMissile, DWORD dwValue);
DWORD __stdcall MissileGetActivateAt(HUNIT hMissile);
DWORD __stdcall MissileGetAnimRate(HUNIT hMissile);
void __stdcall MissileSetAnimRate(HUNIT hMissile, DWORD dwValue);
void __fastcall MissileSetStream(HUNIT hMissile, struct MISSTREAM * ptStream);
struct MISSTREAM * __fastcall MissileGetStream(HUNIT hMissile);
void __stdcall MissileSetScratchFirst(HUNIT hMissile, DWORD dwValue);
DWORD __stdcall MissileGetScratchFirst(HUNIT hMissile);
void __stdcall MissileSetScratchSecond(HUNIT hMissile, DWORD dwValue);
DWORD __stdcall MissileGetScratchSecond(HUNIT hMissile);
void __stdcall MissileSetStoredUnit(HUNIT hMissile, HUNIT hUnit);
void __stdcall MissileGetStoredUnit(HUNIT hMissile, DWORD *pdwField0C, DWORD *pdwField10);
void __stdcall MissileCalcDamage(struct MISSILEDAMAGE * ptDamage, HUNIT hUnit, HUNIT hSource, HUNIT hMissile, int nLevel);
void __stdcall MissileSetDamage(HUNIT hOwner, HUNIT hMissile, struct MISSILEDAMAGE * ptDamage, int nLevel);
int __stdcall MissileCalcMinDamage(HUNIT hMissile, HUNIT hOwner, int nMissile, int nLevel);
int __stdcall MissileCalcMaxDamage(HUNIT hMissile, HUNIT hOwner, int nMissile, int nLevel);
int __stdcall MissileCalcEMin(HUNIT hMissile, HUNIT hOwner, int nMissile, int nLevel);
int __stdcall MissileCalcEMax(HUNIT hMissile, HUNIT hOwner, int nMissile, int nLevel);
int __stdcall MissileGetELevLen(HUNIT hMissile, HUNIT hOwner, int nMissile, int nLevel);
int __stdcall MissileCalcFormulaValue(HUNIT hMissile, HUNIT hOwner, BYTE bValue, int nMissile, int nLevel);
int __stdcall MissileCalcMissFormula(HUNIT hMissile, HUNIT hOwner, int nCalc, int nMissile, int nLevel);

int __stdcall MissileTblsGetVel(int eMissile, int nLevel);

DWORD __stdcall DrlgGetLevelType(DWORD nLevelId);
DWORD __stdcall DrlgGetLevelSaveMonsters(DWORD nLevelId);
DWORD __stdcall DrlgGetLevelLOSDraw(DWORD nLevelId);

void __fastcall ProfZoneAccumulate(int nZoneIndex, unsigned __int64 qwStart);
void __fastcall ProfDump(void);
void __fastcall ProfDumpAndReset(void);

int __fastcall ArenaGetCharTemplateCount(void);
int __fastcall ArenaGetCharTemplateClass(int nTemplate, int nLevel);

DWORD __stdcall DataTblsGetExperience(int nClass, int nLevel);
int __stdcall DataTblsGetLevelFromExperience(int nClass, DWORD dwExperience);
void __stdcall DataTblsWriteBinFile(const char *pszName, void *pRecords, int nSize, int nRows);
void __stdcall DataTblsSetReady(BOOL bReady);
void __stdcall DataTblsFreeAll(void);

int __fastcall HoradricCubeGetRecipeCount(void);

int __fastcall ObjTblsGetShrineCount(void);

int __stdcall OverlayTblsGetFrames(int eOverlay);
int __stdcall OverlayTblsGetPreDraw(int eOverlay);
int __stdcall OverlayTblsGetXoffset(int eOverlay);
int __stdcall OverlayTblsGetYoffset(int eOverlay);
int __stdcall OverlayTblsGetTrans(int eOverlay);
BOOL __stdcall OverlayTblsGetLight(int eOverlay, int *pnInitRadius, int *pnRadius, BYTE *pbRed, BYTE *pbGreen, BYTE *pbBlue);
int __stdcall OverlayTblsGet1ofN(int eOverlay);
int __stdcall OverlayTblsGetDir(int eOverlay);

DWORD __stdcall TransformTblsWarnStub(DWORD dwUnused1, DWORD dwUnused2);

int __stdcall PresetTagTableCountRow(BYTE bRow);
int __stdcall PresetTagTableGetCell(BYTE bRow, int nCol);
DWORD __fastcall PresetInfoDetachFirstDword(PTPRESETINFO pInfo, DWORD *pdwOut);
DWORD __fastcall PresetRoomGetInfoFirstDword(PTPRESETROOM pRoom);

BOOL __stdcall EnvTick(PTACT ptAct, struct GAMEROOM *ptRoom);
void __stdcall EnvGetColor(PTACT ptAct, BYTE *pbRed, BYTE *pbGreen, BYTE *pbBlue);
int __stdcall EnvGetIntensity(PTACT ptAct);
DWORD __stdcall EnvGetZeroField(PTACT ptAct);
void __stdcall EnvNextCycle(PTACT ptAct, struct GAMEROOM *ptRoom);
int __stdcall EnvGetCycle(PTACT ptAct);
BOOL __stdcall EnvTickCycle(PTACT ptAct, int nAct);
void __stdcall EnvSetCycle(PTACT ptAct, struct GAMEROOM *ptRoom, int nIndex, int nAngle, BOOL fAlt);
void __stdcall EnvGetState(PTACT ptAct, int *pnCycle, int *pnAngle, BOOL *pfAlt);
void __stdcall EnvGetSun(PTACT ptAct, float *pfX, float *pfY, float *pfZ, DWORD *pdwZero);
int __stdcall EnvGetCycleTime(PTACT ptAct);
void __stdcall EnvNextCycleTime(PTACT ptAct, struct GAMEROOM *ptRoom);
void __stdcall EnvSetAltCycle(PTACT ptAct);
void __stdcall EnvSetUsualCycle(PTACT ptAct);

BOOL __stdcall ITEMSUpdateSet(HUNIT hUnit, HUNIT hItem, int nMode, BOOL fForceLists);

void __stdcall MisStreamCreate(HUNIT hMissile);
void __stdcall MisStreamFree(HUNIT hMissile);
void __stdcall MisStreamHitUnits(HUNIT hMissile, DWORD dwPattern, int nSize, PFNMISSTREAMHIT pfnHit);
void __stdcall MisStreamUpdate(void *pGame, HUNIT hMissile, int nRange, int nStepRange, PFNMISSTREAMCREATE pfnCreate, PFNMISSTREAMFREE pfnFree);

BOOL __stdcall UnitFindsTestRoomsNear(PTUNIT hDestUnit, PTUNIT hSrcUnit);
PTUNIT __stdcall UnitFindsTestUnitNearRoom(PTGAMEROOM hRoom, DWORD dwUnitType, DWORD dwClassId);
DWORD __stdcall UnitFindsSearchRoom(PTGAMEROOM hRoom, PTUNIT *paUnits, PFNUNITTEST pfnUnitTest, DWORD dwContext);
PTUNIT __stdcall UnitFindsFindNearestUnit(PTUNIT hUnit, int nX, int nY, int nMaxDist, PFNUNITTEST pfnUnitTest);
void __stdcall UnitFindsInit(struct D2POOLSYSTEM *pPool, PTUNITFINDDATA ufData, PTGAMEROOM hRoom, DWORD dwX, DWORD dwY, DWORD dwRadius, DWORD dwUnitTest, DWORD dwData);
void __stdcall UnitFindsFreeArray(PTUNITFINDSRECORD ptRec);
DWORD __stdcall UnitFindsFindUnits(PTUNITFINDDATA ufData);
BOOL __stdcall UnitFindsTestUnit(PTUNIT hUnit, PTUNITFINDARGS ptData);

PTTEXTNODE __stdcall TextListNew(struct D2POOLSYSTEM *pPool);
void __stdcall TextListFree(PTTEXTNODE ptList);
PTTEXTNODE __stdcall TextListInsert(PTTEXTNODE ptList, WORD wId, DWORD dwTag);
void __stdcall TextListRemoveById(PTTEXTNODE ptList, WORD wId);
DWORD __stdcall TextListCountMenuLines(PTTEXTNODE ptList);
WORD __stdcall TextListFindMenuLineId(PTTEXTNODE ptList, DWORD nIndex);
WORD __stdcall TextListFindOpeningTextId(PTTEXTNODE ptList, DWORD nIndex);
WORD __stdcall TextListFindFallbackTextId(PTTEXTNODE ptList, DWORD nIndex);
void __stdcall TextListPack(PTTEXTNODE pTextHead, PTTEXTLISTMSG pMsgList);
void __stdcall TextListUnpack(PTTEXTNODE pTextHead, PTTEXTLISTMSG pMsgList);
void __stdcall TextListSort(PTTEXTNODE pTextHead);

PTCHATNODE __stdcall ChatNodeNew(struct D2POOLSYSTEM *pPool, const char *pszInput, DWORD dwFrame);
void __stdcall ChatNodeFree(struct D2POOLSYSTEM *pPool, PTCHATNODE hNode);
DWORD __stdcall ChatNodeGetDuration(PTCHATNODE hNode);
DWORD __stdcall ChatNodeGetEndFrame(PTCHATNODE hNode);
void __stdcall ChatNodeCopyString(PTCHATNODE hNode, char *pszDst);
DWORD __stdcall ChatNodeGetTextBox(PTCHATNODE hNode);
void __stdcall ChatNodeSetTextBox(PTCHATNODE hNode, DWORD dwValue);
BYTE __stdcall ChatNodeGetMessageByte(PTCHATNODE hNode);

#endif
