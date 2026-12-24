#ifndef D2RE_D2GAME_SUNITMSG_H
#define D2RE_D2GAME_SUNITMSG_H

#include "../D2game.h"

void __fastcall SUnitMsgSendUnit(GAME *ptGame, UNIT *hUnit, CLIENT *ptClient);
void __fastcall SUnitMsgSendStates(UNIT *hUnit, CLIENT *ptClient, BOOL bAll);
void __fastcall SUnitMsgSendOverlay(UNIT *hUnit, CLIENT *ptClient);
void __fastcall SUnitMsgSendRemove(UNIT *hUnit, CLIENT *ptClient);
void __fastcall SUnitMsgSendChat(UNIT *hUnit, CLIENT *ptClient);
void __fastcall SUnitMsgItemEffectOn(UNIT *hUnit, int nSkillId, int nLevel, DWORD dwTargetType, DWORD dwTargetId, BYTE bItemEffect);
void __fastcall SUnitMsgItemEffectAt(UNIT *hUnit, int nSkillId, int nLevel, int nX, int nY, BYTE bItemEffect);

void __fastcall SUnitMsgLifeShare(UNIT *hUnit, BYTE bShare);
void __fastcall SUnitMsgSkillDone(UNIT *hUnit, int nSkillId);

void __fastcall SUnitMsgCmdA4(UNIT *hUnit, int nValue);
void __fastcall SUnitMsgCurrentSkill(UNIT *hUnit, BOOL bLeft, WORD wSkillId, DWORD dwItemId);
void __fastcall SUnitMsgUnitStat(UNIT *hUnit, WORD wStat, DWORD dwValue);
void __fastcall SUnitMsgSendQueued(UNIT *hUnit, CLIENT *ptClient);
void __fastcall SUnitMsgSkillEvent(UNIT *hUnit, UNIT *hTarget, WORD wSkill, WORD wLevel, DWORD dwSeed, DWORD dwArg4, BYTE bCharges);
void __fastcall SUnitMsgFreeQueue(UNIT *hUnit);

void __fastcall SUnitNpcSendUnitEvent(UNIT *hUnit, CLIENT *ptClient);
#endif
