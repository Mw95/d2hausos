#ifndef D2RE_D2COMMON_H
#define D2RE_D2COMMON_H

#include <windows.h>
#include "D2Common.imports.h"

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
struct INVLISTNODE;

typedef struct INVLISTNODE *PTINVLISTNODE;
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

struct UNITLOOKUPREC
{
 	BYTE		unobserved_0[64];
 	BYTE		WalkVelocity;
 	BYTE		RunVelocity;
 	BYTE		unobserved_42[196 - 66];
};
typedef struct UNITLOOKUPREC UNITLOOKUPREC, *PTUNITLOOKUPREC;

struct MONSTERTBLREC
{
	BYTE unobserved_0[424];
};
typedef struct MONSTERTBLREC MONSTERTBLREC, *PTMONSTERTBLREC;
struct PLRINFO
{
 	char		szName[16];
 	DWORD		apQuestRecords[3];
 	DWORD		apwWaypoints[3];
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
struct UNITSEQREC
{
 	BYTE		unobserved_0[8];
 	DWORD		dwFrames;
};
typedef struct UNITSEQREC UNITSEQREC, *PTUNITSEQREC;
#define MAX_WAYPOINT_FIELDS	112
#define NUM_MONSTERCLASS	575
struct UNIT
{
 	DWORD		eType;
 	DWORD		dwClassId;
 	struct D2POOLSYSTEM		*ptMemPool;
 	DWORD		dwId;
 	DWORD		dwMode;
 	void		*pTypeData;
 	BYTE		bAct;
 	BYTE		unobserved_15[3];
 	struct ACT	*ptAct;
 	D2SEED		tSeed;
 	DWORD		dwInitSeed;
	union
	{
		struct PATH	*ptPath;
		struct UNITAUXBLOCK	*ptStaticPath;
	};
 	void		*hAnimSequence;
 	DWORD		nSeqLength;
 	DWORD		nSeqPos;
 	DWORD		nSeqRate;
 	DWORD		dwSeqMode;
 	int			nAnimPos;
 	int			nAnimLength;
 	short		nAnimRate;
 	BYTE		bAnimEvent;
	BYTE		unobserved_4f[1];
 	BYTE		*ptAnimRecord;
 	union
	{
		DWORD	hGFX;
	}			uGfx;
 	DWORD		dwDrawColorCount;
 	struct STATS_STRUCT	*ptStats;
 	struct INVENTORY	*ptInventory;
 	DWORD		field_84;
 	DWORD		field_88;
 	DWORD		field_8c;
 	BYTE		field_90;
 	BYTE		unobserved_91[3];
 	DWORD		field_94;
 	DWORD		field_98;
 	DWORD		field_9c;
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
 	struct CHATNODE	*ptChatNode;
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
 	DWORD		field_110;
 	DWORD		field_114;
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

#define INVENTORY_MAGIC 16909060

struct INVENTORY
{
	DWORD dwMagic;
	void *pPool;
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
struct ITEMTYPEDATA
{
	BYTE unobserved_0[128];
	DWORD code;
	BYTE unobserved_84[12];
	DWORD alternategfx;
	BYTE unobserved_94[44];
	DWORD wclass;
	DWORD dwTwoHandedWClass;
	BYTE unobserved_c8[20];
	int bitfield1;
	BYTE unobserved_e0[4];
	int minstack;
	int maxstack;
	int spawnstack;
	BYTE unobserved_f0[10];
	WORD missiletype;
	BYTE unobserved_fc[1];
	BYTE level;
	BYTE unobserved_fe[6];
	BYTE rangeadder;
	BYTE unobserved_105[1];
	WORD strbonus;
	WORD dexbonus;
	WORD reqstr;
	WORD reqdex;
	BYTE unobserved_10e[1];
	BYTE invwidth;
	BYTE invheight;
	BYTE unobserved_111[1];
	BYTE durability;
	BYTE nodurability;
	BYTE unobserved_114[1];
	BYTE component;
	BYTE unobserved_116[6];
	BYTE bTwoHanded;
	BYTE useable;
	short type;
	BYTE unobserved_120[9];
	BYTE unique;
	BYTE quest;
	BYTE unobserved_12b[5];
	BYTE belt;
	BYTE autobelt;
	BYTE stackable;
	BYTE unobserved_133[2];
	BYTE durwarning;
	BYTE qntwarning;
	BYTE hasinv;
	BYTE gemsockets;
	BYTE Transmogrify;
	BYTE unobserved_13a[2];
	char bHitClass;
	BYTE bOneOrTwoHanded;
	BYTE gemapplytype;
	BYTE levelreq;
	BYTE unobserved_140[104];
};
typedef struct ITEMTYPEDATA ITEMTYPEDATA, *PTITEMTYPEDATA;
struct ITEMSTXT;
typedef DWORD (__fastcall *PFNITEMCOSTCALC)(struct UNIT *hItem, struct ITEMSTXT *ptItemStats, DWORD dwCost, DWORD dwModType);
struct ITEMTRANSLATEREC
{
 	DWORD		field_00;
 	DWORD		dwIdentifiable;
 	DWORD		dwRepairable;
 	DWORD		dwWeapon;
 	DWORD		dwArmor;
 	DWORD		dwKeepsRolledQuality;
 	DWORD		dwHasBodyLoc;
 	DWORD		dwMiscellaneous;
 	PFNITEMCOSTCALC	pfnCostCalc;
 	DWORD		dwRowId;
};
typedef struct ITEMTRANSLATEREC ITEMTRANSLATEREC;
#define NUM_ITEM_TRANSLATE_ENTRIES	44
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
#define MAXPATHLEN	100
#define MAX_STEP_LEN	10
#define PATH_TEST_FLAG(ptPath, mask)	((ptPath)->dwFlags & (mask))
#define PATH_SAVE_STEPS_MASK	131072
#define UNIT_MONSTER	1
struct UNITAUXBLOCK
{
	DWORD dwRoom;
	struct GAMECOORD tGameCoord;
	struct GAMECOORD tRoomTileCoord;
	BYTE unobserved_14[8];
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
 	struct TARGETCOORD	tKeptTarget;
 	struct TARGETCOORD	tEndCoord;
 	DWORD		dwRoom;
 	DWORD		field_20;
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
 	DWORD		adwSteps[79];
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
#define STATLIST_FLAG_SECOND 8192
#define STATLIST_FLAG_OPS 536870912
#define STATLIST_FLAG_OFF 1073741824
#define STATLIST_FLAG_OWNER 0x80000000

struct STATLIST
{
	void *pMemPool;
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
#define UNIT_STATE_NUM_STATES	138
#define UNIT_STATE_BLOCKS	5
#define UNIT_STATE_UNINTERRUPTABLE	54
#define STATS_EXPORT_MASK	1
#define STATS_MODIFYING_MASK	64
#define STATS_NONE		(-1)
#define STATS_MAXHP		7
#define STATS_MAXMANA		9
#define STATS_MAXSTAMINA	11
#define STATS_MAXDURABILITY	73
struct DRLGTILEBLOCK;
struct DRLGLOGICINFO;
struct DRLGLEVEL;
struct DRLGROOMLINK;
struct DRLGROOMWARP;
struct PRESETINFO;
struct DUNGEONROOM;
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
 	struct DRLGLEVEL	*ptLevel;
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
 	void		*apTileProjects[32];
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
 	struct DUNGEONROOM	*ptGameRoom;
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
 	void		*pTile;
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

struct GAMEROOM;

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
	BYTE unobserved_28[4];
	struct DRLGTILE tTile;
 	void		*pMemPool;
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
 	BYTE		unobserved_30[4];

 	struct COL	*ptCol;
 	struct ROOM	*ptDrlgRoom;
 	D2SEED		tSeed;
 	PTDUNGEONROOMNODE	ptUnitNodes;
 	DWORD		dwFlags;
 	struct GAMEROOM	**phClients;
 	DWORD		nNumClients;
 	DWORD		nMaxClients;
 	DWORD		dwEmptyCount;
 	BYTE		unobserved_5c[100 - 92];
 	BYTE		bRingIndex;
 	BYTE		unobserved_65[104 - 101];
 	DWORD		adwRing[4];
 	PTACT		ptAct;
 	struct GAMEROOM	*ptActNext;
};
typedef struct GAMEROOM GAMEROOM, *PTGAMEROOM;

struct DUNGEONROOM
{
 	struct GAMERECT	tRect;
 	BYTE		unobserved_10[36 - 16];
 	struct DUNGEONROOM	**pptVisibleRooms;
 	DWORD		dwNumNear;
 	struct UNIT	*ptUnitFirst;
 	struct UNIT	*ptUnitChanged;
 	BYTE		unobserved_34[4];
 	struct ROOM	*ptDrlgRoom;

 	BYTE		unobserved_3c[12];
 	DWORD		dwFlags;
 	BYTE		unobserved_4c[16];
 	int		nPlayerUnits;
 	BYTE		unobserved_60[120 - 96];
 	void		*pAct;

 	BYTE		unobserved_7c[128 - 124];
};
typedef struct DUNGEONROOM DUNGEONROOM, *PTDUNGEONROOM;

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
	WORD wMonEquipRow;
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
struct MONPOPSLOT
{
 	int		nClass;
 	BYTE		bRarity;
 	BYTE		unobserved_5[3];
 	DWORD		dwWeight;
 	BYTE		bTotalVariations;

 	BYTE		abVariations[6];
 	BYTE		unobserved_13;
};
typedef struct MONPOPSLOT MONPOPSLOT, *PTMONPOPSLOT;

#define MONSTERS_MAX_COMPOSITE	3

struct MONPOPRECORD
{
 	BYTE		bAct;
 	BYTE		unobserved_1[12 - 1];
 	DWORD		dwRooms;
 	BYTE		bNumLevelSlots;
 	BYTE		bRarity;
 	BYTE		bNumSlots;
 	BYTE		unobserved_13;
 	struct MONPOPSLOT	tSlots[13];
 	DWORD		dwMonDen;
 	BYTE		bMonUMin;
 	BYTE		bMonUMax;
 	BYTE		bMonWndr;
 	BYTE		unobserved_11f;
 	DWORD		dwLevelSlot;
 	BYTE		unobserved_124[308 - 292];
 	DWORD		field_134;
 	BYTE		bQuest;
 	BYTE		unobserved_139[316 - 313];
};
typedef struct MONPOPRECORD MONPOPRECORD, *PTMONPOPRECORD;

struct QUESTBITARRAY
{
 	BYTE		*pBits;
 	DWORD		dwBitCount;
 	DWORD		dwCurByte;
 	DWORD		dwCurBit;
	BOOL fFull;
};
typedef struct QUESTBITARRAY QUESTBITARRAY, *PTQUESTBITARRAY;
#define NUM_QUEST_WORDS	48

struct TEXTNODE

{
 	union
	{
		void	*pPool;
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
struct ANIMFRAMEREC
{
 	void		*pDataPtr;
 	DWORD		dwRate;
 	DWORD		field_08;
 	DWORD		dwClass;
};
typedef struct ANIMFRAMEREC ANIMFRAMEREC, *PTANIMFRAMEREC;
struct EXCELFILE
{
 	char		*pHeaderCells;
 	char		*pszFirstRow;
 	DWORD		dwRowCount;
 	DWORD		nCellCount;
};
typedef struct EXCELFILE EXCELFILE, *PTEXCELFILE;
struct ITEMMODSENTRY
{
 	BYTE		bFlag;
 	DWORD		dwId;
};
struct DRLGACTCTX;
struct DRLGLEVEL;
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
 	struct DRLGLEVEL	*ptLevel;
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
typedef int (__fastcall *PFNTILESUBDEF)(int nGroup, int nSub);
typedef void (__fastcall *PFNTILESUBCELL)(struct DRLGLEVEL *ptLevel, int nX, int nY);
typedef void (__fastcall *PFNTILESUBSTAMP)(struct DRLGLEVEL *ptLevel, int nX, int nY, int nDef, int nFile, BOOL fBorder);
struct TILESUBCTX
{
 	struct DRLGLEVEL	*ptLevel;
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
 	void		*pMemPool;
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
	DWORD adwTileHash[32];
 	DWORD		dwKurastBorderSide;
 	PTVISINFO	ptVisInfo;
};

struct DRLGLEVEL
{
 	struct DRLGACTCTX	*ptAct;
 	DWORD		nLevelId;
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
	Unicode wszLevelName[40];
	Unicode wszLevelWarp[40];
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

#define GUILD_POST_BUFFER_SIZE	1024
struct GUILDDATA
{
 	void		*pPool;
 	BYTE		*pbSaveData;
 	WORD		wSaveDataReceived;
 	WORD		wSaveDataTotalSize;
 	BYTE		*pbRosterData;
 	WORD		wRosterDataReceived;
 	WORD		wRosterDataTotalSize;
 	void		*pVaultItemData;
 	WORD		wVaultItemDataSize;
 	BYTE		unobserved_1a[28 - 26];
 	void		*pTrophyCaseItemData;
 	WORD		wTrophyCaseItemDataSize;
 	BYTE		unobserved_22[36 - 34];
 	DWORD		dwActive;
 	BYTE		szTag[44 - 40];
 	BYTE		szName[72 - 44];
 	BYTE		szWebLink[291 - 72];
 	BYTE		szCharter[548 - 291];
 	BYTE		bMembers;
 	BYTE		bEmblemIcon;
 	BYTE		bEmblemColor1;
 	BYTE		bEmblemColor2;
 	BYTE		field_228;
 	BYTE		unobserved_229[1];
 	WORD		wRank;
 	DWORD		dwFlags;
 	unsigned __int64  qwCounterA;
 	unsigned __int64  qwCounterB;
 	DWORD		dwVaultInventory;
 	DWORD		dwVaultUnitId;
 	DWORD		dwTrophyCaseInventory;
 	DWORD		dwTrophyCaseUnitId;
 	DWORD		dwMessageBoardUnitId;
 	BYTE		abGuildPostBuffer[GUILD_POST_BUFFER_SIZE];
 	int		nGuildPostCursor;
 	WORD		wGuildPostTotalSize;
 	WORD		wGuildPostReceived;
 	struct GUILDLISTNODE	*ptMemberList;
};
typedef struct GUILDDATA GUILDDATA, *PTGUILDDATA;
struct GUILDLISTNODE
{
 	char		szName[16];
 	BYTE		bMemberId;
 	BYTE		field_11;
 	WORD		field_12;
 	WORD		wFlags;
 	DWORD		dwDonated;
 	struct GUILDLISTNODE	*ptNext;
};
typedef struct GUILDLISTNODE GUILDLISTNODE, *PTGUILDLISTNODE;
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

struct MISSILETBLREC
{
	BYTE unobserved_0[148];
	BYTE HitClass;
	BYTE unobserved_95[227];
	BYTE AnimLen;
	BYTE unobserved_179[17];
	BYTE Size;
	BYTE unobserved_18b[25];
};
typedef struct MISSILETBLREC MISSILETBLREC, *PTMISSILETBLREC;

#endif
