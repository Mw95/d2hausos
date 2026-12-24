#ifndef D2RE_D2GAME_AITHINK_H
#define D2RE_D2GAME_AITHINK_H

#include "../D2game.h"

union AIFINDRECORD;

void __fastcall AiThinkAttackOnce(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
void __fastcall AiThinkTheSmith(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
void __fastcall AiThinkPatrolInit(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
void __fastcall AiThinkPatrolOnMinion(UNIT *hMinion, DWORD dwFlag, DWORD dwUnused);
void __fastcall AiThinkBloodravenInit(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
typedef BYTE(__fastcall *PFNAINPCNODE)(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms, PRESETPATHNODE *ptNode);
BYTE __fastcall AiThinkNpcOnHoldPoint(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms, PRESETPATHNODE *ptNode);
BYTE __fastcall AiThinkNpcOnWalkPoint(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms, PRESETPATHNODE *ptNode);
void __fastcall AiThinkNpc(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
BYTE __fastcall AiThinkNpcCommand(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
BYTE __fastcall AiThinkNpcPath(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
void __fastcall AiThinkTyrael(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
void __fastcall AiThinkNpcCommandOrPath(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
void __fastcall AiThinkKaelan(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
void __fastcall AiThinkDeckardCain(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
BOOL __fastcall AiThinkWalkToQuestSpotStart(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
void __fastcall AiThinkResetThinkOut(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
void __fastcall AiMonHireableOut(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
void __fastcall AiThinkRogueScout(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
void __fastcall AiThinkFightOutOfTown(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
void __fastcall AiThinkAttackInSight(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
void __fastcall AiThinkSpecialAttackInSight(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
void __fastcall AiThinkNavi(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
void __fastcall AiThinkWait(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
void __fastcall AiThinkBuffy(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
void __fastcall AiThinkGroupMember(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
void __fastcall AiThinkAttackOrStepAside(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
void __fastcall AiThinkFleeInit(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
void __fastcall AiThinkFlee(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
void __fastcall AiThinkChargeUnit(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
static void __fastcall AiThinkDiabloOut(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
void __fastcall AiThinkDiablo(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
int __fastcall AiThinkCalcFoeScore(GAME *ptGame, UNIT *hUnit, UNIT *hOther, AICOMMAND *ptCommand);
int __fastcall AiThinkRollCommand(AIGENERAL *ptAi, UNIT *hUnit, UNIT *hBest, int nBest, int nCount, AICOMMAND *ptCommand);

void __fastcall AiThinkStandOrSkillMode(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
void __fastcall AiThinkHydra(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
void __fastcall AiThinkTrappedSoul(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
void __fastcall AiThinkAttackOnceThenDie(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
void __fastcall AiThinkYoungdiablo(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
int __fastcall AiGetKind(AIGENERAL *ptAi);
void __fastcall AiSetParams(AIGENERAL *ptAi, int nParam0, int nParam1, int nParam2);
extern BOOL __fastcall AiThinkKindApplies(UNIT *hUnit, MONSTATS *ptMonStats, int nKind, BOOL bUnique);
void __fastcall AiThinkSet(GAME *ptGame, UNIT *hUnit, AIGENERAL *ptAi, int nKind);
void __fastcall AiThinkProcess(GAME *ptGame, UNIT *hUnit, DWORD dwArg1, DWORD dwArg2);

#endif
