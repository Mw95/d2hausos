#ifndef D2RE_D2GAME_PLRSAVE_H
#define D2RE_D2GAME_PLRSAVE_H

#include "../D2game.h"

int __fastcall PlrSaveWriteItems(GAME *ptGame, UNIT *hUnit, BYTE *pbBuffer, int nSize, BOOL fTrade, BOOL fLeaving);
BOOL __fastcall PlrSaveCharacter(GAME *ptGame, UNIT *hUnit, const char *pszName, BOOL fLeaving);
int __fastcall PlrSaveReadItems(GAME *ptGame, UNIT *hUnit, BYTE *pbData, DWORD dwVersion, int nSize, BOOL fCorpse, int *pnRead);
int __fastcall PlrSaveReadHotkeys(GAME *ptGame, UNIT *hUnit, BYTE *pbData, DWORD dwVersion, int nSize, int *pnRead);
int __fastcall PlrSaveLoadCharacter(GAME *ptGame, CLIENT *ptClient, char *szName, DWORD dwArg, UNIT **phUnit, DWORD, DWORD, DWORD);
int __fastcall PlrSaveOperateStash(OBJOPERATE *pObjectParam);
void __fastcall PlrSaveRequestTrade(GAME *ptGame, UNIT *hUnit, UNIT *hOther);
extern DWORD gdwPlrSaveEnabled;

#endif
