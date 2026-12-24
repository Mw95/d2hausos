#ifndef D2RE_DATATBLS_H
#define D2RE_DATATBLS_H

#include <windows.h>

struct HD2ARCHIVE__;
typedef struct HD2ARCHIVE__ D2ARCHIVE;
typedef D2ARCHIVE *HD2ARCHIVE;

struct LVLTYPESTXT
{
	char File[32][60];
	BYTE Act;
	int Expansion;
};
typedef struct LVLTYPESTXT LVLTYPESTXT, *PTLVLTYPESTXT;

struct EXCELCOLDESC
{
	const char *pszName;
	int nType;
	int nLength;
	int nOffset;
	void *pIndex;
};
typedef struct EXCELCOLDESC EXCELCOLDESC, *PTEXCELCOLDESC;

#define EXCEL_TYPE_END 0
#define EXCEL_TYPE_STRING 1
#define EXCEL_TYPE_DWORD 2
#define EXCEL_TYPE_WORD 3
#define EXCEL_TYPE_BYTE 4
#define EXCEL_TYPE_BYTE_OR 5
#define EXCEL_TYPE_OPTBYTE 6
#define EXCEL_TYPE_OPTSTRING 7
#define EXCEL_TYPE_CODE 9
#define EXCEL_TYPE_INT 8
#define EXCEL_TYPE_ADDCODE 10
#define EXCEL_TYPE_CODETODWORD 11
#define EXCEL_TYPE_CODETOBYTE 13
#define EXCEL_TYPE_ADDNAME 16
#define EXCEL_TYPE_NAMETODWORD 17

#define NUM_DIFFICULTY_LEVELS 3
#define MAX_GEMITEM_PROPERTIES 3
#define NUM_WARP_TYPES 71
#define NUM_STATS 179

struct CHARSTATSTXT
{
	WORD wszClassName[16];
	char Class[16];
	BYTE str;
	BYTE dex;
	BYTE Int;
	BYTE vit;
	BYTE stamina;
	BYTE hpadd;
	BYTE PercentStr;
	BYTE PercentInt;
	BYTE PercentDex;
	BYTE PercentVit;
	BYTE ManaRegen;
	BYTE unobserved_3b[1];
	int ToHitFactor;
	BYTE WalkVelocity;
	BYTE RunVelocity;
	BYTE RunDrain;
	BYTE LifePerLevel;
	BYTE StaminaPerLevel;
	BYTE ManaPerLevel;
	BYTE LifePerVitality;
	BYTE StaminaPerVitality;
	BYTE ManaPerMagic;
	BYTE BlockFactor;
	BYTE unobserved_4a[2];
	DWORD basewclass;
	int StartSkill;
	DWORD item1;
	BYTE item1loc;
	BYTE item1count;
	BYTE unobserved_5a[2];
	DWORD item2;
	BYTE item2loc;
	BYTE item2count;
	BYTE unobserved_62[2];
	DWORD item3;
	BYTE item3loc;
	BYTE item3count;
	BYTE unobserved_6a[2];
	DWORD item4;
	BYTE item4loc;
	BYTE item4count;
	BYTE unobserved_72[2];
	DWORD item5;
	BYTE item5loc;
	BYTE item5count;
	BYTE unobserved_7a[2];
	DWORD item6;
	BYTE item6loc;
	BYTE item6count;
	BYTE unobserved_82[2];
	DWORD item7;
	BYTE item7loc;
	BYTE item7count;
	BYTE unobserved_8a[2];
	DWORD item8;
	BYTE item8loc;
	BYTE item8count;
	BYTE unobserved_92[2];
	DWORD item9;
	BYTE item9loc;
	BYTE item9count;
	BYTE unobserved_9a[2];
	DWORD item10;
	BYTE item10loc;
	BYTE item10count;
	BYTE unobserved_a2[2];
};
typedef struct CHARSTATSTXT CHARSTATSTXT, *PTCHARSTATSTXT;

#define NUM_PLAYERCLASS 7

struct CHARTEMPLATETXT
{
	char Name[30];
	BYTE nClassId;
	BYTE level;
	BYTE act;
	BYTE str;
	BYTE dex;
	BYTE Int;
	BYTE vit;
	BYTE Mana;
	BYTE Hitpoints;
	BYTE ManaRegenBonus;
	BYTE Velocity;
	BYTE AttackRate;
	BYTE OtherRate;
	BYTE unobserved_2b[1];
	int RightSkill;
	int Skill[9];
	int SkillLevel[9];
	DWORD item1;
	BYTE item1loc;
	BYTE item1count;
	BYTE unobserved_86[2];
	DWORD item2;
	BYTE item2loc;
	BYTE item2count;
	BYTE unobserved_8e[2];
	DWORD item3;
	BYTE item3loc;
	BYTE item3count;
	BYTE unobserved_96[2];
	DWORD item4;
	BYTE item4loc;
	BYTE item4count;
	BYTE unobserved_9e[2];
	DWORD item5;
	BYTE item5loc;
	BYTE item5count;
	BYTE unobserved_a6[2];
	DWORD item6;
	BYTE item6loc;
	BYTE item6count;
	BYTE unobserved_ae[2];
	DWORD item7;
	BYTE item7loc;
	BYTE item7count;
	BYTE unobserved_b6[2];
	DWORD item8;
	BYTE item8loc;
	BYTE item8count;
	BYTE unobserved_be[2];
	DWORD item9;
	BYTE item9loc;
	BYTE item9count;
	BYTE unobserved_c6[2];
	DWORD item10;
	BYTE item10loc;
	BYTE item10count;
	BYTE unobserved_ce[2];
	DWORD item11;
	BYTE item11loc;
	BYTE item11count;
	BYTE unobserved_d6[2];
	DWORD item12;
	BYTE item12loc;
	BYTE item12count;
	BYTE unobserved_de[2];
	DWORD item13;
	BYTE item13loc;
	BYTE item13count;
	BYTE unobserved_e6[2];
	DWORD item14;
	BYTE item14loc;
	BYTE item14count;
	BYTE unobserved_ee[2];
	DWORD item15;
	BYTE item15loc;
	BYTE item15count;
	BYTE unobserved_f6[2];
};
typedef struct CHARTEMPLATETXT CHARTEMPLATETXT, *PTCHARTEMPLATETXT;

struct SKILLSTXT
{
	DWORD dwSkillId;
	char skill[16];
	BYTE charclass;
	BYTE unobserved_15[3];
	int monster;
	int enhanceable;
	int cost_mult;
	int cost_add;
	int ClassReq;
	BYTE AttackRank;
	BYTE unobserved_2d[3];
	DWORD itemclass[6];
	char anim[8];
	char monanim[8];
	int dwAnimMode;
	int dwMonAnimMode;
	BYTE seqnum;
	BYTE Durability;
	BYTE Shiver;
	BYTE unobserved_63[1];
	int UseAttackRate;
	BYTE LineOfSight;
	BYTE unobserved_69[3];
	int itemeffect;
	int TargetableOnly;
	int SearchEnemyXY;
	int SearchMonsterNear;
	int SelectDead;
	int SearchOpenXY;
	BYTE TargetPet;
	BYTE TargetAlly;
	char range[8];
	BYTE unobserved_8e[2];
	int dwRangeType;
	int AttackNoMana;
	BYTE reqlevel;
	BYTE reqstr;
	BYTE reqdex;
	BYTE reqint;
	BYTE reqvit;
	BYTE unobserved_9d[3];
	int reqskill1;
	int reqskill2;
	int reqskill3;
	int caster_state;
	int victim_state;
	BYTE isaura;
	BYTE unobserved_b5[3];
	struct SKILLSTXT *ptReqSkill1;
	struct SKILLSTXT *ptReqSkill2;
	struct SKILLSTXT *ptReqSkill3;
	int state1;
	int state2;
	int state3;
	int Delay;
	BYTE skillpage;
	BYTE skillrow;
	BYTE skillcolumn;
	BYTE iconcel;
	BYTE leftskl;
	BYTE unobserved_d9[3];
	int manashift;
	int mana;
	int lvlmana;
	BYTE Interrupt;
	BYTE InTown;
	BYTE Periodic;
	BYTE Finishing;
	BYTE Passive;
	BYTE unobserved_ed[3];
	int Param[6];
	int InGame;
	int Open;
	int Beta;
	int dwNeedsShield;
	int dwNotBow;
	BYTE unobserved_11c[4];
	int ToHit;
	int LevToHit;
	BYTE HitShift;
	BYTE SrcDam;
	BYTE unobserved_12a[2];
	int MinDam;
	int MaxDam;
	int LevDam[3];
	BYTE EType;
	BYTE unobserved_141[3];
	int EMin;
	int EMax;
	int ELev[3];
	int ELen;
	int ELevLen[3];
};
typedef struct SKILLSTXT SKILLSTXT, *PTSKILLSTXT;

struct EXPERIENCETXT
{
	int Amazon;
	int Sorceress;
	int Necromancer;
	int Paladin;
	int Barbarian;
	int Druid;
	int Assassin;
};
typedef struct EXPERIENCETXT EXPERIENCETXT, *PTEXPERIENCETXT;

struct DIFFICULTYLEVELSTXT
{
	int ResistPenalty;
	int DeathExpPenalty;
	int UberCodeOddsNormal;
	int UberCodeOddsGood;
	int MonsterSkillBonus;
	int MonsterFreezeDivisor;
	int MonsterColdDivisor;
	int AiCurseDivisor;
	int UltraCodeOddsNormal;
	int UltraCodeOddsGood;
	int LifeStealDivisor;
	int ManaStealDivisor;
	int ExtraUniqueMonsters;
	int UniqueDamageBonus;
	int ChampionDamageBonus;
	int HireableBossDamagePercent;
	int StaticFieldMin;
};
typedef struct DIFFICULTYLEVELSTXT DIFFICULTYLEVELSTXT, *PTDIFFICULTYLEVELSTXT;

struct ANIMDATAREC
{
	char szCofName[8];
	DWORD dwFrames;
	DWORD dwSpeed;
	BYTE abFrameEvents[144];
};
typedef struct ANIMDATAREC ANIMDATAREC, *PTANIMDATAREC;
struct ANIMDATABUCKET
{
	DWORD dwNumRecords;
	ANIMDATAREC atRecords[1];
};
typedef struct ANIMDATABUCKET ANIMDATABUCKET, *PTANIMDATABUCKET;

struct ANIMDATATBL
{
	void *pBuffer;
	PTANIMDATABUCKET aptBuckets[256];
	ANIMDATAREC tDefaultRecord;
};
typedef struct ANIMDATATBL ANIMDATATBL, *PTANIMDATATBL;

struct TOKENTXT
{
	char name[32];
	DWORD token;
	BYTE DT_Dir;
	BYTE NU_Dir;
	BYTE WL_Dir;
	BYTE GH_Dir;
	BYTE A1_Dir;
	BYTE A2_Dir;
	BYTE BL_Dir;
	BYTE SC_Dir;
	BYTE S1_Dir;
	BYTE S2_Dir;
	BYTE S3_Dir;
	BYTE S4_Dir;
	BYTE DD_Dir;
	BYTE KB_Dir;
	BYTE SQ_Dir;
	BYTE RN_Dir;
};
typedef struct TOKENTXT TOKENTXT, *PTTOKENTXT;

struct MONITEMPERCENTTXT
{
	BYTE HeartPercent;
	BYTE BodyPartPercent;
	BYTE TreasureClassPercent;
	BYTE ComponentPercent;
};
typedef struct MONITEMPERCENTTXT MONITEMPERCENTTXT, *PTMONITEMPERCENTTXT;

struct LVLWARPTXT
{
	int Id;
	int SelectX;
	int SelectY;
	int SelectDX;
	int SelectDY;
	int ExitWalkX;
	int ExitWalkY;
	int OffsetX;
	int OffsetY;
	int LitVersion;
	int Tiles;
	char Direction[2];
	BYTE unobserved_2e[2];
};
typedef struct LVLWARPTXT LVLWARPTXT, *PTLVLWARPTXT;

struct LVLMAZETXT
{
	int Level;
	int Rooms;
	int SizeX;
	int SizeY;
	int Merge;
};
typedef struct LVLMAZETXT LVLMAZETXT, *PTLVLMAZETXT;

struct ITEMRATIOTXT
{
	int Unique;
	int UniqueDivisor;
	int UniqueMin;
	int Rare;
	int RareDivisor;
	int RareMin;
	int Set;
	int SetDivisor;
	int SetMin;
	int Magic;
	int MagicDivisor;
	int MagicMin;
	int HiQuality;
	int HiQualityDivisor;
	int Normal;
	int NormalDivisor;
	WORD Version;
	BYTE Uber;
	BYTE Class_Specific;
};
typedef struct ITEMRATIOTXT ITEMRATIOTXT, *PTITEMRATIOTXT;

struct ITEMSTATCOSTTXT
{
	BYTE damagerelated;
	BYTE itemspecific;
	BYTE unobserved_2[2];
	int divide;
	int multiply;
	int add;
	BYTE valshift;
	BYTE save_bits;
	BYTE unobserved_12[2];
	int save_add;
	int target_stat;
	BYTE percent;
	BYTE perlevel;
	BYTE perlevelshift;
	BYTE bytime;
	BYTE encode;
	BYTE unobserved_21[3];
};
typedef struct ITEMSTATCOSTTXT ITEMSTATCOSTTXT, *PTITEMSTATCOSTTXT;

struct SHRINESTXT
{
	BYTE bCode;
	BYTE unobserved_1[3];
	int Arg0;
	int Arg1;
	int nDurationInFrames;
	BYTE bResetTimeInMinutes;
	BYTE rarity;
	char szViewName[32];
	char niftyphrase[128];
	BYTE effectclass;
	BYTE unobserved_b3[1];
	int LevelMin;
};
typedef struct SHRINESTXT SHRINESTXT, *PTSHRINESTXT;

struct ITEMMODTXT
{
	int nModOffset;
	int param;
	int nModMin;
	int nModMax;
};
typedef struct ITEMMODTXT ITEMMODTXT, *PTITEMMODTXT;

struct ITEMSTXT
{
	char name[64];
	WORD wszName[64];
	char flippyfile[32];
	char invfile[32];
	char uniqueinvfile[32];
	char setinvfile[32];
	DWORD BetterGem;
	DWORD code;
	DWORD normcode;
	DWORD ubercode;
	DWORD ultracode;
	DWORD alternategfx;
	DWORD wclass;
	DWORD dwTwoHandedWClass;
	DWORD TMogType;
	int minac;
	int maxac;
	int gamble_cost;
	int speed;
	int bitfield1;
	int cost;
	int minstack;
	int maxstack;
	int spawnstack;
	int spelloffset;
	int gemoffset;
	WORD version;
	WORD auto_prefix;
	WORD missiletype;
	BYTE rarity;
	BYTE level;
	BYTE mindam;
	BYTE maxdam;
	BYTE minmisdam;
	BYTE maxmisdam;
	BYTE bTwoHandMinDam;
	BYTE bTwoHandMaxDam;
	BYTE rangeadder;
	BYTE strbonus;
	BYTE dexbonus;
	BYTE reqstr;
	BYTE reqdex;
	BYTE absorbs;
	BYTE invwidth;
	BYTE invheight;
	BYTE block;
	BYTE durability;
	BYTE nodurability;
	BYTE missile;
	BYTE component;
	BYTE rArm;
	BYTE lArm;
	BYTE torso;
	BYTE legs;
	BYTE rspad;
	BYTE lspad;
	BYTE bTwoHanded;
	BYTE useable;
	BYTE type;
	BYTE type2;
	BYTE subtype;
	BYTE sound;
	BYTE unique;
	BYTE quest;
	BYTE transparent;
	BYTE transtbl;
	BYTE unobserved_1bb[1];
	BYTE lightradius;
	BYTE belt;
	BYTE autobelt;
	BYTE stackable;
	BYTE spawnable;
	BYTE spellicon;
	BYTE durwarning;
	BYTE qntwarning;
	BYTE hasinv;
	BYTE gemsockets;
	BYTE Transmogrify;
	BYTE TMogMin;
	BYTE TMogMax;
	BYTE bHitClass;
	BYTE bOneOrTwoHanded;
	BYTE gemapplytype;
	BYTE levelreq;
	BYTE magic_lvl;
	BYTE Transform;
	BYTE InvTrans;
	BYTE compactsave;
	BYTE SkipName;
	BYTE Nameable;
	BYTE Min[17];
	BYTE Max[17];
	BYTE MagicMin[17];
	BYTE MagicMax[17];
	BYTE MagicLvl[17];
	DWORD NightmareUpgrade;
	DWORD HellUpgrade;
	BYTE PermStoreItem;
	BYTE unobserved_231[3];
};
typedef struct ITEMSTXT ITEMSTXT, *PTITEMSTXT;

struct QUALITYITEMSTXT
{
	BYTE armor;
	BYTE weapon;
	BYTE shield;
	BYTE scepter;
	BYTE wand;
	BYTE staff;
	BYTE bow;
	BYTE boots;
	BYTE gloves;
	BYTE belt;
	BYTE nummods;
	BYTE unobserved_b[1];
	ITEMMODTXT mod[2];
	char effect1[32];
	char effect2[32];
	WORD wEffect1String;
	WORD wEffect2String;
};
typedef struct QUALITYITEMSTXT QUALITYITEMSTXT, *PTQUALITYITEMSTXT;

struct GEMSTXT
{
	char name[32];
	char letter[6];
	BYTE unobserved_26[2];
	int code;
	WORD wCodeString;
	BYTE bNumProperties;
	BYTE transform;
	ITEMMODTXT weaponmod[3];
	ITEMMODTXT helmmod[3];
	ITEMMODTXT shieldmod[3];
};
typedef struct GEMSTXT GEMSTXT, *PTGEMSTXT;

struct BOOKSTXT
{
	BYTE spellicon;
	BYTE unobserved_1[3];
	int spelloffset;
	int skillscrolloffset;
	int skillbookoffset;
	int basecost;
	int costpercharge;
	DWORD scrollspellcode;
	DWORD bookspellcode;
	char name[32];
	WORD wNameString;
	BYTE unobserved_42[2];
};
typedef struct BOOKSTXT BOOKSTXT, *PTBOOKSTXT;

struct LOWQUALITYITEMSTXT
{
	char Name[32];
	WORD wNameString;
};
typedef struct LOWQUALITYITEMSTXT LOWQUALITYITEMSTXT, *PTLOWQUALITYITEMSTXT;

struct GAMBLETXT
{
	DWORD code;
	DWORD dwLevel;
	int nIndex;
};
typedef struct GAMBLETXT GAMBLETXT, *PTGAMBLETXT;

struct BELTBOXTXT
{
	int left;
	int right;
	int top;
	int bottom;
};
typedef struct BELTBOXTXT BELTBOXTXT;
struct BELTSTXT
{
	BYTE unobserved_0[4];
	BYTE numboxes;
	BYTE unobserved_5[3];
	BELTBOXTXT box[16];
};
typedef struct BELTSTXT BELTSTXT, *PTBELTSTXT;

struct UNIQUENAMETXT
{
	char Name[60];
	WORD wszName[60];
	BYTE MonType[36];
	BYTE unobserved_d8[540];
};
typedef struct UNIQUENAMETXT UNIQUENAMETXT, *PTUNIQUENAMETXT;

struct OBJECTSTXT
{
	char Name[64];
	WORD wszName[64];
	char Token[3];
	BYTE SpawnMax;
	BYTE Selectable[8];
	BYTE TrapProb;
	BYTE unobserved_cd[3];
	int SizeX;
	int SizeY;
	int FrameCnt[8];
	int FrameDelta[8];
	BYTE CycleAnim[8];
	BYTE Lit[8];
	BYTE BlocksLight[8];
	BYTE HasCollision[8];
	BYTE IsAttackable0;
	BYTE Start[8];
	BYTE OrderFlag[8];
	BYTE EnvEffect;
	BYTE IsDoor;
	BYTE BlocksVis;
	BYTE Orientation;
	BYTE PreOperate;
	BYTE Trans;
	BYTE Mode[8];
	BYTE unobserved_157[1];
	int Xoffset;
	int Yoffset;
	BYTE Draw;
	BYTE HD;
	BYTE TR;
	BYTE LG;
	BYTE RA;
	BYTE LA;
	BYTE RH;
	BYTE LH;
	BYTE SH;
	BYTE S[8];
	BYTE TotalPieces;
	BYTE XSpace;
	BYTE YSpace;
	BYTE Red;
	BYTE Green;
	BYTE Blue;
	BYTE SubClass;
	int NameOffset;
	BYTE unobserved_17c[1];
	BYTE MonsterOK;
	BYTE OperateRange;
	BYTE ShrineFunction;
	BYTE Act;
	BYTE Lockable;
	BYTE Gore;
	BYTE Restore;
	BYTE RestoreVirgins;
	BYTE Sync;
	BYTE Flicker;
	BYTE unobserved_187[1];
	int Parm[8];
	BYTE nTgtFX;
	BYTE nTgtFY;
	BYTE nTgtBX;
	BYTE nTgtBY;
	BYTE Damage;
	BYTE CollisionSubst;
	BYTE unobserved_1ae[2];
	int Left;
	int Top;
	int Width;
	int Height;
	BYTE Beta;
	BYTE InitFn;
	BYTE PopulateFn;
	BYTE OperateFn;
	BYTE bClientProcessFunction;
	BYTE Overlay;
	BYTE BlockMissile;
	BYTE DrawUnder;
	BYTE OpenWarp;
	BYTE unobserved_1c9[3];
	int AutoMap;
};
typedef struct OBJECTSTXT OBJECTSTXT, *PTOBJECTSTXT;

struct OBJGROUPTXT
{
	int ID[8];
	BYTE DENSITY[8];
	BYTE PROB[8];
	BYTE SHRINES;
	BYTE WELLS;
	BYTE unobserved_32[2];
};
typedef struct OBJGROUPTXT OBJGROUPTXT, *PTOBJGROUPTXT;

struct OVERLAYTXT
{
	char Filename[64];
	int Frames;
	BYTE PreDraw;
	BYTE unobserved_45[3];
	int nOneOfN;
	BYTE Dir;
	BYTE Open;
	BYTE Beta;
	BYTE unobserved_4f[1];
	int Xoffset;
	int Yoffset;
	int Height1;
	int Height2;
	int Height3;
	int Height4;
	int AnimRate;
	int InitRadius;
	int Radius;
	int LoopWaitTime;
	BYTE Trans;
	BYTE Red;
	BYTE Green;
	BYTE Blue;
	BYTE NumDirections;
	BYTE LocalBlood;
	BYTE unobserved_7e[2];
};
typedef struct OVERLAYTXT OVERLAYTXT, *PTOVERLAYTXT;

#define NUM_OVERLAY_CLASSES 293

struct LVLPRESTTXT
{
	int Def;
	int LevelId;
	int Populate;
	int Logicals;
	int Outdoors;
	int Animate;
	int KillEdge;
	int FillBlanks;
	int Expansion;
	int nAnimStep;
	int SizeX;
	int SizeY;
	int AutoMap;
	int Scan;
	int Pops;
	int PopPad;
	int Files;
	char File[6][60];
	int Dt1Mask;
};
typedef struct LVLPRESTTXT LVLPRESTTXT, *PTLVLPRESTTXT;

#define NUM_PRESET_DEFS 1090

struct LVLSUBTXT
{
	int Type;
	char File[60];
	int CheckAll;
	int BordType;
	int Dt1Mask;
	int GridSize;
	struct PRESETDS1 *ptFile;
	struct DRLGGRID atOrientations[4];
	struct DRLGGRID atWalls[4];
	struct DRLGGRID tFloor;
	struct DRLGGRID tShadows;
	int Prob[5];
	int Trials[5];
	int Max[5];
	int Expansion;
};
typedef struct LVLSUBTXT LVLSUBTXT, *PTLVLSUBTXT;

struct AUTOMAPTXT
{
	char LevelName[16];
	char TileName[8];
	BYTE Style;
	BYTE StartSequence;
	BYTE EndSequence;
	BYTE unobserved_1b[1];
	int Cel[4];
};
typedef struct AUTOMAPTXT AUTOMAPTXT, *PTAUTOMAPTXT;

struct AUTOMAPSUB
{
	int nLevelType;
	int nTile;
	BYTE bStyle;
	BYTE bStartSequence;
	BYTE bEndSequence;
	BYTE unobserved_b[1];
	int anCels[4];
	int nCelNum;
};
typedef struct AUTOMAPSUB AUTOMAPSUB, *PTAUTOMAPSUB;

struct TREASURECLASSTXT
{
	char treasure_class[32];
	int picks;
	WORD magic;
	WORD rare;
	WORD set;
	WORD unique;
	WORD unobserved_2c[2];
	int nodrop;
	char item[10][64];
	int prob[10];
};
typedef struct TREASURECLASSTXT TREASURECLASSTXT, *PTTREASURECLASSTXT;

struct SUPERUNIQUESTXT
{
	char Name[60];
	WORD wszName[60];
	int Class;
	int Mod1;
	int Mod2;
	int Mod3;
	int MinGrp;
	int MaxGrp;
	int AutoPos;
	int EClass;
	int Stacks;
	int TC[3];
};
typedef struct SUPERUNIQUESTXT SUPERUNIQUESTXT, *PTSUPERUNIQUESTXT;

#define NUM_MISSILE_CLASSES 644
struct MISSILESTXT
{
	BYTE Vel;
	BYTE MaxVel;
	BYTE unobserved_2[2];
	int Accel;
	int Range;
	int LevRange;
	BYTE Light;
	BYTE Flicker;
	BYTE Red;
	BYTE Green;
	BYTE Blue;
	BYTE InitSteps;
	BYTE Activate;
	BYTE LoopAnim;
	char CelFile[64];
	BYTE AnimLen;
	BYTE unobserved_59[3];
	int RandStart;
	BYTE SubLoop;
	BYTE SubStart;
	BYTE SubStop;
	BYTE CollideType;
	BYTE Collision;
	BYTE ClientCol;
	BYTE CollideKill;
	BYTE CollideFriend;
	BYTE LastCollide;
	BYTE CanDestroy;
	BYTE ClientSend;
	BYTE NextHit;
	BYTE NextDelay;
	BYTE Size;
	BYTE ToHit;
	BYTE AlwaysExplode;
	BYTE Explosion;
	BYTE CanSlow;
	BYTE ReturnFire;
	BYTE GetHit;
	BYTE KnockBack;
	BYTE Trans;
	BYTE Qty;
	BYTE Pierce;
	int Param1;
	int Param2;
	BYTE Open;
	BYTE Beta;
	BYTE unobserved_82[2];
	int SpecialSetup;
	int Skill;
	BYTE HitShift;
	BYTE unobserved_8d[3];
	int SrcDamage;
	int nMinDamage;
	int nMaxDamage;
	int LevDam[3];
	int EType;
	int EMin;
	int EMax;
	int ELev[3];
	int ELen;
	int ELevLen[3];
	BYTE unobserved_b8[4];
	int HitClass;
	int DamageRate;
	BYTE NumDirections;
	BYTE AnimSpeed;
	BYTE LocalBlood;
	BYTE unobserved_db[1];
};
typedef struct MISSILESTXT MISSILESTXT, *PTMISSILESTXT;

struct INVBODYLOCTXT
{
	int Left;
	int Right;
	int Top;
	int Bottom;
	BYTE Width;
	BYTE Height;
	BYTE unobserved_12[2];
};
typedef struct INVBODYLOCTXT INVBODYLOCTXT;
struct INVRECTTXT
{
	int Left;
	int Right;
	int Top;
	int Bottom;
};
typedef struct INVRECTTXT INVRECTTXT;
struct INVGRIDTXT
{
	BYTE gridX;
	BYTE gridY;
	BYTE unobserved_2[2];
	int Left;
	int Right;
	int Top;
	int Bottom;
	BYTE BoxWidth;
	BYTE BoxHeight;
	BYTE unobserved_16[2];
};
typedef struct INVGRIDTXT INVGRIDTXT;
struct INVENTORYTXT
{
	INVRECTTXT inv;
	INVGRIDTXT grid;
	INVBODYLOCTXT atBodyLocs[10];
};
typedef struct INVENTORYTXT INVENTORYTXT, *PTINVENTORYTXT;

struct MAGICAFFIXTXT
{
	char name[32];
	WORD wNameString;
	WORD version;
	ITEMMODTXT mod[3];
	BYTE spawnable;
	BYTE unobserved_55[1];
	BYTE transformcolor;
	BYTE unobserved_57[1];
	int level;
	int group;
	int maxlevel;
	BYTE rare;
	BYTE levelreq;
	BYTE classspecific;
	BYTE Class;
	BYTE classlevelreq;
	BYTE itype[7];
	BYTE etype[5];
	BYTE frequency;
	BYTE unobserved_76[2];
	int divide;
	int multiply;
	int add;
};
typedef struct MAGICAFFIXTXT MAGICAFFIXTXT, *PTMAGICAFFIXTXT;

struct RAREAFFIXTXT
{
	BYTE unobserved_0[12];
	WORD wNameString;
	WORD version;
	BYTE itype[7];
	BYTE etype[4];
	char name[32];
	BYTE unobserved_3b[1];
};
typedef struct RAREAFFIXTXT RAREAFFIXTXT, *PTRAREAFFIXTXT;

struct UNIQUEITEMSTXT
{
	DWORD code;
	WORD version;
	char name[32];
	WORD wNameString;
	BYTE beta;
	BYTE transform;
	BYTE invtransform;
	BYTE transformcolor;
	int level;
	BYTE levelreq;
	BYTE unobserved_31[3];
	int cost_mult;
	int cost_add;
	BYTE completed;
	BYTE unobserved_3d[3];
	int rarity;
	ITEMMODTXT itemmod[10];
};
typedef struct UNIQUEITEMSTXT UNIQUEITEMSTXT, *PTUNIQUEITEMSTXT;

struct SETITEMINFO
{
	DWORD item;
	WORD wItemSuffixString;
	BYTE unobserved_6[2];
	int rarity;
	BYTE lvlreq;
	BYTE unobserved_d[3];
	int cost_mult;
	int cost_add;
	BYTE add;
	char itemsuffix[32];
	BYTE unobserved_39[3];
};
typedef struct SETITEMINFO SETITEMINFO, *PTSETITEMINFO;

struct SETITEMSTXT
{
	char name[96];
	WORD version;
	WORD wNameString;
	BYTE numitems;
	BYTE unobserved_65[32];
	BYTE transform;
	BYTE transformcolor;
	BYTE unobserved_87[1];
	int level;
	SETITEMINFO items[6];
	ITEMMODTXT itemmod[6][7];
	ITEMMODTXT pmod[4];
	ITEMMODTXT fmod[6];
};
typedef struct SETITEMSTXT SETITEMSTXT, *PTSETITEMSTXT;

struct ARENATXT
{
	int Suicide;
	int PlayerKill;
	int PlayerKillPercent;
	int MonsterKill;
	int PlayerDeath;
	int PlayerDeathPercent;
	int MonsterDeath;
};
typedef struct ARENATXT ARENATXT, *PTARENATXT;

#define CUBE_NUM_INPUTS 7
#define CUBE_NUM_OUTPUTS 1
#define CUBE_NUM_MODS 5

struct CUBEITEM
{
	WORD wFlags;
	WORD wClass;
	WORD wUnique;
	BYTE bQuality;
	BYTE bQuantity;
};
typedef struct CUBEITEM CUBEITEM, *PTCUBEITEM;

struct CUBEINPUTTXT
{
	char szText[24];
	CUBEITEM tItem;
};
typedef struct CUBEINPUTTXT CUBEINPUTTXT, *PTCUBEINPUTTXT;

struct CUBEMODTXT
{
	int mod;
	WORD param;
	WORD min;
	WORD max;
	BYTE chance;
	BYTE unobserved_b[1];
};
typedef struct CUBEMODTXT CUBEMODTXT, *PTCUBEMODTXT;

struct CUBEOUTPUTTXT
{
	char szText[24];
	CUBEITEM tItem;
	BYTE bType;
	BYTE lvl;
	BYTE plvl;
	BYTE ilvl;
	WORD wPrefix[3];
	WORD wSuffix[3];
	CUBEMODTXT tMod[CUBE_NUM_MODS];
};
typedef struct CUBEOUTPUTTXT CUBEOUTPUTTXT, *PTCUBEOUTPUTTXT;

struct CUBEMAINTXT
{
	BYTE enabled;
	BYTE min_diff;
	BYTE start_day;
	BYTE stop_day;
	BYTE weekday;
	BYTE playerclass;
	BYTE numinputs;
	BYTE unobserved_7[1];
	WORD version;
	CUBEINPUTTXT tInput[CUBE_NUM_INPUTS];
	BYTE unobserved_ea[2];
	CUBEOUTPUTTXT tOutput[CUBE_NUM_OUTPUTS];
};
typedef struct CUBEMAINTXT CUBEMAINTXT, *PTCUBEMAINTXT;

struct ITEMTYPESTXT
{
	DWORD code;
	BYTE equiv1;
	BYTE equiv2;
	BYTE repair;
	BYTE body;
	BYTE bodyloc1;
	BYTE bodyloc2;
	BYTE unobserved_a[2];
	int shoots;
	int quiver;
	BYTE throwable;
	BYTE reload;
	BYTE reequip;
	BYTE autostack;
	BYTE magic;
	BYTE rare;
	BYTE normal;
	BYTE charm;
	BYTE gem;
	BYTE beltable;
	BYTE maxsock1;
	BYTE maxsock25;
	BYTE maxsock40;
	BYTE treasureclass;
	BYTE rarity;
	BYTE staffmods;
	BYTE costformula;
	BYTE Class;
	BYTE storepage;
	BYTE bVarInvGfx;
	char invgfx[6][32];
};
typedef struct ITEMTYPESTXT ITEMTYPESTXT, *PTITEMTYPESTXT;

struct MAGICITEMMODSDATATBLDESC
{
	int nSize;
	PTMAGICAFFIXTXT ptItemMods;
	PTMAGICAFFIXTXT ptSuffixes;
	PTMAGICAFFIXTXT ptPrefixes;
	PTMAGICAFFIXTXT ptAutoMagic;
};
typedef struct MAGICITEMMODSDATATBLDESC MAGICITEMMODSDATATBLDESC;

struct RUNESTXT
{
	char name[64];
	char rune_name[64];
	BYTE complete;
	BYTE server;
	WORD wNameString;
	BYTE unobserved_84[2];
	BYTE itype[6];
	BYTE etype[3];
	BYTE unobserved_8f[1];
	int rune[6];
	ITEMMODTXT t1[7];
};
typedef struct RUNESTXT RUNESTXT, *PTRUNESTXT;

struct HIRELINGTXT
{
	int id;
	int Class;
	int act;
	int difficulty;
	int seller;
	int gold;
	int level;
	int exp_lvl;
	int hp;
	int hp_lvl;
	int defense;
	int def_lvl;
	int str;
	int str_lvl;
	int dex;
	int dex_lvl;
	int ar;
	int ar_lvl;
	int share;
	int dmg_min;
	int dmg_max;
	int dmg_lvl;
	int resist;
	int resist_lvl;
	int defaultchance;
	int head;
	int torso;
	int weapon;
	int shield;
	int skill[6];
	int chance[6];
	int chanceperlvl[6];
	BYTE mode[6];
	BYTE skilllevel[6];
	BYTE lvlperlvl[6];
	BYTE hiredesc;
	char namefirst[60];
	char namelast[60];
	BYTE unobserved_147[1];
	WORD wNameFirst;
	WORD wNameLast;
};
typedef struct HIRELINGTXT HIRELINGTXT, *PTHIRELINGTXT;

struct NPCTXT
{
	char npc[60];
	int nClassId;
	int sell_mult;
	int buy_mult;
	int rep_mult;
	int questflag[3];
	int questsellmult[3];
	int questbuymult[3];
	int questrepmult[3];
	int max_buy[3];
};
typedef struct NPCTXT NPCTXT, *PTNPCTXT;

const BYTE TCNODE_UNIQUE = 1;
const BYTE TCNODE_SET = 2;
const BYTE TCNODE_TREASURECLASS = 4;
const BYTE TCNODE_EXPANSION = 16;

struct TREASURECLASSNODE
{
	int nClassicProb;
	int nProb;
	int nIndex;
	WORD wSpecial;
	BYTE bFlags;
	WORD awQuality[6];
};
typedef struct TREASURECLASSNODE TREASURECLASSNODE, *PTTREASURECLASSNODE;

struct TREASURECLASSREC
{
	int nNumEntries;
	int nClassicTotal;
	int nTotal;
	int nPicks;
	int nNoDrop;
	WORD unobserved_14;
	WORD awQuality[6];
	PTTREASURECLASSNODE ptEntries;
};
typedef struct TREASURECLASSREC TREASURECLASSREC, *PTTREASURECLASSREC;

struct UNIQUEITEMMODSDATATBLDESC
{
	int nSize;
	PTUNIQUEITEMSTXT ptItemMods;
};
typedef struct UNIQUEITEMMODSDATATBLDESC UNIQUEITEMMODSDATATBLDESC;

struct SETITEMMODSDATATBLDESC
{
	int nSize;
	PTSETITEMSTXT ptItemMods;
};
typedef struct SETITEMMODSDATATBLDESC SETITEMMODSDATATBLDESC;

struct ITEMTYPESTATSTBLDESC
{
	int nSize;
	PTITEMTYPESTXT ptItemTypeStats;
	int nEquivWords;
	DWORD *pdwEquivBits;
};
typedef struct ITEMTYPESTATSTBLDESC ITEMTYPESTATSTBLDESC;

struct CODETXT
{
	DWORD code;
};
typedef struct CODETXT CODETXT, *PTCODETXT;

struct NAMETXT
{
	char name[16];
};
typedef struct NAMETXT NAMETXT, *PTNAMETXT;

struct DATATABLES
{
	PTCODETXT ptPlayerClassTxt;
	void *ptPlayerClassIndex;
	PTCODETXT ptBodyLocsTxt;
	void *ptBodyLocsIndex;
	PTCODETXT ptStorePageTxt;
	void *ptStorePageIndex;
	PTCODETXT ptElemTypesTxt;
	void *ptElemTypesIndex;
	PTCODETXT ptHitClassTxt;
	void *ptHitClassIndex;
	void *ptSkillsIndex;
	void *ptItemsIndex;
	void *ptItemTypesIndex;
	PTNAMETXT ptPropertiesTxt;
	void *ptPropertiesIndex;
	void *ptRunesIndex;
	PTCODETXT ptHireDescTxt;
	void *ptHireDescIndex;
	PTNAMETXT ptStatesTxt;
	void *ptStatesIndex;
	PTHIRELINGTXT ptHirelingStats;
	int nNumHirelings;
	PTNPCTXT ptNpcTxt;
	int nNumNpcs;
	PTCODETXT ptCubeTypeTxt;
	void *ptCubeTypeIndex;
	PTCODETXT ptCubeModTxt;
	void *ptCubeModIndex;
	PTCODETXT ptColorsTxt;
	void *ptColorsIndex;
	void *ptTreasureClassIndex;
	PTTREASURECLASSREC ptTreasureClasses;
	int nTreasureClassExTbl;
	PTTREASURECLASSREC aptChestTreasureClass[3][5][3];
	PTCHARSTATSTXT ptCharStatsTxt;
	PTSKILLSTXT ptSkillsTxt;
	int nNumSkills;
	PTANIMDATATBL ptAnimData;
	PTEXPERIENCETXT ptExperienceTxt;
	PTDIFFICULTYLEVELSTXT ptDifficultyLevelsTxt;
	int nNumDifficultyLevels;
	BOOL bCompileTables;
};
typedef struct DATATABLES DATATABLES;
extern DATATABLES sgtDataTables;
extern BOOL gbReadBinTables;

UNIQUEITEMMODSDATATBLDESC *__fastcall ItemTblsGetUniqueItemDesc(void);
SETITEMMODSDATATBLDESC *__fastcall ItemTblsGetSetItemDesc(void);
ITEMTYPESTATSTBLDESC *__fastcall ItemTblsGetItemTypeDesc(void);
struct ITEMSTATSDATATBLDESC *__fastcall ItemTblsGetItemStatsDesc(void);
PTITEMTYPESTXT __stdcall ItemTblsGetItemType(int nIndex);
PTITEMSTXT __stdcall ItemTblsGetItemStats(DWORD nIndex);
PTITEMSTXT __stdcall ItemTblsFindItemByCode(DWORD dwCode, int *pnIndex);
BOOL __stdcall ITEMSIsClassSpecificByIndex(DWORD dwItemClassIndex);
BOOL __stdcall ITEMSTestUbercodeUnsetNoCheck(DWORD dwItemClassIndex);

#define NUM_LEVEL_IDS 133

PTANIMDATATBL __fastcall AnimTblsLoad(HD2ARCHIVE hArchive);
PTANIMDATAREC __fastcall AnimTblsFindSequence(DWORD dwUnit, DWORD dwClass, DWORD dwMode, DWORD dwUnitType, DWORD dwInventory);
PTANIMDATATBL __fastcall DataTblsGetAnimData(void);
void __fastcall MonsterTblsLoadMonStats(HD2ARCHIVE hArchive);
void __fastcall ArenaLoadArena(HD2ARCHIVE hArchive);
void __fastcall ArenaFreeArena(void);
void __fastcall ArenaLoadCharTemplate(HD2ARCHIVE hArchive);
void __fastcall HoradricCubeLoad(HD2ARCHIVE hArchive);
void __fastcall HoradricCubeFree(void);
void __fastcall ItemTblsLoadItemTypes(HD2ARCHIVE hArchive);
void __fastcall ItemTblsFreeItemTypes(void);
void __fastcall ItemTblsLoadRunes(HD2ARCHIVE hArchive);
void __fastcall MonsterTblsLoadHirelings(HD2ARCHIVE hArchive);
void __fastcall MonsterTblsFreeHirelings(void);
void __fastcall MonsterTblsLoadNpcs(HD2ARCHIVE hArchive);
void __fastcall MonsterTblsFreeNpcs(void);
void __fastcall BeltTblsLoad(HD2ARCHIVE hArchive);
void __fastcall InvTblsLoad(HD2ARCHIVE hArchive);
void __fastcall ItemTblsLoadItems(HD2ARCHIVE hArchive);
void __fastcall ItemTblsLoadMagicAffixes(HD2ARCHIVE hArchive);
void __fastcall ItemTblsLoadRareAffixes(HD2ARCHIVE hArchive);
void __fastcall ItemTblsLoadUniqueItems(HD2ARCHIVE hArchive);
void __fastcall ItemTblsLoadSetItems(HD2ARCHIVE hArchive);
void __fastcall LvlTblsLoadLevels(HD2ARCHIVE hArchive);
void __fastcall LvlTblsLoadLevelDefs(HD2ARCHIVE hArchive);
void __fastcall LvlTblsLoadLvlTypes(HD2ARCHIVE hArchive);
PTMISSILESTXT __fastcall MissileTblsLoad(HD2ARCHIVE hArchive);
void __fastcall MonsterTblsLoadTreasureClass(HD2ARCHIVE hArchive);
void __fastcall MonsterTblsLoadSuperUniques(HD2ARCHIVE hArchive);
void __fastcall ItemTblsLoadQualityItems(HD2ARCHIVE hArchive);
void __fastcall ItemTblsLoadGems(HD2ARCHIVE hArchive);
void __fastcall ItemTblsLoadBooks(HD2ARCHIVE hArchive);
void __fastcall ItemTblsLoadLowQualityItems(HD2ARCHIVE hArchive);
PTITEMRATIOTXT __fastcall ItemTblsLoadItemRatio(HD2ARCHIVE hArchive);
PTITEMSTATCOSTTXT __fastcall ItemTblsLoadItemStatCost(HD2ARCHIVE hArchive);
void __fastcall ItemTblsLoadGamble(HD2ARCHIVE hArchive);
void __fastcall ItemTblsFreeItems(void);
void __fastcall ItemTblsFreeMagicAffixes(void);
void __fastcall ItemTblsFreeRareAffixes(void);
void __fastcall ItemTblsFreeUniqueItems(void);
void __fastcall ItemTblsFreeSetItems(void);
void __fastcall ItemTblsFreeQualityItems(void);
void __fastcall ItemTblsFreeLowQualityItems(void);
void __fastcall ItemTblsFreeGems(void);
void __fastcall ItemTblsFreeBooks(void);
void __fastcall ItemTblsFreeItemRatio(void);
void __fastcall ItemTblsFreeItemStatCost(void);
void __fastcall ItemTblsFreeGamble(void);
void __fastcall MonsterTblsLoadUniqueNames(HD2ARCHIVE hArchive, char *pszName, int nType);
void __fastcall ObjTblsLoadObjects(HD2ARCHIVE hArchive);
PTOBJGROUPTXT __fastcall ObjTblsLoadObjGroup(HD2ARCHIVE hArchive);
void __fastcall OverlayTblsLoad(HD2ARCHIVE hArchive);
void __fastcall TokTblsLoadPlrTypeModes(HD2ARCHIVE hArchive);
void __fastcall TokTblsLoadMonTypeModes(HD2ARCHIVE hArchive);
void __fastcall TokTblsLoadObjTypeModes(HD2ARCHIVE hArchive);
void __fastcall LvlTblsLoadLvlPrest(HD2ARCHIVE hArchive, BOOL fLoadFiles);
void __fastcall LvlTblsLoadLvlSub(HD2ARCHIVE hArchive, BOOL fLoadFiles, BOOL fLoadFiles2);
void __fastcall LvlTblsLoadLvlTypeFiles(HD2ARCHIVE hArchive);
void __fastcall LvlTblsLoadAutomap(HD2ARCHIVE hArchive);
void __fastcall LvlTblsLoadLvlWarp(HD2ARCHIVE hArchive);
PTLVLMAZETXT __fastcall LvlTblsLoadLvlMaze(HD2ARCHIVE hArchive);
PTLVLPRESTTXT __fastcall LvlTblsGetPrestByLevel(int nLevelId);
PTLVLMAZETXT __fastcall LvlTblsGetMazeDef(int nLevelId);
PTLVLSUBTXT __fastcall LvlTblsGetTileSubs(int nType);
void __fastcall TileSubFreeRow(PTLVLSUBTXT ptTileSub);
PTMONITEMPERCENTTXT __fastcall MonsterTblsLoadMonItemPercent(HD2ARCHIVE hArchive);
PTSHRINESTXT __fastcall ObjTblsLoadShrines(HD2ARCHIVE hArchive);
PTTOKENTXT __fastcall TokTblsLoadComposit(HD2ARCHIVE hArchive);
PTTOKENTXT __fastcall TokTblsLoadArmType(HD2ARCHIVE hArchive);
void __fastcall TokTblsLoadNothing(HD2ARCHIVE hArchive);

BOOL __stdcall FieldTblsLoad(void *pBuffer, int nBufferSize);
void __fastcall FieldTblsLoadFile(HD2ARCHIVE hArchive);
BOOL __fastcall FieldTblsFree(void);
void __fastcall AnimTblsFree(PTANIMDATATBL ptTbl);
void __fastcall ArenaFreeCharTemplate(void);
void __fastcall BeltTblsFree(void);
void __fastcall InvTblsFree(void);
void __fastcall LvlTblsFreeLevels(void);
void __fastcall LvlTblsFreeLevelDefs(void);
void __fastcall LvlTblsFreeLvlTypes(void);
void __fastcall LvlTblsFreeLvlPrest(void);
void __fastcall LvlTblsFreeLvlWarp(void);
void __fastcall LvlTblsFreeLvlMaze(void);
void __fastcall LvlTblsFreeLvlSub(void);
void __fastcall LvlTblsFreeLvlTypeFiles(void);
void __fastcall LvlTblsFreeAutomap(void);
void __fastcall MissileTblsFree(void);
void __fastcall MonsterTblsFreeMonStats(void);
void __fastcall MonsterTblsFreeTreasureClass(void);
void __fastcall MonsterTblsFreeMonItemPercent(void);
void __fastcall ObjTblsFreeObjects(void);
void __fastcall ObjTblsFreeObjGroup(void);
void __fastcall ObjTblsFreeShrines(void);
void __fastcall OverlayTblsFree(void);
void __fastcall TokTblsFree(void);
void __fastcall TokTblsFreeNothing(void);

void *__fastcall ArchiveAllocBufferAndRead(HD2ARCHIVE hArchive, const char *pszFileName, DWORD *pdwSize, const char *pszFile, int nLine);

void *__stdcall DataTblsAllocAndTokenize(HD2ARCHIVE hArchive, char *pszName, void *pDescriptors, int *pnRows, int nStride);
void __stdcall DataTblsFreeBlock(void *p);

struct ARENATXT * __fastcall ArenaGetArena(int nArenaType);
struct CHARTEMPLATETXT * __fastcall ArenaGetCharTemplate(int nTemplate, int nLevel);

void __stdcall BeltTblsGetBelt(int nIndex, int nResolution, struct BELTSTXT *ptBelt);
void __stdcall BeltTblsGetBox(int nIndex, int nResolution, struct BELTBOXTXT *ptBox, int nBox);

void __stdcall DataTblsLoadAll(struct HD2ARCHIVE__ *hArchive, DWORD dwLoadFiles, DWORD dwLoadSubFiles);
struct CHARSTATSTXT * __stdcall DataTblsGetCharStats(int nClass);
struct CHARSTATSTXT * __fastcall DataTblsGetCharStatsTxt(void);
struct DIFFICULTYLEVELSTXT * __stdcall DataTblsGetDifficultyLevel(int nDifficultyLevel);

struct CUBEMAINTXT * __stdcall HoradricCubeGetRecipe(int nIndex);

void __stdcall InvTblsGetInvRect(DWORD nIndex, int nResolution, struct INVRECTTXT *ptRect);
void __stdcall InvTblsGetGrid(DWORD nIndex, int nResolution, struct INVGRIDTXT *ptGrid);
void __stdcall InvTblsGetBodyLoc(DWORD nIndex, int nResolution, struct INVBODYLOCTXT *ptBodyLoc, int nLoc);

struct ITEMSTATCOSTTXT * __stdcall ItemTblsGetItemStatCost(int nStat);
struct MAGICITEMMODSDATATBLDESC * __fastcall ItemTblsGetMagicAffixDesc(void);
struct MAGICAFFIXTXT * __stdcall ItemTblsGetMagicAffix(int nIndex);
struct RAREITEMMODSDATATBLDESC * __fastcall ItemTblsGetRareAffixDesc(void);
struct RAREAFFIXTXT * __stdcall ItemTblsGetRareAffix(int nIndex);
struct UNIQUEITEMSTXT * __stdcall ItemTblsGetUniqueItem(int nIndex);
struct SETITEMSTXT * __stdcall ItemTblsGetSetItem(int nIndex);
struct HIQUALITYITEMMODSDATATBLDESC * __fastcall ItemTblsGetQualityItemDesc(void);
struct QUALITYITEMSTXT * __stdcall ItemTblsGetQualityItem(int nIndex);
struct LOWQUALITYITEMMODSDATATBLDESC * __fastcall ItemTblsGetLowQualityItemDesc(void);
struct LOWQUALITYITEMSTXT * __stdcall ItemTblsGetLowQualityItem(int nIndex);
struct GEMITEMMODSDATATBLDESC * __fastcall ItemTblsGetGemDesc(void);
struct GEMSTXT * __stdcall ItemTblsGetGem(int nIndex);
struct BOOKITEMMODSDATATBLDESC * __fastcall ItemTblsGetBookDesc(void);
struct BOOKSTXT * __stdcall ItemTblsGetBook(int nIndex);
struct RUNEWORDSTBLDESC * __fastcall ItemTblsGetRuneWordDesc(void);
struct RUNESTXT * __stdcall ItemTblsGetRuneWord(int nIndex);
void __stdcall ItemTblsSetRuneWord(int nIndex, struct RUNESTXT *ptRune);
struct ITEMRATIODATATBLDESC * __fastcall ItemTblsGetItemRatioDesc(void);
struct ITEMRATIOTXT * __stdcall ItemTblsGetItemRatio(DWORD dwItemClassIndex, DWORD dwUnused, WORD wVersion);

struct HIRELINGTXT * __stdcall MonsterTblsGetHireling(int nId, int nLevel);
struct HIRELINGTXT * __stdcall MonsterTblsFindNextHireling(int nAct, int nDifficulty, struct HIRELINGTXT *ptPrev);
struct HIRELINGTXT * __stdcall MonsterTblsFindHirelingByName(WORD wName, struct HIRELINGTXT *ptPrev);
struct HIRELINGTXT * __stdcall MonsterTblsFindHirelingByClass(int nClass, struct HIRELINGTXT *ptPrev);
struct HIRELINGTXT * __stdcall MonsterTblsFindHirelingBySeller(int nSeller, int nDifficulty, struct HIRELINGTXT *ptPrev);
struct NPCTXT * __stdcall MonsterTblsGetNpc(int nClass);
struct TREASURECLASSREC * __stdcall MonsterTblsFindTreasureClass(const char *pszName);
struct TREASURECLASSREC * __stdcall MonsterTblsGetTreasureClassRec(int nIndex);
struct TREASURECLASSREC * __stdcall MonsterTblsGetChestTreasureClass(int nDifficulty, int nAct, int nIndex);
struct MONITEMPERCENTDATATBLDESC * __fastcall MonsterTblsGetMonItemPercentDesc(void);
struct MONITEMPERCENTTXT * __stdcall MonsterTblsGetMonItemPercent(int nIndex);
struct SUPERUNIQUESTXT * __stdcall MonsterTblsGetSuperUnique(int nIndex);

struct SHRINESTXT * __stdcall ObjTblsGetShrine(DWORD nIndex);
struct OBJGROUPTXT * __stdcall ObjTblsGetObjGroup(DWORD nIndex);

struct OVERLAYTXT * __stdcall OverlayTblsGetOverlay(int eOverlay);

struct TOKENDATATBLDESC * __fastcall TokTblsGetPlayerDesc(void);
struct TOKENDATATBLDESC * __fastcall TokTblsGetMonsterDesc(void);
struct TOKENDATATBLDESC * __fastcall TokTblsGetObjectDesc(void);
struct TOKENTXT * __stdcall TokTblsGetPlayerToken(DWORD nIndex, int nType);
struct TOKENTXT * __stdcall TokTblsGetMonsterToken(DWORD nIndex, int nType);
struct TOKENTXT * __stdcall TokTblsGetObjectToken(DWORD nIndex, int nType);
struct TOKENTXT * __stdcall TokTblsGetComponent(int eComponent);
struct TOKENTXT * __stdcall TokTblsGetArmor(int nIndex);
void __stdcall TokTblsGetFrameData(BYTE *pBase, int nFrame, int nOldFrame, void **ppDataPtr, DWORD *pdwRate, DWORD *pdwField08, DWORD *pdwClass);
void __stdcall TokTblsGetFrameClass(BYTE *pBase, int nFrame, DWORD *pdwClass);

void __stdcall ITEMSModsApplySetProperties(HUNIT hOwner, HUNIT hItem, struct SETITEMSTXT *ptSetMods);
BOOL __stdcall ITEMSModsTestMagicFits(HUNIT hItem, struct MAGICAFFIXTXT *ptMod);
BOOL __stdcall ITEMSModsTestRareFits(HUNIT hItem, struct RAREAFFIXTXT *ptMod);
void __stdcall ITEMSModsApplyAffixProperty(HUNIT hItem, struct ITEMMODTXT *ptProperty, BOOL fExpansion);

struct SETITEMINFO * __stdcall ITEMSGetSetItemInfo(HUNIT hItem);

struct ANIMDATAREC * __stdcall UnitSetAnimRecord(PTUNIT ptUnit, DWORD eType, DWORD nClass, DWORD nMode);

#endif
