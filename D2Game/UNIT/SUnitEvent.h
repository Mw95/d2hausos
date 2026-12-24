#ifndef D2RE_D2GAME_SUNITEVENT_H
#define D2RE_D2GAME_SUNITEVENT_H

#include "../D2game.h"

typedef BOOL (__fastcall *PFNSUNITEVENT)(GAME *ptGame, DWORD eEvent, UNIT *hUnit, UNIT *hOther, DAMAGE *ptDamage, int nSkill, int nLevel);

void __fastcall SUnitEventFree(GAME *ptGame, UNIT *hUnit);
struct SUNITEVENT *__fastcall SUnitEventAdd(GAME *ptGame, UNIT *hUnit, BYTE eEvent, int nSkill, int nLevel, PFNSUNITEVENT pfnEvent, DWORD dwKey, DWORD dwOwner);
void __fastcall SUnitEventRemove(GAME *ptGame, UNIT *hUnit, DWORD dwKey, DWORD dwOwner);
struct SUNITEVENT *__fastcall SUnitEventFind(GAME *ptGame, UNIT *hUnit, DWORD dwKey, DWORD dwOwner, int nSkill);
BOOL __fastcall SUnitEventRun(GAME *ptGame, DWORD eEvent, UNIT *hUnit, UNIT *hOther, DAMAGE *ptDamage);

#endif
