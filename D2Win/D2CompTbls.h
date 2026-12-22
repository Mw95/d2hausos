#ifndef D2RE_D2WIN_D2COMPTBLS_H
#define D2RE_D2WIN_D2COMPTBLS_H

#include <stddef.h>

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
#define EXCEL_TYPE_INT 8
#define EXCEL_TYPE_CODE 9
#define EXCEL_TYPE_ADDCODE 10
#define EXCEL_TYPE_CODETODWORD 11
#define EXCEL_TYPE_CODETOBYTE 13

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

struct HITCLASSTXT
{
	DWORD code;
};
typedef struct HITCLASSTXT HITCLASSTXT, *PTHITCLASSTXT;

struct ITEMSTATSDATATBLDESC
{
	int nSize;
	PTITEMSTXT ptItemStats;
	PTITEMSTXT ptWeaponsStart;
	int nWeapons;
	PTITEMSTXT ptArmorStart;
	int nArmor;
	PTITEMSTXT ptMiscStart;
	int nMisc;
	WORD *pwIndexOldToCurrent;
};

struct ITEMTYPESTATSTBLDESC
{
	int nSize;
	PTITEMTYPESTXT ptItemTypeStats;
};

extern "C"
{
	void *__stdcall FogOrdinal10211(void);
	int __stdcall FogOrdinal10215(void *, DWORD);
	void __stdcall FogOrdinal10207(void *, void *, void *, DWORD, DWORD);
	void *__stdcall FogOrdinal10208(void *, int);
	void __stdcall FogOrdinal10209(void *);
	DWORD __stdcall FogOrdinal10210(void *);
	DWORD __fastcall D2LangOrdinal10003(DWORD);
}
#define FogExcelReadRecords(hExcel, pFields, pRecords, nRows, nStride) \
	FogOrdinal10207((hExcel), (pFields), (pRecords), (DWORD)(nRows), (DWORD)(nStride))
#define FogExcelOpen(pBuffer, nSize) \
	FogOrdinal10208((pBuffer), (nSize))
#define FogExcelClose(hExcel) \
	FogOrdinal10209(hExcel)
#define FogExcelGetRowCount(hExcel) \
	FogOrdinal10210(hExcel)
#define FogExcelIndexCreate() \
	FogOrdinal10211()
#define FogExcelIndexAddCode(hIndex, dwCode) \
	FogOrdinal10215((hIndex), (DWORD)(dwCode))
#define D2LangStrGetStringByKey(pszKey) \
	((void *)D2LangOrdinal10003((DWORD)(pszKey)))

#endif
