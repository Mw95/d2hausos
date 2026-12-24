#ifndef D2RE_D2CMP_H
#define D2RE_D2CMP_H

#include <windows.h>
#include <stddef.h>
#include "Archive.h"

#define CELFILE_VERSION		6
#define CELFILE_SERIALIZED	1
#define CELFILE_POINTERS	2
#define CELFILE_24BIT		4
#define CELFILE_NUMGAMEDIRECTIONS	64

typedef struct D2CELSLOT D2CELSLOT;

struct D2CEL
{
 	DWORD		dwFlags;
 	DWORD		dwWidth;
 	DWORD		dwHeight;
 	int			nOffsetX;
 	int			nOffsetY;
 	DWORD		dwExtraSize;
 	D2CELSLOT	*ptSlot;
 	DWORD		dwDataSize;
 	BYTE		abData[1];
};

#define CELSIZE(dwDataSize)	((dwDataSize) + offsetof(D2CEL, abData) + 3)

struct D2CELSLOT
{
 	DWORD		unobserved_00[10];
 	BYTE		*pbExtraData;
};

struct D2CELFILE
{
 	DWORD		dwVersion;
 	DWORD		dwFlags;
 	DWORD		format;
 	DWORD		dwKeyColor;
 	DWORD		dwNumDirections;
 	DWORD		dwCelsPerDirection;
 	D2CEL		*aptCels[1];
};

struct D2UNITINFO
{
 	DWORD		dwUnitToken;
 	DWORD		dwComponentToken;
 	DWORD		dwVariantToken;
 	DWORD		dwModeToken;
 	DWORD		dwWClassToken;
 	char		*pszFileName;
};

struct D2CELCONTEXT
{
 	D2CEL		*hCel;
 	D2CELFILE	*hCelFile;
 	DWORD		dwFrame;
 	DWORD		dwDirection;
 	DWORD		unobserved_10;
 	DWORD		dwCelsPerDirection;
 	DWORD		dwFlags;
 	BYTE		bUnitFlags;
 	BYTE		unobserved_1d[3];
 	DWORD		dwUnitType;
 	DWORD		dwClassId;
 	DWORD		dwMode;
 	DWORD		dwOverlayClass;
 	D2UNITINFO	tUnitInfo;
};

#define CELCONTEXT_DCC			1
#define CELCONTEXT_LOADED		4

#define CELCONTEXTUNIT_ITEMLIT	1
#define CELCONTEXTUNIT_OVERLAY	2
#define CELCONTEXTUNIT_CONVERT	4
#define CELCONTEXTUNIT_PLAYERSEP	8

#define UNITGFX_PLAYER		0
#define UNITGFX_MONSTER		1
#define UNITGFX_OBJECT		2
#define UNITGFX_MISSILE		3
#define UNITGFX_ITEM		4
#define UNITGFX_OVERLAY		6

#define CELCONTEXT_ISOVERLAY(p) \
	((p)->dwUnitType == UNITGFX_OVERLAY && ((p)->bUnitFlags & CELCONTEXTUNIT_OVERLAY))

typedef struct D2LRUBLOCK D2LRUBLOCK;
typedef struct D2SPRITEBLOCK D2SPRITEBLOCK;
typedef struct D2GFXELEMENT D2GFXELEMENT;
typedef struct D2CELDATAELEMENT D2CELDATAELEMENT;

#define MAX_DIROFFSETS		33
#define OFFSET_ARRAYSIZE	16384

#define CELDATAFLAG_NOFILE	1
#define CELDATAFLAG_DCC		2

#define CELHDR_DIRS			4
#define CELHDR_FRAMES		5

#define GFXBLOCK_NOFILE		1
#define GFXBLOCK_BLOCKS		2
#define GFXBLOCK_PENDING	4

struct D2GFXBLOCK
{
 	BYTE		bFlags;
 	BYTE		bNumDirections;
 	BYTE		bFirstDirection;
 	BYTE		field_03;
 	BYTE		bCelsPerDirection;
 	BYTE		unobserved_05[3];
 	BOOL		fHardwareCelData;
 	int			nOffsets[MAX_DIROFFSETS];
 	void		*lpAsyncData;
 	D2SPRITEBLOCK	*ptCacheBlock;
};

struct D2GFXNODE
{
 	DWORD		field_00;
 	DWORD		dwMode;
 	DWORD		dwClassId;
 	DWORD		adwTokens[5];
 	D2GFXBLOCK	tGfxBlock;
};

struct D2SPRITEBLOCK
{
 	void		*lpData;
 	DWORD		dwSize;
 	D2GFXELEMENT	*ptOwner;
 	BOOL		fLoad;
 	DWORD		dwUseTick;
 	D2SPRITEBLOCK	*ptNext;
 	D2SPRITEBLOCK	*ptPrev;
};

struct D2CELDATAELEMENT
{
 	DWORD		dwKey;
 	char		szFileName[32];
 	D2LRUBLOCK	*lpBlock;
 	D2CELDATAELEMENT	*ptPrev;
 	D2CELDATAELEMENT	*ptNext;
};

struct D2GFXELEMENT
{
 	DWORD		dwKey;
 	DWORD		dwClass;
 	DWORD		adwTokens[5];
 	DWORD		dwDirBlock;
 	D2GFXNODE	*ptGfxNode;
 	D2SPRITEBLOCK	*ptCacheBlock;
 	D2GFXELEMENT	*ptPrev;
 	D2GFXELEMENT	*ptNext;
};

typedef struct D2TILECOMP D2TILECOMP;
typedef struct D2LRUCACHE D2LRUCACHE;

struct D2LRUBLOCK
{
 	void		*lpData;
 	DWORD		dwSize;
 	void		*pOwner;
 	D2LRUBLOCK	*ptNext;
 	D2LRUBLOCK	*ptPrev;
};

struct D2LRUCACHE
{
 	void		*pMemPool;
 	DWORD		dwMaxAllocated;
 	DWORD		dwAllocated;
 	DWORD		dwNumUsedBlocks;
 	D2LRUBLOCK	*ptBlocks;
 	DWORD		dwMaxBlocks;
 	D2LRUBLOCK	*ptUsedHead;
 	D2LRUBLOCK	*ptUsedTail;
 	D2LRUBLOCK	*ptFreeHead;
 	D2LRUBLOCK	*ptFreeTail;
 	void		(__fastcall *field_28)(D2LRUBLOCK *ptBlock);
 	DWORD		dwNumAllocs;
 	DWORD		dwNumUses;
};

struct D2TILECOMP
{
 	WORD		wOffsetX;
 	WORD		wOffsetY;
 	WORD		unobserved_04;
 	BYTE		bColumn;
 	BYTE		bRow;
 	WORD		wFlags;
 	WORD		wCompLength;
 	DWORD		unobserved_0c;
 	BYTE		*ptData;
};

struct D2TILE
{
 	DWORD		field_00;
 	WORD		wYOffset;
 	WORD		wFlags;
 	DWORD		dwHeight;
 	DWORD		dwWidth;
 	DWORD		field_10;
 	DWORD		dwOrientation;
 	DWORD		dwStyle;
 	DWORD		dwSequence;
 	DWORD		dwRarity;
 	DWORD		dwKeyColor;
 	BYTE		abCollisionMask[25];
 	BYTE		unobserved_41[5];
 	BYTE		bTypeFlag;
 	BYTE		unobserved_47;
 	DWORD		dwCompOffset;
 	DWORD		dwCompSize;
 	int			nCompCount;
 	D2TILECOMP	*ptCompArray;
 	char		*pszProjectName;
 	D2LRUBLOCK	*ptLRUCache;
};

#define TILETYPEFLAG_GAMESQAURE24	8
#define TILETYPEFLAG_SQUISHED	16
#define TILECOMP_PRESENT		1
#define TILECOMP_BLOCK			4096
#define TILECOMP_GAMESQUARE		8192

#define TILEPROJECT_VERSION		7
#define TILEPROJECT_FLAG_24BIT	1
#define TILEPROJECT_SERIALIZED	2
#define TILEPROJECT_LOADED		4
#define TILEPROJECT_FEWBLOCKS	8

#define BITCOUNT(x) \
	(((((x) - (((x) >> 1) & 2004318071) - (((x) >> 2) & 858993459) - (((x) >> 3) & 286331153)) + \
	(((x) - (((x) >> 1) & 2004318071) - (((x) >> 2) & 858993459) - (((x) >> 3) & 286331153)) >> 4)) & \
	252645135) % 255)

typedef struct D2FINDTILEKEY D2FINDTILEKEY;

#endif
