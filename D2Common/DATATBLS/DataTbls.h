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

struct EXCELFIELD
{
	const char *pszName;
	int nType;
	int nLength;
	int nOffset;
	void *pIndex;
};
typedef struct EXCELFIELD EXCELFIELD, *PTEXCELFIELD;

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
#define EXCEL_TYPE_ADDCODEBYTE 12
#define EXCEL_TYPE_CODETOBYTE 13
#define EXCEL_TYPE_ADDCODEWORD 14
#define EXCEL_TYPE_CODETOWORD 15
#define EXCEL_TYPE_ADDNAME 16
#define EXCEL_TYPE_ADDNAMEWORD 17
#define EXCEL_TYPE_ADDNAMEDWORD 18
#define EXCEL_TYPE_NAMETODWORD 19
#define EXCEL_TYPE_NAMETOWORD 20
#define EXCEL_TYPE_NAMETOBYTE 21
#define EXCEL_TYPE_CALLWORD 22
#define EXCEL_TYPE_CALLBACK 23
#define EXCEL_TYPE_FORMULA 25
#define EXCEL_TYPE_BIT 26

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
	char StatPerLevel;
	BYTE unobserved_51[1];
	WORD StrAllSkills;
	WORD StrSkillTab[3];
	WORD StrClassOnly;
	DWORD item1;
	char item1loc;
	BYTE item1count;
	BYTE unobserved_62[2];
	DWORD item2;
	char item2loc;
	BYTE item2count;
	BYTE unobserved_6a[2];
	DWORD item3;
	char item3loc;
	BYTE item3count;
	BYTE unobserved_72[2];
	DWORD item4;
	char item4loc;
	BYTE item4count;
	BYTE unobserved_7a[2];
	DWORD item5;
	char item5loc;
	BYTE item5count;
	BYTE unobserved_82[2];
	DWORD item6;
	char item6loc;
	BYTE item6count;
	BYTE unobserved_8a[2];
	DWORD item7;
	char item7loc;
	BYTE item7count;
	BYTE unobserved_92[2];
	DWORD item8;
	char item8loc;
	BYTE item8count;
	BYTE unobserved_9a[2];
	DWORD item9;
	char item9loc;
	BYTE item9count;
	BYTE unobserved_a2[2];
	DWORD item10;
	char item10loc;
	BYTE item10count;
	BYTE unobserved_aa[2];
	short StartSkill;
	short Skill[10];
	BYTE unobserved_c2[2];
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
	short skill;
	BYTE unobserved_2[2];
	BYTE abFlags[8];
	char charclass;
	BYTE unobserved_d[3];
	char anim;
	char monanim;
	char seqtrans;
	BYTE seqnum;
	char range;
	BYTE SelectProc;
	BYTE seqinput;
	BYTE unobserved_17[1];
	short itypea[3];
	short itypeb[3];
	short etypea[2];
	short etypeb[2];
	short srvstfunc;
	short srvdofunc;
	WORD srvprgfunc[3];
	BYTE unobserved_36[2];
	int prgcalc[3];
	BYTE prgdam;
	BYTE unobserved_45[1];
	short srvmissile;
	short srvmissilea;
	short srvmissileb;
	short srvmissilec;
	short srvoverlay;
	int aurafilter;
	short aurastat[6];
	int auralencalc;
	int aurarangecalc;
	int aurastatcalc[6];
	short aurastate;
	short auratargetstate;
	short auraevent[3];
	short auraeventfunc[3];
	short auratgtevent;
	WORD auratgteventfunc;
	short passivestate;
	short passiveitype;
	short passivestat[5];
	BYTE unobserved_a2[2];
	int passivecalc[5];
	short passiveevent;
	WORD passiveeventfunc;
	short summon;
	char pettype;
	char summode;
	int petmax;
	short sumskill[5];
	BYTE unobserved_ce[2];
	int sumsk1calc;
	int sumsk2calc;
	int sumsk3calc;
	int sumsk4calc;
	int sumsk5calc;
	WORD sumumod;
	short sumoverlay;
	short cltmissile;
	short cltmissilea;
	short cltmissileb;
	short cltmissilec;
	short cltmissiled;
	WORD cltstfunc;
	short cltdofunc;
	short cltprgfunc[3];
	short stsound;
	short stsoundclass;
	short dosound;
	short dosound_a;
	short dosound_b;
	short castoverlay;
	short tgtoverlay;
	short tgtsound;
	short prgoverlay;
	short prgsound;
	short cltoverlaya;
	short cltoverlayb;
	int cltcalc[3];
	BYTE ItemTarget;
	BYTE unobserved_121[1];
	short ItemCastSound;
	short ItemCastOverlay;
	BYTE unobserved_126[2];
	int perdelay;
	short maxlvl;
	WORD ResultFlags;
	int HitFlags;
	int HitClass;
	int calc[4];
	int Param[8];
	BYTE weapsel;
	BYTE unobserved_169[1];
	WORD itemeffect;
	WORD ItemCltEffect;
	BYTE unobserved_16e[2];
	int skpoints;
	short reqlevel;
	short reqstr;
	short reqdex;
	short reqint;
	short reqvit;
	short reqskill1;
	short reqskill2;
	short reqskill3;
	short startmana;
	short minmana;
	WORD manashift;
	short mana;
	short lvlmana;
	BYTE AttackRank;
	BYTE LineOfSight;
	int Delay;
	short skilldesc;
	BYTE unobserved_196[2];
	int ToHit;
	int LevToHit;
	int ToHitCalc;
	BYTE HitShift;
	BYTE SrcDam;
	BYTE unobserved_1a6[2];
	int MinDam;
	int MaxDam;
	int MinLevDam[5];
	int MaxLevDam[5];
	int DmgSymPerCalc;
	BYTE EType;
	BYTE unobserved_1dd[3];
	int EMin;
	int EMax;
	int EMinLev[5];
	int EMaxLev[5];
	int EDmgSymPerCalc;
	int ELen;
	int ELevLen[3];
	int ELenSymPerCalc;
	BYTE restrict;
	BYTE unobserved_229[1];
	short state[3];
	BYTE aitype;
	BYTE unobserved_231[1];
	short aibonus;
	int cost_mult;
	int cost_add;
};
typedef struct SKILLSTXT SKILLSTXT, *PTSKILLSTXT;
#define SKILLSTXT_FLAG_lob 1
#define SKILLSTXT_FLAG_decquant 0
#define SKILLSTXT_FLAG_immediate 15
#define SKILLSTXT_FLAG_stsuccessonly 12
#define SKILLSTXT_FLAG_stsounddelay 13
#define SKILLSTXT_FLAG_weaponsnd 14
#define SKILLSTXT_FLAG_warp 38
#define SKILLSTXT_FLAG_progressive 2
#define SKILLSTXT_FLAG_finishing 3
#define SKILLSTXT_FLAG_prgstack 7
#define SKILLSTXT_FLAG_InTown 8
#define SKILLSTXT_FLAG_Kick 9
#define SKILLSTXT_FLAG_passive 4
#define SKILLSTXT_FLAG_aura 5
#define SKILLSTXT_FLAG_periodic 6
#define SKILLSTXT_FLAG_general 35
#define SKILLSTXT_FLAG_scroll 36
#define SKILLSTXT_FLAG_ItemTgtDo 29
#define SKILLSTXT_FLAG_ItemCheckStart 33
#define SKILLSTXT_FLAG_ItemCltCheckStart 34
#define SKILLSTXT_FLAG_InGame 10
#define SKILLSTXT_FLAG_noammo 16
#define SKILLSTXT_FLAG_enhanceable 17
#define SKILLSTXT_FLAG_durability 18
#define SKILLSTXT_FLAG_UseAttackRate 19
#define SKILLSTXT_FLAG_TargetableOnly 20
#define SKILLSTXT_FLAG_SearchEnemyXY 21
#define SKILLSTXT_FLAG_SearchEnemyNear 22
#define SKILLSTXT_FLAG_SearchOpenXY 23
#define SKILLSTXT_FLAG_TargetCorpse 24
#define SKILLSTXT_FLAG_TargetPet 25
#define SKILLSTXT_FLAG_TargetAlly 26
#define SKILLSTXT_FLAG_TargetItem 27
#define SKILLSTXT_FLAG_AttackNoMana 28
#define SKILLSTXT_FLAG_leftskill 30
#define SKILLSTXT_FLAG_interrupt 31
#define SKILLSTXT_FLAG_TgtPlaceCheck 32
#define SKILLSTXT_FLAG_repeat 11
#define SKILLSTXT_FLAG_usemanaondo 37

struct EXPERIENCETXT
{
	int Amazon;
	int Sorceress;
	int Necromancer;
	int Paladin;
	int Barbarian;
	int Druid;
	int Assassin;
	int ExpRatio;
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
	int UniqueDamageBonus;
	int ChampionDamageBonus;
	int HireableBossDamagePercent;
	int MonsterCEDamagePercent;
	int StaticFieldMin;
	int GambleRare;
	int GambleSet;
	int GambleUnique;
	int GambleUber;
	int GambleUltra;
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
	int Rooms[3];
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

struct ITEMSTATOPREC
{
	WORD wBaseStat;
	WORD wStat;
	BYTE op;
	BYTE op_param;
};
typedef struct ITEMSTATOPREC ITEMSTATOPREC, *PTITEMSTATOPREC;

struct ITEMSTATCOSTTXT
{
	short stat;
	BYTE unobserved_2[2];
	BYTE abFlags[4];
	BYTE send_bits;
	BYTE send_param_bits;
	BYTE csvbits;
	BYTE csvparam;
	int divide;
	int multiply;
	int add;
	BYTE valshift;
	BYTE save_bits[2];
	BYTE unobserved_1b[1];
	int save_add[2];
	int save_param_bits[2];
	int minaccr;
	BYTE encode;
	BYTE unobserved_31[1];
	short maxstat;
	WORD descpriority;
	BYTE descfunc;
	BYTE descval;
	WORD descstrpos;
	WORD descstrneg;
	WORD descstr2;
	WORD dgrp;
	BYTE dgrpfunc;
	BYTE dgrpval;
	WORD dgrpstrpos;
	WORD dgrpstrneg;
	WORD dgrpstr2;
	short itemevent[2];
	short itemeventfunc[2];
	BYTE keepzero;
	BYTE bIsOpBase;
	BYTE bIsOpTarget;
	BYTE bIsOpByUnit;
	BYTE op;
	BYTE op_param;
	WORD op_base;
	WORD op_stat[3];
	WORD awOpStats[64];
	ITEMSTATOPREC atOps[16];
	BYTE unobserved_13e[2];
	int stuff;
};
typedef struct ITEMSTATCOSTTXT ITEMSTATCOSTTXT, *PTITEMSTATCOSTTXT;
#define ITEMSTATCOSTTXT_FLAG_send_other 0
#define ITEMSTATCOSTTXT_FLAG_signed 1
#define ITEMSTATCOSTTXT_FLAG_updateanimrate 9
#define ITEMSTATCOSTTXT_FLAG_fmin 10
#define ITEMSTATCOSTTXT_FLAG_damagerelated 2
#define ITEMSTATCOSTTXT_FLAG_itemspecific 3
#define ITEMSTATCOSTTXT_FLAG_direct 4
#define ITEMSTATCOSTTXT_FLAG_fcallback 11
#define ITEMSTATCOSTTXT_FLAG_saved 12
#define ITEMSTATCOSTTXT_FLAG_csvsigned 13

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
	char flippyfile[32];
	char invfile[32];
	char uniqueinvfile[32];
	char setinvfile[32];
	DWORD code;
	DWORD normcode;
	DWORD ubercode;
	DWORD ultracode;
	DWORD alternategfx;
	int pSpell;
	short state;
	short cstate[2];
	short stat[3];
	int calc[3];
	int len;
	BYTE spelldesc;
	BYTE unobserved_b5[1];
	WORD spelldescstr;
	int spelldesccalc;
	DWORD BetterGem;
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
	int gemoffset;
	WORD namestr;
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
	BYTE unobserved_105[1];
	WORD strbonus;
	WORD dexbonus;
	WORD reqstr;
	WORD reqdex;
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
	short type;
	short type2;
	BYTE subtype;
	BYTE unobserved_123[1];
	short dropsound;
	short usesound;
	BYTE dropsfxframe;
	BYTE unique;
	BYTE quest;
	BYTE questdiffcheck;
	BYTE transparent;
	BYTE transtbl;
	BYTE unobserved_12e[1];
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
	char bHitClass;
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
	BYTE unobserved_19b[1];
	DWORD NightmareUpgrade;
	DWORD HellUpgrade;
	BYTE PermStoreItem;
	BYTE multibuy;
	BYTE unobserved_1a6[2];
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
	WORD name;
	BYTE spellicon;
	BYTE unobserved_3[1];
	int pSpell;
	int scrollskill;
	int bookskill;
	int basecost;
	int costpercharge;
	DWORD scrollspellcode;
	DWORD bookspellcode;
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
	WORD FrameDelta[8];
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
	BYTE unobserved_147[1];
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
	BYTE unobserved_16c[1];
	BYTE MonsterOK;
	BYTE OperateRange;
	BYTE ShrineFunction;
	BYTE Act;
	BYTE Lockable;
	BYTE Gore;
	BYTE Restore;
	BYTE RestoreVirgins;
	BYTE Sync;
	BYTE unobserved_176[2];
	int Parm[8];
	BYTE nTgtFX;
	BYTE nTgtFY;
	BYTE nTgtBX;
	BYTE nTgtBY;
	BYTE Damage;
	BYTE CollisionSubst;
	BYTE unobserved_19e[2];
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
	BYTE unobserved_1b9[3];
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
	short overlay;
	char Filename[64];
	WORD version;
	int Frames;
	BYTE PreDraw;
	BYTE unobserved_49[3];
	int nOneOfN;
	BYTE Dir;
	BYTE Open;
	BYTE Beta;
	BYTE unobserved_53[1];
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
	BYTE unobserved_82[2];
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
	WORD group;
	WORD level;
	WORD magic;
	WORD rare;
	WORD set;
	WORD unique;
	BYTE unobserved_30[4];
	int nodrop;
	char item[10][64];
	int prob[10];
};
typedef struct TREASURECLASSTXT TREASURECLASSTXT, *PTTREASURECLASSTXT;

struct SUPERUNIQUESTXT
{
	short Superunique;
	WORD Name;
	int Class;
	int hcIdx;
	int Mod1;
	int Mod2;
	int Mod3;
	int MonSound;
	int MinGrp;
	int MaxGrp;
	BYTE AutoPos;
	BYTE EClass;
	BYTE Stacks;
	BYTE Replaceable;
	BYTE Utrans[3];
	BYTE unobserved_2b[1];
	short TC[3];
	BYTE unobserved_32[2];
};
typedef struct SUPERUNIQUESTXT SUPERUNIQUESTXT, *PTSUPERUNIQUESTXT;

#define NUM_MISSILE_CLASSES 644
struct MISSILESTXT
{
	short Missile;
	BYTE unobserved_2[2];
	BYTE abFlags[4];
	WORD pCltDoFunc;
	WORD pCltHitFunc;
	short pSrvDoFunc;
	WORD pSrvHitFunc;
	WORD pSrvDmgFunc;
	short TravelSound;
	short HitSound;
	short ExplosionMissile;
	short SubMissile[3];
	short CltSubMissile[3];
	short HitSubMissile[4];
	short CltHitSubMissile[4];
	short ProgSound;
	short ProgOverlay;
	int Param[5];
	int sHitPar[3];
	int CltParam[5];
	int cHitPar[3];
	int dParam[2];
	int SrvCalc1;
	int CltCalc1;
	int SHitCalc1;
	int CHitCalc1;
	int DmgCalc1;
	BYTE HitClass;
	BYTE unobserved_95[1];
	short nRange;
	short LevRange;
	BYTE Vel;
	BYTE VelLev;
	BYTE MaxVel;
	BYTE unobserved_9d[1];
	WORD Accel;
	short animrate;
	short xoffset;
	short yoffset;
	short zoffset;
	int HitFlags;
	WORD ResultFlags;
	BYTE KnockBack;
	BYTE unobserved_af[1];
	int nMinDamage;
	int nMaxDamage;
	int MinLevDam[5];
	int MaxLevDam[5];
	int DmgSymPerCalc;
	BYTE EType;
	BYTE unobserved_e5[3];
	int EMin;
	int EMax;
	int MinELev[5];
	int MaxELev[5];
	int EDmgSymPerCalc;
	int ELen;
	int ELevLen[3];
	BYTE CltSrcTown;
	BYTE SrcDamage;
	BYTE SrcMissDmg;
	BYTE Holy;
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
	BYTE unobserved_179[3];
	int RandStart;
	BYTE SubLoop;
	BYTE SubStart;
	BYTE SubStop;
	BYTE CollideType;
	BYTE Collision;
	BYTE ClientCol;
	BYTE CollideKill;
	BYTE CollideFriend;
	BYTE NextHit;
	BYTE NextDelay;
	BYTE Size;
	BYTE ToHit;
	BYTE AlwaysExplode;
	BYTE Trans;
	BYTE Qty;
	BYTE unobserved_18f[1];
	int SpecialSetup;
	short Skill;
	BYTE HitShift;
	BYTE unobserved_197[5];
	int DamageRate;
	BYTE NumDirections;
	BYTE AnimSpeed;
	BYTE LocalBlood;
	BYTE unobserved_1a3[1];
};
typedef struct MISSILESTXT MISSILESTXT, *PTMISSILESTXT;
#define MISSILESTXT_FLAG_LastCollide 0
#define MISSILESTXT_FLAG_Explosion 1
#define MISSILESTXT_FLAG_Pierce 2
#define MISSILESTXT_FLAG_CanSlow 3
#define MISSILESTXT_FLAG_CanDestroy 4
#define MISSILESTXT_FLAG_NoMultiShot 12
#define MISSILESTXT_FLAG_NoUniqueMod 13
#define MISSILESTXT_FLAG_ClientSend 5
#define MISSILESTXT_FLAG_GetHit 6
#define MISSILESTXT_FLAG_SoftHit 7
#define MISSILESTXT_FLAG_ApplyMastery 8
#define MISSILESTXT_FLAG_ReturnFire 9
#define MISSILESTXT_FLAG_Town 10
#define MISSILESTXT_FLAG_SrcTown 11
#define MISSILESTXT_FLAG_MissileSkill 15
#define MISSILESTXT_FLAG_Half2HSrc 14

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
	char classspecific;
	char Class;
	BYTE classlevelreq;
	BYTE unobserved_69[1];
	short itype[7];
	short etype[5];
	BYTE frequency;
	BYTE unobserved_83[1];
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
	short itype[7];
	short etype[4];
	char name[32];
	BYTE unobserved_46[2];
};
typedef struct RAREAFFIXTXT RAREAFFIXTXT, *PTRAREAFFIXTXT;

struct UNIQUEITEMSTXT
{
	short nIndex;
	char index[32];
	WORD wNameString;
	WORD version;
	BYTE unobserved_26[2];
	DWORD code;
	BYTE abFlags[4];
	WORD rarity;
	BYTE unobserved_32[2];
	short lvl;
	short lvl_req;
	char chrtransform;
	char invtransform;
	char flippyfile[32];
	char invfile[32];
	BYTE unobserved_7a[2];
	int cost_mult;
	int cost_add;
	short dropsound;
	short usesound;
	BYTE dropsfxframe;
	BYTE unobserved_89[3];
	ITEMMODTXT itemmod[12];
};
typedef struct UNIQUEITEMSTXT UNIQUEITEMSTXT, *PTUNIQUEITEMSTXT;
#define UNIQUEITEMSTXT_FLAG_enabled 0
#define UNIQUEITEMSTXT_FLAG_ladder 3
#define UNIQUEITEMSTXT_FLAG_nolimit 1
#define UNIQUEITEMSTXT_FLAG_carry1 2

struct SETITEMSTXT
{
	short nIndex;
	char index[32];
	WORD version;
	WORD wNameString;
	BYTE unobserved_26[2];
	DWORD item;
	short set;
	short nIndexInSet;
	short lvl;
	short lvl_req;
	int rarity;
	int cost_mult;
	int cost_add;
	char chrtransform;
	char invtransform;
	char flippyfile[32];
	char invfile[32];
	short dropsound;
	short usesound;
	BYTE dropsfxframe;
	BYTE add_func;
	ITEMMODTXT itemmod[9];
	ITEMMODTXT amod[5][2];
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
#define CUBE_NUM_OUTPUTS 3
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
	BYTE ladder;
	BYTE min_diff;
	char playerclass;
	BYTE op;
	BYTE unobserved_5[3];
	int param;
	int value;
	BYTE numinputs;
	BYTE unobserved_11[1];
	WORD version;
	CUBEITEM tInput[CUBE_NUM_INPUTS];
	CUBEOUTPUTTXT tOutput[CUBE_NUM_OUTPUTS];
};
typedef struct CUBEMAINTXT CUBEMAINTXT, *PTCUBEMAINTXT;

struct ITEMTYPESTXT
{
	DWORD code;
	short equiv1;
	short equiv2;
	BYTE repair;
	BYTE body;
	char bodyloc1;
	char bodyloc2;
	short shoots;
	short quiver;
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
	char staffmods;
	BYTE costformula;
	char Class;
	char storepage;
	BYTE bVarInvGfx;
	char invgfx[6][32];
};
typedef struct ITEMTYPESTXT ITEMTYPESTXT, *PTITEMTYPESTXT;

struct MAGICITEMMODSDATATBLDESC
{
 	int			nSize;
 	PTMAGICAFFIXTXT	ptItemMods;
 	PTMAGICAFFIXTXT	ptSuffixes;
 	PTMAGICAFFIXTXT	ptPrefixes;
 	PTMAGICAFFIXTXT	ptAutoMagic;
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
	short itype[6];
	short etype[3];
	int rune[6];
	ITEMMODTXT t1[7];
};
typedef struct RUNESTXT RUNESTXT, *PTRUNESTXT;

struct HIRELINGTXT
{
	WORD version;
	BYTE unobserved_2[2];
	int nId;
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
	char hiredesc;
	char namefirst[32];
	char namelast[32];
	BYTE unobserved_113[1];
	WORD wNameFirst;
	WORD wNameLast;
};
typedef struct HIRELINGTXT HIRELINGTXT, *PTHIRELINGTXT;

struct NPCTXT
{
	int npc;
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
	WORD wIndex;
	WORD wSpecial;
	BYTE bFlags;
	WORD awQuality[6];
};
typedef struct TREASURECLASSNODE TREASURECLASSNODE, *PTTREASURECLASSNODE;

struct TREASURECLASSREC
{
	WORD wGroup;
	WORD wLevel;
	int nNumEntries;
	int nClassicTotal;
	int nTotal;
	int nPicks;
	int nNoDrop;
	WORD unobserved_18;
	WORD awQuality[6];
	PTTREASURECLASSNODE ptEntries;
};
typedef struct TREASURECLASSREC TREASURECLASSREC, *PTTREASURECLASSREC;

struct CODETXT
{
	DWORD code;
};
typedef struct CODETXT CODETXT, *PTCODETXT;

struct SKILLDESCTXT
{
	short skilldesc;
	char skillpage;
	BYTE skillrow;
	BYTE skillcolumn;
	char ListRow;
	BYTE ListPool;
	BYTE iconcel;
	WORD str_name;
	WORD str_short;
	WORD str_long;
	WORD str_alt;
	WORD str_mana;
	WORD descdam;
	WORD descatt;
	BYTE unobserved_16[2];
	int ddam_calc[2];
	char p1dmelem;
	char p2dmelem;
	char p3dmelem;
	BYTE unobserved_23[1];
	int p1dmmin;
	int p2dmmin;
	int p3dmmin;
	int p1dmmax;
	int p2dmmax;
	int p3dmmax;
	short descmissile[3];
	BYTE descline[6];
	BYTE dsc2line[4];
	BYTE dsc3line[7];
	BYTE unobserved_53[1];
	WORD desctexta[6];
	WORD dsc2texta[4];
	WORD dsc3texta[7];
	WORD desctextb[6];
	WORD dsc2textb[4];
	WORD dsc3textb[7];
	int desccalca[6];
	int dsc2calca[4];
	int dsc3calca[7];
	int desccalcb[6];
	int dsc2calcb[4];
	int dsc3calcb[7];
};
typedef struct SKILLDESCTXT SKILLDESCTXT, *PTSKILLDESCTXT;

struct STATESTXT
{
	short state;
	short overlay[4];
	short castoverlay;
	short removerlay;
	short pgsvoverlay;
	BYTE abFlags[8];
	short stat;
	WORD setfunc;
	WORD remfunc;
	short group;
	BYTE colorpri;
	BYTE colorshift;
	BYTE light_r;
	BYTE light_g;
	BYTE light_b;
	BYTE unobserved_25[1];
	short onsound;
	short offsound;
	short itemtype;
	BYTE itemtrans;
	BYTE gfxtype;
	short gfxclass;
	short cltevent;
	short clteventfunc;
	short cltactivefunc;
	WORD srvactivefunc;
	short skill;
	short missile;
};
typedef struct STATESTXT STATESTXT, *PTSTATESTXT;
enum STATEFLAG
{
	STATEFLAG_AURA = 1,
	STATEFLAG_HIDE,
	STATEFLAG_TRANSFORM,
	STATEFLAG_PGSV,
	STATEFLAG_ACTIVE,
	STATEFLAG_REMHIT,
	STATEFLAG_DAMBLUE,
	STATEFLAG_DAMRED,
	STATEFLAG_ATTBLUE,
	STATEFLAG_ATTRED,
	STATEFLAG_CURSE,
	STATEFLAG_CURABLE,
	STATEFLAG_PLRSTAYDEATH,
	STATEFLAG_MONSTAYDEATH,
	STATEFLAG_BOSSSTAYDEATH,
	STATEFLAG_DISGUISE,
	STATEFLAG_RESTRICT,
	STATEFLAG_BLUE,
	STATEFLAG_ARMBLUE,
	STATEFLAG_RFBLUE,
	STATEFLAG_RCBLUE,
	STATEFLAG_RLBLUE,
	STATEFLAG_RPBLUE,
	STATEFLAG_STAMBARBLUE,
	STATEFLAG_ARMRED,
	STATEFLAG_RFRED,
	STATEFLAG_RCRED,
	STATEFLAG_RLRED,
	STATEFLAG_RPRED,
	STATEFLAG_EXP,
	STATEFLAG_SHATTER,
	STATEFLAG_LIFE,
	STATEFLAG_UDEAD,
	STATEFLAG_GREEN
};
#define STATESTXT_FLAG_nosend 0
#define STATESTXT_FLAG_hide 2
#define STATESTXT_FLAG_transform 3
#define STATESTXT_FLAG_aura 1
#define STATESTXT_FLAG_pgsv 4
#define STATESTXT_FLAG_active 5
#define STATESTXT_FLAG_remhit 6
#define STATESTXT_FLAG_damblue 7
#define STATESTXT_FLAG_damred 8
#define STATESTXT_FLAG_attblue 9
#define STATESTXT_FLAG_attred 10
#define STATESTXT_FLAG_curse 11
#define STATESTXT_FLAG_curable 12
#define STATESTXT_FLAG_plrstaydeath 13
#define STATESTXT_FLAG_monstaydeath 14
#define STATESTXT_FLAG_bossstaydeath 15
#define STATESTXT_FLAG_disguise 16
#define STATESTXT_FLAG_bossinv 37
#define STATESTXT_FLAG_meleeonly 38
#define STATESTXT_FLAG_restrict 17
#define STATESTXT_FLAG_blue 18
#define STATESTXT_FLAG_armblue 19
#define STATESTXT_FLAG_rfblue 20
#define STATESTXT_FLAG_rcblue 21
#define STATESTXT_FLAG_rlblue 22
#define STATESTXT_FLAG_rpblue 23
#define STATESTXT_FLAG_stambarblue 24
#define STATESTXT_FLAG_armred 25
#define STATESTXT_FLAG_rfred 26
#define STATESTXT_FLAG_rcred 27
#define STATESTXT_FLAG_rlred 28
#define STATESTXT_FLAG_rpred 29
#define STATESTXT_FLAG_exp 30
#define STATESTXT_FLAG_shatter 31
#define STATESTXT_FLAG_life 32
#define STATESTXT_FLAG_udead 33
#define STATESTXT_FLAG_green 34
#define STATESTXT_FLAG_nooverlays 35
#define STATESTXT_FLAG_notondead 39
#define STATESTXT_FLAG_noclear 36

struct PETTYPETXT
{
	DWORD pet_type;
	BYTE abFlags[4];
	short group;
	short basemax;
	WORD name;
	BYTE icontype;
	char baseicon[32];
	char micon[4][32];
	BYTE unobserved_af[3];
	WORD mclass[4];
	BYTE unobserved_ba[2];
	int nNumSkills;
	short anSkills[16];
};
typedef struct PETTYPETXT PETTYPETXT, *PTPETTYPETXT;
#define PETTYPETXT_FLAG_warp 0
#define PETTYPETXT_FLAG_range 1
#define PETTYPETXT_FLAG_partysend 2
#define PETTYPETXT_FLAG_unsummon 3
#define PETTYPETXT_FLAG_automap 4
#define PETTYPETXT_FLAG_drawhp 5

struct SETSTXT
{
	short index;
	WORD name;
	WORD version;
	BYTE unobserved_6[6];
	int nNumItems;
	ITEMMODTXT pmod[4][2];
	ITEMMODTXT fmod[8];
	struct SETITEMSTXT *aptItems[6];
};
typedef struct SETSTXT SETSTXT, *PTSETSTXT;

struct PROPERTIESTXT
{
	short code;
	BYTE set[7];
	BYTE unobserved_9[1];
	WORD val[7];
	BYTE func[7];
	BYTE unobserved_1f[1];
	short stat[7];
};
typedef struct PROPERTIESTXT PROPERTIESTXT, *PTPROPERTIESTXT;

struct MONUMODTXT
{
	short uniquemod;
	BYTE unobserved_2[2];
	WORD version;
	BYTE enabled;
	BYTE xfer;
	BYTE champion;
	BYTE fpick;
	short exclude[2];
	WORD cpick[3];
	short upick[3];
	BYTE unobserved_1a[2];
	int constants;
};
typedef struct MONUMODTXT MONUMODTXT, *PTMONUMODTXT;

struct MONSOUNDSTXT
{
	short Id;
	BYTE unobserved_2[2];
	int Attack1;
	int Att1Del;
	int Att1Prb;
	int Weapon1;
	int Wea1Del;
	int Wea1Vol;
	int Attack2;
	int Att2Del;
	int Att2Prb;
	int Weapon2;
	int Wea2Del;
	int Wea2Vol;
	int HitSound;
	int HitDelay;
	int DeathSound;
	int DeaDelay;
	int Skill[4];
	int Footstep;
	int FootstepLayer;
	int FsCnt;
	int FsOff;
	int FsPrb;
	int Neutral;
	int NeuTime;
	int Init;
	int Taunt;
	int Flee;
	char CvtMo1;
	char CvtTgt1;
	BYTE unobserved_7e[2];
	int CvtSk1;
	char CvtMo2;
	char CvtTgt2;
	BYTE unobserved_86[2];
	int CvtSk2;
	char CvtMo3;
	char CvtTgt3;
	BYTE unobserved_8e[2];
	int CvtSk3;
};
typedef struct MONSOUNDSTXT MONSOUNDSTXT, *PTMONSOUNDSTXT;

struct MONSTATS2TXT
{
	short Id;
	BYTE unobserved_2[2];
	BYTE abFlags[4];
	char SizeX;
	char SizeY;
	BYTE spawnCol;
	BYTE Height;
	BYTE overlayHeight;
	BYTE pixHeight;
	BYTE MeleeRng;
	BYTE unobserved_f[1];
	DWORD BaseW;
	BYTE HitClass;
	BYTE abNumVariants[16];
	BYTE bNumPieces;
	BYTE abVariants[16][12];
	BYTE unobserved_e6[2];
	BYTE abPieces[4];
	BYTE TotalPieces;
	BYTE unobserved_ed[3];
	BYTE abModes[4];
	BYTE dDT;
	BYTE dNU;
	BYTE dWL;
	BYTE dGH;
	BYTE dA[2];
	BYTE dBL;
	BYTE dSC;
	BYTE dS[4];
	BYTE dDD;
	BYTE dKB;
	BYTE dSQ;
	BYTE dRN;
	BYTE abModesMoving[4];
	BYTE InfernoLen;
	BYTE InfernoAnim;
	BYTE InfernoRollback;
	char ResurrectMode;
	short ResurrectSkill;
	short htTop;
	short htLeft;
	short htWidth;
	short htHeight;
	BYTE unobserved_116[2];
	int automapCel;
	BYTE localBlood;
	BYTE bleed;
	BYTE light;
	BYTE light_r;
	BYTE light_g;
	BYTE light_b;
	BYTE Utrans[3];
	BYTE unobserved_125[3];
	DWORD Heart;
	DWORD BodyPart;
	BYTE restore;
	BYTE unobserved_131[3];
};
typedef struct MONSTATS2TXT MONSTATS2TXT, *PTMONSTATS2TXT;
#define MONSTATS2TXT_FLAG_HD 0
#define MONSTATS2TXT_FLAG_TR 1
#define MONSTATS2TXT_FLAG_LG 2
#define MONSTATS2TXT_FLAG_RA 3
#define MONSTATS2TXT_FLAG_LA 4
#define MONSTATS2TXT_FLAG_RH 5
#define MONSTATS2TXT_FLAG_LH 6
#define MONSTATS2TXT_FLAG_SH 7
#define MONSTATS2TXT_FLAG_S1 8
#define MONSTATS2TXT_FLAG_S2 9
#define MONSTATS2TXT_FLAG_S3 10
#define MONSTATS2TXT_FLAG_S4 11
#define MONSTATS2TXT_FLAG_S5 12
#define MONSTATS2TXT_FLAG_S6 13
#define MONSTATS2TXT_FLAG_S7 14
#define MONSTATS2TXT_FLAG_S8 15
#define MONSTATS2TXT_FLAG_mDT 0
#define MONSTATS2TXT_FLAG_mNU 1
#define MONSTATS2TXT_FLAG_mWL 2
#define MONSTATS2TXT_FLAG_mGH 3
#define MONSTATS2TXT_FLAG_mA1 4
#define MONSTATS2TXT_FLAG_mA2 5
#define MONSTATS2TXT_FLAG_mBL 6
#define MONSTATS2TXT_FLAG_mSC 7
#define MONSTATS2TXT_FLAG_mS1 8
#define MONSTATS2TXT_FLAG_mS2 9
#define MONSTATS2TXT_FLAG_mS3 10
#define MONSTATS2TXT_FLAG_mS4 11
#define MONSTATS2TXT_FLAG_mDD 12
#define MONSTATS2TXT_FLAG_mKB 13
#define MONSTATS2TXT_FLAG_mSQ 14
#define MONSTATS2TXT_FLAG_mRN 15
#define MONSTATS2TXT_FLAG_A1mv 4
#define MONSTATS2TXT_FLAG_A2mv 5
#define MONSTATS2TXT_FLAG_SCmv 7
#define MONSTATS2TXT_FLAG_S1mv 8
#define MONSTATS2TXT_FLAG_S2mv 9
#define MONSTATS2TXT_FLAG_S3mv 10
#define MONSTATS2TXT_FLAG_S4mv 11
#define MONSTATS2TXT_FLAG_noGfxHitTest 0
#define MONSTATS2TXT_FLAG_noMap 1
#define MONSTATS2TXT_FLAG_noOvly 2
#define MONSTATS2TXT_FLAG_isSel 3
#define MONSTATS2TXT_FLAG_alSel 4
#define MONSTATS2TXT_FLAG_noSel 5
#define MONSTATS2TXT_FLAG_shiftSel 6
#define MONSTATS2TXT_FLAG_corpseSel 7
#define MONSTATS2TXT_FLAG_revive 8
#define MONSTATS2TXT_FLAG_isAtt 9
#define MONSTATS2TXT_FLAG_large 11
#define MONSTATS2TXT_FLAG_small 10
#define MONSTATS2TXT_FLAG_soft 12
#define MONSTATS2TXT_FLAG_critter 13
#define MONSTATS2TXT_FLAG_inert 17
#define MONSTATS2TXT_FLAG_objCol 18
#define MONSTATS2TXT_FLAG_deadCol 19
#define MONSTATS2TXT_FLAG_unflatDead 20
#define MONSTATS2TXT_FLAG_shadow 14
#define MONSTATS2TXT_FLAG_noUniqueShift 15
#define MONSTATS2TXT_FLAG_compositeDeath 16

struct MONTYPETXT
{
	short type;
	short equiv[3];
	WORD strsing;
	WORD strplur;
};
typedef struct MONTYPETXT MONTYPETXT, *PTMONTYPETXT;

struct MONPROPTXT
{
	DWORD Id;
	ITEMMODTXT prop[3][6];
	BYTE chance[3][6];
	BYTE unobserved_136[2];
};
typedef struct MONPROPTXT MONPROPTXT, *PTMONPROPTXT;

struct MONLVLTXT
{
	int AC[3];
	int L_AC[3];
	int TH[3];
	int L_TH[3];
	int HP[3];
	int L_HP[3];
	int DM[3];
	int L_DM[3];
	int XP[3];
	int L_XP[3];
};
typedef struct MONLVLTXT MONLVLTXT, *PTMONLVLTXT;

struct MONPRESETTXT
{
	BYTE Act;
	BYTE bType;
	WORD wClass;
};
typedef struct MONPRESETTXT MONPRESETTXT, *PTMONPRESETTXT;

struct MONSEQTXT
{
	short sequence;
	BYTE mode;
	BYTE frame;
	BYTE dir;
	BYTE event;
};
typedef struct MONSEQTXT MONSEQTXT, *PTMONSEQTXT;

struct MONEQUIPTXT
{
	short monster;
	short level;
	BYTE oninit;
	BYTE unobserved_5[3];
	DWORD item[3];
	char loc[3];
	char mod[3];
	BYTE unobserved_1a[2];
};
typedef struct MONEQUIPTXT MONEQUIPTXT, *PTMONEQUIPTXT;

struct FORMULACODE
{
	BYTE *pbCode;
	int nUsed;
	int nSize;
};
typedef struct FORMULACODE FORMULACODE, *PTFORMULACODE;

struct STATELIST
{
	short *pwStates;
	short nCount;
	BYTE unobserved_6[2];
};
typedef struct STATELIST STATELIST, *PTSTATELIST;

struct MONSEQRANGE
{
	PTMONSEQTXT ptFirst;
	int nCount;
	int nFrames;
};
typedef struct MONSEQRANGE MONSEQRANGE, *PTMONSEQRANGE;

#define NUM_STATE_FLAGS 40
#define NUM_SUPERUNIQUE_LOOKUPS 66

struct DATATABLES
{
	PTCODETXT ptPlayerClassTxt;
	struct EXCELINDEX *ptPlayerClassIndex;
	PTCODETXT ptBodyLocsTxt;
	struct EXCELINDEX *ptBodyLocsIndex;
	PTCODETXT ptStorePageTxt;
	struct EXCELINDEX *ptStorePageIndex;
	PTCODETXT ptElemTypesTxt;
	struct EXCELINDEX *ptElemTypesIndex;
	PTCODETXT ptHitClassTxt;
	struct EXCELINDEX *ptHitClassIndex;
	PTCODETXT ptMonModeTxt;
	struct EXCELINDEX *ptMonModeIndex;
	PTCODETXT ptPlrModeTxt;
	struct EXCELINDEX *ptPlrModeIndex;
	PTCODETXT ptSkillCalcTxt;
	struct EXCELINDEX *ptSkillCalcIndex;
	FORMULACODE tSkillsCode;
	FORMULACODE tSkillDescCode;
	PTCODETXT ptMissCalcTxt;
	struct EXCELINDEX *ptMissCalcIndex;
	FORMULACODE tMissilesCode;
	short *pnSkillNamesTxt;
	struct EXCELINDEX *ptSkillNamesIndex;
	short *pnEventsTxt;
	struct EXCELINDEX *ptEventsIndex;
	PTCODETXT ptCompCodeTxt;
	struct EXCELINDEX *ptCompCodeIndex;
	int nNumCompCodes;
	short *pnMonAiTxt;
	struct EXCELINDEX *ptMonAiIndex;
	int nNumMonAi;
	struct EXCELINDEX *ptItemsIndex;
	FORMULACODE tItemsCode;
	PTPROPERTIESTXT ptPropertiesTxt;
	struct EXCELINDEX *ptPropertiesIndex;
	int nNumProperties;
	struct EXCELINDEX *ptRunesIndex;
	PTCODETXT ptHireDescTxt;
	struct EXCELINDEX *ptHireDescIndex;
	PTSTATESTXT ptStatesTxt;
	struct EXCELINDEX *ptStatesIndex;
	int nNumStates;
	DWORD *pdwStateFlags;
	DWORD *apdwStateFlags[NUM_STATE_FLAGS];
	STATELIST tStatesPgsv;
	STATELIST tStatesCurse;
	STATELIST tStatesDisguise;
	STATELIST tStatesActive;
	STATELIST tStatesWithItemType;
	short *pnSoundsTxt;
	struct EXCELINDEX *ptSoundsIndex;
	int nNumSounds;
	PTHIRELINGTXT ptHirelingStats;
	int nNumHirelings;
	int anHirelingLookup[2][256];
	PTNPCTXT ptNpcTxt;
	int nNumNpcs;
	PTCODETXT ptColorsTxt;
	struct EXCELINDEX *ptColorsIndex;
	struct EXCELINDEX *ptTreasureClassIndex;
	PTTREASURECLASSREC ptTreasureClasses;
	int nTreasureClassExTbl;
	PTTREASURECLASSREC aptChestTreasureClass[3][5][3];
	struct MONSTATS *ptMonsterStats;
	struct EXCELINDEX *ptMonStatsIndex;
	int nMonsterStats;
	PTMONSOUNDSTXT ptMonSoundsTxt;
	struct EXCELINDEX *ptMonSoundsIndex;
	int nNumMonSounds;
	PTMONSTATS2TXT ptMonStats2Txt;
	struct EXCELINDEX *ptMonStats2Index;
	int nNumMonStats2;
	short *pnMonPlaceTxt;
	struct EXCELINDEX *ptMonPlaceIndex;
	int nNumMonPlaces;
	PTMONPRESETTXT ptMonPresetTxt;
	PTMONPRESETTXT aptMonPreset[5];
	int anMonPresets[5];
	PTSUPERUNIQUESTXT ptSuperUniquesTxt;
	struct EXCELINDEX *ptSuperUniquesIndex;
	int nNumSuperUniques;
	WORD pwSuperUniqueLookup[NUM_SUPERUNIQUE_LOOKUPS];
	PTMISSILESTXT ptMissilesTxt;
	struct EXCELINDEX *ptMissilesIndex;
	int nNumMissiles;
	PTMONLVLTXT ptMonLvlTxt;
	int nNumMonLvls;
	PTMONSEQTXT ptMonSeqTxt;
	struct EXCELINDEX *ptMonSeqIndex;
	int nNumMonSeqRows;
	PTMONSEQRANGE ptMonSequences;
	int nNumMonSequences;
	PTSKILLDESCTXT ptSkillDescTxt;
	struct EXCELINDEX *ptSkillDescIndex;
	int nNumSkillDescs;
	PTSKILLSTXT ptSkillsTxt;
	struct EXCELINDEX *ptSkillsIndex;
	int nNumSkills;
	int *pnClassSkillCount;
	int nMaxClassSkills;
	short *pnClassSkills;
	int nNumPassiveSkills;
	short *pnPassiveSkills;
	struct EXCELINDEX *ptOverlayIndex;
	PTOVERLAYTXT ptOverlayTxt;
	int nNumOverlays;
	PTCHARSTATSTXT ptCharStatsTxt;
	int nNumCharStats;
	PTITEMSTATCOSTTXT ptItemStatCostTxt;
	struct EXCELINDEX *ptItemStatCostIndex;
	int nNumStats;
	short *pnDescStats;
	int nNumDescStats;
	PTMONEQUIPTXT ptMonEquipTxt;
	int nNumMonEquip;
	PTPETTYPETXT ptPetTypeTxt;
	struct EXCELINDEX *ptPetTypeIndex;
	int nNumPetTypes;
	struct EXCELINDEX *ptItemTypesIndex;
	PTITEMTYPESTXT ptItemTypesTxt;
	int nNumItemTypes;
	int nItemTypeEquivWords;
	DWORD *pdwItemTypeEquivBits;
	struct EXCELINDEX *ptSetsIndex;
	PTSETSTXT ptSetsTxt;
	int nNumSets;
	struct EXCELINDEX *ptSetItemsIndex;
	PTSETITEMSTXT ptSetItemsTxt;
	int nNumSetItems;
	struct EXCELINDEX *ptUniqueItemsIndex;
	PTUNIQUEITEMSTXT ptUniqueItemsTxt;
	int nNumUniqueItems;
	struct EXCELINDEX *ptMonPropIndex;
	PTMONPROPTXT ptMonPropTxt;
	int nNumMonProps;
	struct EXCELINDEX *ptMonTypeIndex;
	PTMONTYPETXT ptMonTypeTxt;
	int nNumMonTypes;
	DWORD *pdwMonTypeEquivBits;
	int nMonTypeEquivWords;
	struct EXCELINDEX *ptMonUModIndex;
	PTMONUMODTXT ptMonUModTxt;
	int nNumMonUMods;
	struct LEVELDATAREC *ptLevelsTxt;
	int nLevelData;
	struct LEVELSREC *ptLevelDefsTxt;
	PTLVLPRESTTXT ptLvlPrestTxt;
	int nNumLvlPrests;
	int nStuffBits;
	int nStuffMask;
	PTANIMDATATBL ptAnimData;
	PTEXPERIENCETXT ptExperienceTxt;
	PTDIFFICULTYLEVELSTXT ptDifficultyLevelsTxt;
	int nNumDifficultyLevels;
	BOOL bCompileTables;
};
typedef struct DATATABLES DATATABLES, *PTDATATABLES;
extern DATATABLES sgtDataTables;
extern BOOL gbReadBinTables;

struct ITEMSTATSDATATBLDESC * __fastcall ItemTblsGetItemStatsDesc(void);
PTITEMSTXT __stdcall ItemTblsGetItemStats(DWORD nIndex);
PTITEMSTXT __stdcall ItemTblsFindItemByCode(DWORD dwCode, int *pnIndex);
BOOL __stdcall ITEMSIsClassSpecificByIndex(DWORD dwItemClassIndex);
BOOL __stdcall ITEMSTestUbercodeUnsetNoCheck(DWORD dwItemClassIndex);

#define NUM_LEVEL_IDS 133

PTANIMDATATBL __fastcall AnimTblsLoad(HD2ARCHIVE hArchive);
PTANIMDATAREC __fastcall AnimTblsFindSequence(HUNIT hUnit, DWORD dwClass, DWORD dwMode, DWORD dwUnitType, PTINVENTORY ptInventory);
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
void __fastcall MissileTblsLoad(HD2ARCHIVE hArchive);
void __fastcall MonsterTblsLoadSuperUniques(HD2ARCHIVE hArchive);
void __fastcall ItemTblsLoadQualityItems(HD2ARCHIVE hArchive);
void __fastcall ItemTblsLoadGems(HD2ARCHIVE hArchive);
void __fastcall ItemTblsLoadBooks(HD2ARCHIVE hArchive);
void __fastcall ItemTblsLoadLowQualityItems(HD2ARCHIVE hArchive);
PTITEMRATIOTXT __fastcall ItemTblsLoadItemRatio(HD2ARCHIVE hArchive);
void __fastcall ItemTblsLoadItemStatCost(HD2ARCHIVE hArchive);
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
void __fastcall TransformTblsLoad(HD2ARCHIVE hArchive);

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
void __fastcall MonsterTblsFreeMonItemPercent(void);
void __fastcall ObjTblsFreeObjects(void);
void __fastcall ObjTblsFreeObjGroup(void);
void __fastcall ObjTblsFreeShrines(void);
void __fastcall OverlayTblsFree(void);
void __fastcall TokTblsFree(void);
void __fastcall TransformTblsFree(void);

void *__fastcall ArchiveAllocBufferAndRead(HD2ARCHIVE hArchive, const char *pszFileName, DWORD *pdwSize, const char *pszFile, int nLine);

void *__stdcall DataTblsAllocAndTokenize(HD2ARCHIVE hArchive, char *pszName, PTEXCELFIELD pDescriptors, int *pnRows, int nStride);
void __stdcall DataTblsFreeBlock(void *p);

WORD __fastcall DataTblsFindStringId(char *pszKey);
void __fastcall DataTblsLoadFormulaCode(HD2ARCHIVE hArchive, const char *pszName, BYTE **ppbCode, int *pnUsed, int *pnSize);
int __fastcall DataTblsAppendFormulaCode(BYTE **ppbCode, int *pnUsed, int *pnSize, const BYTE *pbCode, int nCodeSize);
int __fastcall DataTblsFindFormulaFunction(const char *pszName);
int __fastcall DataTblsGetFormulaParams(int nFunction);
int __fastcall DataTblsFindFormulaName(const char *pszName, int *pbConst, int nLastOp, int nLastFunction);
void __fastcall ItemTblsLoadProperties(HD2ARCHIVE hArchive);
void __fastcall ItemTblsFreeProperties(void);
void __fastcall ItemTblsFreeRunes(void);
void __fastcall MonsterTblsLoadMonTypes(HD2ARCHIVE hArchive);
void __fastcall MonsterTblsFreeMonTypes(void);
void __fastcall MonsterTblsLoadSounds(HD2ARCHIVE hArchive);
void __fastcall MonsterTblsFreeSounds(void);
void __fastcall MonsterTblsLoadAll(HD2ARCHIVE hArchive);
void __fastcall MonsterTblsFreeAll(void);
PTMONPRESETTXT __stdcall MonsterTblsGetMonPresets(int nAct, int *pnCount);
int __stdcall MonsterTblsGetNumSuperUniques(void);

struct RAREITEMMODSDATATBLDESC
{
 	int			nSize;
 	PTRAREAFFIXTXT	ptItemMods;
 	PTRAREAFFIXTXT	ptSuffixes;
 	PTRAREAFFIXTXT	ptPrefixes;
};
typedef struct RAREITEMMODSDATATBLDESC RAREITEMMODSDATATBLDESC;
struct HIQUALITYITEMMODSDATATBLDESC
{
 	int			nSize;
 	PTQUALITYITEMSTXT	ptItemMods;
};
typedef struct HIQUALITYITEMMODSDATATBLDESC HIQUALITYITEMMODSDATATBLDESC;
struct GEMITEMMODSDATATBLDESC
{
 	int			nSize;
 	PTGEMSTXT	ptItemMods;
};
typedef struct GEMITEMMODSDATATBLDESC GEMITEMMODSDATATBLDESC;
struct BOOKITEMMODSDATATBLDESC
{
 	int			nSize;
 	PTBOOKSTXT	ptItemMods;
};
typedef struct BOOKITEMMODSDATATBLDESC BOOKITEMMODSDATATBLDESC;
struct LOWQUALITYITEMMODSDATATBLDESC
{
 	int			nSize;
 	PTLOWQUALITYITEMSTXT	ptItemMods;
};
typedef struct LOWQUALITYITEMMODSDATATBLDESC LOWQUALITYITEMMODSDATATBLDESC;
struct ITEMRATIODATATBLDESC
{
 	int			nSize;
 	PTITEMRATIOTXT	ptItemMods;
};
typedef struct ITEMRATIODATATBLDESC ITEMRATIODATATBLDESC;

struct MONITEMPERCENTDATATBLDESC
{
	int nSize;
	PTMONITEMPERCENTTXT ptPercent;
};
typedef struct MONITEMPERCENTDATATBLDESC MONITEMPERCENTDATATBLDESC;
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

struct TOKENDATATBLDESC
{
	int nSize;
	PTTOKENTXT ptTokenStats;
	PTTOKENTXT ptTypeStats;
	PTTOKENTXT ptModeStats;
};
typedef struct TOKENDATATBLDESC TOKENDATATBLDESC;

void __stdcall BeltTblsGetBelt(int nIndex, int nResolution, BELTSTXT *ptBelt);
void __stdcall BeltTblsGetBox(int nIndex, int nResolution, BELTBOXTXT *ptBox, int nBox);

void __stdcall InvTblsGetInvRect(DWORD nIndex, int nResolution, INVRECTTXT *ptRect);
void __stdcall InvTblsGetGrid(DWORD nIndex, int nResolution, INVGRIDTXT *ptGrid);
void __stdcall InvTblsGetBodyLoc(DWORD nIndex, int nResolution, INVBODYLOCTXT *ptBodyLoc, int nLoc);

struct RUNEWORDSTBLDESC
{
 	int			nSize;
 	PTRUNESTXT	ptRunes;
};
typedef struct RUNEWORDSTBLDESC RUNEWORDSTBLDESC;

MAGICITEMMODSDATATBLDESC * __fastcall ItemTblsGetMagicAffixDesc(void);
PTMAGICAFFIXTXT __stdcall ItemTblsGetMagicAffix(int nIndex);
RAREITEMMODSDATATBLDESC * __fastcall ItemTblsGetRareAffixDesc(void);
PTRAREAFFIXTXT __stdcall ItemTblsGetRareAffix(int nIndex);
HIQUALITYITEMMODSDATATBLDESC * __fastcall ItemTblsGetQualityItemDesc(void);
PTQUALITYITEMSTXT __stdcall ItemTblsGetQualityItem(int nIndex);
GEMITEMMODSDATATBLDESC * __fastcall ItemTblsGetGemDesc(void);
PTGEMSTXT __stdcall ItemTblsGetGem(int nIndex);
BOOKITEMMODSDATATBLDESC * __fastcall ItemTblsGetBookDesc(void);
PTBOOKSTXT __stdcall ItemTblsGetBook(int nIndex);
LOWQUALITYITEMMODSDATATBLDESC * __fastcall ItemTblsGetLowQualityItemDesc(void);
PTLOWQUALITYITEMSTXT __stdcall ItemTblsGetLowQualityItem(int nIndex);
ITEMRATIODATATBLDESC * __fastcall ItemTblsGetItemRatioDesc(void);
PTITEMRATIOTXT __stdcall ItemTblsGetItemRatio(DWORD dwItemClassIndex, DWORD dwUnused, WORD wVersion);
RUNEWORDSTBLDESC * __fastcall ItemTblsGetRuneWordDesc(void);
void __stdcall ItemTblsSetRuneWord(int nIndex, PTRUNESTXT ptRune);
PTRUNESTXT __stdcall ItemTblsGetRuneWord(int nIndex);

PTLEVELSREC __fastcall LvlTblsGetLevelDef(int eLevelID);
PTLVLTYPESTXT __stdcall LvlTblsGetLevelTypeDef(int nType);
PTLVLPRESTTXT __stdcall LvlTblsGetPrest(int nIndex);
PTLEVELDATAREC __stdcall LvlTblsGetLevelData(int eLevelID);

PTOBJECTSTXT __stdcall ObjTblsGetObject(DWORD nIndex);
PTOBJGROUPTXT __stdcall ObjTblsGetObjGroup(DWORD nIndex);
PTSHRINESTXT __stdcall ObjTblsGetShrine(DWORD nIndex);

void __stdcall TokTblsGetFrameClass(PTMONSEQTXT ptFrames, int nFrame, DWORD *pdwClass);
TOKENDATATBLDESC *__fastcall TokTblsGetPlayerDesc(void);
TOKENDATATBLDESC *__fastcall TokTblsGetMonsterDesc(void);
TOKENDATATBLDESC *__fastcall TokTblsGetObjectDesc(void);
PTTOKENTXT __stdcall TokTblsGetPlayerToken(DWORD nIndex, int nType);
PTTOKENTXT __stdcall TokTblsGetMonsterToken(DWORD nIndex, int nType);
PTTOKENTXT __stdcall TokTblsGetObjectToken(DWORD nIndex, int nType);
PTTOKENTXT __stdcall TokTblsGetComponent(int eComponent);
PTTOKENTXT __stdcall TokTblsGetArmor(int nIndex);

void __stdcall TokTblsGetFrameData(PTMONSEQTXT ptFrames, int nFrame, int nOldFrame, DWORD *pdwMode, DWORD *pdwFrame, DWORD *pdwDirection, DWORD *pdwEvent);

PTCHARSTATSTXT __fastcall DataTblsGetCharStatsTxt(void);
PTDIFFICULTYLEVELSTXT __stdcall DataTblsGetDifficultyLevel(int nDifficultyLevel);
void __stdcall DataTblsLoadAll(HD2ARCHIVE hArchive, DWORD dwLoadFiles, DWORD dwLoadSubFiles);

BOOL __stdcall MonsterTblsCalcLevelStats(int nClass, BOOL bLadder, int nDifficulty, int nLevel, DWORD dwFlags, struct MONSTERLEVELSTATS *ptStats);
PTTREASURECLASSREC __stdcall MonsterTblsFindTreasureClass(const char *pszName);
PTTREASURECLASSREC __stdcall MonsterTblsGetTreasureClassRec(WORD wIndex, int nLevel);
PTTREASURECLASSREC __stdcall MonsterTblsGetChestTreasureClass(int nDifficulty, int nAct, int nIndex);
MONITEMPERCENTDATATBLDESC *__fastcall MonsterTblsGetMonItemPercentDesc(void);
PTMONITEMPERCENTTXT __stdcall MonsterTblsGetMonItemPercent(int nIndex);
PTSUPERUNIQUESTXT __stdcall MonsterTblsGetSuperUnique(int nIndex);
PTHIRELINGTXT __stdcall MonsterTblsGetHireling(BOOL bExpansion, int nId, int nLevel);
PTHIRELINGTXT __stdcall MonsterTblsFindHirelingByName(BOOL bExpansion, WORD wName, PTHIRELINGTXT ptPrev);
PTHIRELINGTXT __stdcall MonsterTblsFindHirelingByClass(BOOL bExpansion, int nClass, PTHIRELINGTXT ptPrev);
PTHIRELINGTXT __stdcall MonsterTblsFindHirelingBySeller(BOOL bExpansion, int nSeller, int nDifficulty, PTHIRELINGTXT ptPrev);
PTHIRELINGTXT __stdcall MonsterTblsFindNextHireling(BOOL bExpansion, int nAct, int nDifficulty, PTHIRELINGTXT ptPrev);
PTNPCTXT __stdcall MonsterTblsGetNpc(int nClass);
PTMONSOUNDSTXT __stdcall MonsterTblsGetMonSounds(int nIndex);
PTMONSOUNDSTXT __stdcall MonsterTblsGetClassSounds(int nClass);
PTMONSEQRANGE __stdcall MonsterTblsGetMonSequence(int nSequence);

PTSETITEMSTXT __stdcall ITEMSGetSetItemInfo(HUNIT hItem);

extern "C" PTDATATABLES sgptDataTables;

PTARENATXT __fastcall ArenaGetArena(int nArenaType);
PTCHARTEMPLATETXT __fastcall ArenaGetCharTemplate(int nTemplate, int nLevel);

PTCUBEMAINTXT __stdcall HoradricCubeGetRecipe(int nIndex);

UNIT *__stdcall DungeonRoomGetWarpUnit(PTGAMEROOM ptRoom, int bExit, PTLVLWARPTXT *pptWarpDef);
PTLVLWARPTXT __stdcall DungeonRoomGetUnitWarpDef(PTGAMEROOM ptRoom, UNIT *ptUnit);

void __stdcall ITEMSModsApplySetProperties(HUNIT hOwner, HUNIT hItem, PTSETITEMSTXT ptSetMods);
BOOL __stdcall ITEMSModsTestMagicFits(HUNIT hItem, PTMAGICAFFIXTXT ptMod);
BOOL __stdcall ITEMSModsTestRareFits(HUNIT hItem, PTRAREAFFIXTXT ptMod);
void __stdcall ITEMSModsApplyAffixProperty(HUNIT hItem, PTITEMMODTXT ptProperty, BOOL fExpansion);
void __stdcall ITEMSModsApplyPropertyRow(int eMods, HUNIT hOwner, HUNIT hItem, void *pMods, int nIndex, DWORD nType, PTITEMMODTXT ptProperty, DWORD nState, DWORD nFlag, HUNIT hParent);

PTANIMDATAREC __stdcall UnitSetAnimRecord(PTUNIT ptUnit, DWORD eType, DWORD nClass, DWORD nMode);

#endif
