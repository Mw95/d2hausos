#ifndef D2RE_D2WIN_D2COMPTBLS_H
#define D2RE_D2WIN_D2COMPTBLS_H

#include <stddef.h>

struct EXCELFIELD
{
	const char *pszName;
	int nType;
	int nLength;
	int nOffset;
	void *pIndex;
};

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
#define EXCEL_TYPE_CODETOWORD 15

struct ITEMSTXT
{
	BYTE unobserved_0[128];
	DWORD code;
	BYTE unobserved_84[12];
	DWORD alternategfx;
	BYTE unobserved_94[44];
	DWORD wclass;
	DWORD dwTwoHandedWClass;
	BYTE unobserved_c8[46];
	WORD version;
	BYTE unobserved_f8[5];
	BYTE level;
	BYTE unobserved_fe[23];
	BYTE component;
	BYTE unobserved_116[8];
	short type;
	BYTE unobserved_120[19];
	BYTE spawnable;
	BYTE unobserved_134[9];
	BYTE bOneOrTwoHanded;
	BYTE unobserved_13e[3];
	BYTE Transform;
	BYTE unobserved_142[102];
};
typedef struct ITEMSTXT ITEMSTXT, *PTITEMSTXT;

struct ITEMTYPESTXT
{
	DWORD code;
	short equiv1;
	short equiv2;
	BYTE repair;
	BYTE body;
	BYTE bodyloc1;
	BYTE bodyloc2;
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
	PTITEMTYPESTXT ptItemTypeStats;
	int nSize;
};

#endif
