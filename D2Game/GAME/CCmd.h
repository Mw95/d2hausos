#ifndef D2RE_D2GAME_CCMD_H
#define D2RE_D2GAME_CCMD_H

#include "../D2game.h"

BOOL __fastcall CCmdStringIsTerminated(const char *psz, int nMax);
void __fastcall ProcessClientMessage(SRVMSG *ptMsg, DWORD dwLength);

void __fastcall ProcessCltSysMessage(SRVMSG *ptMsg, DWORD dwLength);
#endif
