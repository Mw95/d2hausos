#ifndef D2RE_D2GAME_PLRSAVE_H
#define D2RE_D2GAME_PLRSAVE_H

#include "../D2game.h"

#pragma pack(push, 1)
struct SAVE2HIRE
{
 	DWORD		dwFlags;
 	DWORD		dwSeed;
 	WORD		wName;
 	WORD		wHireId;
 	DWORD		dwExperience;
 	DWORD		adwUnused[4];
};
struct SAVE2HEADER
{
 	DWORD		dwMagic;
 	DWORD		dwVersion;
 	DWORD		dwSize;
 	DWORD		dwChecksum;
 	DWORD		dwWeaponSwitch;
 	char		szName[16];
 	DWORD		dwFlags;
 	BYTE		bClass;
 	BYTE		bStats;
 	BYTE		bSkills;
 	BYTE		bLevel;
 	DWORD		dwCreateTime;
 	DWORD		dwSaveTime;
 	DWORD		dwField34;
 	WORD		awHotkeys[16][2];
 	WORD		wLeftSkill;
 	WORD		wLeftItem;
 	WORD		wRightSkill;
 	WORD		wRightItem;
 	WORD		wSwapLeftSkill;
 	WORD		wSwapLeftItem;
 	WORD		wSwapRightSkill;
 	WORD		wSwapRightItem;
 	BYTE		abComponentGfx[16];
 	BYTE		abComponentColors[16];
 	BYTE		abTown[3];
 	DWORD		dwSeed;
 	SAVE2HIRE	tHire;
 	BYTE		bGuildEmblem;
 	BYTE		abUnused[127];
};
#pragma pack(pop)
typedef struct SAVE2HIRE SAVE2HIRE;
typedef struct SAVE2HEADER SAVE2HEADER;

int __fastcall PlrSave2LoadCharacter(GAME *ptGame, CLIENT *hClient, BYTE *pbData, int nSize, UNIT **phPlayer, DWORD dwArg2, DWORD dwArg3, DWORD dwArg4);
int __fastcall PlrSave2WriteCharacter(GAME *ptGame, UNIT *hPlayer, BYTE *pbBuffer, int *pnSize, int nMaxSize, BOOL fTrade, BOOL fLeaving);
DWORD __fastcall PlrSaveComputeChecksum(SAVE2HEADER *ptHeader, DWORD dwSize);
int __fastcall PlrSaveWriteItems(GAME *ptGame, UNIT *hUnit, BYTE *pbBuffer, int nSize, BOOL fTrade, BOOL fLeaving);
BOOL __fastcall PlrSaveCharacter(GAME *ptGame, UNIT *hUnit, const char *pszName, BOOL fLeaving);
int __fastcall PlrSaveReadItems(GAME *ptGame, UNIT *hUnit, BYTE *pbData, DWORD dwVersion, int nSize, BOOL fCorpse, int *pnRead);
int __fastcall PlrSaveLoadCharacter(GAME *ptGame, CLIENT *ptClient, char *szName, DWORD dwArg, UNIT **phUnit, DWORD, DWORD, DWORD);
void __fastcall PlrSaveSetEnabled(DWORD dwEnabled);

int __fastcall PlrSavePackItem(GAME *ptGame, UNIT *hPlayer, UNIT *hItem, BYTE *pbBuffer, int nSize, BOOL fTrade, BOOL fLeaving);

int __fastcall PlrMsgLoadItem(GAME *ptGame, UNIT *hUnit, struct ITEMSAVE *ptItemSave, UNIT **phParent, int *pnAttached);
#endif
