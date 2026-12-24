/* The statement logic of the driver functions of the ai, the ai functions of the monsters with their find functions (without AiMonCircle and AiMonNestStart), those of the shadow and AiThinkCalcFoeScore and the functions without a caller follows redivivus (https://github.com/jaenster/redivivus), MIT License, Copyright (c) 2026 the Redivivus contributors; licence text: LICENSE-redivivus. */
#define D2_THIS_FILE "C:\\projects\\D2\\head\\Diablo2\\Source\\D2Game\\Ai\\AiThink.cpp"
#include <stdio.h>
#include "../D2game.h"
#include "D2Macros.h"
#include "../GAME/Event.h"
#include "../GAME/SCmd.h"
#include "../GAME/Targets.h"
#include "../MONSTER/Monster.h"
#include "../MONSTER/MonsterAI.h"
#include "../MONSTER/MonsterMode.h"
#include "../MONSTER/MonsterMsg.h"
#include "../MONSTER/MonsterSpawn.h"
#include "../MONSTER/MonsterUnique.h"
#include "../OBJECTS/ObjMode.h"
#include "../PLAYER/Player.h"
#include "../PLAYER/PlayerPets.h"
#include "../UNIT/SUnit.h"
#include "../UNIT/SUnitDmg.h"
#include "../QUESTS/a1q4.h"
#include "../QUESTS/a1q5.h"
#include "../QUESTS/a2q1.h"
#include "../QUESTS/a2q4.h"
#include "../QUESTS/a2q5.h"
#include "../QUESTS/a2q6.h"
#include "../QUESTS/a3q3.h"
#include "../QUESTS/a3q4.h"
#include "../QUESTS/a3q7.h"
#include "../QUESTS/a4q1.h"
#include "AiGeneral.h"
#include "AiUtil.h"
#include "AiTatics.h"
#include "AiThink.h"
#include "../MONSTER/MonsterRead.h"
#include "../SKILLS/Skills.h"
#include "MinMax.h"
#include "Fog.h"
#include "../UNIT/SUnitMsg.h"
#include "../QUESTS/a5q1.h"
#include "../QUESTS/a5q2.h"
#include "../QUESTS/a5q3.h"
#include "../QUESTS/a5q4.h"
#include "../QUESTS/a5q5.h"
#include "../QUESTS/a5q6.h"
#include "../SKILLS/SkillEMonst.h"
#include "../UNIT/SUnitInactive.h"

UNIT *__fastcall AiFindFriendFn(GAME *ptGame, UNIT *hUnit, UNIT *hCandidate, AIFINDRECORD *ptFind);
UNIT *__fastcall AiFindFallenBodyFn(GAME *ptGame, UNIT *hUnit, UNIT *hCandidate, AIFINDRECORD *ptFind);
UNIT *__fastcall AiFindFamilyFn(GAME *ptGame, UNIT *hUnit, UNIT *hCandidate, AIFINDRECORD *ptFind);
UNIT *__fastcall AiFindRaisableFn(GAME *ptGame, UNIT *hUnit, UNIT *hCandidate, AIFINDRECORD *ptFind);
UNIT *__fastcall AiFindFeebleFn(GAME *ptGame, UNIT *hUnit, UNIT *hCandidate, AIFINDRECORD *ptFind);
UNIT *__fastcall AiFindHurtZealotFn(GAME *ptGame, UNIT *hUnit, UNIT *hCandidate, AIFINDRECORD *ptFind);
UNIT *__fastcall AiFindMephistoFoesFn(GAME *ptGame, UNIT *hUnit, UNIT *hCandidate, AIFINDRECORD *ptFind);
BOOL __fastcall AiIsWisp(UNIT *hUnit, DWORD dwArgs);
BOOL __fastcall AiSurface(GAME *ptGame, UNIT *hUnit);
UNIT *__fastcall AiMephistoPickTarget(GAME *ptGame, UNIT *hUnit, MONSTATS *ptMonStats, UNIT *hTarget);
void __fastcall AiMonCircle(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
void __fastcall AiMonSkeleton(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
void __fastcall AiMonZombie(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
void __fastcall AiMonBighead(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
void __fastcall AiMonBloodHawk(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
void __fastcall AiMonFallen(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
void __fastcall AiMonBrute(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
void __fastcall AiMonSandRaider(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
void __fastcall AiMonWraith(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
void __fastcall AiMonCorruptRogue(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
void __fastcall AiMonBaboon(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
void __fastcall AiMonQuillRat(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
void __fastcall AiMonFallenShaman(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
void __fastcall AiMonSandMaggotEnd(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
void __fastcall AiMonSandMaggot(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
void __fastcall AiMonClawViper(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
void __fastcall AiMonClawViperEx(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
void __fastcall AiMonSandLeaper(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
void __fastcall AiMonPantherWoman(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
void __fastcall AiMonGoatman(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
void __fastcall AiMonSwarm(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
void __fastcall AiMonScarab(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
void __fastcall AiMonMummy(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
void __fastcall AiMonGreaterMummy(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
void __fastcall AiMonVulture(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
void __fastcall AiMonMosquito(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
void __fastcall AiMonWillOWisp(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
void __fastcall AiMonArach(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
void __fastcall AiMonThornHulk(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
void __fastcall AiMonVampire(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
void __fastcall AiMonBatDemonEnd(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
void __fastcall AiMonBatDemon(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
void __fastcall AiMonFetish(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
void __fastcall AiMonHellMeteor(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
void __fastcall AiMonAndariel(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
void __fastcall AiMonCorruptArcher(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
void __fastcall AiMonCorruptLancer(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
void __fastcall AiMonSkeletonBow(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
void __fastcall AiMonMaggotLarva(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
void __fastcall AiMonPinHead(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
void __fastcall AiMonMaggotEgg(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
void __fastcall AiMonNestStart(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
void __fastcall AiMonFoulCrowNest(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
void __fastcall AiMonDuriel(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
void __fastcall AiMonSarcophagus(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
void __fastcall AiMonElementalBeast(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
void __fastcall AiMonFlyingScimitar(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
void __fastcall AiMonZakarumZealot(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
void __fastcall AiMonZakarumPriest(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
void __fastcall AiMonMephisto(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
void __fastcall AiMonFrogDemonEnd(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
void __fastcall AiMonFrogDemon(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
void __fastcall AiMonSummoner(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
void __fastcall AiMonIzual(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
void __fastcall AiMonTentacle(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
void __fastcall AiMonTentacleHead(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);

struct AIMONFETISHES
{
	UNIT		*hDead;
	int			nDeadDist;
	int			nMaxDist;
	UNIT		*hAlive;
	int			nAliveDist;
	int			nAlive;
	int			nKind;
};
typedef struct AIMONFETISHES AIMONFETISHES;

struct AIMONKNIGHTS
{
	UNIT		*hKnight;
	UNIT		*hWeak;
	int			nMaxDist;
	int			nKnightDist;
	int			nWeakDist;
};
typedef struct AIMONKNIGHTS AIMONKNIGHTS;

struct AIMONWOUNDED
{
	UNIT		*hFound;
	int			nLife;
	int			nMaxDist;
};
typedef struct AIMONWOUNDED AIMONWOUNDED;

struct AIMONMINIONS
{
	int			nWeakDist;
	int			nFrenzyDist;
	int			nLife;
	UNIT		*hWeak;
	UNIT		*hFrenzy;
	int			nCount;
};
typedef struct AIMONMINIONS AIMONMINIONS;

union AIMONFIND
{
	AIFINDRECORD	tFind;
	AIMONFETISHES	tFetishes;
	AIMONKNIGHTS	tKnights;
	AIMONWOUNDED	tWounded;
	AIMONMINIONS	tMinions;
};
typedef union AIMONFIND AIMONFIND;

struct AIMONPETNEAR
{
	UNIT		*hUnit;
	UNIT		*hPet;
	int			nCount;
};
typedef struct AIMONPETNEAR AIMONPETNEAR;

void __fastcall AiMonGargoyleTrap(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
void __fastcall AiMonSkeletonMage(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
void __fastcall AiMonFetishShaman(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
UNIT *__fastcall AiMonFindFetishFn(GAME *ptGame, UNIT *hUnit, UNIT *hCandidate, AIFINDRECORD *ptFind);
void __fastcall AiMonSandMaggotQueen(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
void __fastcall AiMonVileMother(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
void __fastcall AiMonVileDog(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
void __fastcall AiMonFingerMage(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
static UNIT *__fastcall AiMonFindCorpseFn(GAME *ptGame, UNIT *hUnit, UNIT *hCandidate, AIFINDRECORD *ptFind);
void __fastcall AiMonRegurgitator(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
void __fastcall AiMonDoomKnight(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
void __fastcall AiMonAbyssKnight(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
static UNIT *__fastcall AiMonFindKnightFn(GAME *ptGame, UNIT *hUnit, UNIT *hCandidate, AIFINDRECORD *ptFind);
void __fastcall AiMonOblivionKnight(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
void __fastcall AiMonQuillMother(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
void __fastcall AiMonEvilHole(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
void __fastcall AiMonTrapMissile(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
void __fastcall AiMonTrapRightArrow(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
void __fastcall AiMonTrapLeftArrow(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
void __fastcall AiMonTrapPoison(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
void __fastcall AiMonTrapNova(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
void __fastcall AiMonTrapMelee(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
void __fastcall AiMonInvisoSpawner(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
void __fastcall AiMonMosquitoNest(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
void __fastcall AiMonBoneWallInit(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
void __fastcall AiMonBoneWall(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
static UNIT *__fastcall AiMonFindWoundedFn(GAME *ptGame, UNIT *hUnit, UNIT *hCandidate, AIFINDRECORD *ptFind);
void __fastcall AiMonHighPriest(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
void __fastcall AiMonDesertTurret(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
void __fastcall AiMonMegademon(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
void __fastcall AiMonArcaneTower(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
void __fastcall AiMonPantherJavelin(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
void __fastcall AiMonFetishBlowgun(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
void __fastcall AiMonReanimatedHorde(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
static UNIT *__fastcall AiMonFindImpFn(GAME *ptGame, UNIT *hUnit, UNIT *hCandidate, AIFINDRECORD *ptFind);
void __fastcall AiMonSiegeTower(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
void __fastcall AiMonSiegeBeast(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
void __fastcall AiMonMinion(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
void __fastcall AiMonSuicideMinion(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
void __fastcall AiMonSuccubus(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
void __fastcall AiMonSuccubusWitch(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
void __fastcall AiMonSpecialFrenzy(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
static UNIT *__fastcall AiMonFindMinionFn(GAME *ptGame, UNIT *hUnit, UNIT *hCandidate, AIFINDRECORD *ptFind);
void __fastcall AiMonOverseer(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
static UNIT *__fastcall AiMonCountMinionsFn(GAME *ptGame, UNIT *hUnit, UNIT *hCandidate, AIFINDRECORD *ptFind);
void __fastcall AiMonMinionSpawner(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
void __fastcall AiMonSpecialRiderInit(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
void __fastcall AiMonSpecialRider(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
void __fastcall AiMonImpInit(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
void __fastcall AiMonImp(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
void __fastcall AiMonCatapult(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
void __fastcall AiMonFrozenHorror(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
void __fastcall AiMonBloodLord(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
void __fastcall AiMonNecroPet(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
BOOL __fastcall AiMonPetMove(GAME *ptGame, UNIT *hOwner, UNIT *hUnit, int nAction, BOOL fRun, int nVel, BYTE bRange);
void __fastcall AiMonCountNearPet(GAME *ptGame, UNIT *hOwner, UNIT *hPet, void *pArg);
BOOL __fastcall AiMonPetFollow(GAME *ptGame, UNIT *hUnit, UNIT *hTarget, UNIT *hOwner, DWORD dwInReach, AIPARMS *ptParms, BOOL fStay, int nRange);
__inline void __fastcall AiMonPetMelee(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
void __fastcall AiMonHireable(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
BOOL __fastcall AiMonHirelingMove(GAME *ptGame, UNIT *hOwner, UNIT *hUnit, int nAction, BOOL fRun, int nVel, BYTE bRange);
void __fastcall AiMonHirelingFight(GAME *ptGame, UNIT *hUnit, int nClass, UNIT *hOwner, UNIT *hTarget, D2SEED *ptSeed, AIPARMS *ptParms);
void __fastcall AiMonHirelingSkill(GAME *ptGame, UNIT *hUnit, int nClass, DWORD dwHire, UNIT *hTarget, D2SEED *ptSeed);
void __fastcall AiMonSpecialPatrol(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
void __fastcall AiMonGriswold(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
void __fastcall AiMonSpecialGuard(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
BOOL __fastcall AiMonGuardLine(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
void __fastcall AiMonGenericSpawnerInit(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
void __fastcall AiMonGenericSpawner(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
void __fastcall AiMonBloodRaven(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
BYTE __fastcall AiMonNpcPlayer(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
BYTE __fastcall AiMonNpcFirstSkillPoint(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms, PRESETPATHNODE *ptNode);
BYTE __fastcall AiMonNpcSecondSkillPoint(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms, PRESETPATHNODE *ptNode);

struct AITHINKROW
{
	int nTarget;
	PFNAITHINK pfnThinkInit;
	PFNAITHINK pfnThink;
	PFNAITHINK pfnThinkOut;
};
typedef struct AITHINKROW AITHINKROW;

struct AIFINDCALM
{
	int nHurtMax;
	int nCalmMax;
	int nLife;
	UNIT *hHurt;
	UNIT *hCalm;
	int nCount;
};

struct AIFINDSHADOW
{
	UNIT *hOwner;
	UNIT *hNear;
	int nNear;
	int nClose;
	UNIT *hOwnerNear;
	int nOwnerNear;
	int nOwnerClose;
	int nInRange;
	int nMinions;
	UNIT *hLeader;
};

void __fastcall AiThinkBaal(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
void __fastcall AiThinkBaalOut(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
void __fastcall AiThinkBaalThroneInit(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
void __fastcall AiThinkRow263(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);

typedef BOOL (__fastcall *PFNAIQUESTSPOT)(GAME *ptGame, UNIT *hUnit);
typedef void (__fastcall *PFNAIQUESTARRIVED)(GAME *ptGame, UNIT *hUnit);
typedef BOOL (__fastcall *PFNAIQUESTGETSPOT)(GAME *ptGame, UNIT *hUnit, GAMECOORD *ptCoord);
typedef BOOL(__fastcall *PFNAICULL)(UNIT *hUnit, UNIT *hTarget);

extern const AITHINKROW *__fastcall AiThinkGetRow(UNIT *hUnit, int nKind);
static BOOL __fastcall AiThinkFoeInRange(UNIT *hUnit, UNIT *hTarget);
UNIT *__fastcall AiThinkFindFoe(GAME *ptGame, UNIT *hUnit, int *pnBest, int *pnCount, AICOMMAND *ptCommand, PFNAICULL pfnCull);
void __fastcall AiThinkSentryInit(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
BOOL __fastcall AiThinkSentrySpent(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms, BOOL fUse);
void __fastcall AiThinkShadowWarriorInit(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
void __fastcall AiThinkAssassinSentry(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
void __fastcall AiThinkBladeCreeperInit(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
void __fastcall AiThinkBladeCreeper(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
void __fastcall AiThinkInvisoPet(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
void __fastcall AiThinkDeathSentry(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
void __fastcall AiThinkShadowWarrior(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
BOOL __fastcall AiThinkShadowCanCast(GAME *ptGame, UNIT *hUnit, UNIT *hOwner, void *hSkill, int nSkill, BOOL fReach, AIPARMS *ptParms);
static BOOL AiThinkHasStateOfGroup(UNIT *hUnit, int nState);	/* FIT: static (extern before) only for the fold order of the link; its word has no witness */
static BOOL AiThinkPreempt(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);	/* FIT: static (extern before) only for the fold order of the link; its word has no witness */
extern void __fastcall AiMonPetCast(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
extern BOOL __fastcall AiThinkShadowMaySummon(GAME *ptGame, UNIT *hOwner, UNIT *hUnit, int nSkill);
void __fastcall AiThinkShadowMasterInit(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
void __fastcall AiThinkShadowMasterNoInitInit(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
BOOL __fastcall AiThinkShadowUseSkill(GAME *ptGame, UNIT *hOwner, UNIT *hUnit, int nSkill, BOOL fReach, UNIT *hTarget, int nX, int nY, AIPARMS *ptParms);
UNIT *__fastcall AiFindForShadow(GAME *ptGame, UNIT *hUnit, UNIT *hCandidate, union AIFINDRECORD *ptFind);
void __fastcall AiThinkShadowMaster(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
BOOL __fastcall AiThinkIsLeader(UNIT *hUnit, UNIT *hLeader);
void __fastcall AiThinkVinesInit(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
void __fastcall AiThinkVines(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
void __fastcall AiThinkCycleOfLife(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
void __fastcall AiThinkRavenInit(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
void __fastcall AiThinkRaven(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
static void __fastcall AiThinkSpiritWolf(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
void __fastcall AiThinkDireWolf(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
void __fastcall AiThinkDruidWolf(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
void __fastcall AiThinkDruidBear(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
void __fastcall AiThinkTotem(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
void __fastcall AiThinkNpcBarb(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
UNIT *__fastcall AiFindRider(GAME *ptGame, UNIT *hUnit, UNIT *hCandidate, AIFINDRECORD *ptFind);
void __fastcall AiThinkCatapultSpotter(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
void __fastcall AiThinkDeathMauler(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
void __fastcall AiThinkWussie(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
void __fastcall AiThinkNihlathak(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
static BOOL __fastcall AiThinkSameLevel(UNIT *hUnit, UNIT *hTarget);
void __fastcall AiThinkAncientStatue(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
void __fastcall AiThinkAncient(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
void __fastcall AiThinkBaalThrone(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
UNIT *__fastcall AiFindChamberPortal(GAME *ptGame, UNIT *hUnit, UNIT *hCandidate, AIFINDRECORD *ptFind);
void __fastcall AiThinkBaalToStairs(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
void __fastcall AiThinkBaalTaunt(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
void __fastcall AiThinkBaalTentacle(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
void __fastcall AiThinkBaalMinion(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
UNIT *__fastcall AiFindEMonstTarget(GAME *ptGame, UNIT *hUnit, UNIT *hCandidate, AIFINDRECORD *ptFind);
void __fastcall AiThinkPutridDefiler(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);

extern void __fastcall AiThinkSetThroneFlag(AIPARMS *ptParms, DWORD dwFlag, BOOL fSet);
BOOL __fastcall AiThinkMindOwner(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
BOOL __fastcall AiThinkReact(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);

#define AIMOVE_ALL				7
#define AIMOVE_EVENTDELETE		4
#define AIMOVE_MARK				1
#define UnitIsDead(hUnit)		SUnitIsDead(hUnit)
#define AIPARAM_KEEP			(-666)
#define AITHINK_ROWS			144
#define AITHINK_SPECIALS		18
static inline int AiThinkAbs(int nValue)
{
	if (nValue < 0)
		nValue = -nValue;
	return nValue;
}
#define ABS(nValue)				AiThinkAbs(nValue)
#define NUM_MONSTERS107			575
#define NUM_SKILLS				319
static int gnAiThinkNpcWalks = 0;

__inline int AiSquareDistance(UNIT *hUnit, UNIT *hOther)
{
	int nDX;
	int nDY;

	nDX = UnitReadX(hUnit) - UnitReadX(hOther);
	nDY = UnitReadY(hUnit) - UnitReadY(hOther);
	return nDX * nDX + nDY * nDY;
}

__inline int AiReadFamily(UNIT *hUnit)
{
	MONSTATS *ptRec;
	int nClass;

	if (UnitGetType(hUnit) == UNIT_MONSTER)
	{
		nClass = UnitGetClass(hUnit);
		ptRec = MonStatsGetRec(nClass);
		if (ptRec != NULL)
			nClass = ptRec->nBaseId;
		return nClass;
	}
	return -1;
}

__inline int AiLimit(int nValue, int nMin, int nMax)
{
	if (nValue <= nMin)
		return nMin;
	if (nValue >= nMax)
		return nMax;
	return nValue;
}

__inline int AiRunBonus(MONSTATS *ptMonStats)
{
	int nBonus;

	nBonus = 0;
	if (ptMonStats->nVelocity > 0)
		nBonus = ptMonStats->Run * 100 / ptMonStats->nVelocity - 100;
	return D2Clamp(nBonus, 0, 120);
}

static void __fastcall AiThinkNone(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
}

void __fastcall AiThinkWait(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	if (UnitGetPathRoom(hUnit))
		AiStand(ptGame, hUnit, 200);
}

void __fastcall AiMonCircle(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	UNIT *hTarget;
	int nDist;
	AIGENERAL *ptAi;
	D2SEED *ptSeed;

	ptSeed = &hUnit->tSeed;
	hTarget = ptParms->hTarget;
	nDist = ptParms->nDist;
	if (!MonsterTestPrevModeGetHit(hUnit) && nDist >= 4)
	{
		ptAi = ptParms->ptAi;
		if (nDist > 10 && !ptAi->anParam[0])
		{
			ptAi->anParam[0] = 1;
			AiWalkAround(ptGame, hUnit, hTarget, 12);
			return;
		}
		if ((SeedStep(ptSeed) & 255) < 77)
		{
			AiStepAside(ptGame, hUnit, 4);
			return;
		}
		if ((SeedStep(ptSeed) & 255) < 26)
			ptAi->anParam[0] = 0;
		AiStand(ptGame, hUnit, 10);
		return;
	}
	AiThinkSet(ptGame, hUnit, ptParms->ptAi, 0);
	AiStand(ptGame, hUnit, 10);
}

void __fastcall AiMonSkeleton(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	UNIT *hTarget;
	MONSTATS *ptMonStats;
	D2SEED *ptSeed;

	ptSeed = &hUnit->tSeed;
	hTarget = ptParms->hTarget;
	ptMonStats = ptParms->ptMonStats;
	if (ptParms->fTargetInReach)
	{
		if (SeedRoll(ptSeed, 100) < ptMonStats->aip3[ptGame->bDifficultyLevel])
		{
			if (SeedRoll(ptSeed, 100) < ptMonStats->aip4[ptGame->bDifficultyLevel])
			{
				AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hTarget);
				return;
			}
			AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK2, hTarget);
			return;
		}
		AiStand(ptGame, hUnit, ptMonStats->aip2[ptGame->bDifficultyLevel]);
		return;
	}
	if (SeedRoll(ptSeed, 100) < ptMonStats->aip1[ptGame->bDifficultyLevel])
	{
		AiWalkToTarget(ptGame, hUnit, hTarget, AIMOVE_ALL);
		return;
	}
	AiStand(ptGame, hUnit, ptMonStats->aip2[ptGame->bDifficultyLevel]);
}

void __fastcall AiMonZombie(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	UNIT *hTarget;
	int nDist;
	MONSTATS *ptMonStats;
	int nNear;
	int nChance;
	D2SEED *ptSeed;

	ptSeed = &hUnit->tSeed;
	nDist = ptParms->nDist;
	hTarget = ptParms->hTarget;
	ptMonStats = ptParms->ptMonStats;
	if (ptParms->fTargetInReach)
	{
		if (SeedRoll(ptSeed, 100) < ptMonStats->aip4[ptGame->bDifficultyLevel])
		{
			AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hTarget);
			return;
		}
		AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK2, hTarget);
		return;
	}
	nNear = ptMonStats->aip2[ptGame->bDifficultyLevel];
	nChance = ptMonStats->aip1[ptGame->bDifficultyLevel];
	if (MonsterTestPrevModeGetHit(hUnit))
		goto run;
	if (nDist < nNear && SeedRoll(ptSeed, 100) < nChance)
		goto run;
	if (DungeonRoomGetLevelId(UnitGetPathRoom(hUnit)) == 17)
	{
run:
		AiSetVelocity(hUnit, 0, 100, 0);
		AiRunToTarget(ptGame, hUnit, hTarget);
		return;
	}
	AiStepAside(ptGame, hUnit, 3);
}

void __fastcall AiMonBighead(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	UNIT *hTarget;
	int nDist;
	BOOL bInReach;
	MONSTATS *ptMonStats;
	DWORD dwDir;
	D2SEED *ptSeed;

	ptSeed = &hUnit->tSeed;
	nDist = ptParms->nDist;
	bInReach = ptParms->fTargetInReach;
	hTarget = ptParms->hTarget;
	ptMonStats = ptParms->ptMonStats;
	if (!bInReach && MonsterTestPrevModeGetHit(hUnit))
	{
		AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK2, hTarget);
		return;
	}
	if (MonsterGetLifePercent(hUnit) >= ptMonStats->aip1[ptGame->bDifficultyLevel])
	{
		if (bInReach)
		{
			AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hTarget);
			return;
		}
		if (nDist < 15 && AiFindTargetInSight(ptGame, hUnit, &nDist, &dwDir) && SeedRoll(ptSeed, 100) < ptMonStats->aip3[ptGame->bDifficultyLevel])
		{
			AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK2, hTarget);
			return;
		}
		AiWalkToTarget(ptGame, hUnit, hTarget, AIMOVE_ALL);
		return;
	}
	if (nDist < 3)
	{
		AiSetVelocity(hUnit, 0, 50, 0);
		if (!AiWalkAway(ptGame, hUnit, hTarget, 5, TRUE))
			AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK2, hTarget);
		return;
	}
	if (nDist > 15)
	{
		AiWalkToTargetStep(ptGame, hUnit, hTarget, 6);
		return;
	}
	if (AiFindTargetInSight(ptGame, hUnit, &nDist, &dwDir) && SeedRoll(ptSeed, 100) < ptMonStats->aip4[ptGame->bDifficultyLevel])
	{
		AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK2, hTarget);
		return;
	}
	if (SeedRoll(ptSeed, 100) >= ptMonStats->aip2[ptGame->bDifficultyLevel])
	{
		AiStand(ptGame, hUnit, 10);
		return;
	}
	AiWalkToTargetFast(ptGame, hUnit, hTarget, 3, FALSE);
}

void __fastcall AiMonBloodHawk(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	UNIT *hTarget;
	int nDist;
	BOOL bInReach;
	MONSTATS *ptMonStats;
	AIGENERAL *ptAi;
	D2SEED *ptSeed;

	ptSeed = &hUnit->tSeed;
	hTarget = ptParms->hTarget;
	nDist = ptParms->nDist;
	bInReach = ptParms->fTargetInReach;
	ptMonStats = ptParms->ptMonStats;
	ptAi = ptParms->ptAi;
	if (ptAi->anParam[0] == 1 && bInReach)
	{
		ptAi->anParam[0] = 0;
		AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hTarget);
		return;
	}
	ptAi->anParam[0] = 0;
	if (bInReach)
	{
		if (SeedRoll(ptSeed, 100) < ptMonStats->aip3[ptGame->bDifficultyLevel])
		{
			AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hTarget);
			return;
		}
		AiSetVelocity(hUnit, 0, ptMonStats->aip4[ptGame->bDifficultyLevel], 0);
		if (!AiWalkAway(ptGame, hUnit, hTarget, 4, TRUE))
			AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hTarget);
		return;
	}
	if (SeedRoll(ptSeed, 100) < ptMonStats->aip1[ptGame->bDifficultyLevel])
	{
		AiSetVelocity(hUnit, 0, ptMonStats->aip5[ptGame->bDifficultyLevel], nDist);
		ptAi->anParam[0] = 1;
		AiWalkToTarget(ptGame, hUnit, hTarget, 0);
		return;
	}
	if (nDist > 3)
	{
		if (SeedRoll(ptSeed, 100) < ptMonStats->aip2[ptGame->bDifficultyLevel])
		{
			AiSetVelocity(hUnit, 0, -50, 0);
			AiStepAside(ptGame, hUnit, 4);
			return;
		}
		AiSetVelocity(hUnit, 0, 0, 0);
		AiStepAside(ptGame, hUnit, 3);
		return;
	}
	AiSetVelocity(hUnit, 0, ptMonStats->aip4[ptGame->bDifficultyLevel], 0);
	if (!AiWalkAway(ptGame, hUnit, hTarget, 4, TRUE))
		AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hTarget);
}

void __fastcall AiMonFallen(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	AIGENERAL *ptAi;
	DWORD dwMode;
	GAMEROOM *hRoom;
	int nX;
	int nY;
	GAMEROOM **phNear;
	int dwNear;
	DWORD *pdwRing;
	int i;
	UNIT *hBody;
	int nDist;
	BOOL bInReach;
	UNIT *hTarget;
	MONSTATS *ptMonStats;
	AICOMMAND *ptCommand;
	AICOMMAND tCommand;
	D2SEED *ptSeed;

	ptSeed = &hUnit->tSeed;
	ptAi = ptParms->ptAi;
	if (hUnit == NULL)
		return;
	dwMode = UnitGetMode(hUnit);
	if (!dwMode || dwMode == MONMODE_DEAD)
		return;
	EventRemoveByType(ptGame, hUnit, EVENT_RUN_AI, 0);
	hRoom = UnitGetPathRoom(hUnit);
	if (hRoom == NULL)
		return;
	nX = UnitReadX(hUnit);
	nY = UnitReadY(hUnit);
	DungeonRoomGetNear(hRoom, &phNear, &dwNear);
	while (dwNear)
	{
		pdwRing = (*phNear)->adwRing;
		for (i = 0; i < 4; pdwRing++, i++)
		{
			hBody = SUnitFind(ptGame, UNIT_MONSTER, *pdwRing);
			if (hBody != NULL && !UnitGetMode(hBody) && (DWORD)AiThinkUnitPointDistance(hBody, nX, nY) < 15)
			{
				ptAi->anParam[0] = 1;
				AiPopCommand(ptGame, hUnit);
				AiSetVelocity(hUnit, 0, 50, 0);
				if (AiWalkAway(ptGame, hUnit, ptParms->hTarget, 12, TRUE))
				{
					if (SeedRoll(ptSeed, 20) < 1)
						SUnitSetEvent(hUnit, 17, NULL);
					return;
				}
				dwNear = 1;
				break;
			}
		}
		phNear++;
		dwNear--;
	}
	if (dwMode == 1)
	{
		nDist = ptParms->nDist;
		bInReach = ptParms->fTargetInReach;
		hTarget = ptParms->hTarget;
		ptMonStats = ptParms->ptMonStats;
		ptCommand = AiGetCommand(hUnit);
		if (ptCommand == NULL)
		{
			if (!bInReach && MonsterTestPrevModeGetHit(hUnit))
			{
				AiWalkToTarget(ptGame, hUnit, hTarget, 0);
				return;
			}
			if (nDist < 15 && AiGetOwner(hUnit) == hUnit && SeedRoll(ptSeed, 100) < ptMonStats->aip1[ptGame->bDifficultyLevel])
			{
				tCommand.nCommand = 1;
				AiCommandMinions(ptGame, hUnit, &tCommand);
				AiPushCommand(ptGame, hUnit, &tCommand);
				AiSetModeOnTarget(ptGame, hUnit, MONMODE_SKILL2, hTarget);
				return;
			}
			if (bInReach)
			{
				if (ptAi->anParam[0] || SeedRoll(ptSeed, 100) < ptMonStats->aip3[ptGame->bDifficultyLevel])
				{
					ptAi->anParam[0] = 0;
					if (SeedRoll(ptSeed, 100) < ptMonStats->aip4[ptGame->bDifficultyLevel])
					{
						AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hTarget);
						return;
					}
					AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK2, hTarget);
					return;
				}
				if (SeedRoll(ptSeed, 100) < 30)
				{
					AiSetModeOnTarget(ptGame, hUnit, MONMODE_SKILL2, hTarget);
					return;
				}
				AiStand(ptGame, hUnit, 10);
				return;
			}
			if (nDist > ptMonStats->aip2[ptGame->bDifficultyLevel])
			{
				if (SeedRoll(ptSeed, 100) < 30)
				{
					AiStepAside(ptGame, hUnit, 3);
					return;
				}
				AiStand(ptGame, hUnit, 10);
				return;
			}
			AiWalkToTarget(ptGame, hUnit, hTarget, AIMOVE_ALL);
			return;
		}
		if (ptCommand->nCommand == 1)
		{
			if (bInReach)
			{
				if (SeedRoll(ptSeed, 100) < ptMonStats->aip3[ptGame->bDifficultyLevel])
				{
					if (SeedRoll(ptSeed, 100) < ptMonStats->aip4[ptGame->bDifficultyLevel])
					{
						AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hTarget);
						return;
					}
					AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK2, hTarget);
					return;
				}
				AiStand(ptGame, hUnit, 5);
				return;
			}
			if (!AiWalkToTarget(ptGame, hUnit, hTarget, 0))
				AiPopCommand(ptGame, hUnit);
			return;
		}
		AiPopCommand(ptGame, hUnit);
	}
	AiStand(ptGame, hUnit, 10);
}

void __fastcall AiMonBrute(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	UNIT *hTarget;
	MONSTATS *ptMonStats;
	int nLife;
	D2SEED *ptSeed;

	ptSeed = &hUnit->tSeed;
	hTarget = ptParms->hTarget;
	ptMonStats = ptParms->ptMonStats;
	if (ptParms->fTargetInReach)
	{
		if (SeedRoll(ptSeed, 100) < ptMonStats->aip3[ptGame->bDifficultyLevel])
		{
			if (SeedRoll(ptSeed, 100) < ptMonStats->aip4[ptGame->bDifficultyLevel])
			{
				AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hTarget);
				return;
			}
			AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK2, hTarget);
			return;
		}
		if (SeedRoll(ptSeed, 100) < ptMonStats->aip3[ptGame->bDifficultyLevel])
		{
			AiWalkToTargetFast(ptGame, hUnit, hTarget, 4, FALSE);
			return;
		}
		AiStand(ptGame, hUnit, 15);
		return;
	}
	nLife = UnitCalcLifePercent(hUnit);
	if (nLife < 40)
		nLife = 40;
	else if (nLife > 100)
		nLife = 100;
	AiSetVelocity(hUnit, 0, 100 - nLife, 0);
	AiChargeTarget(ptGame, hUnit, hTarget, AIMOVE_ALL);
}

void __fastcall AiMonSandRaider(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	UNIT *hTarget;
	int nDist;
	BOOL bInReach;
	MONSTATS *ptMonStats;
	AIGENERAL *ptAi;
	AIFINDRECORD tFind;
	int nPause;
	D2SEED *ptSeed;

	ptSeed = &hUnit->tSeed;
	nDist = ptParms->nDist;
	bInReach = ptParms->fTargetInReach;
	hTarget = ptParms->hTarget;
	ptMonStats = ptParms->ptMonStats;
	ptAi = ptParms->ptAi;
	if (!ptAi->anParam[0])
	{
		StatsUnitSetActiveStateBit(hUnit, STATE_BLUE, 0);
		StatsUnitSetActiveStateBit(hUnit, STATE_RED, 0);
		ptAi->anParam[1] = 0;
	}
	ptAi->anParam[0]++;
	if (ptAi->anParam[0] == ptMonStats->aip5[ptGame->bDifficultyLevel])
	{
		switch (ptMonStats->aip6[ptGame->bDifficultyLevel])
		{
			case 1:
				UnitAddAnimOverlay(hUnit, OVERLAY_SRICEHIT, 0);
				break;
			default:
				UnitAddAnimOverlay(hUnit, OVERLAY_SRFIREHIT, 0);
				break;
		}
		AiStand(ptGame, hUnit, ptMonStats->aidel[ptGame->bDifficultyLevel] + 1);
		return;
	}
	if (ptAi->anParam[0] > ptMonStats->aip5[ptGame->bDifficultyLevel])
	{
		switch (ptMonStats->aip6[ptGame->bDifficultyLevel])
		{
			case 1:
				StatsUnitSetActiveStateBit(hUnit, STATE_BLUE, 1);
				break;
			default:
				StatsUnitSetActiveStateBit(hUnit, STATE_RED, 1);
				break;
		}
		ptAi->anParam[1] = 1;
	}
	if (ptAi->anParam[2] < 7 && MonsterGetLifePercent(hUnit) < ptMonStats->aip1[ptGame->bDifficultyLevel])
	{
		tFind.tUnit.hUnit = NULL;
		tFind.tUnit.nDist = 2147483647;
		AiFind(ptGame, hUnit, &tFind, AiFindFriendFn, 1);
		if (tFind.tUnit.hUnit != NULL)
		{
			AiWalkToTarget(ptGame, hUnit, tFind.tUnit.hUnit, 0);
			return;
		}
		ptAi->anParam[2]++;
	}
	if (nDist > 4 && !ptAi->anParam[1] && SeedRoll(ptSeed, 100) < ptMonStats->aip2[ptGame->bDifficultyLevel])
	{
		AiWalkToTargetFast(ptGame, hUnit, hTarget, 0, FALSE);
		return;
	}
	if (bInReach)
	{
		if (ptAi->anParam[1] == 1 && ptMonStats->Skill[0] >= 0)
		{
			AiUseSkillInMode(ptGame, hUnit, ptMonStats->Skmode[0], ptMonStats->Skill[0], hTarget, 0, 0);
			ptAi->anParam[0] = 0;
			ptAi->anParam[1] = 0;
			return;
		}
		if (SeedRoll(ptSeed, 100) < ptMonStats->aip3[ptGame->bDifficultyLevel])
		{
			if (SeedRoll(ptSeed, 100) < ptMonStats->aip7[ptGame->bDifficultyLevel])
			{
				AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK2, hTarget);
				return;
			}
			AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hTarget);
			return;
		}
	}
	else if (ptAi->anParam[1] || SeedRoll(ptSeed, 100) < ptMonStats->aip4[ptGame->bDifficultyLevel])
	{
		AiWalkToTarget(ptGame, hUnit, hTarget, 0);
		return;
	}
	nPause = 24 - ptMonStats->aip5[ptGame->bDifficultyLevel];
	if (nPause < 6)
		nPause = 6;
	if (ptAi->anParam[0] > ptMonStats->aip5[ptGame->bDifficultyLevel] + nPause)
	{
		ptAi->anParam[0] = 0;
		ptAi->anParam[1] = 0;
	}
	AiStand(ptGame, hUnit, 15);
}

UNIT * __fastcall AiFindFriendFn(GAME *ptGame, UNIT *hUnit, UNIT *hCandidate, AIFINDRECORD *ptFind)
{
	int nDist;

	if (hUnit != hCandidate && UnitGetType(hCandidate) == UNIT_MONSTER && !StatsUnitGetAlignment(hCandidate) && !MonsterUnitTestFieldC(hCandidate))
	{
		nDist = AiSquareDistance(hUnit, hCandidate);
		if (nDist < ptFind->tUnit.nDist)
		{
			ptFind->tUnit.hUnit = hCandidate;
			ptFind->tUnit.nDist = nDist;
		}
	}
	return NULL;
}

void __fastcall AiMonWraith(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	UNIT *hTarget;
	MONSTATS *ptMonStats;
	D2SEED *ptSeed;

	ptSeed = &hUnit->tSeed;
	hTarget = ptParms->hTarget;
	ptMonStats = ptParms->ptMonStats;
	if (ptParms->fTargetInReach)
	{
		if (SeedRoll(ptSeed, 100) < ptMonStats->aip3[ptGame->bDifficultyLevel])
		{
			AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hTarget);
			return;
		}
	}
	else if (SeedRoll(ptSeed, 100) < ptMonStats->aip1[ptGame->bDifficultyLevel])
	{
		AiWalkToDistance(ptGame, hUnit, hTarget, 12, 0);
		return;
	}
	AiStand(ptGame, hUnit, ptMonStats->aip2[ptGame->bDifficultyLevel]);
}

void __fastcall AiMonCorruptRogue(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	UNIT *hTarget;
	int nDist;
	BOOL bInReach;
	MONSTATS *ptMonStats;
	MONSTERSCALE tScale;
	D2SEED *ptSeed;

	ptSeed = &hUnit->tSeed;
	nDist = ptParms->nDist;
	bInReach = ptParms->fTargetInReach;
	hTarget = ptParms->hTarget;
	ptMonStats = ptParms->ptMonStats;
	MonsterGetScale(ptGame, &tScale, UnitGetPathRoom(hUnit), hUnit);
	if (nDist > 20 - tScale.nDifficulty * 3)
	{
		AiSetVelocity(hUnit, 13, ptMonStats->aip4[ptGame->bDifficultyLevel], 0);
		AiRunToTargetStep(ptGame, hUnit, hTarget, 3);
		return;
	}
	if (bInReach)
	{
		if (SeedRoll(ptSeed, 100) < ptMonStats->aip3[ptGame->bDifficultyLevel])
		{
			AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hTarget);
			return;
		}
		AiStand(ptGame, hUnit, ptMonStats->aip2[ptGame->bDifficultyLevel]);
		return;
	}
	if (SeedRoll(ptSeed, 100) < ptMonStats->aip1[ptGame->bDifficultyLevel])
	{
		if (SeedRoll(ptSeed, 100) < ptMonStats->aip5[ptGame->bDifficultyLevel])
		{
			AiSetVelocity(hUnit, 13, ptMonStats->aip4[ptGame->bDifficultyLevel], 0);
			AiRunToTargetStep(ptGame, hUnit, hTarget, 3);
			return;
		}
		AiWalkToTarget(ptGame, hUnit, hTarget, AIMOVE_ALL);
		return;
	}
	AiStand(ptGame, hUnit, ptMonStats->aip2[ptGame->bDifficultyLevel]);
}

void __fastcall AiMonBaboon(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	UNIT *hTarget;
	int nDist;
	BOOL bInReach;
	MONSTATS *ptMonStats;
	AIGENERAL *ptAi;
	int nLife;
	int nBonus;
	int nRegen;
	D2SEED *ptSeed;

	ptSeed = &hUnit->tSeed;
	nDist = ptParms->nDist;
	bInReach = ptParms->fTargetInReach;
	hTarget = ptParms->hTarget;
	ptMonStats = ptParms->ptMonStats;
	ptAi = ptParms->ptAi;
	nLife = UnitCalcLifePercent(hUnit);
	nBonus = ptMonStats->nVelocity > 0 ? ptMonStats->Run * 100 / ptMonStats->nVelocity : 0;
	if (nBonus < 100)
		nBonus = 0;
	else
	{
		nBonus -= 100;
		if (nBonus > 120)
			nBonus = 120;
	}
	if (ptAi->anParam[0])
	{
		ptAi->anParam[1] = 0;
		ptAi->anParam[0]--;
		if (!ptAi->anParam[0] || nLife > 75)
		{
			nRegen = StatsUnitGetValue(hUnit, STATS_HPREGEN, 0);
			StatsUnitSetValue(hUnit, STATS_HPREGEN, nRegen - ptAi->anParam[2], 0);
		}
		if (!bInReach)
		{
			if (nLife > 75)
			{
				ptAi->anParam[0] = 0;
				AiSetVelocity(hUnit, 13, nBonus, 0);
				AiChargeTarget(ptGame, hUnit, hTarget, AIMOVE_ALL);
				return;
			}
		}
		else if (SeedRoll(ptSeed, 100) < 33)
		{
			if (SeedRoll(ptSeed, 100) < ptMonStats->aip4[ptGame->bDifficultyLevel])
			{
				AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hTarget);
				return;
			}
			AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK2, hTarget);
			return;
		}
		if (nDist >= 24 && !MonsterTestPrevModeGetHit(hUnit))
		{
			if (SeedRoll(ptSeed, 100) < 33)
				AiWalkToTargetFast(ptGame, hUnit, hTarget, 4, FALSE);
			AiStand(ptGame, hUnit, 20);
			return;
		}
		AiSetVelocity(hUnit, 2, nBonus, 0);
		if (!AiWalkAway(ptGame, hUnit, hTarget, 15, TRUE))
		{
			if (bInReach)
			{
				if (SeedRoll(ptSeed, 100) < ptMonStats->aip4[ptGame->bDifficultyLevel])
				{
					AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hTarget);
					return;
				}
				AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK2, hTarget);
				return;
			}
			AiStepAside(ptGame, hUnit, 5);
		}
		return;
	}
	if (!bInReach)
	{
		AiChargeTarget(ptGame, hUnit, hTarget, AIMOVE_ALL);
		return;
	}
	if (MonsterTestPrevModeGetHit(hUnit))
	{
		if (nLife < ptMonStats->aip1[ptGame->bDifficultyLevel] && SeedRoll(ptSeed, 100) < 50)
		{
			ptAi->anParam[0] = SeedRoll(ptSeed, 5) + 2;
			nRegen = StatsUnitGetValue(hUnit, STATS_HPREGEN, 0);
			if (nRegen)
			{
				ptAi->anParam[2] = nRegen * ptMonStats->aip5[ptGame->bDifficultyLevel] / 8;
				StatsUnitSetValue(hUnit, STATS_HPREGEN, nRegen + ptAi->anParam[2], 0);
			}
			else
				ptAi->anParam[2] = 0;
			AiSetVelocity(hUnit, 2, nBonus, 0);
			AiWalkAway(ptGame, hUnit, hTarget, 15, FALSE);
			return;
		}
		if (ptAi->anParam[1] && SeedRoll(ptSeed, 100) < 20)
		{
			AiWalkToTargetFast(ptGame, hUnit, hTarget, 3, FALSE);
			ptAi->anParam[1] = 0;
			return;
		}
	}
	if (ptAi->anParam[1] && SeedRoll(ptSeed, 100) >= ptMonStats->aip3[ptGame->bDifficultyLevel])
	{
		if (SeedRoll(ptSeed, 100) < ptMonStats->aip2[ptGame->bDifficultyLevel])
		{
			AiWalkToTargetFast(ptGame, hUnit, hTarget, 3, FALSE);
			ptAi->anParam[1] = 0;
		}
		AiStand(ptGame, hUnit, 15);
		return;
	}
	ptAi->anParam[1] = 1;
	if (SeedRoll(ptSeed, 100) < ptMonStats->aip4[ptGame->bDifficultyLevel])
	{
		AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hTarget);
		return;
	}
	AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK2, hTarget);
}

void __fastcall AiMonQuillRat(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	UNIT *hTarget;
	int nDist;
	BOOL bInReach;
	MONSTATS *ptMonStats;
	AICOMMAND *ptCommand;
	BYTE bStep;
	D2SEED *ptSeed;

	ptSeed = &hUnit->tSeed;
	nDist = ptParms->nDist;
	bInReach = ptParms->fTargetInReach;
	hTarget = ptParms->hTarget;
	ptMonStats = ptParms->ptMonStats;
	ptCommand = AiGetCommand(hUnit);
	if (ptCommand != NULL)
	{
		if (SUnitFind(ptGame, ptCommand->nArg1, ptCommand->nArg2))
		{
			AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK2, hTarget);
			AiPopCommand(ptGame, hUnit);
			return;
		}
		AiPopCommand(ptGame, hUnit);
	}
	if (bInReach)
	{
		AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hTarget);
		return;
	}
	if (MonsterTestPrevModeGetHit(hUnit))
	{
		AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK2, hTarget);
		return;
	}
	if (nDist < ptMonStats->aip1[ptGame->bDifficultyLevel])
	{
		if (SeedRoll(ptSeed, 100) < ptMonStats->aip2[ptGame->bDifficultyLevel])
		{
			AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK2, hTarget);
			return;
		}
		if (AiWalkAway(ptGame, hUnit, hTarget, (BYTE)ptMonStats->aip4[ptGame->bDifficultyLevel], TRUE))
			return;
		if (nDist < 4)
		{
			AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK2, hTarget);
			return;
		}
	}
	if (ptMonStats->aip4[ptGame->bDifficultyLevel] < 3)
		bStep = 3;
	else
		bStep = (BYTE)ptMonStats->aip4[ptGame->bDifficultyLevel];
	AiStepAside(ptGame, hUnit, bStep);
}

void __fastcall AiMonGoatman(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	UNIT *hTarget;
	MONSTATS *ptMonStats;
	D2SEED *ptSeed;

	ptSeed = &hUnit->tSeed;
	hTarget = ptParms->hTarget;
	ptMonStats = ptParms->ptMonStats;
	if (ptParms->fTargetInReach)
	{
		if (SeedRoll(ptSeed, 100) < ptMonStats->aip3[ptGame->bDifficultyLevel])
		{
			AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hTarget);
			return;
		}
	}
	else if (SeedRoll(ptSeed, 100) < ptMonStats->aip1[ptGame->bDifficultyLevel])
	{
		AiWalkToTarget(ptGame, hUnit, hTarget, AIMOVE_ALL);
		return;
	}
	AiStand(ptGame, hUnit, ptMonStats->aip2[ptGame->bDifficultyLevel]);
}

void __fastcall AiMonFallenShaman(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	UNIT *hTarget;
	int nDist;
	MONSTATS *ptMonStats;
	AIFINDRECORD tFind;
	AICOMMAND tCommand;
	UNIT *hNear;
	D2SEED *ptSeed;

	ptSeed = &hUnit->tSeed;
	nDist = ptParms->nDist;
	hTarget = ptParms->hTarget;
	ptMonStats = ptParms->ptMonStats;
	if (ptParms->fTargetInReach && SeedRoll(ptSeed, 100) < ptMonStats->aip3[ptGame->bDifficultyLevel])
	{
		AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hTarget);
		return;
	}
	tFind.tDead.hUnit = NULL;
	tFind.tDead.nCount = 0;
	tFind.tDead.nMax = ptMonStats->aip4[ptGame->bDifficultyLevel] * ptMonStats->aip4[ptGame->bDifficultyLevel];
	if (MonsterUniqueTestFlags(hUnit, MONUNIQUE_UNIQUE) && !MonsterUniqueTestFlags(hUnit, MONUNIQUE_CHAMPION))
		AiFind(ptGame, hUnit, &tFind, AiFindFallenBodyFn, 1);
	else
		AiFind(ptGame, hUnit, &tFind, NULL, 9);
	if (SeedRoll(ptSeed, 100) < ptMonStats->aip1[ptGame->bDifficultyLevel])
	{
		tCommand.nCommand = 1;
		AiCommandMinions(ptGame, hUnit, &tCommand);
	}
	hNear = tFind.tDead.hUnit;
	if (hNear != NULL && tFind.tDead.nCount && SeedRoll(ptSeed, 100) < ptMonStats->aip1[ptGame->bDifficultyLevel]
		&& MonsterCanUseSkill(ptGame, hUnit, ptMonStats->Skill[0], hNear, 0, 0))
	{
		AiUseSkill(ptGame, hUnit, ptMonStats->Skill[0], hNear, 0, 0);
		return;
	}
	if (hTarget != NULL && nDist < ptMonStats->aip5[ptGame->bDifficultyLevel] && SeedRoll(ptSeed, 100) < ptMonStats->aip2[ptGame->bDifficultyLevel])
	{
		AiUseSkillInMode(ptGame, hUnit, ptMonStats->Skmode[1], ptMonStats->Skill[1], hTarget, 0, 0);
		return;
	}
	hNear = AiFindTargetInSight(ptGame, hUnit, &nDist, NULL);
	if (hNear != NULL && nDist < ptMonStats->aip5[ptGame->bDifficultyLevel] && SeedRoll(ptSeed, 100) < ptMonStats->aip2[ptGame->bDifficultyLevel])
	{
		AiUseSkillInMode(ptGame, hUnit, ptMonStats->Skmode[1], ptMonStats->Skill[1], hNear, 0, 0);
		return;
	}
	if (SeedRoll(ptSeed, 100) < ptMonStats->aip3[ptGame->bDifficultyLevel])
	{
		AiWalkToTargetFast(ptGame, hUnit, hTarget, 3, FALSE);
		return;
	}
	AiStand(ptGame, hUnit, 10);
}

UNIT * __fastcall AiFindFallenBodyFn(GAME *ptGame, UNIT *hUnit, UNIT *hCandidate, AIFINDRECORD *ptFind)
{
	int nClass;
	int nDist;

	if (hUnit != hCandidate && UnitGetType(hCandidate) == UNIT_MONSTER)
	{
		nClass = MonStatsCheckClass(MonsterGetClassBase(hCandidate));
		if ((nClass == 19 || nClass == 58) && !StatsUnitGetAlignment(hCandidate) && UnitReadFlag0(hCandidate, 2) && !StatsUnitTestStateGroupC(hCandidate)
			&& UnitGetMode(hCandidate) == MONMODE_DEAD && !StatsUnitTestStateGroupB(hCandidate))
		{
			nDist = AiSquareDistance(hUnit, hCandidate);
			if (nDist <= ptFind->tDead.nMax && !MonsterUniqueTestFlags(hCandidate, MONUNIQUE_UNIQUE | MONUNIQUE_CHAMPION))
			{
				ptFind->tDead.hUnit = hCandidate;
				ptFind->tDead.nCount++;
				ptFind->tDead.nDist = nDist;
			}
		}
	}
	return NULL;
}

void __fastcall AiMonSandMaggotEnd(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	AICOMMAND *ptCommand;
	AIGENERAL *ptAi;
	MONSTATS *ptMonStats;
	DWORD dwParam;

	ptCommand = AiFindOrAddCommand(ptGame, hUnit, 14, FALSE);
	ptAi = ptParms->ptAi;
	ptMonStats = ptParms->ptMonStats;
	if (ptCommand->nArg4 == 1 && ptMonStats->Skill[0] >= 0)
	{
		AiUseSkillInMode(ptGame, hUnit, ptMonStats->Skmode[0], ptMonStats->Skill[0], SUnitGetTarget(ptGame, hUnit), 0, 0);
		AiThinkWithin(ptGame, hUnit, 30);
		ptCommand->nArg4 = 0;
		return;
	}
	dwParam = ptAi->anParam[2];
	AiThinkSet(ptGame, hUnit, ptAi, ptAi->nThinkKind);
	ptAi->anParam[2] = dwParam;
	AiThinkWithin(ptGame, hUnit, 1);
}

void __fastcall AiMonSandMaggot(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	UNIT *hTarget;
	BOOL bInReach;
	MONSTATS *ptMonStats;
	AIGENERAL *ptAi;
	UNIT *hNear;
	int nNear;
	D2SEED *ptSeed;

	ptSeed = &hUnit->tSeed;
	bInReach = ptParms->fTargetInReach;
	hTarget = ptParms->hTarget;
	ptMonStats = ptParms->ptMonStats;
	ptAi = ptParms->ptAi;
	hNear = AiFindTargetInSight(ptGame, hUnit, &nNear, NULL);
	if (ptAi->anParam[0] < 3 && hTarget == NULL && (hNear == NULL || nNear > 10) && ptGame->nFrame > ptAi->anParam[1] && ptMonStats->Skill[1] >= 0)
	{
		AiUseSkillInMode(ptGame, hUnit, ptMonStats->Skmode[1], ptMonStats->Skill[1], NULL, 0, 0);
		AiThinkWithin(ptGame, hUnit, 30);
		ptAi->anParam[1] = ptMonStats->aip5[ptGame->bDifficultyLevel] + ptGame->nFrame;
		ptAi->anParam[0] = 3;
		return;
	}
	if ((hTarget != NULL || (hNear != NULL && nNear < 16)) && ptAi->anParam[0] == 3 && ptGame->nFrame > ptAi->anParam[1] && ptMonStats->Skill[0] >= 0)
	{
		AiUseSkillInMode(ptGame, hUnit, ptMonStats->Skmode[0], ptMonStats->Skill[0], hTarget, 0, 0);
		AiThinkWithin(ptGame, hUnit, 25);
		ptAi->anParam[1] = ptMonStats->aip5[ptGame->bDifficultyLevel] + ptGame->nFrame;
		ptAi->anParam[0] = 1;
		return;
	}
	if (ptAi->anParam[0] == 3)
	{
		AiThinkWithin(ptGame, hUnit, 20);
		return;
	}
	if (MonsterGetLifePercent(hUnit) < 25 && ptMonStats->Skill[1] >= 0 && nNear < 7 && ptGame->nFrame > ptAi->anParam[1] && SeedRoll(ptSeed, 100) < 20)
	{
		AiUseSkillInMode(ptGame, hUnit, ptMonStats->Skmode[1], ptMonStats->Skill[1], hTarget, 0, 0);
		AiThinkWithin(ptGame, hUnit, 30);
		ptAi->anParam[1] = ptMonStats->aip5[ptGame->bDifficultyLevel] + ptGame->nFrame;
		ptAi->anParam[0] = 3;
		return;
	}
	if (bInReach && SeedRoll(ptSeed, 100) < ptMonStats->aip4[ptGame->bDifficultyLevel])
	{
		AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hTarget);
		return;
	}
	if (hNear != NULL && nNear < 15 && SeedRoll(ptSeed, 100) < ptMonStats->aip2[ptGame->bDifficultyLevel])
	{
		AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK2, hNear);
		return;
	}
	if (SeedRoll(ptSeed, 100) < 20)
	{
		AiWalkToTargetFast(ptGame, hUnit, hTarget, 6, FALSE);
		return;
	}
	if (ptAi->anParam[2] < ptMonStats->aip3[ptGame->bDifficultyLevel] && SeedRoll(ptSeed, 100) < ptMonStats->aip1[ptGame->bDifficultyLevel])
	{
		if (ptAi->anParam[0] != 2 || ptMonStats->Skill[2] < 0)
		{
			AiWalkToTargetFast(ptGame, hUnit, hTarget, 6, FALSE);
			ptAi->anParam[0] = 2;
			return;
		}
		ptAi->anParam[2]++;
		ptAi->anParam[0] = 1;
		AiUseSkillInMode(ptGame, hUnit, ptMonStats->Skmode[2], ptMonStats->Skill[2], hTarget, 0, 0);
		AiThinkWithin(ptGame, hUnit, 20);
		return;
	}
	AiThinkWithin(ptGame, hUnit, 12);
}

__inline void AiClawViperSetColour(UNIT *hUnit, int nKind, BOOL bSet)
{
	switch (nKind)
	{
		case 0:
			break;
		case 2:
			StatsUnitSetActiveStateBit(hUnit, STATE_RED, bSet);
			break;
		default:
			StatsUnitSetActiveStateBit(hUnit, STATE_BLUE, bSet);
			break;
	}
}

void __fastcall AiMonClawViper(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	UNIT *hTarget;
	int nDist;
	BOOL bInReach;
	MONSTATS *ptMonStats;
	D2SEED *ptSeed;

	ptSeed = &hUnit->tSeed;
	nDist = ptParms->nDist;
	hTarget = ptParms->hTarget;
	bInReach = ptParms->fTargetInReach;
	ptMonStats = ptParms->ptMonStats;
	if (ptParms->ptAi->anParam[0])
		AiClawViperSetColour(hUnit, ptMonStats->aip6[ptGame->bDifficultyLevel], FALSE);
	if (bInReach)
	{
		if (SeedRoll(ptSeed, 100) < ptMonStats->aip3[ptGame->bDifficultyLevel])
		{
			if (SeedRoll(ptSeed, 100) < ptMonStats->aip4[ptGame->bDifficultyLevel])
			{
				AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hTarget);
				return;
			}
			AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK2, hTarget);
			return;
		}
		AiStand(ptGame, hUnit, ptMonStats->aip5[ptGame->bDifficultyLevel]);
		return;
	}
	if (ptMonStats->Skill[0] >= 0 && nDist < ptMonStats->aip2[ptGame->bDifficultyLevel] && SeedRoll(ptSeed, 100) < ptMonStats->aip1[ptGame->bDifficultyLevel]
		&& MonsterCanUseSkill(ptGame, hUnit, ptMonStats->Skill[0], hTarget, UnitReadX(hTarget), UnitReadY(hTarget)))
	{
		AiUseSkillInMode(ptGame, hUnit, ptMonStats->Skmode[0], ptMonStats->Skill[0], hTarget, 0, 0);
		AiClawViperSetColour(hUnit, ptMonStats->aip6[ptGame->bDifficultyLevel], TRUE);
		ptParms->ptAi->anParam[0] = 1;
		return;
	}
	if (SeedRoll(ptSeed, 100) < 50)
	{
		AiWalkToTarget(ptGame, hUnit, hTarget, AIMOVE_ALL);
		return;
	}
	AiStand(ptGame, hUnit, ptMonStats->aip5[ptGame->bDifficultyLevel]);
}

void __fastcall AiMonClawViperEx(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	UNIT *hTarget;
	int nDist;
	BOOL bInReach;
	MONSTATS *ptMonStats;
	D2SEED *ptSeed;

	ptSeed = &hUnit->tSeed;
	nDist = ptParms->nDist;
	bInReach = ptParms->fTargetInReach;
	hTarget = ptParms->hTarget;
	ptMonStats = ptParms->ptMonStats;
	if (ptParms->ptAi->anParam[0])
		AiClawViperSetColour(hUnit, ptMonStats->aip6[ptGame->bDifficultyLevel], FALSE);
	if (bInReach)
	{
		if (SeedRoll(ptSeed, 100) < ptMonStats->aip3[ptGame->bDifficultyLevel])
		{
			AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK2, hTarget);
			return;
		}
		AiStand(ptGame, hUnit, ptMonStats->aip5[ptGame->bDifficultyLevel]);
		return;
	}
	if (nDist < ptMonStats->aip7[ptGame->bDifficultyLevel] && SeedRoll(ptSeed, 100) < ptMonStats->aip4[ptGame->bDifficultyLevel])
	{
		if (ptParms->ptAi->anParam[1] < ptGame->nFrame)
		{
			AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hTarget);
			ptParms->ptAi->anParam[1] = ptMonStats->aip8[ptGame->bDifficultyLevel] + ptGame->nFrame;
			return;
		}
		AiStand(ptGame, hUnit, ptMonStats->aip5[ptGame->bDifficultyLevel]);
		return;
	}
	if (ptMonStats->Skill[0] >= 0 && nDist < ptMonStats->aip2[ptGame->bDifficultyLevel] && SeedRoll(ptSeed, 100) < ptMonStats->aip1[ptGame->bDifficultyLevel]
		&& MonsterCanUseSkill(ptGame, hUnit, ptMonStats->Skill[0], hTarget, UnitReadX(hTarget), UnitReadY(hTarget)))
	{
		AiUseSkillInMode(ptGame, hUnit, ptMonStats->Skmode[0], ptMonStats->Skill[0], hTarget, 0, 0);
		AiClawViperSetColour(hUnit, ptMonStats->aip6[ptGame->bDifficultyLevel], TRUE);
		ptParms->ptAi->anParam[0] = 1;
		return;
	}
	if (SeedRoll(ptSeed, 100) < 50)
	{
		AiWalkToTarget(ptGame, hUnit, hTarget, AIMOVE_ALL);
		return;
	}
	AiStand(ptGame, hUnit, ptMonStats->aip5[ptGame->bDifficultyLevel]);
}

void __fastcall AiMonSandLeaper(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	UNIT *hTarget;
	int nDist;
	BOOL bInReach;
	MONSTATS *ptMonStats;
	D2SEED *ptSeed;

	ptSeed = &hUnit->tSeed;
	nDist = ptParms->nDist;
	bInReach = ptParms->fTargetInReach;
	hTarget = ptParms->hTarget;
	ptMonStats = ptParms->ptMonStats;
	if (ptMonStats->Skill[0] >= 0 && nDist < 5 && SeedRoll(ptSeed, 100) < ptMonStats->aip1[ptGame->bDifficultyLevel]
		&& MonsterCanUseSkill(ptGame, hUnit, ptMonStats->Skill[0], hTarget, 0, 0))
	{
		AiUseSkillInMode(ptGame, hUnit, ptMonStats->Skmode[0], ptMonStats->Skill[0], hTarget, 0, 0);
		return;
	}
	if (bInReach)
	{
		if (SeedRoll(ptSeed, 100) < ptMonStats->aip2[ptGame->bDifficultyLevel])
		{
			AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK2, hTarget);
			return;
		}
		AiStand(ptGame, hUnit, 10);
		return;
	}
	if (nDist > 10)
	{
		AiSetVelocity(hUnit, 0, 75, 0);
		AiWalkAround(ptGame, hUnit, hTarget, 5);
		return;
	}
	if (SeedRoll(ptSeed, 100) < ptMonStats->aip3[ptGame->bDifficultyLevel])
	{
		AiWalkToTarget(ptGame, hUnit, hTarget, AIMOVE_ALL);
		return;
	}
	if (SeedRoll(ptSeed, 100) < ptMonStats->aip4[ptGame->bDifficultyLevel])
	{
		AiWalkToTargetFast(ptGame, hUnit, hTarget, 4, FALSE);
		return;
	}
	AiStand(ptGame, hUnit, 10);
}

void __fastcall AiMonPantherWoman(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	UNIT *hTarget;
	BOOL bInReach;
	MONSTATS *ptMonStats;
	AIFINDRECORD tFind;
	UNIT *hNear;
	D2SEED *ptSeed;

	ptSeed = &hUnit->tSeed;
	bInReach = ptParms->fTargetInReach;
	hTarget = ptParms->hTarget;
	ptMonStats = ptParms->ptMonStats;
	if (bInReach)
	{
		if (SeedRoll(ptSeed, 100) < ptMonStats->aip2[ptGame->bDifficultyLevel])
		{
			AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hTarget);
			return;
		}
		AiStand(ptGame, hUnit, ptMonStats->aip4[ptGame->bDifficultyLevel]);
		return;
	}
	if (!bInReach && SeedRoll(ptSeed, 100) < ptMonStats->aip1[ptGame->bDifficultyLevel])
	{
		AiSetVelocity(hUnit, 0, 75, 0);
		AiChargeTarget(ptGame, hUnit, hTarget, AIMOVE_ALL);
		return;
	}
	tFind.tUnit.hUnit = NULL;
	tFind.tUnit.nDist = 2147483647;
	AiFind(ptGame, hUnit, &tFind, AiFindFamilyFn, 1);
	hNear = tFind.tUnit.hUnit;
	if (hNear != NULL && tFind.tUnit.nDist > ptMonStats->aip3[ptGame->bDifficultyLevel] * ptMonStats->aip3[ptGame->bDifficultyLevel])
	{
		AiSetVelocity(hUnit, 0, 75, 0);
		AiWalkToTarget(ptGame, hUnit, hNear, AIMOVE_ALL);
		return;
	}
	if (SeedRoll(ptSeed, 100) < 25)
	{
		AiWalkToTargetFast(ptGame, hUnit, hTarget, 3, FALSE);
		return;
	}
	AiStand(ptGame, hUnit, ptMonStats->aip4[ptGame->bDifficultyLevel]);
}

UNIT * __fastcall AiFindFamilyFn(GAME *ptGame, UNIT *hUnit, UNIT *hCandidate, AIFINDRECORD *ptFind)
{
	int nDist;

	if (UnitGetType(hCandidate) == UNIT_MONSTER && hUnit != hCandidate && AiReadFamily(hUnit) == AiReadFamily(hCandidate) && !MonsterUnitTestFieldC(hCandidate))
	{
		nDist = AiSquareDistance(hUnit, hCandidate);
		if (nDist < ptFind->tUnit.nDist)
		{
			ptFind->tUnit.hUnit = hCandidate;
			ptFind->tUnit.nDist = nDist;
		}
	}
	return NULL;
}

void __fastcall AiMonSwarm(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	UNIT *hTarget;
	MONSTATS *ptMonStats;
	D2SEED *ptSeed;

	ptSeed = &hUnit->tSeed;
	hTarget = ptParms->hTarget;
	ptMonStats = ptParms->ptMonStats;
	if (ptParms->fTargetInReach)
	{
		if (SeedRoll(ptSeed, 100) < ptMonStats->aip3[ptGame->bDifficultyLevel])
		{
			AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hTarget);
			return;
		}
	}
	else if (SeedRoll(ptSeed, 100) < ptMonStats->aip1[ptGame->bDifficultyLevel])
	{
		AiWalkToTarget(ptGame, hUnit, hTarget, AIMOVE_ALL);
		return;
	}
	AiStand(ptGame, hUnit, ptMonStats->aip2[ptGame->bDifficultyLevel]);
}

void __fastcall AiMonScarab(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	UNIT *hTarget;
	int nDist;
	BOOL bInReach;
	MONSTATS *ptMonStats;
	AIGENERAL *ptAi;
	AICOMMAND *ptCommand;
	AICOMMAND tCommand;
	D2SEED *ptSeed;

	ptSeed = &hUnit->tSeed;
	nDist = ptParms->nDist;
	bInReach = ptParms->fTargetInReach;
	hTarget = ptParms->hTarget;
	ptMonStats = ptParms->ptMonStats;
	ptAi = ptParms->ptAi;
	ptCommand = AiGetCommand(hUnit);
	if (ptCommand == NULL && nDist < 20 && AiGetOwner(hUnit) == hUnit && SeedRoll(ptSeed, 100) < ptMonStats->aip5[ptGame->bDifficultyLevel])
	{
		tCommand.nCommand = 1;
		AiCommandMinions(ptGame, hUnit, &tCommand);
		AiPushCommand(ptGame, hUnit, &tCommand);
		ptCommand = &tCommand;
	}
	if (ptCommand != NULL && ptCommand->nCommand == 1)
	{
		if (bInReach && ptMonStats->Skill[0] >= 0)
		{
			AiPopCommand(ptGame, hUnit);
			AiUseSkillInMode(ptGame, hUnit, ptMonStats->Skmode[0], ptMonStats->Skill[0], hTarget, 0, 0);
			return;
		}
		AiSetVelocity(hUnit, 2, 100, 0);
		if (!AiWalkToTarget(ptGame, hUnit, hTarget, 0))
			AiPopCommand(ptGame, hUnit);
		return;
	}
	if (bInReach)
	{
		if (SeedRoll(ptSeed, 100) < ptMonStats->aip1[ptGame->bDifficultyLevel])
		{
			if (ptMonStats->Skill[0] >= 0 && SeedRoll(ptSeed, 100) < ptMonStats->aip4[ptGame->bDifficultyLevel])
			{
				AiUseSkillInMode(ptGame, hUnit, ptMonStats->Skmode[0], ptMonStats->Skill[0], hTarget, 0, 0);
				return;
			}
			if (SeedRoll(ptSeed, 100) < ptMonStats->aip2[ptGame->bDifficultyLevel])
			{
				AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hTarget);
				return;
			}
			AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK2, hTarget);
			return;
		}
		AiStand(ptGame, hUnit, ptMonStats->aip3[ptGame->bDifficultyLevel]);
		return;
	}
	if (!ptAi->anParam[0])
	{
		AiWalkToTargetFast(ptGame, hUnit, hTarget, 0, FALSE);
		ptAi->anParam[0] = 1;
		return;
	}
	AiSetVelocity(hUnit, 2, 0, 4);
	AiWalkToTarget(ptGame, hUnit, hTarget, AIMOVE_ALL);
	if (SeedRoll(ptSeed, 100) > 10)
		ptAi->anParam[0] = 0;
}

void __fastcall AiMonMummy(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	UNIT *hTarget;
	int nDist;
	BOOL bInReach;
	MONSTATS *ptMonStats;
	D2SEED *ptSeed;

	ptSeed = &hUnit->tSeed;
	nDist = ptParms->nDist;
	bInReach = ptParms->fTargetInReach;
	hTarget = ptParms->hTarget;
	ptMonStats = ptParms->ptMonStats;
	if (MonsterTestPrevModeGetHit(hUnit) && !bInReach)
	{
		AiWalkToTarget(ptGame, hUnit, hTarget, AIMOVE_ALL);
		return;
	}
	if (nDist > ptMonStats->aip1[ptGame->bDifficultyLevel])
	{
		if (SeedRoll(ptSeed, 100) < ptMonStats->aip2[ptGame->bDifficultyLevel])
		{
			AiStepAside(ptGame, hUnit, 3);
			return;
		}
		AiStand(ptGame, hUnit, ptMonStats->aip5[ptGame->bDifficultyLevel]);
		return;
	}
	if (bInReach)
	{
		if (SeedRoll(ptSeed, 100) < ptMonStats->aip3[ptGame->bDifficultyLevel])
		{
			if (SeedRoll(ptSeed, 100) < ptMonStats->aip4[ptGame->bDifficultyLevel])
			{
				AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hTarget);
				return;
			}
			AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK2, hTarget);
			return;
		}
		AiStand(ptGame, hUnit, ptMonStats->aip5[ptGame->bDifficultyLevel]);
	}
	AiWalkToTarget(ptGame, hUnit, hTarget, AIMOVE_ALL);
}

void __fastcall AiMonGreaterMummy(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	UNIT *hTarget;
	int nDist;
	MONSTATS *ptMonStats;
	AIFINDRECORD tFind;
	UNIT *hNear;
	UNIT *hRaise;
	D2SEED *ptSeed;

	ptSeed = &hUnit->tSeed;
	nDist = ptParms->nDist;
	hTarget = ptParms->hTarget;
	ptMonStats = ptParms->ptMonStats;
	if (ptParms->fTargetInReach && SeedRoll(ptSeed, 100) < ptMonStats->aip1[ptGame->bDifficultyLevel])
	{
		AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hTarget);
		return;
	}
	if (nDist < 5 && SeedRoll(ptSeed, 100) < ptMonStats->aip1[ptGame->bDifficultyLevel])
	{
		AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK2, hTarget);
		return;
	}
	tFind.tRaisable.hDead = NULL;
	tFind.tRaisable.hHurt = NULL;
	tFind.tRaisable.nUsable = 0;
	tFind.tRaisable.nInRange = 0;
	tFind.tRaisable.nMax = ptMonStats->aip5[ptGame->bDifficultyLevel] * ptMonStats->aip5[ptGame->bDifficultyLevel];
	tFind.tRaisable.bUndead = FALSE;
	tFind.tRaisable.bUniques = FALSE;
	if (UnitGetClass(hUnit) == MonStatsCheckClass(229))
	{
		A2Q1MonsterThink(ptGame, hUnit);
		tFind.tRaisable.nMax = (ptMonStats->aip5[ptGame->bDifficultyLevel] + 10) * (ptMonStats->aip5[ptGame->bDifficultyLevel] + 10);
		tFind.tRaisable.bUndead = TRUE;
		if (!ptGame->bDifficultyLevel)
			tFind.tRaisable.bUniques = TRUE;
	}
	AiFind(ptGame, hUnit, &tFind, AiFindRaisableFn, 1);
	hRaise = tFind.tRaisable.hHurt;
	if (ptMonStats->Skill[1] >= 0 && hRaise != NULL && SeedRoll(ptSeed, 100) < ptMonStats->aip3[ptGame->bDifficultyLevel])
	{
		UnitSetTarget(hUnit, tFind.tRaisable.hHurt);
		AiUseSkillInMode(ptGame, hUnit, ptMonStats->Skmode[1], ptMonStats->Skill[1], hRaise, 0, 0);
		return;
	}
	hRaise = tFind.tRaisable.hDead;
	if (hRaise != NULL && SeedRoll(ptSeed, 100) < ptMonStats->aip2[ptGame->bDifficultyLevel]
		&& MonsterCanUseSkill(ptGame, hUnit, ptMonStats->Skill[0], hRaise, 0, 0))
	{
		UnitSetTarget(hUnit, hRaise);
		AiUseSkill(ptGame, hUnit, ptMonStats->Skill[0], hRaise, 0, 0);
		return;
	}
	if (ptMonStats->Skill[2] >= 0 && SeedRoll(ptSeed, 100) < ptMonStats->aip4[ptGame->bDifficultyLevel])
	{
		hNear = AiFindTargetInSight(ptGame, hUnit, &nDist, NULL);
		if (hNear != NULL)
		{
			AiUseSkillInMode(ptGame, hUnit, ptMonStats->Skmode[2], ptMonStats->Skill[2], hNear, 0, 0);
			return;
		}
	}
	if (tFind.tRaisable.nInRange <= 0)
	{
		AiSetVelocity(hUnit, 0, 50, 0);
		AiWalkToTargetStep(ptGame, hUnit, hTarget, 3);
		return;
	}
	if (SeedRoll(ptSeed, 100) < 50)
	{
		AiWalkToTargetFast(ptGame, hUnit, hTarget, 3, FALSE);
		return;
	}
	AiStand(ptGame, hUnit, 6);
}

__inline BOOL AiUnitIsHurt(UNIT *hUnit)
{
	int nLife;

	nLife = StatsUnitGetValue(hUnit, STATS_HITPOINTS, 0);
	if (StatsUnitCalcMaxHp(hUnit) != nLife)
		return TRUE;
	return FALSE;
}

UNIT * __fastcall AiFindRaisableFn(GAME *ptGame, UNIT *hUnit, UNIT *hCandidate, AIFINDRECORD *ptFind)
{
	AIFINDRAISABLE *ptRaise;
	MONSTATS *ptMonStats;

	if (UnitGetType(hCandidate) != UNIT_MONSTER || hUnit == hCandidate)
		return NULL;
	if (!StatsUnitsTestSameAlignment(hUnit, hCandidate) || StatsUnitGetAlignment(hCandidate) == 2 || !UnitReadFlag0(hCandidate, 2)
		|| StatsUnitTestStateGroupC(hCandidate))
		return NULL;
	ptRaise = &ptFind->tRaisable;
	ptMonStats = MonStatsGetRec(UnitGetClass(hCandidate));
	if (ptRaise->bUndead)
	{
		if (!MonsterRegionUnitIsUndead(hCandidate))
			return NULL;
	}
	else if (!(ptMonStats->abFlags[MONSTATS_FLAG_lUndead >> 3] & gdwBitMasks[MONSTATS_FLAG_lUndead & 7]))
		return NULL;
	if (!ptRaise->bUniques && MonsterUniqueTestFlags(hCandidate, MONUNIQUE_UNIQUE))
		return NULL;
	if (AiSquareDistance(hUnit, hCandidate) > ptRaise->nMax)
		return NULL;
	ptRaise->nInRange++;
	if (UnitGetMode(hCandidate) == MONMODE_DEAD && !StatsUnitTestStateGroupB(hCandidate))
	{
		ptRaise->nUsable++;
		ptRaise->hDead = hCandidate;
		return NULL;
	}
	if (AiUnitIsHurt(hCandidate) && UnitGetMode(hCandidate))
	{
		ptRaise->nUsable++;
		ptRaise->hHurt = hCandidate;
	}
	return NULL;
}

extern void AiLeaveGround(GAME *ptGame, UNIT *hUnit);
__inline void AiLeaveGround(GAME *ptGame, UNIT *hUnit)
{
	CollisnClearPoint(UnitGetPathRoom(hUnit), UnitReadX(hUnit), UnitReadY(hUnit), 4096);
	CollisnClearPoint(UnitGetPathRoom(hUnit), UnitReadX(hUnit), UnitReadY(hUnit), 256);
	PathSetCollisionPatternByUnit(hUnit, 5);
	PathSetCollisionTestMask(hUnit->ptPath, 0);
	AiThinkIn(ptGame, hUnit, 12);
}

__inline void AiSubmerge(GAME *ptGame, UNIT *hUnit)
{
	UnitClearFlag0(hUnit, 12);
	MonsterSetUnitFlags(hUnit, 2, FALSE);
	AiLeaveGround(ptGame, hUnit);
}

__inline BOOL AiLand(GAME *ptGame, UNIT *hUnit, UNIT *hTo, AIGENERAL *ptAi)
{
	if (AiSurface(ptGame, hUnit))
	{
		AiMoveToDistance(ptGame, hUnit, hTo, MONMODE_SKILL2, 2, 3);
		AiThinkIn(ptGame, hUnit, 12);
		ptAi->anParam[0] = -1;
		return TRUE;
	}
	return FALSE;
}

__inline int AiSpread(int nPos, int nRange, D2SEED *ptSeed)
{
	return nPos - nRange + SeedRoll(ptSeed, nRange * 2);
}

__inline BOOL AiFindSpot(UNIT *hNear, UNIT *hUnit, COLPOINT *ptPoint)
{
	return CollisnFindSpawnPointNear(UnitGetPathRoom(hNear), ptPoint, UnitGetSizeX(hUnit), 65535, 1) != NULL;
}

void __fastcall AiMonVulture(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	UNIT *hTarget;
	int nDist;
	BOOL bInReach;
	MONSTATS *ptMonStats;
	AIGENERAL *ptAi;
	int nTurns;
	BOOL bFar;
	AIFINDRECORD tFind;
	D2SEED *ptSeed;

	nDist = ptParms->nDist;
	bInReach = ptParms->fTargetInReach;
	hTarget = ptParms->hTarget;
	ptSeed = &hUnit->tSeed;
	ptMonStats = ptParms->ptMonStats;
	ptAi = ptParms->ptAi;
	nTurns = ptAi->anParam[0];
	if (hTarget == NULL)
	{
		if (nTurns < 1)
		{
			AiThinkIn(ptGame, hUnit, 12);
			return;
		}
		if (AiLand(ptGame, hUnit, hUnit, ptAi))
			return;
	}
	bFar = AiSquareDistance(hUnit, hTarget) > 144;
	if (hTarget != NULL && UnitGetPathRoom(hTarget) != UnitGetPathRoom(hUnit) && bFar)
	{
		if (nTurns >= 1)
		{
			if (AiLand(ptGame, hUnit, hUnit, ptAi))
				return;
		}
		else
		{
			AiWalkToDistance(ptGame, hUnit, hTarget, 9, 0);
			return;
		}
	}
	if (!nTurns && AiGetOwner(hUnit) == NULL && hTarget != NULL && bFar && SeedRoll(ptSeed, 100) < 60)
	{
		AiSubmerge(ptGame, hUnit);
		ptAi->anParam[0] = (SeedStep(ptSeed) & 7) + 24;
		AiMoveToDistance(ptGame, hUnit, hTarget, MONMODE_SKILL1, 8, 8);
		AiThinkIn(ptGame, hUnit, 12);
		return;
	}
	tFind.tFeeble.hUnit = NULL;
	tFind.tFeeble.nDist = 121;
	tFind.tFeeble.nPercent = ptMonStats->aip3[ptGame->bDifficultyLevel];
	AiFind(ptGame, hUnit, &tFind, AiFindFeebleFn, 1);
	if (nTurns > 1)
	{
		if (tFind.tFeeble.hUnit != NULL)
			goto down;
		if (nDist < 6 && SeedRoll(ptSeed, 100) < 15)
		{
		down:
			ptAi->anParam[0] = 1;
			nTurns = 1;
			goto land;
		}
		else
		{
			int nUnitX;
			int nUnitY;
			int nRange;
			int nX;
			int nY;
			int nMin;

			AiSubmerge(ptGame, hUnit);
			nUnitX = UnitReadX(hUnit);
			nUnitY = UnitReadY(hUnit);
			if (ptAi->anParam[1] && ptAi->anParam[2] && (DWORD)AiThinkPointDistance(hUnit, ptAi->anParam[1], ptAi->anParam[2]) > 1)
			{
				COLPOINT tPoint;

				tPoint.nX = ptAi->anParam[1];
				tPoint.nY = ptAi->anParam[2];
				if (hTarget != NULL && AiFindSpot(hTarget, hUnit, &tPoint))
				{
					ptAi->anParam[1] = tPoint.nX;
					ptAi->anParam[2] = tPoint.nY;
				}
				else if (AiFindSpot(hUnit, hUnit, &tPoint))
				{
					ptAi->anParam[1] = tPoint.nX;
					ptAi->anParam[2] = tPoint.nY;
				}
				ptAi->anParam[0]--;
				AiSetVelocity(hUnit, 7, 0, 0);
				AiSetModeToPoint(ptGame, hUnit, ptAi->anParam[1], ptAi->anParam[2], MONMODE_SKILL1);
				AiThinkIn(ptGame, hUnit, 12);
				return;
			}
			nRange = nTurns + 8;
			nX = AiSpread(UnitReadX(hTarget), nRange, ptSeed);
			nY = AiSpread(UnitReadY(hTarget), nRange, ptSeed);
			nMin = nRange << 1;
			if (nMin < 12)
				nMin = 12;
			else if (nMin > 36)
				nMin = 36;
			while (AiThinkPointDistance(hUnit, nX, nY) < nMin)
			{
				if (nX < nUnitX)
					nX--;
				else if (nX > nUnitX)
					nX++;
				if (nY < nUnitY)
					nY--;
				else if (nY > nUnitY)
					nY++;
				if (nX == nUnitX && nY == nUnitY)
				{
					nX++;
					nY++;
				}
			}
			ptAi->anParam[1] = nX;
			ptAi->anParam[2] = nY;
			AiSetVelocity(hUnit, 1, 0, 0);
			AiSetModeToPoint(ptGame, hUnit, nX, nY, MONMODE_SKILL1);
			AiThinkIn(ptGame, hUnit, 12);
			ptAi->anParam[0]--;
			return;
		}
	}
	else if (nTurns >= 1)
	{
	land:
		if (AiLand(ptGame, hUnit, hTarget, ptAi))
			return;
		ptAi->anParam[0] = 8;
		AiThinkIn(ptGame, hUnit, 12);
	}
	if (bInReach)
	{
		if (SeedRoll(ptSeed, 100) < ptMonStats->aip1[ptGame->bDifficultyLevel])
		{
			AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hTarget);
			return;
		}
		AiThinkIn(ptGame, hUnit, ptMonStats->aip2[ptGame->bDifficultyLevel]);
		return;
	}
	if (nTurns != -1 && SeedRoll(ptSeed, 100) >= ptMonStats->aip5[ptGame->bDifficultyLevel])
	{
		AiThinkIn(ptGame, hUnit, ptMonStats->aip2[ptGame->bDifficultyLevel]);
		return;
	}
	if (SeedRoll(ptSeed, 100) < ptMonStats->aip4[ptGame->bDifficultyLevel])
		AiWalkToTargetFast(ptGame, hUnit, hTarget, 6, FALSE);
	else
		AiWalkToDistance(ptGame, hUnit, hTarget, 9, 0);
	ptAi->anParam[0] = 0;
	AiThinkIn(ptGame, hUnit, 12);
}

BOOL __fastcall AiSurface(GAME *ptGame, UNIT *hUnit)
{
	UnitSetFlag0(hUnit, 14);
	if (PathGetCollisionPatternByUnit(hUnit) != 1)
	{
		if (!SUnitMoveToRoom(ptGame, hUnit, UnitGetPathRoom(hUnit), UnitReadX(hUnit), UnitReadY(hUnit), FALSE, FALSE))
			return FALSE;
		CollisnSetPattern(UnitGetPathRoom(hUnit), UnitReadX(hUnit), UnitReadY(hUnit), 1, 256);
		PathSetCollisionPatternByUnit(hUnit, 1);
		PathSetCollisionTestMask(hUnit->ptPath, 15361);
		AiThinkIn(ptGame, hUnit, 12);
		return TRUE;
	}
	return FALSE;
}

UNIT * __fastcall AiFindFeebleFn(GAME *ptGame, UNIT *hUnit, UNIT *hCandidate, AIFINDRECORD *ptFind)
{
	AIFINDFEEBLE *ptFeeble;
	int nDist;
	int nLife;

	if (hCandidate != NULL && (UnitGetType(hCandidate) == UNIT_MONSTER || UnitGetType(hCandidate) == UNIT_PLAYER) && hUnit != hCandidate && !MonsterUnitTestFieldC(hCandidate))
	{
		nDist = AiSquareDistance(hUnit, hCandidate);
		ptFeeble = &ptFind->tFeeble;
		if (nDist > ptFeeble->nDist)
			return NULL;
		{
			nLife = StatsUnitGetValue(hCandidate, STATS_HITPOINTS, 0);
			if (nLife <= StatsUnitCalcMaxHp(hCandidate) / 100 * ptFeeble->nPercent)
			{
				ptFeeble->hUnit = hCandidate;
				ptFeeble->nDist = nDist;
			}
		}
	}
	return NULL;
}

void __fastcall AiMonMosquito(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	UNIT *hTarget;
	MONSTATS *ptMonStats;
	AIGENERAL *ptAi;
	D2SEED *ptSeed;

	ptSeed = &hUnit->tSeed;
	hTarget = ptParms->hTarget;
	ptMonStats = ptParms->ptMonStats;
	ptAi = ptParms->ptAi;
	if (ptParms->fTargetInReach)
	{
		if (SeedRoll(ptSeed, 100) < ptMonStats->aip3[ptGame->bDifficultyLevel] || !ptAi->anParam[1])
		{
			ptAi->anParam[1]++;
			if (ptMonStats->Skill[0] >= 0 && SeedRoll(ptSeed, 100) < ptMonStats->aip4[ptGame->bDifficultyLevel])
			{
				AiUseSkillInMode(ptGame, hUnit, ptMonStats->Skmode[0], ptMonStats->Skill[0], hTarget, 0, 0);
				return;
			}
			AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hTarget);
			return;
		}
		if (SeedRoll(ptSeed, 100) > 20)
		{
			AiStand(ptGame, hUnit, 15);
			return;
		}
		ptAi->anParam[0] = 2;
		ptAi->anParam[1] = 0;
	}
	if (!ptAi->anParam[0])
	{
		AiSetVelocity(hUnit, 13, 100, 0);
		AiWalkToTarget(ptGame, hUnit, hTarget, 0);
		return;
	}
	if (ptAi->anParam[0] == 1)
	{
		AiSetVelocity(hUnit, 0, 50, 0);
		AiStepAside(ptGame, hUnit, 4);
		ptAi->anParam[1]++;
		if (ptAi->anParam[1] > ptMonStats->aip5[ptGame->bDifficultyLevel])
		{
			ptAi->anParam[0] = 0;
			ptAi->anParam[1] = 0;
		}
		return;
	}
	if (ptAi->anParam[0] == 2)
	{
		AiSetVelocity(hUnit, 2, 100, 0);
		AiWalkAway(ptGame, hUnit, hTarget, 10, TRUE);
		ptAi->anParam[0] = 1;
		ptAi->anParam[1] = 0;
		return;
	}
	ptAi->anParam[0] = 0;
	ptAi->anParam[1] = 0;
	AiStand(ptGame, hUnit, 10);
}

void __fastcall AiMonWillOWisp(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	BOOL bInReach = ptParms->fTargetInReach;
	UNIT *hTarget = ptParms->hTarget;
	MONSTATS *ptMonStats = ptParms->ptMonStats;
	AIGENERAL *ptAi = ptParms->ptAi;
	int aaanGo6[7][4][2] = {
		{ { -10, -3 }, { 1, -5 }, { 6, 0 }, { 4, 10 } },
		{ { -9, -2 }, { -6, -11 }, { -2, -5 }, { 6, 1 } },
		{ { 0, 13 }, { -12, 0 }, { 7, 5 }, { -3, -11 } },
		{ { -15, -3 }, { -6, -3 }, { -4, -5 }, { -6, -13 } },
		{ { -12, -2 }, { -6, 2 }, { -5, 5 }, { 1, 11 } },
		{ { -13, -6 }, { -8, -11 }, { -7, 0 }, { 1, 8 } },
		{ { -5, -8 }, { -8, 1 }, { 1, -6 }, { 6, 9 } },
	};
	int aaanCast6[7][4][2] = {
		{ { 1, -5 }, { 6, 0 }, { 4, 10 }, { -10, -3 } },
		{ { 1, 8 }, { -9, -2 }, { -5, 4 }, { 1, 8 } },
		{ { -12, 0 }, { 7, 5 }, { -3, -11 }, { 11, -2 } },
		{ { 7, 9 }, { -15, -3 }, { -6, -13 }, { 9, 7 } },
		{ { -5, -7 }, { -5, -7 }, { 9, 0 }, { -12, -2 } },
		{ { -8, -11 }, { -2, -6 }, { -2, -6 }, { -13, -6 } },
		{ { -8, 1 }, { 1, -6 }, { 6, 9 }, { 0, 0 } },
	};
	int aanGo5[5][2] = {
		{ -5, -5 }, { 3, -5 }, { 6, 3 }, { 3, 6 }, { -5, 3 },
	};
	int aanCast5[5][2] = {
		{ 6, 3 }, { 3, 6 }, { -5, 3 }, { -5, -5 }, { 3, -5 },
	};

	if (hTarget != NULL && ptGame->nFrame > ptAi->anParam[2] && AiSquareDistance(hUnit, hTarget) < 1024 && ptAi->anParam[0] < 4
		&& SeedRoll(&hUnit->tSeed, 1000) <= ptGame->bDifficultyLevel + 2)
		ptAi->anParam[0] = 4;
	if (ptAi->anParam[0] == 4)
	{
		GAMEROOM *hRoom;
		int i;
		UNITFINDDATA tFind;
		UNITFINDARGS tArgs;
		int nX;
		int nY;

		hRoom = UnitGetPathRoom(hUnit);
		nX = UnitReadX(hUnit);
		nY = UnitReadY(hUnit);
		memset(&tArgs, 0, sizeof(tArgs));
		tArgs.nX = nX;
		tArgs.nY = nY;
		tArgs.dwFlags = 1411;
		tArgs.nDistance = 32;
		UnitFindsInit(ptGame->pMemPool, &tFind, hRoom, nX, nY, 32, (DWORD)AiIsWisp, &tArgs);
		UnitFindsFindUnits(&tFind);
		if (tFind.nNumUnits == 4)
		{
			for (i = 0; i < 4; i++)
			{
				AiSetParam(tFind.phUnitsArray[i], 1, 6);
				AiSetParam(tFind.phUnitsArray[i], 2, 0);
				AiSetParam(tFind.phUnitsArray[i], 3, i + 1);
				AiStand(ptGame, tFind.phUnitsArray[i], 337 - ptGame->nFrame % 337);
			}
			AiStand(ptGame, hUnit, 337 - ptGame->nFrame % 337);
			UnitFindsFreeArray(&tFind);
			return;
		}
		if (tFind.nNumUnits == 5)
		{
			for (i = 0; i < 5; i++)
			{
				AiSetParam(tFind.phUnitsArray[i], 1, 5);
				AiSetParam(tFind.phUnitsArray[i], 2, 0);
				AiSetParam(tFind.phUnitsArray[i], 3, i + 1);
				AiStand(ptGame, tFind.phUnitsArray[i], 337 - ptGame->nFrame % 337);
			}
			AiStand(ptGame, hUnit, 337 - ptGame->nFrame % 337);
			UnitFindsFreeArray(&tFind);
			return;
		}
		ptAi->anParam[0] = 2;
		AiStand(ptGame, hUnit, 8);
		UnitFindsFreeArray(&tFind);
		return;
	}
	if (ptAi->anParam[0] >= 6)
	{
		int nX;
		int nY;
		int nCastX;
		int nCastY;

		if (ptAi->anParam[2] > 4)
		{
			ptAi->anParam[0] = 2;
			AiStand(ptGame, hUnit, 8);
			return;
		}
		nX = UnitReadX(hTarget) + aaanGo6[ptAi->anParam[0] - 6][ptAi->anParam[2] - 1][0];
		nY = UnitReadY(hTarget) + aaanGo6[ptAi->anParam[0] - 6][ptAi->anParam[2] - 1][1];
		if ((DWORD)AiThinkPointDistance(hUnit, nX, nY) > 3)
		{
			if (SeedRoll(&hUnit->tSeed, 100) < 34)
			{
				AiStepAside(ptGame, hUnit, 4);
				return;
			}
			AiSetModeToPointPathZero(ptGame, hUnit, nX, nY, MONMODE_WALK);
			return;
		}
		if (ptGame->nFrame % 67)
		{
			AiStand(ptGame, hUnit, 67 - ptGame->nFrame % 67);
			return;
		}
		if (ptAi->anParam[1] < 3)
		{
			if (!aaanCast6[ptAi->anParam[0] - 6][ptAi->anParam[2] - 1][0] && !aaanCast6[ptAi->anParam[0] - 6][ptAi->anParam[2] - 1][1])
			{
				ptAi->anParam[1]++;
				AiStand(ptGame, hUnit, 67 - ptGame->nFrame % 67);
				return;
			}
			nCastX = UnitReadX(hTarget) + aaanCast6[ptAi->anParam[0] - 6][ptAi->anParam[2] - 1][0];
			nCastY = UnitReadY(hTarget) + aaanCast6[ptAi->anParam[0] - 6][ptAi->anParam[2] - 1][1];
			AiSetModeAtPoint(ptGame, hUnit, MONMODE_CAST, nCastX, nCastY);
			ptAi->anParam[1]++;
			return;
		}
		ptAi->anParam[0]++;
		ptAi->anParam[1] = 0;
		if (ptAi->anParam[0] - 6 > 6)
		{
			ptAi->anParam[0] = 2;
			ptAi->anParam[2] = ptGame->nFrame + 1800;
		}
		AiStand(ptGame, hUnit, 337 - ptGame->nFrame % 337);
		if (UnitGetType(hTarget) == UNIT_PLAYER && !SUnitIsDead(hTarget))
		{
			int nEnd;
			void *hStatList;

			nEnd = ptGame->nFrame + 1728000;
			hStatList = StatsAllocList(ptGame->pMemPool, 2, nEnd, UnitGetType(hTarget), UnitGetId(hTarget));
			if (hStatList)
			{
				StatsListSetValueB(hStatList, STATS_ITEM_MAGICBONUS, (ptGame->bDifficultyLevel + 1) * 50, 0);
				StatsSetListEndFrame(hStatList, nEnd);
				EventAdd(ptGame, hTarget, EVENT_STATEEND, nEnd, 0, 0);
				StatsUnitLinkList(hTarget, hStatList, TRUE);
			}
		}
		return;
	}
	if (ptAi->anParam[0] == 5)
	{
		int nX;
		int nY;
		int nCastX;
		int nCastY;

		if (ptAi->anParam[2] > 5)
		{
			ptAi->anParam[0] = 2;
			AiStand(ptGame, hUnit, 8);
			return;
		}
		nX = UnitReadX(hTarget) + aanGo5[ptAi->anParam[2] - 1][0];
		nY = UnitReadY(hTarget) + aanGo5[ptAi->anParam[2] - 1][1];
		if ((DWORD)AiThinkPointDistance(hUnit, nX, nY) > 3)
		{
			if (SeedRoll(&hUnit->tSeed, 100) < 34)
			{
				AiStepAside(ptGame, hUnit, 4);
				return;
			}
			AiSetModeToPointPathZero(ptGame, hUnit, nX, nY, MONMODE_WALK);
			return;
		}
		if (ptGame->nFrame % 67)
		{
			AiStand(ptGame, hUnit, 67 - ptGame->nFrame % 67);
			return;
		}
		if (ptAi->anParam[1] < 3)
		{
			if (!aanCast5[ptAi->anParam[2] - 1][0] && !aanCast5[ptAi->anParam[2] - 1][1])
			{
				ptAi->anParam[1]++;
				AiStand(ptGame, hUnit, 337 - ptGame->nFrame % 337);
			}
			else
			{
				nCastX = UnitReadX(hTarget) + aanCast5[ptAi->anParam[2] - 1][0];
				nCastY = UnitReadY(hTarget) + aanCast5[ptAi->anParam[2] - 1][1];
				AiSetModeAtPoint(ptGame, hUnit, MONMODE_CAST, nCastX, nCastY);
				ptAi->anParam[1]++;
			}
		}
		else
		{
			ptAi->anParam[0] = 2;
			ptAi->anParam[2] = ptGame->nFrame + 1800;
			AiStand(ptGame, hUnit, 337 - ptGame->nFrame % 337);
		}
		return;
	}
	if (ptAi->anParam[0] == 1)
	{
		if (ptAi->anParam[1] <= 0)
		{
			if (bInReach)
			{
				AiSetModeOnTarget(ptGame, hUnit, MONMODE_SKILL1, NULL);
				ptAi->anParam[0] = 3;
				return;
			}
			if (SeedRoll(&hUnit->tSeed, 100) < ptMonStats->aip1[ptGame->bDifficultyLevel])
			{
				AiSetModeOnTarget(ptGame, hUnit, MONMODE_SKILL1, NULL);
				ptAi->anParam[0] = 2;
				return;
			}
		}
		ptAi->anParam[1]--;
		if (SeedRoll(&hUnit->tSeed, 100) < ptMonStats->aip3[ptGame->bDifficultyLevel])
		{
			ptAi->anParam[0] = 1;
			AiWalkToTarget(ptGame, hUnit, hTarget, 0);
			return;
		}
		ptAi->anParam[0] = 1;
		AiStepAside(ptGame, hUnit, 6);
		return;
	}
	if (!bInReach && (ptAi->anParam[0] == 2 || SeedRoll(&hUnit->tSeed, 100) < ptMonStats->aip1[ptGame->bDifficultyLevel]))
	{
		AiSetModeOnTarget(ptGame, hUnit, MONMODE_CAST, hTarget);
		ptAi->anParam[0] = 0;
		return;
	}
	if (bInReach && (ptAi->anParam[0] == 3 || SeedRoll(&hUnit->tSeed, 100) < ptMonStats->aip2[ptGame->bDifficultyLevel]))
	{
		AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hTarget);
		ptAi->anParam[0] = 0;
		return;
	}
	if (SeedRoll(&hUnit->tSeed, 100) < ptMonStats->aip3[ptGame->bDifficultyLevel])
	{
		ptAi->anParam[0] = 1;
		AiWalkToTarget(ptGame, hUnit, hTarget, 0);
		ptAi->anParam[1] = 3;
		return;
	}
	ptAi->anParam[0] = 1;
	AiStepAside(ptGame, hUnit, 4);
	ptAi->anParam[1] = 3;
}

BOOL __fastcall AiIsWisp(UNIT *hUnit, DWORD dwArgs)
{
	if (UnitGetType(hUnit) != UNIT_MONSTER)
		return FALSE;
	if (MonsterUnitTestFieldC(hUnit))
		return FALSE;
	if (MonStatsCheckClass(MonsterGetClassBase(hUnit)) != 118)
		return FALSE;
	return TRUE;
}

void __fastcall AiMonArach(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	UNIT *hTarget;
	int nDist;
	BOOL bInReach;
	MONSTATS *ptMonStats;
	AIGENERAL *ptAi;
	int nLife;
	D2SEED *ptSeed;

	ptSeed = &hUnit->tSeed;
	nDist = ptParms->nDist;
	bInReach = ptParms->fTargetInReach;
	hTarget = ptParms->hTarget;
	ptMonStats = ptParms->ptMonStats;
	ptAi = ptParms->ptAi;
	nLife = UnitCalcLifePercent(hUnit);
	if (ptAi->anParam[0] == 1)
	{
		ptAi->anParam[1] = 0;
		if (nLife > 75)
		{
			ptAi->anParam[0] = 0;
			if (SeedRoll(ptSeed, 100) < ptMonStats->aip3[ptGame->bDifficultyLevel])
			{
				ptAi->anParam[0] = 2;
				AiChargeTarget(ptGame, hUnit, hTarget, 0);
				return;
			}
			AiWalkToTargetFast(ptGame, hUnit, hTarget, 6, FALSE);
			return;
		}
		if (bInReach && ptMonStats->aip1[ptGame->bDifficultyLevel] > 25 && SeedRoll(ptSeed, 100) < ptMonStats->aip1[ptGame->bDifficultyLevel] - 25)
		{
			AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hTarget);
			return;
		}
		if (nDist >= ptMonStats->aip4[ptGame->bDifficultyLevel] && !MonsterTestPrevModeGetHit(hUnit))
		{
			ptAi->anParam[0] = 0;
			AiWalkToTargetFast(ptGame, hUnit, hTarget, 12, FALSE);
			return;
		}
		AiWalkAway(ptGame, hUnit, hTarget, 4, FALSE);
		return;
	}
	if (bInReach)
	{
		ptAi->anParam[0] = 2;
		if (SeedRoll(ptSeed, 100) < ptMonStats->aip1[ptGame->bDifficultyLevel])
		{
			AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hTarget);
			return;
		}
		if (nLife < ptMonStats->aip5[ptGame->bDifficultyLevel])
		{
			ptAi->anParam[0] = 1;
			if (ptMonStats->Skill[0] >= 0 && !StatsGetState(hUnit, 22))
			{
				AiUseSkillInMode(ptGame, hUnit, ptMonStats->Skmode[0], ptMonStats->Skill[0], NULL, 0, 0);
				return;
			}
			AiWalkAway(ptGame, hUnit, hTarget, 8, FALSE);
			return;
		}
		if (SeedRoll(ptSeed, 100) < ptMonStats->aip2[ptGame->bDifficultyLevel])
		{
			AiWalkToTargetFast(ptGame, hUnit, hTarget, 4, FALSE);
			return;
		}
		AiStand(ptGame, hUnit, 15);
		return;
	}
	if (MonsterTestPrevModeGetHit(hUnit) || ptAi->anParam[1] == 1)
	{
		ptAi->anParam[1] = 1;
		AiChargeTarget(ptGame, hUnit, hTarget, 0);
		return;
	}
	ptAi->anParam[2]++;
	if (ptAi->anParam[2] > 20)
		ptAi->anParam[2] = 0;
	ptAi->anParam[1] = 0;
	if (ptAi->anParam[2] == 1 && SeedRoll(ptSeed, 100) < ptMonStats->aip3[ptGame->bDifficultyLevel])
	{
		ptAi->anParam[1] = 1;
		AiChargeTarget(ptGame, hUnit, hTarget, 0);
		return;
	}
	if (SeedRoll(ptSeed, 100) < 20)
	{
		AiStepAside(ptGame, hUnit, 6);
		return;
	}
	AiStand(ptGame, hUnit, 15);
}

void __fastcall AiMonThornHulk(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	UNIT *hTarget;
	MONSTATS *ptMonStats;
	AIGENERAL *ptAi;
	int nEnd;
	D2SEED *ptSeed;

	ptSeed = &hUnit->tSeed;
	hTarget = ptParms->hTarget;
	ptMonStats = ptParms->ptMonStats;
	ptAi = ptParms->ptAi;
	if (ptParms->fTargetInReach == FALSE || hTarget == NULL)
	{
		ptAi->anParam[0] = 0;
		AiChargeTarget(ptGame, hUnit, hTarget, AIMOVE_ALL);
		return;
	}
	if (ptAi->anParam[0] > 0)
	{
		AiUseSkillInMode(ptGame, hUnit, MONMODE_ATTACK2, ptMonStats->Skill[0], hTarget, 0, 0);
		nEnd = EventGetFirstFrame(ptGame, hUnit, 1);
		if (nEnd > ptGame->nFrame)
			AiThinkIn(ptGame, hUnit, nEnd - ptGame->nFrame + ptMonStats->aip5[ptGame->bDifficultyLevel]);
		ptAi->anParam[0]--;
		if (ptAi->anParam[0] <= 0)
			ptAi->anParam[1] = 3;
		return;
	}
	if (SeedRoll(ptSeed, 100) < ptMonStats->aip1[ptGame->bDifficultyLevel])
	{
		if (ptAi->anParam[1] <= 0 && SeedRoll(ptSeed, 100) < ptMonStats->aip4[ptGame->bDifficultyLevel])
		{
			AiUseSkillInMode(ptGame, hUnit, MONMODE_ATTACK2, ptMonStats->Skill[0], hTarget, 0, 0);
			nEnd = EventGetFirstFrame(ptGame, hUnit, 1);
			if (nEnd > ptGame->nFrame)
				AiThinkIn(ptGame, hUnit, nEnd - ptGame->nFrame + ptMonStats->aip5[ptGame->bDifficultyLevel]);
			ptAi->anParam[0] = ptMonStats->aip6[ptGame->bDifficultyLevel];
			return;
		}
		ptAi->anParam[1]--;
		if (SeedRoll(ptSeed, 100) < ptMonStats->aip2[ptGame->bDifficultyLevel])
		{
			AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK2, hTarget);
			return;
		}
		AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hTarget);
		return;
	}
	if (SeedRoll(ptSeed, 100) < ptMonStats->aip3[ptGame->bDifficultyLevel])
	{
		AiWalkToTargetFast(ptGame, hUnit, hTarget, 4, FALSE);
		return;
	}
	AiStand(ptGame, hUnit, 15);
}

void __fastcall AiMonVampire(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	UNIT *hTarget;
	int nDist;
	BOOL bInReach;
	MONSTATS *ptMonStats;
	AIGENERAL *ptAi;
	int fBolts;
	int fWall;
	int fMeteor;
	UNIT *hNear;
	int nNear;
	int nLife;
	D2SEED *ptSeed;

	ptSeed = &hUnit->tSeed;
	nDist = ptParms->nDist;
	bInReach = ptParms->fTargetInReach;
	hTarget = ptParms->hTarget;
	ptMonStats = ptParms->ptMonStats;
	ptAi = ptParms->ptAi;
	fBolts = ptMonStats->aip5[ptGame->bDifficultyLevel] & 1;
	fWall = ptMonStats->aip5[ptGame->bDifficultyLevel] & 2;
	fMeteor = ptMonStats->aip5[ptGame->bDifficultyLevel] & 4;
	if (ptAi->anParam[2] > 0)
		ptAi->anParam[2]--;
	hNear = AiFindTargetInSight(ptGame, hUnit, &nNear, NULL);
	if (MonsterTestPrevModeGetHit(hUnit))
	{
		if (!ptAi->anParam[0])
			ptAi->anParam[0] = 1;
		if (nDist < 30 && nDist > ptAi->anParam[1])
			ptAi->anParam[1] = nDist;
		if (bInReach)
		{
			if (SeedRoll(ptSeed, 100) <= 30 && fBolts)
			{
				if (SeedRoll(ptSeed, 100) < 50)
				{
					AiUseSkillInMode(ptGame, hUnit, ptMonStats->Skmode[0], ptMonStats->Skill[0], hTarget, 0, 0);
					return;
				}
				AiUseSkillInMode(ptGame, hUnit, ptMonStats->Skmode[3], ptMonStats->Skill[3], hTarget, 0, 0);
				return;
			}
			AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hTarget);
			return;
		}
	}
	nLife = UnitCalcLifePercent(hUnit);
	if (ptAi->anParam[0] == 2)
	{
		if (nLife >= 75)
		{
			ptAi->anParam[0] = 1;
			AiWalkToTarget(ptGame, hUnit, hTarget, AIMOVE_ALL);
			return;
		}
		if (nDist < 14 || nDist <= ptAi->anParam[1])
		{
			AiSetVelocity(hUnit, 0, AiRunBonus(ptMonStats), 0);
			if (AiWalkAway(ptGame, hUnit, hTarget, 8, TRUE))
				return;
		}
		if (nDist < ptMonStats->aip3[ptGame->bDifficultyLevel] && SeedRoll(ptSeed, 100) < ptMonStats->aip2[ptGame->bDifficultyLevel])
		{
			if (fWall && ptAi->anParam[2] <= 0 && SeedRoll(ptSeed, 100) < ptMonStats->aip4[ptGame->bDifficultyLevel])
			{
				AiUseSkillInMode(ptGame, hUnit, ptMonStats->Skmode[1], ptMonStats->Skill[1], hTarget, 0, 0);
				ptAi->anParam[2] = 11;
				return;
			}
			if (fMeteor && ptAi->anParam[2] <= 0 && SeedRoll(ptSeed, 100) < ptMonStats->aip4[ptGame->bDifficultyLevel])
			{
				AiUseSkillInMode(ptGame, hUnit, ptMonStats->Skmode[2], ptMonStats->Skill[2], hTarget, 0, 0);
				ptAi->anParam[2] = 11;
				return;
			}
			if (fBolts && hNear != NULL && nNear <= 20)
			{
				if (SeedRoll(ptSeed, 100) < 50)
				{
					AiUseSkillInMode(ptGame, hUnit, ptMonStats->Skmode[0], ptMonStats->Skill[0], hNear, 0, 0);
					return;
				}
				AiUseSkillInMode(ptGame, hUnit, ptMonStats->Skmode[3], ptMonStats->Skill[3], hNear, 0, 0);
				return;
			}
			AiWalkToTargetFast(ptGame, hUnit, hTarget, 4, FALSE);
			return;
		}
		AiStand(ptGame, hUnit, 15);
		return;
	}
	if (nLife < 33)
	{
		ptAi->anParam[0] = 2;
		if (AiWalkAway(ptGame, hUnit, hTarget, 8, FALSE))
			return;
	}
	if (bInReach)
	{
		ptAi->anParam[0] = 1;
		if (SeedRoll(ptSeed, 100) < ptMonStats->aip1[ptGame->bDifficultyLevel])
		{
			if (fBolts == FALSE || hNear == NULL || SeedRoll(ptSeed, 100) > 30)
			{
				AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hTarget);
				return;
			}
			if (nNear <= 20)
			{
				if (SeedRoll(ptSeed, 100) < 50)
				{
					AiUseSkillInMode(ptGame, hUnit, ptMonStats->Skmode[0], ptMonStats->Skill[0], hNear, 0, 0);
					return;
				}
				AiUseSkillInMode(ptGame, hUnit, ptMonStats->Skmode[3], ptMonStats->Skill[3], hNear, 0, 0);
				return;
			}
		}
		if (SeedRoll(ptSeed, 100) < 33)
		{
			AiWalkToTargetFast(ptGame, hUnit, hTarget, 4, FALSE);
			return;
		}
		AiStand(ptGame, hUnit, 10);
		return;
	}
	if (nDist < ptMonStats->aip3[ptGame->bDifficultyLevel])
	{
		ptAi->anParam[0] = 1;
		if (SeedRoll(ptSeed, 100) < ptMonStats->aip2[ptGame->bDifficultyLevel])
		{
			if (fWall && ptAi->anParam[2] <= 0 && SeedRoll(ptSeed, 100) < ptMonStats->aip4[ptGame->bDifficultyLevel])
			{
				AiUseSkillInMode(ptGame, hUnit, ptMonStats->Skmode[1], ptMonStats->Skill[1], hTarget, 0, 0);
				ptAi->anParam[2] = 11;
				return;
			}
			if (fMeteor && ptAi->anParam[2] <= 0 && SeedRoll(ptSeed, 100) < ptMonStats->aip4[ptGame->bDifficultyLevel])
			{
				AiUseSkillInMode(ptGame, hUnit, ptMonStats->Skmode[2], ptMonStats->Skill[2], hTarget, 0, 0);
				ptAi->anParam[2] = 11;
				return;
			}
			if (fBolts && hNear != NULL && nNear <= 20)
			{
				if (SeedRoll(ptSeed, 100) < 75)
				{
					if (SeedRoll(ptSeed, 100) < 50)
					{
						AiUseSkillInMode(ptGame, hUnit, ptMonStats->Skmode[0], ptMonStats->Skill[0], hNear, 0, 0);
						return;
					}
					AiUseSkillInMode(ptGame, hUnit, ptMonStats->Skmode[3], ptMonStats->Skill[3], hNear, 0, 0);
					return;
				}
				AiWalkToTargetFast(ptGame, hUnit, hTarget, 4, FALSE);
				return;
			}
			AiWalkToTarget(ptGame, hUnit, hTarget, AIMOVE_ALL);
			return;
		}
		if (nDist > 20)
		{
			AiWalkToTarget(ptGame, hUnit, hTarget, AIMOVE_ALL);
			return;
		}
		if (nDist < 9 && SeedRoll(ptSeed, 100) < 50)
		{
			AiWalkAway(ptGame, hUnit, hTarget, 8, FALSE);
			return;
		}
		if (SeedRoll(ptSeed, 100) < 50)
		{
			AiWalkToTargetFast(ptGame, hUnit, hTarget, 4, FALSE);
			return;
		}
		AiStand(ptGame, hUnit, 10);
		return;
	}
	if (ptAi->anParam[0] == 1)
	{
		AiWalkToTarget(ptGame, hUnit, hTarget, AIMOVE_ALL);
		return;
	}
	AiStand(ptGame, hUnit, 15);
}

void __fastcall AiMonBatDemonEnd(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	AIGENERAL *ptAi;

	ptAi = ptParms->ptAi;
	if (UnitGetMode(hUnit) == MONMODE_SKILL4)
	{
		ptAi->anParam[0] = 1;
		AiThinkIn(ptGame, hUnit, 1);
		return;
	}
	if (ptAi->anParam[0] == 4)
	{
		ptAi->anParam[0] = 1;
		AiSetModeOnTarget(ptGame, hUnit, MONMODE_SKILL3, NULL);
		return;
	}
	AiThinkSet(ptGame, hUnit, ptAi, ptAi->nThinkKind);
	AiStand(ptGame, hUnit, 1);
}

void __fastcall AiMonBatDemon(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	UNIT *hTarget;
	int nDist;
	BOOL bInReach;
	MONSTATS *ptMonStats;
	AIGENERAL *ptAi;
	int nLife;
	int nRegen;
	D2SEED *ptSeed;

	ptSeed = &hUnit->tSeed;
	nDist = ptParms->nDist;
	bInReach = ptParms->fTargetInReach;
	hTarget = ptParms->hTarget;
	ptMonStats = ptParms->ptMonStats;
	ptAi = ptParms->ptAi;
	nLife = UnitCalcLifePercent(hUnit);
	if (!ptAi->anParam[0] || ptAi->anParam[0] == 4)
	{
		AiSetModeOnTarget(ptGame, hUnit, MONMODE_SKILL3, NULL);
		AiThinkIn(ptGame, hUnit, 8);
		ptAi->anParam[0] = 1;
		ptAi->anParam[1] = 0;
		nRegen = StatsUnitGetValue(hUnit, STATS_HPREGEN, 0);
		if (nRegen)
		{
			ptAi->anParam[2] = nRegen * ptMonStats->aip5[ptGame->bDifficultyLevel] / 8;
			StatsUnitSetValue(hUnit, STATS_HPREGEN, nRegen + ptAi->anParam[2], 0);
			return;
		}
		ptAi->anParam[2] = 0;
		return;
	}
	if (ptAi->anParam[0] == 1)
	{
		if (ptAi->anParam[1] > 1 && (bInReach || nDist < 7 || MonsterTestPrevModeGetHit(hUnit) || (nDist < 14 && nLife > 50)))
		{
			if (ptAi->anParam[2])
			{
				nRegen = StatsUnitGetValue(hUnit, STATS_HPREGEN, 0);
				StatsUnitSetValue(hUnit, STATS_HPREGEN, nRegen - ptAi->anParam[2], 0);
			}
			AiSetModeOnTarget(ptGame, hUnit, MONMODE_SKILL2, NULL);
			AiThinkIn(ptGame, hUnit, 6);
			ptAi->anParam[0] = 3;
			return;
		}
		AiSetModeOnTarget(ptGame, hUnit, MONMODE_SKILL4, NULL);
		if (!ptAi->anParam[1])
			AiThinkIn(ptGame, hUnit, 10);
		else
			AiThinkIn(ptGame, hUnit, 15);
		ptAi->anParam[1]++;
		return;
	}
	if (ptAi->anParam[0] == 2)
	{
		if (nLife < ptMonStats->aip1[ptGame->bDifficultyLevel] && AiWalkAway(ptGame, hUnit, hTarget, 15, FALSE))
		{
			ptAi->anParam[0] = 4;
			return;
		}
		if (SeedRoll(ptSeed, 100) < 33)
		{
			AiWalkToTarget(ptGame, hUnit, hTarget, 0);
			ptAi->anParam[0] = 3;
			return;
		}
		if (SeedRoll(ptSeed, 100) < 15)
		{
			AiStepAside(ptGame, hUnit, 6);
			return;
		}
		AiStand(ptGame, hUnit, 10);
		return;
	}
	if (ptAi->anParam[0] == 3)
	{
		if (nLife < ptMonStats->aip1[ptGame->bDifficultyLevel] && AiWalkAway(ptGame, hUnit, hTarget, 15, FALSE))
		{
			ptAi->anParam[0] = 4;
			return;
		}
		if (!bInReach)
		{
			AiWalkToTarget(ptGame, hUnit, hTarget, 0);
			return;
		}
		if (ptAi->anParam[1] > 0)
		{
			AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK2, hTarget);
			ptAi->anParam[1] = 0;
			return;
		}
		if (MonsterTestPrevModeGetHit(hUnit) && SeedRoll(ptSeed, 100) < ptMonStats->aip2[ptGame->bDifficultyLevel]
			&& AiWalkAway(ptGame, hUnit, hTarget, 12, FALSE))
		{
			ptAi->anParam[0] = 2;
			return;
		}
		if (SeedRoll(ptSeed, 100) < ptMonStats->aip3[ptGame->bDifficultyLevel])
		{
			if (SeedRoll(ptSeed, 100) < ptMonStats->aip4[ptGame->bDifficultyLevel])
			{
				AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK2, hTarget);
				return;
			}
			AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hTarget);
			return;
		}
		AiStand(ptGame, hUnit, 10);
		return;
	}
	if (nDist < 15)
	{
		AiWalkToTarget(ptGame, hUnit, hTarget, 0);
		ptAi->anParam[0] = 3;
		return;
	}
	ptAi->anParam[0] = 4;
	AiStand(ptGame, hUnit, 15);
}

void __fastcall AiMonFetish(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	UNIT *hTarget;
	int nDist;
	BOOL bInReach;
	MONSTATS *ptMonStats;
	AIGENERAL *ptAi;
	AICOMMAND *ptCommand;
	UNIT *hOther;
	int nLife;
	D2SEED *ptSeed;

	ptSeed = &hUnit->tSeed;
	nDist = ptParms->nDist;
	bInReach = ptParms->fTargetInReach;
	hTarget = ptParms->hTarget;
	ptMonStats = ptParms->ptMonStats;
	ptAi = ptParms->ptAi;
	ptCommand = AiGetCommand(hUnit);
	if (ptCommand != NULL)
	{
		if (ptCommand->nCommand == 1)
		{
			hOther = SUnitFind(ptGame, ptCommand->nArg2, ptCommand->nArg1);
			if (hOther != NULL)
			{
				ptAi->anParam[0] = 0;
				ptAi->anParam[1] = 0;
				AiSetVelocity(hUnit, 13, 50, 0);
				AiWalkToTarget(ptGame, hUnit, hOther, 0);
				AiPopCommand(ptGame, hUnit);
				return;
			}
		}
		if (ptCommand->nCommand == 14)
		{
			hOther = SUnitFind(ptGame, ptCommand->nArg2, ptCommand->nArg1);
			if (hOther != NULL)
			{
				ptAi->anParam[0] = 0;
				ptAi->anParam[1] = 0;
				AiSetVelocity(hUnit, 13, 50, 0);
				AiWalkToTarget(ptGame, hUnit, hOther, 0);
				AiPopCommand(ptGame, hUnit);
				return;
			}
		}
		AiPopCommand(ptGame, hUnit);
	}
	nLife = UnitCalcLifePercent(hTarget);
	switch (ptAi->anParam[0])
	{
		case 0:
			if (bInReach)
			{
				ptAi->anParam[0] = 1;
				ptAi->anParam[1] = 0;
				if (SeedRoll(ptSeed, 100) < ptMonStats->aip1[ptGame->bDifficultyLevel])
				{
					AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hTarget);
					return;
				}
				AiStand(ptGame, hUnit, ptMonStats->aip2[ptGame->bDifficultyLevel]);
				return;
			}
			AiSetVelocity(hUnit, 13, 50, 0);
			AiWalkToTarget(ptGame, hUnit, hTarget, AIMOVE_ALL);
			return;
		case 1:
			ptAi->anParam[1]++;
			if (ptAi->anParam[1] > ptMonStats->aip3[ptGame->bDifficultyLevel] && nLife > ptMonStats->aip4[ptGame->bDifficultyLevel])
			{
				ptAi->anParam[0] = 2;
				ptAi->anParam[1] = 0;
				AiSetVelocity(hUnit, 2, 50, 0);
				AiWalkAway(ptGame, hUnit, hTarget, 14, TRUE);
				return;
			}
			if (bInReach)
			{
				if (SeedRoll(ptSeed, 100) < ptMonStats->aip1[ptGame->bDifficultyLevel])
				{
					AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hTarget);
					return;
				}
				AiStand(ptGame, hUnit, ptMonStats->aip2[ptGame->bDifficultyLevel]);
				return;
			}
			AiSetVelocity(hUnit, 13, 50, 0);
			AiWalkToTarget(ptGame, hUnit, hTarget, AIMOVE_ALL);
			return;
		case 2:
			if (nDist > 12)
			{
				ptAi->anParam[1]++;
				if (ptAi->anParam[1] > 1)
				{
					ptAi->anParam[0] = 0;
					ptAi->anParam[1] = 0;
				}
				if (SeedRoll(ptSeed, 100) < 20)
				{
					AiWalkToTargetFast(ptGame, hUnit, hTarget, 4, FALSE);
					return;
				}
				AiStand(ptGame, hUnit, 10);
				return;
			}
			AiSetVelocity(hUnit, 2, 50, 0);
			if (AiWalkAway(ptGame, hUnit, hTarget, 14, TRUE))
				return;
			ptAi->anParam[0] = 0;
			ptAi->anParam[1] = 0;
			break;
	}
	AiStand(ptGame, hUnit, 10);
}

void __fastcall AiMonHellMeteor(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	MONSTATS *ptMonStats;
	int nX;
	int nY;
	D2SEED *ptSeed;

	ptSeed = &hUnit->tSeed;
	ptMonStats = ptParms->ptMonStats;
	if (ptMonStats->Skill[0] >= 0 && SeedRoll(ptSeed, 100) < ptMonStats->aip1[ptGame->bDifficultyLevel])
	{
		nX = UnitReadX(hUnit) - ptMonStats->aip3[ptGame->bDifficultyLevel] + SeedRoll(ptSeed, ptMonStats->aip3[ptGame->bDifficultyLevel] * 2);
		nY = UnitReadY(hUnit) - ptMonStats->aip3[ptGame->bDifficultyLevel] + SeedRoll(ptSeed, ptMonStats->aip3[ptGame->bDifficultyLevel] * 2);
		AiUseSkillInMode(ptGame, hUnit, ptMonStats->Skmode[0], ptMonStats->Skill[0], NULL, nX, nY);
		return;
	}
	AiStand(ptGame, hUnit, ptMonStats->aip2[ptGame->bDifficultyLevel]);
}

void __fastcall AiMonAndariel(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	UNIT *hTarget;
	MONSTATS *ptMonStats;
	D2SEED *ptSeed;

	ptSeed = &hUnit->tSeed;
	hTarget = ptParms->hTarget;
	ptMonStats = ptParms->ptMonStats;
	if (ptParms->fTargetInReach)
	{
		if (ptMonStats->Skill[0] >= 0 && SeedRoll(ptSeed, 100) < ptMonStats->aip1[ptGame->bDifficultyLevel])
		{
			AiUseSkillInMode(ptGame, hUnit, ptMonStats->Skmode[0], ptMonStats->Skill[0], hTarget, 0, 0);
			return;
		}
		AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hTarget);
		return;
	}
	if (SeedRoll(ptSeed, 100) < ptMonStats->aip2[ptGame->bDifficultyLevel])
	{
		AiStand(ptGame, hUnit, 5);
		return;
	}
	if (SeedRoll(ptSeed, 100) < ptMonStats->aip3[ptGame->bDifficultyLevel])
	{
		if (ptMonStats->Skill[0] >= 0 && SeedRoll(ptSeed, 100) < ptMonStats->aip4[ptGame->bDifficultyLevel])
		{
			AiUseSkillInMode(ptGame, hUnit, ptMonStats->Skmode[0], ptMonStats->Skill[0], hTarget, 0, 0);
			return;
		}
		if (ptMonStats->Skill[1] >= 0)
		{
			AiUseSkillInMode(ptGame, hUnit, ptMonStats->Skmode[1], ptMonStats->Skill[1], hTarget, 0, 0);
			return;
		}
	}
	AiSetVelocity(hUnit, 1, 0, 0);
	AiWalkToTarget(ptGame, hUnit, hTarget, AIMOVE_ALL);
}

void __fastcall AiMonCorruptArcher(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	UNIT *hTarget;
	int nDist;
	BOOL bInReach;
	MONSTATS *ptMonStats;
	UNIT *hNear;
	D2SEED *ptSeed;

	ptSeed = &hUnit->tSeed;
	nDist = ptParms->nDist;
	bInReach = ptParms->fTargetInReach;
	hTarget = ptParms->hTarget;
	ptMonStats = ptParms->ptMonStats;
	hNear = AiFindTargetInSight(ptGame, hUnit, &nDist, NULL);
	if (hNear == NULL)
	{
		if (SeedRoll(ptSeed, 100) < 50)
		{
			AiWalkToTargetFast(ptGame, hUnit, hTarget, 3, FALSE);
			return;
		}
		AiStand(ptGame, hUnit, ptMonStats->aip3[ptGame->bDifficultyLevel]);
		return;
	}
	if (!bInReach && MonsterTestPrevModeGetHit(hUnit))
	{
		AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hNear);
		return;
	}
	if (nDist < 6 && SeedRoll(ptSeed, 100) < ptMonStats->aip4[ptGame->bDifficultyLevel])
	{
		AiSetVelocity(hUnit, 0, 100, 0);
		if (AiRunAway(ptGame, hUnit, hNear, 12, TRUE))
			return;
	}
	if (ptMonStats->aip8[ptGame->bDifficultyLevel] > 0 && nDist > ptMonStats->aip8[ptGame->bDifficultyLevel]
		&& SeedRoll(ptSeed, 100) < ptMonStats->aip1[ptGame->bDifficultyLevel])
	{
		AiSetVelocity(hUnit, 0, 10, 0);
		AiWalkToTargetStep(ptGame, hUnit, hNear, (BYTE)ptMonStats->aip8[ptGame->bDifficultyLevel]);
		return;
	}
	if (nDist > ptMonStats->aip5[ptGame->bDifficultyLevel])
	{
		AiSetVelocity(hUnit, 0, 100, 0);
		AiRunToTargetStep(ptGame, hUnit, hNear, (BYTE)ptMonStats->aip5[ptGame->bDifficultyLevel]);
		return;
	}
	if (SeedRoll(ptSeed, 100) < ptMonStats->aip2[ptGame->bDifficultyLevel])
	{
		if (ptMonStats->Skill[1] >= 0 && SeedRoll(ptSeed, 100) < ptMonStats->aip6[ptGame->bDifficultyLevel])
		{
			AiUseSkillInMode(ptGame, hUnit, ptMonStats->Skmode[1], ptMonStats->Skill[1], hNear, 0, 0);
			return;
		}
		if (ptMonStats->Skill[2] >= 0 && SeedRoll(ptSeed, 100) < ptMonStats->aip7[ptGame->bDifficultyLevel])
		{
			AiUseSkillInMode(ptGame, hUnit, ptMonStats->Skmode[2], ptMonStats->Skill[2], hNear, 0, 0);
			return;
		}
		if (ptMonStats->Skill[0] >= 0)
		{
			AiUseSkillInMode(ptGame, hUnit, ptMonStats->Skmode[0], ptMonStats->Skill[0], hNear, 0, 0);
			return;
		}
		AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hNear);
		return;
	}
	AiStand(ptGame, hUnit, ptMonStats->aip3[ptGame->bDifficultyLevel]);
}

void __fastcall AiMonCorruptLancer(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	UNIT *hTarget;
	BOOL bInReach;
	MONSTATS *ptMonStats;
	AIGENERAL *ptAi;
	D2SEED *ptSeed;

	ptSeed = &hUnit->tSeed;
	hTarget = ptParms->hTarget;
	bInReach = ptParms->fTargetInReach;
	ptMonStats = ptParms->ptMonStats;
	ptAi = ptParms->ptAi;
	if (ptParms->nDist > ptMonStats->aip5[ptGame->bDifficultyLevel])
	{
		PathSetStopDistance(hUnit->ptPath, ptParms->ptMonStats2->MeleeRng);
		AiSetVelocity(hUnit, 13, 100, 0);
		AiRunToTargetStep(ptGame, hUnit, hTarget, ptParms->ptMonStats2->MeleeRng);
		ptAi->anParam[0] = 1;
		return;
	}
	if (bInReach)
	{
		if (!ptAi->anParam[0] && SeedRoll(ptSeed, 100) >= ptMonStats->aip2[ptGame->bDifficultyLevel])
		{
			AiStand(ptGame, hUnit, ptMonStats->aip3[ptGame->bDifficultyLevel]);
			return;
		}
		ptAi->anParam[0] = 0;
		if (ptMonStats->Skill[0] >= 0 && SeedRoll(ptSeed, 100) < ptMonStats->aip6[ptGame->bDifficultyLevel])
		{
			AiUseSkillInMode(ptGame, hUnit, ptMonStats->Skmode[0], ptMonStats->Skill[0], hTarget, 0, 0);
			return;
		}
		if (ptMonStats->Skill[1] >= 0 && SeedRoll(ptSeed, 100) < ptMonStats->aip7[ptGame->bDifficultyLevel])
		{
			AiUseSkillInMode(ptGame, hUnit, ptMonStats->Skmode[1], ptMonStats->Skill[1], hTarget, 0, 0);
			return;
		}
		if (ptMonStats->Skill[2] >= 0 && SeedRoll(ptSeed, 100) < ptMonStats->aip8[ptGame->bDifficultyLevel])
		{
			AiUseSkillInMode(ptGame, hUnit, ptMonStats->Skmode[2], ptMonStats->Skill[2], hTarget, 0, 0);
			return;
		}
		AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hTarget);
		return;
	}
	if (SeedRoll(ptSeed, 100) < ptMonStats->aip1[ptGame->bDifficultyLevel])
	{
		PathSetStopDistance(hUnit->ptPath, ptParms->ptMonStats2->MeleeRng);
		if (SeedRoll(ptSeed, 100) < ptMonStats->aip4[ptGame->bDifficultyLevel])
		{
			AiSetVelocity(hUnit, 13, 100, 0);
			AiRunToTargetStep(ptGame, hUnit, hTarget, ptParms->ptMonStats2->MeleeRng);
			return;
		}
		AiWalkToTargetStep(ptGame, hUnit, hTarget, 3);
		return;
	}
	AiStand(ptGame, hUnit, ptMonStats->aip3[ptGame->bDifficultyLevel]);
}

void __fastcall AiMonSkeletonBow(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	UNIT *hTarget;
	int nDist;
	MONSTATS *ptMonStats;
	UNIT *hNear;
	D2SEED *ptSeed;

	ptSeed = &hUnit->tSeed;
	nDist = ptParms->nDist;
	hTarget = ptParms->hTarget;
	ptMonStats = ptParms->ptMonStats;
	if (MonsterTestPrevModeGetHit(hUnit))
	{
		hNear = AiFindTargetInSight(ptGame, hUnit, &nDist, NULL);
		if (hNear != NULL)
		{
			AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hNear);
			return;
		}
	}
	hNear = AiFindTargetInSight(ptGame, hUnit, &nDist, NULL);
	if (hNear == NULL || nDist >= 20)
	{
		if (SeedRoll(ptSeed, 100) < ptMonStats->aip3[ptGame->bDifficultyLevel])
		{
			AiWalkToDistance(ptGame, hUnit, hTarget, ptMonStats->aip4[ptGame->bDifficultyLevel], ptMonStats->aip5[ptGame->bDifficultyLevel]);
			return;
		}
		AiStand(ptGame, hUnit, 20);
		return;
	}
	if (SeedRoll(ptSeed, 100) < ptMonStats->aip1[ptGame->bDifficultyLevel])
	{
		AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hNear);
		return;
	}
	if (SeedRoll(ptSeed, 100) < 20)
	{
		AiWalkToTargetFast(ptGame, hUnit, hTarget, 3, FALSE);
		return;
	}
	AiStand(ptGame, hUnit, ptMonStats->aip2[ptGame->bDifficultyLevel]);
}

void __fastcall AiMonMaggotLarva(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	UNIT *hTarget;
	MONSTATS *ptMonStats;
	AIGENERAL *ptAi;
	D2SEED *ptSeed;

	ptSeed = &hUnit->tSeed;
	hTarget = ptParms->hTarget;
	ptMonStats = ptParms->ptMonStats;
	ptAi = ptParms->ptAi;
	if (ptParms->fTargetInReach)
	{
		if (!ptAi->anParam[0] && SeedRoll(ptSeed, 100) < ptMonStats->aip1[ptGame->bDifficultyLevel])
		{
			ptAi->anParam[0] = 1;
			AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hTarget);
			return;
		}
		ptAi->anParam[0] = 0;
		AiStand(ptGame, hUnit, ptMonStats->aip2[ptGame->bDifficultyLevel]);
		return;
	}
	ptAi->anParam[0] = 0;
	if (SeedRoll(ptSeed, 100) < ptMonStats->aip3[ptGame->bDifficultyLevel])
	{
		AiWalkToTarget(ptGame, hUnit, hTarget, AIMOVE_MARK);
		return;
	}
	AiStand(ptGame, hUnit, ptMonStats->aip4[ptGame->bDifficultyLevel]);
}

void __fastcall AiMonPinHead(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	UNIT *hTarget;
	MONSTATS *ptMonStats;
	AIGENERAL *ptAi;
	D2SEED *ptSeed;

	ptSeed = &hUnit->tSeed;
	hTarget = ptParms->hTarget;
	ptMonStats = ptParms->ptMonStats;
	ptAi = ptParms->ptAi;
	if (ptParms->fTargetInReach)
	{
		if (ptAi->anParam[0] && SeedRoll(ptSeed, 100) >= ptMonStats->aip1[ptGame->bDifficultyLevel])
		{
			AiStand(ptGame, hUnit, ptMonStats->aip2[ptGame->bDifficultyLevel]);
			return;
		}
		ptAi->anParam[0] = 1;
		if (ptMonStats->Skill[0] >= 0 && SeedRoll(ptSeed, 100) < ptMonStats->aip5[ptGame->bDifficultyLevel])
		{
			AiUseSkillInMode(ptGame, hUnit, ptMonStats->Skmode[0], ptMonStats->Skill[0], hTarget, 0, 0);
			return;
		}
		if (ptMonStats->Skill[1] >= 0 && SeedRoll(ptSeed, 100) < ptMonStats->aip6[ptGame->bDifficultyLevel])
		{
			AiUseSkillInMode(ptGame, hUnit, ptMonStats->Skmode[1], ptMonStats->Skill[1], hTarget, 0, 0);
			return;
		}
		AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hTarget);
		return;
	}
	ptAi->anParam[0] = 0;
	if (SeedRoll(ptSeed, 100) < ptMonStats->aip3[ptGame->bDifficultyLevel])
	{
		AiWalkToTarget(ptGame, hUnit, hTarget, AIMOVE_ALL);
		return;
	}
	AiStand(ptGame, hUnit, ptMonStats->aip4[ptGame->bDifficultyLevel]);
}

void __fastcall AiMonMaggotEgg(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	UNIT *hTarget;
	MONSTATS *ptMonStats;
	AIGENERAL *ptAi;
	D2SEED *ptSeed;

	ptSeed = &hUnit->tSeed;
	hTarget = ptParms->hTarget;
	ptMonStats = ptParms->ptMonStats;
	ptAi = ptParms->ptAi;
	if (ptMonStats->Skill[0] >= 0 && ptAi->anParam[0] != 1 && SeedRoll(ptSeed, 100) < ptMonStats->aip2[ptGame->bDifficultyLevel])
	{
		AiUseSkillInMode(ptGame, hUnit, ptMonStats->Skmode[0], ptMonStats->Skill[0], hTarget, 0, 0);
		AiThinkIn(ptGame, hUnit, ptMonStats->aip1[ptGame->bDifficultyLevel]);
		ptAi->anParam[0] = 1;
		return;
	}
	if (ptAi->anParam[0] == 1)
		SUnitDmgKill(ptGame, hUnit, SUnitGetTarget(ptGame, hUnit), TRUE);
	AiStand(ptGame, hUnit, ptMonStats->aip1[ptGame->bDifficultyLevel]);
}

void __fastcall AiMonNestStart(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	AIGENERAL *ptAi;

	ptAi = ptParms->ptAi;
	ptAi->anParam[0] = ptGame->nFrame;
	ptAi->anParam[1] = 0;
}

void __fastcall AiMonFoulCrowNest(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	UNIT *hTarget;
	MONSTATS *ptMonStats;
	AIGENERAL *ptAi;
	int nPassed;
	D2SEED *ptSeed;

	ptSeed = &hUnit->tSeed;
	hTarget = ptParms->hTarget;
	ptMonStats = ptParms->ptMonStats;
	ptAi = ptParms->ptAi;
	if (ptParms->nDist > 20)
	{
		AiStand(ptGame, hUnit, 25);
		return;
	}
	if (ptAi->anParam[1] >= ptMonStats->aip3[ptGame->bDifficultyLevel])
	{
		UnitSetFlag0(hUnit, UNITFLAG0_NOTREASURE);
		AiSetModeAtPoint(ptGame, hUnit, MONMODE_DEATH, 0, 0);
		return;
	}
	nPassed = ABS(ptGame->nFrame - ptAi->anParam[0]);
	if (ptMonStats->Skill[0] >= 0 && nPassed >= ptMonStats->aip1[ptGame->bDifficultyLevel])
	{
		ptAi->anParam[0] = ptGame->nFrame;
		if (MonsterHasRoom(MonStatsCheckClass(206), UnitGetPathRoom(hUnit), UnitReadX(hUnit), UnitReadY(hUnit), FALSE))
		{
			ptAi->anParam[1]++;
			AiUseSkillInMode(ptGame, hUnit, ptMonStats->Skmode[0], ptMonStats->Skill[0], hTarget, 0, 0);
			return;
		}
	}
	AiStand(ptGame, hUnit, SeedRoll(ptSeed, 10) + 20);
}

void __fastcall AiMonDuriel(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	UNIT *hTarget;
	BOOL bInReach;
	MONSTATS *ptMonStats;
	D2SEED *ptSeed;

	ptSeed = &hUnit->tSeed;
	hTarget = ptParms->hTarget;
	bInReach = ptParms->fTargetInReach;
	ptMonStats = ptParms->ptMonStats;
	if (ptMonStats->Skill[3] >= 0 && !UnitGetRightSkill(hUnit))
	{
		SkillsSetLevel(hUnit, ptMonStats->Skill[3], ptMonStats->aip1[ptGame->bDifficultyLevel], 1);
		SkillsSetCurrent(hUnit, FALSE, ptMonStats->Skill[3], -1);
	}
	if (bInReach)
	{
		if (ptMonStats->Skill[2] >= 0 && SeedRoll(ptSeed, 100) < ptMonStats->aip2[ptGame->bDifficultyLevel])
		{
			AiUseSkillInMode(ptGame, hUnit, ptMonStats->Skmode[2], ptMonStats->Skill[2], hTarget, 0, 0);
			return;
		}
		if (ptMonStats->Skill[1] >= 0 && SeedRoll(ptSeed, 100) < ptMonStats->aip3[ptGame->bDifficultyLevel])
		{
			AiUseSkillInMode(ptGame, hUnit, ptMonStats->Skmode[1], ptMonStats->Skill[1], hTarget, 0, 0);
			return;
		}
		if (SeedRoll(ptSeed, 100) < ptMonStats->aip4[ptGame->bDifficultyLevel])
		{
			AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK2, hTarget);
			return;
		}
		AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hTarget);
		return;
	}
	if (ptMonStats->Skill[0] >= 0 && SeedRoll(ptSeed, 100) < ptMonStats->aip5[ptGame->bDifficultyLevel])
	{
		AiUseSkillInMode(ptGame, hUnit, ptMonStats->Skmode[0], ptMonStats->Skill[0], hTarget, 0, 0);
		return;
	}
	AiSetVelocity(hUnit, 13, 0, 0);
	AiWalkToTarget(ptGame, hUnit, hTarget, AIMOVE_ALL);
}

void __fastcall AiMonSarcophagus(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	UNIT *hTarget;
	MONSTATS *ptMonStats;
	AIGENERAL *ptAi;
	int nPassed;
	D2SEED *ptSeed;

	ptSeed = &hUnit->tSeed;
	hTarget = ptParms->hTarget;
	ptMonStats = ptParms->ptMonStats;
	ptAi = ptParms->ptAi;
	if (ptParms->nDist > 25)
	{
		AiStand(ptGame, hUnit, 25);
		return;
	}
	if (ptAi->anParam[1] > ptMonStats->aip3[ptGame->bDifficultyLevel])
	{
		UnitSetFlag0(hUnit, UNITFLAG0_NOTREASURE);
		AiSetModeAtPoint(ptGame, hUnit, MONMODE_DEATH, 0, 0);
		return;
	}
	nPassed = ABS(ptGame->nFrame - ptAi->anParam[0]);
	if (ptMonStats->Skill[0] >= 0 && nPassed >= ptMonStats->aip1[ptGame->bDifficultyLevel]
		&& MonsterHasRoom(MonStatsCheckClass(228), UnitGetPathRoom(hUnit), UnitReadX(hUnit), UnitReadY(hUnit), FALSE))
	{
		ptAi->anParam[0] = ptGame->nFrame;
		ptAi->anParam[1]++;
		AiUseSkillInMode(ptGame, hUnit, ptMonStats->Skmode[0], ptMonStats->Skill[0], hTarget, 0, 0);
		return;
	}
	AiStand(ptGame, hUnit, SeedRoll(ptSeed, 10) + 20);
}

void __fastcall AiMonElementalBeast(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	UNIT *hTarget;
	int nDist;
	BOOL bInReach;
	MONSTATS *ptMonStats;
	AIGENERAL *ptAi;
	D2SEED *ptSeed;

	ptSeed = &hUnit->tSeed;
	hTarget = ptParms->hTarget;
	nDist = ptParms->nDist;
	bInReach = ptParms->fTargetInReach;
	ptMonStats = ptParms->ptMonStats;
	ptAi = ptParms->ptAi;
	if (ptAi->anParam[0] == 2)
	{
		SUnitDmgKill(ptGame, hUnit, hTarget, TRUE);
		return;
	}
	if (!ptAi->anParam[0] && (nDist < ptMonStats->aip2[ptGame->bDifficultyLevel] || MonsterTestPrevModeGetHit(hUnit)))
	{
		AiSetModeOnTarget(ptGame, hUnit, MONMODE_SKILL1, hTarget);
		ptAi->anParam[0] = 1;
		return;
	}
	if (ptAi->anParam[0] == 1)
	{
		if (!bInReach)
		{
			if (SeedRoll(ptSeed, 100) < ptMonStats->aip1[ptGame->bDifficultyLevel])
			{
				AiWalkToTarget(ptGame, hUnit, hTarget, 0);
				return;
			}
			AiStepAside(ptGame, hUnit, 8);
			return;
		}
		AiSetModeOnTarget(ptGame, hUnit, MONMODE_SKILL1, hTarget);
		EventAdd(ptGame, hUnit, EVENT_MODEFRAME, ptGame->nFrame + 1, 0, 0);
		ptAi->anParam[0] = 2;
		return;
	}
	AiStand(ptGame, hUnit, ptMonStats->aip3[ptGame->bDifficultyLevel]);
}

void __fastcall AiMonFlyingScimitar(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	UNIT *hTarget;
	MONSTATS *ptMonStats;
	D2SEED *ptSeed;

	ptSeed = &hUnit->tSeed;
	hTarget = ptParms->hTarget;
	ptMonStats = ptParms->ptMonStats;
	if (ptParms->fTargetInReach)
	{
		if (SeedRoll(ptSeed, 100) < ptMonStats->aip2[ptGame->bDifficultyLevel])
		{
			AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hTarget);
			return;
		}
		if (SeedRoll(ptSeed, 100) < ptMonStats->aip4[ptGame->bDifficultyLevel])
		{
			AiWalkToTargetFast(ptGame, hUnit, hTarget, 2, FALSE);
			return;
		}
		AiStand(ptGame, hUnit, ptMonStats->aip3[ptGame->bDifficultyLevel]);
		return;
	}
	else
	{
		if (SeedRoll(ptSeed, 100) < ptMonStats->aip1[ptGame->bDifficultyLevel])
		{
			AiWalkToDistance(ptGame, hUnit, hTarget, 8, 1);
			return;
		}
		if (SeedRoll(ptSeed, 100) < ptMonStats->aip1[ptGame->bDifficultyLevel])
		{
			AiWalkToTarget(ptGame, hUnit, hTarget, AIMOVE_ALL);
			return;
		}
	}
	AiStand(ptGame, hUnit, ptMonStats->aip3[ptGame->bDifficultyLevel]);
}

void __fastcall AiMonZakarumZealot(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	UNIT *hTarget;
	BOOL bInReach;
	MONSTATS *ptMonStats;
	AIGENERAL *ptAi;
	int nBonus;
	int nLife;
	int nSpeed;
	UNIT *hLeader;
	DWORD dwOwnerId;
	DWORD dwOwnerType;
	D2SEED *ptSeed;

	ptSeed = &hUnit->tSeed;
	hTarget = ptParms->hTarget;
	bInReach = ptParms->fTargetInReach;
	ptMonStats = ptParms->ptMonStats;
	ptAi = ptParms->ptAi;
	nBonus = 0;
	if (ptMonStats->nVelocity > 0)
	{
		nSpeed = ptMonStats->Run * 100 / ptMonStats->nVelocity - 100;
		if (nSpeed <= 0)
			nSpeed = 0;
		if (nSpeed < 120)
			nBonus = nSpeed;
		else
			nBonus = 120;
	}
	nLife = UnitCalcLifePercent(hUnit);
	hLeader = hTarget;
	if (hTarget != NULL)
	{
		if (UnitGetType(hTarget) == UNIT_MONSTER)
		{
			AiGetOwnerId(hTarget, &dwOwnerId, &dwOwnerType);
			if (dwOwnerType == UNIT_PLAYER)
				hLeader = SUnitFind(ptGame, UNIT_PLAYER, dwOwnerId);
		}
		if (UnitGetType(hLeader) == UNIT_PLAYER && DrlgGetActNum(DungeonRoomGetLevelId(UnitGetPathRoom(hUnit))) == 2)
		{
			void *pRecord = (UnitGetPlrInfo(hLeader))->apQuestRecords[ptGame->bDifficultyLevel];
			if (StepTestGridBit(pRecord, 21, 0))
			{
				AiSetVelocity(hUnit, 0, nBonus, 0);
				if (AiRunAway(ptGame, hUnit, hTarget, 8, TRUE))
					return;
				AiStepAside(ptGame, hUnit, 6);
				return;
			}
		}
	}
	if (MonsterTestPrevModeGetHit(hUnit))
	{
		if (!ptAi->anParam[1] && nLife < ptMonStats->aip3[ptGame->bDifficultyLevel])
		{
			ptAi->anParam[0] = 0;
			AiSetVelocity(hUnit, 0, nBonus, 0);
			if (AiRunAway(ptGame, hUnit, hTarget, 8, TRUE))
				return;
			ptAi->anParam[1] = 5;
		}
		if (CollisnTestPoint(UnitGetPathRoom(hUnit), UnitReadX(hUnit), UnitReadY(hUnit), 64))
		{
			if (bInReach)
			{
				AiWalkToTargetFast(ptGame, hUnit, hTarget, 4, FALSE);
				return;
			}
			AiWalkToTarget(ptGame, hUnit, hTarget, AIMOVE_ALL);
			return;
		}
	}
	if (ptAi->anParam[1])
		ptAi->anParam[1]--;
	if (bInReach)
	{
		if (ptAi->anParam[0] && SeedRoll(ptSeed, 100) >= ptMonStats->aip1[ptGame->bDifficultyLevel])
		{
			ptAi->anParam[0] = 0;
			if (SeedRoll(ptSeed, 100) < 80)
			{
				AiStand(ptGame, hUnit, 10);
				return;
			}
			AiWalkToTargetFast(ptGame, hUnit, hTarget, 4, FALSE);
			return;
		}
		ptAi->anParam[0] = 1;
		if (SeedRoll(ptSeed, 100) < ptMonStats->aip2[ptGame->bDifficultyLevel])
		{
			AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK2, hTarget);
			return;
		}
		AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hTarget);
		return;
	}
	ptAi->anParam[0] = 0;
	if (SeedRoll(ptSeed, 100) < ptMonStats->aip4[ptGame->bDifficultyLevel])
	{
		AiSetVelocity(hUnit, 0, nBonus, 0);
		AiRunToTarget(ptGame, hUnit, hTarget);
		return;
	}
	AiWalkToTarget(ptGame, hUnit, hTarget, AIMOVE_ALL);
}

void __fastcall AiMonZakarumPriest(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	UNIT *hTarget;
	BOOL bInReach;
	MONSTATS *ptMonStats;
	AIGENERAL *ptAi;
	AIFINDRECORD tFind;
	int nLife;
	int nUnitX;
	int nUnitY;
	int nX;
	int nY;
	int nShift;
	D2SEED *ptSeed;

	ptSeed = &hUnit->tSeed;
	bInReach = ptParms->fTargetInReach;
	hTarget = ptParms->hTarget;
	ptMonStats = ptParms->ptMonStats;
	ptAi = ptParms->ptAi;
	nLife = UnitCalcLifePercent(hUnit);
	if (bInReach || MonsterTestPrevModeGetHit(hUnit))
	{
		if (ptMonStats->Skill[2] >= 0 && nLife < 33 && ptGame->nFrame > ptAi->anParam[0])
		{
			nShift = 0;
			ptAi->anParam[0] = ptGame->nFrame + ptMonStats->aip5[ptGame->bDifficultyLevel] * 4;
			nUnitX = UnitReadX(hUnit);
			nUnitY = UnitReadY(hUnit);
			nX = UnitReadX(hTarget);
			nY = UnitReadY(hTarget);
			if (bInReach)
				nShift = 2;
			nX += (nX - nUnitX) << nShift;
			nY += (nY - nUnitY) << nShift;
			if (MonsterCanUseSkill(ptGame, hUnit, ptMonStats->Skill[2], NULL, nX, nY))
			{
				AiUseSkillInMode(ptGame, hUnit, ptMonStats->Skmode[2], ptMonStats->Skill[2], NULL, nX, nY);
				return;
			}
		}
		if (bInReach && SeedRoll(ptSeed, 100) < ptMonStats->aip1[ptGame->bDifficultyLevel])
		{
			AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hTarget);
			return;
		}
	}
	tFind.tZealot.hUnit = NULL;
	tFind.tZealot.nCount = 0;
	tFind.tZealot.nLife = 2147483647;
	tFind.tZealot.nMax = ptMonStats->aip6[ptGame->bDifficultyLevel] * ptMonStats->aip6[ptGame->bDifficultyLevel];
	AiFind(ptGame, hUnit, &tFind, AiFindHurtZealotFn, 1);
	if (ptMonStats->Skill[0] >= 0 && tFind.tZealot.hUnit != NULL && SeedRoll(ptSeed, 100) < 25)
	{
		AiUseSkillInMode(ptGame, hUnit, ptMonStats->Skmode[0], ptMonStats->Skill[0], tFind.tZealot.hUnit, 0, 0);
		return;
	}
	if (UnitLineClear(hUnit, hTarget))
	{
		if (SeedRoll(ptSeed, 100) < ptMonStats->aip4[ptGame->bDifficultyLevel])
		{
			if (ptMonStats->Skill[3] >= 0 && ptGame->nFrame > ptAi->anParam[1] && SeedRoll(ptSeed, 100) < ptMonStats->aip2[ptGame->bDifficultyLevel])
			{
				AiUseSkillInMode(ptGame, hUnit, ptMonStats->Skmode[3], ptMonStats->Skill[3], hTarget, 0, 0);
				ptAi->anParam[1] = ptMonStats->aip5[ptGame->bDifficultyLevel] + ptGame->nFrame;
				return;
			}
			if (ptMonStats->Skill[1] >= 0 && ptGame->nFrame > ptAi->anParam[2] && SeedRoll(ptSeed, 100) < ptMonStats->aip3[ptGame->bDifficultyLevel])
			{
				AiUseSkillInMode(ptGame, hUnit, ptMonStats->Skmode[1], ptMonStats->Skill[1], hTarget, 0, 0);
				ptAi->anParam[2] = ptGame->nFrame + 20;
				return;
			}
		}
	}
	else if (SeedRoll(ptSeed, 100) < ptMonStats->aip1[ptGame->bDifficultyLevel] && ptMonStats->Skill[3] >= 0 && ptGame->nFrame > ptAi->anParam[1]
		&& SeedRoll(ptSeed, 100) < ptMonStats->aip2[ptGame->bDifficultyLevel])
	{
		AiUseSkillInMode(ptGame, hUnit, ptMonStats->Skmode[3], ptMonStats->Skill[3], hTarget, 0, 0);
		ptAi->anParam[1] = ptMonStats->aip5[ptGame->bDifficultyLevel] + ptGame->nFrame;
		return;
	}
	if (SeedRoll(ptSeed, 100) < 30)
	{
		AiWalkToTargetFast(ptGame, hUnit, hTarget, 4, FALSE);
		return;
	}
	AiStand(ptGame, hUnit, 20);
}

UNIT * __fastcall AiFindHurtZealotFn(GAME *ptGame, UNIT *hUnit, UNIT *hCandidate, AIFINDRECORD *ptFind)
{
	AIFINDZEALOT *ptHurt;
	int nLife;

	if (hUnit != hCandidate && UnitGetType(hCandidate) == UNIT_MONSTER && StatsUnitsTestSameAlignment(hUnit, hCandidate)
		&& StatsUnitGetAlignment(hCandidate) != 2 && !MonsterUnitTestFieldC(hCandidate))
	{
		switch (MonStatsCheckClass(MonsterGetClassBase(hCandidate)))
		{
			case 235:
			case 238:
				ptHurt = &ptFind->tZealot;
				if (AiSquareDistance(hUnit, hCandidate) <= ptHurt->nMax)
				{
					nLife = UnitCalcLifePercent(hCandidate);
					if (nLife <= 60)
					{
						if (ptHurt->nLife <= 0)
							ptHurt->nLife = 2147483647;
						ptHurt->nCount++;
						if (nLife < ptHurt->nLife)
							ptHurt->hUnit = hCandidate;
					}
				}
				break;
		}
	}
	return NULL;
}

UNIT *__fastcall AiMephistoPickTarget(GAME *ptGame, UNIT *hUnit, MONSTATS *ptMonStats, UNIT *hTarget)
{
	AIFINDRECORD tFind;
	D2SEED *ptSeed;

	ptSeed = &hUnit->tSeed;
	memset(&tFind, 0, sizeof(tFind));
	tFind.tFoes.nNearDist = 2147483647;
	tFind.tFoes.nWeakLife = 2147483647;
	tFind.tFoes.nToPlayerDist = 2147483647;
	AiFind(ptGame, hUnit, &tFind, AiFindMephistoFoesFn, 1);
	if (tFind.tFoes.hWeak != NULL && SeedRoll(ptSeed, 100) < ptMonStats->aip2[ptGame->bDifficultyLevel])
		return tFind.tFoes.hWeak;
	if (tFind.tFoes.hNearToPlayer != NULL && SeedRoll(ptSeed, 100) < ptMonStats->aip3[ptGame->bDifficultyLevel])
		return tFind.tFoes.hWeak;
	return hTarget;
}

UNIT * __fastcall AiFindMephistoFoesFn(GAME *ptGame, UNIT *hUnit, UNIT *hCandidate, AIFINDRECORD *ptFind)
{
	AIFINDFOES *ptFoes;
	int nDist;
	int nLife;

	if (hUnit != hCandidate && !SUnitIsDead(hCandidate) && hCandidate != NULL && UnitReadFlag0(hCandidate, UNITFLAG0_TARGET) && SUnitIsHostile(ptGame, hUnit, hCandidate))
	{
		nDist = AiSquareDistance(hUnit, hCandidate);
		if (nDist <= 1024)
		{
			ptFoes = &ptFind->tFoes;
			ptFoes->nCount++;
			if (nDist <= 225)
				ptFoes->nClose++;
			if (nDist < ptFoes->nNearDist)
			{
				ptFoes->hNear = hCandidate;
				ptFoes->nNearDist = nDist;
			}
			nLife = StatsUnitGetValue(hCandidate, STATS_HITPOINTS, 0) >> 8;
			if (nLife < ptFoes->nWeakLife)
			{
				ptFoes->hWeak = hCandidate;
				ptFoes->nWeakLife = nLife;
			}
			if (nDist < ptFoes->nToPlayerDist && UnitGetType(hUnit) == UNIT_PLAYER)
			{
				ptFoes->hNearToPlayer = hCandidate;
				ptFoes->nToPlayerDist = nDist;
			}
		}
	}
	return NULL;
}

void __fastcall AiMonMephisto(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	UNIT *hTarget;
	int nDist;
	BOOL bInReach;
	MONSTATS *ptMonStats;
	AIGENERAL *ptAi;
	int nLife;
	int nHurt;
	int nStep;
	int nSkills;
	int nChance;
	int nRoll;
	BOOL bBlocked;
	int i;
	D2SEED *ptSeed;

	ptSeed = &hUnit->tSeed;
	nDist = ptParms->nDist;
	bInReach = ptParms->fTargetInReach;
	hTarget = ptParms->hTarget;
	ptAi = ptParms->ptAi;
	ptMonStats = ptParms->ptMonStats;
	nLife = UnitCalcLifePercent(hUnit);
	nHurt = (100 - nLife) / 5;
	if (nHurt < 0)
		nHurt = 0;
	nStep = ptAi->anParam[2];
	if (bInReach)
	{
		if (SeedRoll(ptSeed, 100) > ptMonStats->aip1[ptGame->bDifficultyLevel])
			nStep = 3;
		else
		{
			nStep = 2;
			ptAi->anParam[0] = SeedRoll(ptSeed, 3) + 3;
		}
	}
	else if (nDist > 20)
		nStep = 4;
	else
	{
		while (!nStep)
		{
			if (nLife <= 20 && nDist < 5 && SeedRoll(ptSeed, 100) < 40)
			{
				nStep = 1;
				break;
			}
			if (SeedRoll(ptSeed, 100) < nHurt + 50)
			{
				nStep = 2;
				ptAi->anParam[0] = SeedRoll(ptSeed, 3) + 3;
				break;
			}
			nStep = 5;
		}
	}
	switch (nStep)
	{
		case 0:
			nStep = 4;
			AiStand(ptGame, hUnit, 5);
			break;
		case 1:
			nStep = 0;
			AiSetVelocity(hUnit, 0, 50, 0);
			if (AiWalkAway(ptGame, hUnit, hTarget, 8, TRUE))
				break;
			if (bInReach)
			{
				AiUseSkillInMode(ptGame, hUnit, ptMonStats->Skmode[2], ptMonStats->Skill[2], hTarget, 0, 0);
				break;
			}
		case 2:
			ptAi->anParam[0]--;
			if (!ptAi->anParam[0])
				nStep = 0;
			if (ptAi->anParam[1])
			{
				ptAi->anParam[1]++;
				hTarget = AiMephistoPickTarget(ptGame, hUnit, ptMonStats, hTarget);
				nSkills = 0;
				for (i = 0; i < 8; i++)
				{
					if (ptMonStats->Skill[i] < 0)
						break;
					nSkills++;
				}
				if (nSkills > 0)
				{
					nChance = 100 / nSkills;
					nRoll = SeedRoll(ptSeed, 100);
					bBlocked = FALSE;
					if (ptGame->bDifficultyLevel > 0 && hTarget != NULL && UnitTestLineBlocked(hUnit, hTarget, 4))
						bBlocked = TRUE;
					if (ptGame->bDifficultyLevel > 0 && (bBlocked || nDist > 30))
						AiUseSkillInMode(ptGame, hUnit, ptMonStats->Skmode[5], ptMonStats->Skill[5], hTarget, 0, 0);
					else if (nDist < 15 && nRoll < nChance && ptGame->bDifficultyLevel > 0)
						AiUseSkillInMode(ptGame, hUnit, ptMonStats->Skmode[4], ptMonStats->Skill[4], hTarget, 0, 0);
					else if (nRoll < nChance * 2)
						AiUseSkillInMode(ptGame, hUnit, ptMonStats->Skmode[3], ptMonStats->Skill[3], hTarget, 0, 0);
					else if (nRoll < nChance * 3)
						AiUseSkillInMode(ptGame, hUnit, ptMonStats->Skmode[1], ptMonStats->Skill[1], hTarget, 0, 0);
					else
						AiUseSkillInMode(ptGame, hUnit, ptMonStats->Skmode[0], ptMonStats->Skill[0], hTarget, 0, 0);
				}
				else
					AiStepAside(ptGame, hUnit, 6);
				if (SeedRoll(ptSeed, 100) < 50 - nHurt)
					ptAi->anParam[1] = 0;
			}
			else
			{
				ptAi->anParam[1] = 2;
				if (!AiWalkToTargetFast(ptGame, hUnit, hTarget, 3, TRUE))
					AiStepAside(ptGame, hUnit, 12);
			}
			break;
		case 3:
			nStep = 0;
			if (SeedRoll(ptSeed, 100) < nHurt + 80)
			{
				if (SeedRoll(ptSeed, 100) < 80 - nHurt)
					AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hTarget);
				else
					AiUseSkillInMode(ptGame, hUnit, ptMonStats->Skmode[2], ptMonStats->Skill[2], hTarget, 0, 0);
			}
			else
			{
				AiSetVelocity(hUnit, 0, 50, 0);
				if (!AiWalkToTargetFast(ptGame, hUnit, hTarget, 3, TRUE))
					AiStepAside(ptGame, hUnit, 12);
			}
			break;
		case 4:
			nStep = 0;
			AiSetVelocity(hUnit, 0, 50, 0);
			if (!AiWalkAround(ptGame, hUnit, hTarget, 6))
			{
				EventRemoveByType(ptGame, hUnit, EVENT_RUN_AI, 0);
				if (!AiWalkToDistance(ptGame, hUnit, hTarget, 12, 6))
					AiStepAside(ptGame, hUnit, 12);
			}
			break;
		default:
			nStep = 0;
			if (SeedRoll(ptSeed, 100) < 65)
			{
				if (SeedRoll(ptSeed, 100) < 65 || nDist > 5)
					AiWalkToTargetFast(ptGame, hUnit, hTarget, 4, FALSE);
				else
				{
					AiSetVelocity(hUnit, 0, 0, 4);
					AiWalkToTarget(ptGame, hUnit, hTarget, AIMOVE_ALL);
				}
			}
			else
				AiStand(ptGame, hUnit, 10);
			break;
	}
	ptAi->anParam[2] = nStep;
}

void __fastcall AiMonFrogDemonEnd(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	AIGENERAL *ptAi;
	MONSTATS *ptMonStats;

	ptAi = ptParms->ptAi;
	ptMonStats = ptParms->ptMonStats;
	if (ptAi->nThinkKind == 10 || ptAi->nThinkKind == 11)
	{
		AiThinkSet(ptGame, hUnit, ptAi, ptAi->nThinkKind);
		AiThinkIn(ptGame, hUnit, 1);
		return;
	}
	if (ptMonStats->Skill[0] >= 0 && ptAi->anParam[2] >= 2)
	{
		AiUseSkillInMode(ptGame, hUnit, ptMonStats->Skmode[0], ptMonStats->Skill[0], ptParms->hTarget, 0, 0);
		ptAi->anParam[2] = 1;
		UnitClearFlag0(hUnit, 14);
		AiLeaveGround(ptGame, hUnit);
		return;
	}
	AiThinkSet(ptGame, hUnit, ptAi, ptAi->nThinkKind);
	AiThinkIn(ptGame, hUnit, 1);
}

__inline void AiSink(GAME *ptGame, UNIT *hUnit, AIGENERAL *ptAi)
{
	UnitClearFlag0(hUnit, 14);
	AiLeaveGround(ptGame, hUnit);
	AiThinkIn(ptGame, hUnit, 24);
	ptAi->anParam[1]++;
	ptAi->anParam[2] = 1;
}

__inline void AiRise(GAME *ptGame, UNIT *hUnit, MONSTATS *ptMonStats, AIGENERAL *ptAi)
{
	AiUseSkillInMode(ptGame, hUnit, ptMonStats->Skmode[1], ptMonStats->Skill[1], hUnit, 0, 0);
	ptAi->anParam[2] = 2;
}

void __fastcall AiMonFrogDemon(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	UNIT *hTarget;
	int nDist;
	BOOL bInReach;
	MONSTATS *ptMonStats;
	AIGENERAL *ptAi;
	D2SEED *ptSeed;

	ptMonStats = ptParms->ptMonStats;
	nDist = ptParms->nDist;
	bInReach = ptParms->fTargetInReach;
	hTarget = ptParms->hTarget;
	ptAi = ptParms->ptAi;
	ptSeed = &hUnit->tSeed;
	if (!ptAi->anParam[2])
	{
		if (ptMonStats->Skill[0] >= 0 && nDist > 12)
		{
			AiUseSkillInMode(ptGame, hUnit, ptMonStats->Skmode[0], ptMonStats->Skill[0], hTarget, 0, 0);
			AiThinkIn(ptGame, hUnit, 8);
			ptAi->anParam[2] = 1;
			AiSubmerge(ptGame, hUnit);
			return;
		}
		if (ptMonStats->Skill[1] >= 0 && AiSurface(ptGame, hUnit))
			goto emerge;
		if (!CollisnTestPoint(UnitGetPathRoom(hUnit), UnitReadX(hUnit), UnitReadY(hUnit), 3073))
			ptAi->anParam[2] = 2;
		AiStand(ptGame, hUnit, 12);
		return;
	}
	if (ptAi->anParam[2] == 1)
	{
		if (ptMonStats->Skill[1] >= 0 && nDist < ptMonStats->aip8[ptGame->bDifficultyLevel] && AiSurface(ptGame, hUnit))
		{
			AiRise(ptGame, hUnit, ptMonStats, ptAi);
			return;
		}
		if (ptMonStats->Skill[1] >= 0 && nDist < 20 && ptAi->anParam[1] > 64 && AiSurface(ptGame, hUnit))
		{
			AiRise(ptGame, hUnit, ptMonStats, ptAi);
			return;
		}
		AiSink(ptGame, hUnit, ptAi);
		return;
	emerge:
			AiRise(ptGame, hUnit, ptMonStats, ptAi);
			return;
	}
	if (hTarget == NULL)
	{
		AiThinkIn(ptGame, hUnit, 32);
		return;
	}
	if (bInReach)
	{
		if (SeedRoll(ptSeed, 100) < ptMonStats->aip2[ptGame->bDifficultyLevel])
		{
			AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK2, hTarget);
			return;
		}
		if (SeedRoll(ptSeed, 100) < ptMonStats->aip1[ptGame->bDifficultyLevel])
		{
			AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hTarget);
			return;
		}
		if (SeedRoll(ptSeed, 100) < ptMonStats->aip3[ptGame->bDifficultyLevel])
		{
			AiWalkToTargetFast(ptGame, hUnit, hTarget, 3, FALSE);
			return;
		}
		AiThinkIn(ptGame, hUnit, ptMonStats->aip7[ptGame->bDifficultyLevel]);
		return;
	}
	if (nDist < ptMonStats->aip6[ptGame->bDifficultyLevel])
	{
		if (SeedRoll(ptSeed, 100) < ptMonStats->aip5[ptGame->bDifficultyLevel])
		{
			AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK2, hTarget);
			return;
		}
		if (SeedRoll(ptSeed, 100) < ptMonStats->aip4[ptGame->bDifficultyLevel])
		{
			AiWalkToTargetFast(ptGame, hUnit, hTarget, 4, FALSE);
			return;
		}
		AiThinkIn(ptGame, hUnit, ptMonStats->aip7[ptGame->bDifficultyLevel]);
		return;
	}
	if (SeedRoll(ptSeed, 100) < ptMonStats->aip4[ptGame->bDifficultyLevel])
	{
		AiWalkToTargetFast(ptGame, hUnit, hTarget, 3, FALSE);
		return;
	}
	AiWalkToTargetStep(ptGame, hUnit, hTarget, 4);
}

void __fastcall AiMonSummoner(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	UNIT *hTarget;
	int nDist;
	MONSTATS *ptMonStats;
	AIGENERAL *ptAi;
	BOOL bCold;
	int nX;
	int nY;
	UNIT *hNear;
	D2SEED *ptSeed;

	ptSeed = &hUnit->tSeed;
	hTarget = ptParms->hTarget;
	nDist = ptParms->nDist;
	ptMonStats = ptParms->ptMonStats;
	ptAi = ptParms->ptAi;
	if (!ptAi->anParam[0])
	{
		A2Q5BossSeen(ptGame);
		ptAi->anParam[0] = 1;
	}
	if (nDist < 5 && SeedRoll(ptSeed, 100) < ptMonStats->aip6[ptGame->bDifficultyLevel])
		AiWalkAway(ptGame, hUnit, hTarget, 6, FALSE);
	bCold = StatsUnitGetValue(hTarget, STATS_FIRERESIST, 0) >= StatsUnitGetValue(hTarget, STATS_COLDRESIST, 0);
	nX = UnitReadX(hTarget);
	nY = UnitReadY(hTarget);
	if (SeedRoll(ptSeed, 100) < ptMonStats->aip1[ptGame->bDifficultyLevel])
	{
		if (ptMonStats->Skill[4] >= 0 && SeedRoll(ptSeed, 100) < ptMonStats->aip2[ptGame->bDifficultyLevel])
		{
			AiUseSkillInMode(ptGame, hUnit, ptMonStats->Skmode[4], ptMonStats->Skill[4], hTarget, nX, nY);
			return;
		}
		int nNear;
		hNear = AiFindTargetInSight(ptGame, hUnit, &nNear, NULL);
		if (SeedRoll(ptSeed, 100) > ptMonStats->aip3[ptGame->bDifficultyLevel])
			bCold = !bCold;
		if (bCold)
		{
			if (ptMonStats->Skill[1] >= 0 && ptGame->nFrame > ptAi->anParam[1] && nDist < ptMonStats->aip7[ptGame->bDifficultyLevel])
			{
				ptAi->anParam[1] = ptGame->nFrame + ptMonStats->aip4[ptGame->bDifficultyLevel];
				AiUseSkillInMode(ptGame, hUnit, ptMonStats->Skmode[1], ptMonStats->Skill[1], hTarget, nX, nY);
				return;
			}
			if (ptMonStats->Skill[0] >= 0 && hNear != NULL && nDist < ptMonStats->aip8[ptGame->bDifficultyLevel])
			{
				AiUseSkillInMode(ptGame, hUnit, ptMonStats->Skmode[0], ptMonStats->Skill[0], hNear, nX, nY);
				return;
			}
		}
		if (ptMonStats->Skill[3] >= 0 && ptGame->nFrame > ptAi->anParam[2])
		{
			ptAi->anParam[2] = ptGame->nFrame + ptMonStats->aip5[ptGame->bDifficultyLevel];
			AiUseSkillInMode(ptGame, hUnit, ptMonStats->Skmode[3], ptMonStats->Skill[3], hTarget, nX, nY);
			return;
		}
		if (ptMonStats->Skill[2] >= 0 && hNear != NULL && nDist < ptMonStats->aip8[ptGame->bDifficultyLevel])
		{
			AiUseSkillInMode(ptGame, hUnit, ptMonStats->Skmode[2], ptMonStats->Skill[2], hNear, nX, nY);
			return;
		}
		if (!bCold && ptMonStats->Skill[1] >= 0 && ptGame->nFrame > ptAi->anParam[1] && nDist < ptMonStats->aip7[ptGame->bDifficultyLevel])
		{
			ptAi->anParam[1] = ptGame->nFrame + ptMonStats->aip4[ptGame->bDifficultyLevel];
			AiUseSkillInMode(ptGame, hUnit, ptMonStats->Skmode[1], ptMonStats->Skill[1], hTarget, nX, nY);
			return;
		}
		if (ptMonStats->Skill[4] >= 0)
		{
			AiUseSkillInMode(ptGame, hUnit, ptMonStats->Skmode[4], ptMonStats->Skill[4], hTarget, nX, nY);
			return;
		}
	}
	AiStepAside(ptGame, hUnit, 4);
}

void __fastcall AiMonIzual(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	UNIT *hTarget;
	int nDist;
	BOOL bInReach;
	MONSTATS *ptMonStats;
	AIGENERAL *ptAi;
	int nX;
	int nY;
	D2SEED *ptSeed;

	ptSeed = &hUnit->tSeed;
	nDist = ptParms->nDist;
	bInReach = ptParms->fTargetInReach;
	hTarget = ptParms->hTarget;
	ptMonStats = ptParms->ptMonStats;
	ptAi = ptParms->ptAi;
	nX = UnitReadX(hTarget);
	nY = UnitReadY(hTarget);
	if (!ptAi->anParam[0])
	{
		ptAi->anParam[0] = 1;
		A4Q1MonsterSeen(ptGame);
	}
	if (ptAi->anParam[1])
	{
		AiStand(ptGame, hUnit, ptAi->anParam[1]);
		ptAi->anParam[1] = 0;
		return;
	}
	if (!bInReach)
	{
		if (ptMonStats->Skill[0] >= 0 && nDist < 10 && ptAi->anParam[2] <= 0 && SeedRoll(ptSeed, 100) < ptMonStats->aip3[ptGame->bDifficultyLevel])
		{
			AiUseSkillInMode(ptGame, hUnit, ptMonStats->Skmode[0], ptMonStats->Skill[0], hTarget, nX, nY);
			ptAi->anParam[1] = ptMonStats->aip5[ptGame->bDifficultyLevel];
			ptAi->anParam[2] = ptMonStats->aip6[ptGame->bDifficultyLevel];
			return;
		}
		if (ptAi->anParam[2] > 0 || SeedRoll(ptSeed, 100) < ptMonStats->aip2[ptGame->bDifficultyLevel])
		{
			AiWalkToTarget(ptGame, hUnit, hTarget, AIMOVE_ALL);
			return;
		}
		if (nDist > 10)
		{
			AiWalkToDistance(ptGame, hUnit, hTarget, 6, 9);
			return;
		}
		AiStand(ptGame, hUnit, ptMonStats->aidel[ptGame->bDifficultyLevel]);
		return;
	}
	if (ptAi->anParam[2] > 0 || SeedRoll(ptSeed, 100) < ptMonStats->aip1[ptGame->bDifficultyLevel])
	{
		if (ptAi->anParam[2] > 0)
			ptAi->anParam[2]--;
		AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hTarget);
		return;
	}
	ptAi->anParam[2] = 0;
	if (ptMonStats->Skill[0] >= 0 && SeedRoll(ptSeed, 100) < ptMonStats->aip4[ptGame->bDifficultyLevel])
	{
		AiUseSkillInMode(ptGame, hUnit, ptMonStats->Skmode[0], ptMonStats->Skill[0], hTarget, nX, nY);
		ptAi->anParam[1] = ptMonStats->aip5[ptGame->bDifficultyLevel];
		ptAi->anParam[2] = ptMonStats->aip6[ptGame->bDifficultyLevel];
		return;
	}
	AiStand(ptGame, hUnit, ptMonStats->aidel[ptGame->bDifficultyLevel]);
}

void __fastcall AiMonTentacle(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	UNIT *hTarget;
	int nDist;
	BOOL bInReach;
	MONSTATS *ptMonStats;
	AIGENERAL *ptAi;
	UNIT *hOwner;
	int eOwnerMode;
	D2SEED *ptSeed;

	ptSeed = &hUnit->tSeed;
	nDist = ptParms->nDist;
	bInReach = ptParms->fTargetInReach;
	hTarget = ptParms->hTarget;
	ptMonStats = ptParms->ptMonStats;
	ptAi = ptParms->ptAi;
	hOwner = AiGetOwner(hUnit);
	if (hOwner == NULL)
	{
		SUnitDmgKill(ptGame, hUnit, NULL, TRUE);
		return;
	}
	eOwnerMode = UnitGetMode(hOwner);
	if (eOwnerMode == MONMODE_DEAD && SeedRoll(ptSeed, 100) < 40)
	{
		SUnitDmgKill(ptGame, hUnit, SUnitGetTarget(ptGame, hOwner), TRUE);
		return;
	}
	if (ptMonStats->Skill[0] >= 0 && !ptAi->anParam[2])
	{
		AiUseSkillInMode(ptGame, hUnit, ptMonStats->Skmode[0], ptMonStats->Skill[0], hTarget, 0, 0);
		AiThinkIn(ptGame, hUnit, 8);
		ptAi->anParam[1] = ptMonStats->aip3[ptGame->bDifficultyLevel] * 25 + ptGame->nFrame;
		ptAi->anParam[2] = 1;
		return;
	}
	if (ptMonStats->Skill[0] >= 0 && ptAi->anParam[2] == 2 && ptGame->nFrame > ptAi->anParam[1]
		&& (nDist > ptMonStats->aip6[ptGame->bDifficultyLevel] || (!bInReach && SeedRoll(ptSeed, 100) < ptMonStats->aip2[ptGame->bDifficultyLevel])
		|| (eOwnerMode == MONMODE_SEQUENCE && SeedRoll(ptSeed, 100) < 50)))
	{
		AiUseSkillInMode(ptGame, hUnit, ptMonStats->Skmode[0], ptMonStats->Skill[0], hTarget, 0, 0);
		AiThinkIn(ptGame, hUnit, 8);
		ptAi->anParam[1] = ptMonStats->aip3[ptGame->bDifficultyLevel] * 25 + ptGame->nFrame;
		ptAi->anParam[2] = 1;
		return;
	}
	if (ptMonStats->Skill[1] >= 0 && ptAi->anParam[2] == 1 && ptGame->nFrame > ptAi->anParam[1]
		&& (bInReach || nDist < ptMonStats->aip6[ptGame->bDifficultyLevel] || (eOwnerMode != MONMODE_SEQUENCE && SeedRoll(ptSeed, 100) < 5)))
	{
		AiUseSkillInMode(ptGame, hUnit, ptMonStats->Skmode[1], ptMonStats->Skill[1], hUnit, 0, 0);
		ptAi->anParam[1] = ptMonStats->aip4[ptGame->bDifficultyLevel] * 25 + ptGame->nFrame;
		ptAi->anParam[2] = 2;
		return;
	}
	if (ptAi->anParam[2] == 1)
	{
		AiThinkIn(ptGame, hUnit, ptMonStats->aip5[ptGame->bDifficultyLevel]);
		return;
	}
	if (bInReach && SeedRoll(ptSeed, 100) < ptMonStats->aip1[ptGame->bDifficultyLevel])
	{
		AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hTarget);
		return;
	}
	AiStand(ptGame, hUnit, ptMonStats->aip5[ptGame->bDifficultyLevel]);
}

void __fastcall AiMonTentacleHead(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	UNIT *hTarget;
	int nDist;
	BOOL bInReach;
	MONSTATS *ptMonStats;
	AIGENERAL *ptAi;
	UNIT *hNear;
	D2SEED *ptSeed;

	ptSeed = &hUnit->tSeed;
	nDist = ptParms->nDist;
	bInReach = ptParms->fTargetInReach;
	hTarget = ptParms->hTarget;
	ptMonStats = ptParms->ptMonStats;
	ptAi = ptParms->ptAi;
	if (ptMonStats->Skill[0] >= 0 && !ptAi->anParam[2])
	{
		AiUseSkillInMode(ptGame, hUnit, ptMonStats->Skmode[0], ptMonStats->Skill[0], hTarget, 0, 0);
		AiThinkIn(ptGame, hUnit, 8);
		ptAi->anParam[1] = ptMonStats->aip3[ptGame->bDifficultyLevel] * 25 + ptGame->nFrame;
		ptAi->anParam[2] = 1;
		return;
	}
	if (ptMonStats->Skill[0] >= 0 && ptAi->anParam[2] == 2 && ptGame->nFrame > ptAi->anParam[1]
		&& (nDist > ptMonStats->aip6[ptGame->bDifficultyLevel] || (!bInReach && SeedRoll(ptSeed, 100) < ptMonStats->aip2[ptGame->bDifficultyLevel])))
	{
		AiUseSkillInMode(ptGame, hUnit, ptMonStats->Skmode[0], ptMonStats->Skill[0], hTarget, 0, 0);
		AiThinkIn(ptGame, hUnit, 20);
		ptAi->anParam[1] = ptMonStats->aip3[ptGame->bDifficultyLevel] * 25 + ptGame->nFrame;
		ptAi->anParam[2] = 1;
		return;
	}
	if (ptMonStats->Skill[1] >= 0 && ptAi->anParam[2] == 1 && ptGame->nFrame > ptAi->anParam[1] && (bInReach || nDist < ptMonStats->aip6[ptGame->bDifficultyLevel]))
	{
		AiUseSkillInMode(ptGame, hUnit, ptMonStats->Skmode[1], ptMonStats->Skill[1], hUnit, 0, 0);
		ptAi->anParam[1] = ptMonStats->aip4[ptGame->bDifficultyLevel] * 25 + ptGame->nFrame;
		ptAi->anParam[2] = 2;
		return;
	}
	if (ptAi->anParam[2] == 1)
	{
		AiThinkIn(ptGame, hUnit, ptMonStats->aip5[ptGame->bDifficultyLevel]);
		return;
	}
	hNear = AiFindTargetInSight(ptGame, hUnit, &nDist, NULL);
	if (SeedRoll(ptSeed, 100) < ptMonStats->aip1[ptGame->bDifficultyLevel])
	{
		AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hNear);
		return;
	}
	AiStand(ptGame, hUnit, ptMonStats->aip5[ptGame->bDifficultyLevel]);
}

__inline void AiMonDie(GAME *ptGame, UNIT *hUnit)
{
	UnitSetFlag0(hUnit, 131072);
	AiSetModeAtPoint(ptGame, hUnit, MONMODE_DEATH, 0, 0);
}

static const BYTE gabAiMonQuarter[64] = {
	0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 2, 2, 2, 2, 2, 2, 2,
	2, 2, 2, 2, 2, 2, 2, 2, 2, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 0, 0, 0, 0, 0, 0, 0,
};
static const BYTE gabAiMonQuarterDir[4] = {
	31, 49, 0, 17,
};

void __fastcall AiMonGargoyleTrap(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	UNIT *hTarget;
	int nDist;
	MONSTATS *ptStats;
	AIGENERAL *ptAi;
	int nTargetX;
	int nTargetY;
	int nX;
	int nY;
	int nShotX;
	int nShotY;
	BYTE bDir;

	nDist = ptParms->nDist;
	hTarget = ptParms->hTarget;
	ptStats = ptParms->ptMonStats;
	ptAi = ptParms->ptAi;
	if (ptAi->anParam[0] > 0)
	{
		AiStand(ptGame, hUnit, ptAi->anParam[0]);
		ptAi->anParam[0] = 0;
		return;
	}
	UnitSetTarget(hUnit, hTarget);
	nTargetX = UnitReadX(hTarget);
	nTargetY = UnitReadY(hTarget);
	nX = UnitReadX(hUnit);
	nY = UnitReadY(hUnit);
	nShotX = nTargetX;
	nShotY = nTargetY;
	if (D2Abs(nTargetX - nX) < D2Abs(nTargetY - nY))
		nShotX = nX;
	else
		nShotY = nY;
	bDir = UnitSetPositionExtra(hUnit, nShotX, nShotY);
	PathSetFacingImmediate(hUnit->ptPath, gabAiMonQuarterDir[gabAiMonQuarter[bDir]]);
	if ((D2Abs(nTargetX - nX) < 6 || D2Abs(nTargetY - nY) < 6) && ptStats->Skill[0] >= 0 && nDist < ptStats->aip1[ptGame->bDifficultyLevel] && SeedRoll(&hUnit->tSeed, 100) < ptStats->aip2[ptGame->bDifficultyLevel])
	{
		AiUseSkillInMode(ptGame, hUnit, ptStats->Skmode[0], ptStats->Skill[0], hTarget, 0, 0);
		ptAi->anParam[0] = ptStats->aip3[ptGame->bDifficultyLevel];
		return;
	}
	AiStand(ptGame, hUnit, ptStats->aip4[ptGame->bDifficultyLevel]);
}

void __fastcall AiMonSkeletonMage(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	UNIT *hTarget;
	UNIT *hNear;
	int nDist;
	MONSTATS *ptStats;

	ptStats = ptParms->ptMonStats;
	nDist = ptParms->nDist;
	hTarget = ptParms->hTarget;
	hNear = AiFindTargetInSight(ptGame, hUnit, &nDist, NULL);
	if (hNear)
	{
		if (nDist > ptStats->aip2[ptGame->bDifficultyLevel] && SeedRoll(&hUnit->tSeed, 100) < ptStats->aip3[ptGame->bDifficultyLevel])
		{
			AiSetVelocity(hUnit, 0, 10, 0);
			AiWalkToTargetStep(ptGame, hUnit, hNear, (BYTE)ptStats->aip2[ptGame->bDifficultyLevel]);
			return;
		}
		if (nDist <= ptStats->aip4[ptGame->bDifficultyLevel] && SeedRoll(&hUnit->tSeed, 100) < ptStats->aip5[ptGame->bDifficultyLevel])
		{
			AiSetVelocity(hUnit, 0, 25, 0);
			if (!AiWalkAway(ptGame, hUnit, hNear, 5, TRUE))
				AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hTarget);
			return;
		}
		if (nDist < ptStats->aip6[ptGame->bDifficultyLevel] && SeedRoll(&hUnit->tSeed, 100) < ptStats->aip1[ptGame->bDifficultyLevel])
		{
			AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hNear);
			return;
		}
	}
	if (nDist > ptStats->aip2[ptGame->bDifficultyLevel] && SeedRoll(&hUnit->tSeed, 100) < ptStats->aip3[ptGame->bDifficultyLevel])
	{
		AiSetVelocity(hUnit, 0, 10, 0);
		AiWalkToTargetStep(ptGame, hUnit, hTarget, (BYTE)ptStats->aip2[ptGame->bDifficultyLevel]);
		return;
	}
	else if (SeedRoll(&hUnit->tSeed, 100) < ptStats->aip7[ptGame->bDifficultyLevel])
	{
		AiWalkToTargetFast(ptGame, hUnit, hTarget, 4, FALSE);
		return;
	}
	AiStand(ptGame, hUnit, ptStats->aip8[ptGame->bDifficultyLevel]);
}

void __fastcall AiThinkResetThinkOut(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	AIGENERAL *ptAi;

	AIPARMS *ptAiParms = ptParms;
	ptAi = ptParms->ptAi;
	if (StatsGetState(hUnit, STATE_INFERNO))
		StatsUnitSetActiveStateBit(hUnit, STATE_INFERNO, 0);
	AiThinkSet(ptGame, hUnit, ptAiParms->ptAi, ptAi->nThinkKind);
	AiStand(ptGame, hUnit, 1);
}

void __fastcall AiMonFetishShaman(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	UNIT *hTarget;
	int nDist;
	MONSTATS *ptStats;
	void *hSkill;
	int nReach;
	UNIT *hDead;
	AIMONFIND tFind;

	nDist = ptParms->nDist;
	hTarget = ptParms->hTarget;
	ptStats = ptParms->ptMonStats;
	if (ptStats->Skill[0] < 0 || (hSkill = SkillsFindByKey(hUnit, ptStats->Skill[0], -1)) == 0 || (nReach = SkillsCalcNodeLevel(hUnit, hSkill, 1)) <= 0)
		nReach = 1;
	if (ptStats->Skill[0] >= 0 && nDist < nReach && !StatsGetState(hUnit, STATE_INFERNO))
	{
		AICOMMAND tCommand;

		tCommand.nCommand = 1;
		tCommand.nArg1 = UnitGetId(hTarget);
		tCommand.nArg2 = UnitGetType(hTarget);
		AiCommandMinions(ptGame, hUnit, &tCommand);
		AiUseSkillInMode(ptGame, hUnit, ptStats->Skmode[0], ptStats->Skill[0], hTarget, 0, 0);
		return;
	}
	if (StatsGetState(hUnit, STATE_INFERNO))
		StatsUnitSetActiveStateBit(hUnit, STATE_INFERNO, 0);
	tFind.tFetishes.hDead = NULL;
	tFind.tFetishes.nDeadDist = 2147483647;
	tFind.tFetishes.nMaxDist = ptStats->aip5[ptGame->bDifficultyLevel] * ptStats->aip5[ptGame->bDifficultyLevel];
	tFind.tFetishes.hAlive = NULL;
	tFind.tFetishes.nAliveDist = 2147483647;
	tFind.tFetishes.nAlive = 0;
	tFind.tFetishes.nKind = ptStats->aip2[ptGame->bDifficultyLevel];
	AiFind(ptGame, hUnit, &tFind.tFind, AiMonFindFetishFn, 1);
	hDead = tFind.tFetishes.hDead;
	if (hDead && SeedRoll(&hUnit->tSeed, 100) < ptStats->aip1[ptGame->bDifficultyLevel] && MonsterCanUseSkill(ptGame, hUnit, ptStats->Skill[2], tFind.tFetishes.hDead, 0, 0))
	{
		AICOMMAND tCommand;

		tCommand.nCommand = 14;
		tCommand.nArg1 = UnitGetId(hDead);
		tCommand.nArg2 = UNIT_MONSTER;
		AiCommandMinions(ptGame, hUnit, &tCommand);
		if (tFind.tFetishes.nDeadDist > ptStats->aip3[ptGame->bDifficultyLevel])
		{
			AiWalkAround(ptGame, hUnit, hDead, 10);
			return;
		}
		AiUseSkill(ptGame, hUnit, ptStats->Skill[2], hDead, 0, 0);
		return;
	}
	if (SeedRoll(&hUnit->tSeed, 100) < ptStats->aip4[ptGame->bDifficultyLevel])
	{
		AiWalkToTargetFast(ptGame, hUnit, hTarget, 4, FALSE);
		return;
	}
	AiStand(ptGame, hUnit, 10);
}

UNIT *__fastcall AiMonFindFetishFn(GAME *ptGame, UNIT *hUnit, UNIT *hCandidate, AIFINDRECORD *ptFind)
{
	AIMONFETISHES *ptFetishes = (AIMONFETISHES *)ptFind;
	int nClass;
	int nDist;

	if (hUnit == hCandidate || UnitGetType(hCandidate) != UNIT_MONSTER || !UnitReadFlag0(hCandidate, 2))
		return NULL;
	if (StatsUnitTestStateGroupC(hCandidate))
		return NULL;
	if (!ptFetishes->nKind && AiGetOwner(hCandidate) != hUnit)
		return NULL;
	nClass = MonStatsCheckClass(MonsterGetClassBase(hCandidate));
	if (nClass != 141 && (nClass != 396 || ptFetishes->nKind == 1))
		return NULL;
	if (StatsUnitGetAlignment(hCandidate))
		return NULL;
	if (ptFetishes->nKind < 3 && MonsterUniqueTestFlags(hCandidate, MONUNIQUE_CHAMPION | MONUNIQUE_UNIQUE))
		return NULL;
	nDist = AiSquareDistance(hUnit, hCandidate);
	if (nDist > ptFetishes->nMaxDist)
		return NULL;
	if (UnitGetMode(hCandidate) != MONMODE_DEAD)
	{
		ptFetishes->nAlive++;
		if (nDist < ptFetishes->nAliveDist)
		{
			ptFetishes->hAlive = hCandidate;
			ptFetishes->nAliveDist = nDist;
			return NULL;
		}
	}
	else if (nDist < ptFetishes->nDeadDist)
	{
		ptFetishes->hDead = hCandidate;
		ptFetishes->nDeadDist = nDist;
	}
	return NULL;
}

void __fastcall AiMonSandMaggotQueen(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	AIGENERAL *ptAi;
	MONSTATS *ptStats;
	UNIT *hSpawn;
	GAMEROOM *hRoom;
	int nX;
	int nY;
	int nClass;
	int nMode;

	ptStats = ptParms->ptMonStats;
	ptAi = ptParms->ptAi;
	if (ptAi->anParam[2])
	{
		AiStand(ptGame, hUnit, ptStats->aip2[ptGame->bDifficultyLevel] * 25);
		ptAi->anParam[2] = 0;
		return;
	}
	if (!ptAi->anParam[1] && ptAi->anParam[0] < ptStats->aip1[ptGame->bDifficultyLevel])
	{
		AiSetModeToPoint(ptGame, hUnit, UnitReadX(hUnit), UnitReadY(hUnit), MONMODE_SKILL1);
		AiThinkIn(ptGame, hUnit, ptStats->aip2[ptGame->bDifficultyLevel]);
		ptAi->anParam[1] = 1;
		return;
	}
	if (ptAi->anParam[1])
	{
		MonsterGetSpecialPosition(hUnit, &nClass, &nX, &nY, &nMode, 0, AiGetSpawnClass);
		hRoom = RoomFindAt(UnitGetPathRoom(hUnit), nX, nY);
		if (hRoom)
		{
			hSpawn = MonsterSpawn(ptGame, hRoom, nX, nY, nClass, nMode, 2, 66);
			if (hSpawn)
			{
				hSpawn->dwFlags0 |= 67108864;
				ptAi->anParam[0]++;
			}
		}
		AiThinkIn(ptGame, hUnit, ptStats->aip2[ptGame->bDifficultyLevel]);
		ptAi->anParam[1] = 0;
		ptAi->anParam[2] = 1;
	}
}

__inline int AiMonClassInFamily(int nClass, int nIndex)
{
	MONSTATS *ptStats;
	int nFound;
	int i;

	ptStats = MonStatsGetRec(nClass);
	if (ptStats == NULL)
		return -1;
	nFound = ptStats->nBaseId;
	for (i = 0; i < nIndex; i++)
	{
		nFound = ptStats->NextInClass;
		ptStats = MonStatsGetRec(nFound);
		if (ptStats == NULL)
			return nFound;
	}
	return nFound;
}

extern BOOL AiMonLayNest(GAME *ptGame, UNIT *hUnit, UNIT *hTarget, MONSTATS *ptStats);
__inline BOOL AiMonLayNest(GAME *ptGame, UNIT *hUnit, UNIT *hTarget, MONSTATS *ptStats)
{
	BYTE bDir;
	int nOffsetX;
	int nOffsetY;
	int nX;
	int nY;
	int i;
	int nNest;

	bDir = UnitSetPositionExtra(hUnit, UnitReadX(hTarget), UnitReadY(hTarget));
	bDir = MonsterRegionLookupTableB(bDir);
	BYTE abSide[8] = { 6, 4, 2, 2, 2, 0, 6, 6 };
	for (i = 0; i < 8; i++)
	{
		bDir = bDir % 8;
		MonsterRegionGetOffsetPair(abSide[bDir], &nOffsetX, &nOffsetY);
		nX = UnitReadX(hUnit) + nOffsetX * 3;
		nY = UnitReadY(hUnit) + nOffsetY * 3;
		nNest = MonStatsCheckClass(298);
		if (ptStats->Skill[0] >= 0 && MonsterHasRoom(nNest, UnitGetPathRoom(hUnit), nX, nY, FALSE))
		{
			AiUseSkillInMode(ptGame, hUnit, ptStats->Skmode[0], ptStats->Skill[0], NULL, nX, nY);
			return TRUE;
		}
		bDir++;
	}
	return FALSE;
}

void __fastcall AiMonVileMother(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	UNIT *hTarget;
	AIGENERAL *ptAi;
	MONSTATS *ptStats;
	BOOL fInReach;
	int nStep;
	int nBrood;
	AIFINDRECORD tFind;
	D2SEED *ptSeed;

	ptSeed = &hUnit->tSeed;
	fInReach = ptParms->fTargetInReach;
	hTarget = ptParms->hTarget;
	ptStats = ptParms->ptMonStats;
	ptAi = ptParms->ptAi;
	nStep = MonsterTblsGetRun(UnitGetClass(hUnit), NULL, NULL);
	nBrood = AiMonClassInFamily(MonStatsCheckClass(301), nStep);
	if (ptAi->anParam[0] < ptStats->aip1[ptGame->bDifficultyLevel] && !StatsUnitGetAlignment(hUnit) && SeedRoll(ptSeed, 100) < ptStats->aip3[ptGame->bDifficultyLevel])
	{
		tFind.tClass.dwClassId = nBrood;
		tFind.tClass.nMax = 25;
		tFind.tClass.nCount = 0;
		AiFind(ptGame, hUnit, &tFind, NULL, 12);
		if (tFind.tClass.nCount < ptStats->aip2[ptGame->bDifficultyLevel] && AiMonLayNest(ptGame, hUnit, hTarget, ptStats))
		{
			ptAi->anParam[0]++;
			return;
		}
	}
	if (fInReach)
	{
		if (SeedRoll(ptSeed, 100) < ptStats->aip4[ptGame->bDifficultyLevel])
		{
			AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hTarget);
			return;
		}
		AiStand(ptGame, hUnit, ptStats->aip7[ptGame->bDifficultyLevel]);
		return;
	}
	if (ptAi->anParam[0] < ptStats->aip1[ptGame->bDifficultyLevel] && SeedRoll(ptSeed, 100) >= ptStats->aip5[ptGame->bDifficultyLevel])
	{
		if (SeedRoll(ptSeed, 100) < ptStats->aip6[ptGame->bDifficultyLevel])
		{
			AiWalkToTargetFast(ptGame, hUnit, hTarget, 4, FALSE);
			return;
		}
		AiStand(ptGame, hUnit, 15);
		return;
	}
	AiWalkToTarget(ptGame, hUnit, hTarget, AIMOVE_ALL);
}

void __fastcall AiMonVileDog(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	UNIT *hTarget;
	MONSTATS *ptStats;
	BOOL fInReach;

	fInReach = ptParms->fTargetInReach;
	hTarget = ptParms->hTarget;
	ptStats = ptParms->ptMonStats;
	if (!ptParms->ptAi->anParam[0])
	{
		ptParms->ptAi->anParam[0] = 1;
		AiStand(ptGame, hUnit, 5);
		return;
	}
	if (fInReach)
	{
		if (SeedRoll(&hUnit->tSeed, 100) < ptStats->aip1[ptGame->bDifficultyLevel])
		{
			AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hTarget);
			return;
		}
		AiStand(ptGame, hUnit, ptStats->aip2[ptGame->bDifficultyLevel]);
		return;
	}
	if (SeedRoll(&hUnit->tSeed, 100) < ptStats->aip3[ptGame->bDifficultyLevel])
	{
		AiWalkToTarget(ptGame, hUnit, hTarget, AIMOVE_ALL);
		return;
	}
	AiStand(ptGame, hUnit, 10);
}

void __fastcall AiMonFingerMage(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	UNIT *hTarget;
	AIGENERAL *ptAi;
	MONSTATS *ptStats;
	D2SEED *ptSeed;
	BOOL fInReach;
	int nDist;
	int nLife;
	int nHaste;

	ptSeed = &hUnit->tSeed;
	nDist = ptParms->nDist;
	ptAi = ptParms->ptAi;
	fInReach = ptParms->fTargetInReach;
	hTarget = ptParms->hTarget;
	ptStats = ptParms->ptMonStats;
	nLife = UnitCalcLifePercent(hUnit);
	nHaste = 0;
	if (ptStats->nVelocity > 0)
		nHaste = D2Clamp(ptStats->Run * 100 / ptStats->nVelocity - 100, 0, 120);
	if (MonsterTestPrevModeGetHit(hUnit))
	{
		ptAi->anParam[0] = 0;
		if (fInReach)
		{
			AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hTarget);
			return;
		}
		if (ptStats->Skill[0] >= 0 && nDist < ptStats->aip5[ptGame->bDifficultyLevel])
		{
			AiUseSkillInMode(ptGame, hUnit, ptStats->Skmode[0], ptStats->Skill[0], hTarget, 0, 0);
			return;
		}
	}
	if (ptAi->anParam[0] == 1)
	{
		ptAi->anParam[1]++;
		if (nLife > ptStats->aip3[ptGame->bDifficultyLevel] || SeedRoll(ptSeed, 100) < 25 || ptAi->anParam[1] > ptStats->aip6[ptGame->bDifficultyLevel])
			ptAi->anParam[0] = 0;
		else if (nDist < 14)
		{
			AiSetVelocity(hUnit, 0, nHaste, 0);
			AiWalkAway(ptGame, hUnit, hTarget, 14, FALSE);
			return;
		}
		AiStand(ptGame, hUnit, 15);
		return;
	}
	if (!AiGetOwner(hUnit) && nLife < ptStats->aip4[ptGame->bDifficultyLevel])
	{
		ptAi->anParam[0] = 1;
		ptAi->anParam[1] = 0;
		AiWalkAway(ptGame, hUnit, hTarget, 9, FALSE);
		return;
	}
	if (fInReach)
	{
		if (SeedRoll(ptSeed, 100) < ptStats->aip1[ptGame->bDifficultyLevel])
		{
			AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hTarget);
			return;
		}
		if (ptStats->Skill[0] >= 0 && SeedRoll(ptSeed, 100) < ptStats->aip2[ptGame->bDifficultyLevel])
		{
			AiUseSkillInMode(ptGame, hUnit, ptStats->Skmode[0], ptStats->Skill[0], hTarget, 0, 0);
			return;
		}
		AiWalkToTargetFast(ptGame, hUnit, hTarget, 5, FALSE);
		return;
	}
	if (nDist < ptStats->aip5[ptGame->bDifficultyLevel])
	{
		if (ptStats->Skill[0] >= 0 && SeedRoll(ptSeed, 100) < ptStats->aip2[ptGame->bDifficultyLevel])
		{
			AiUseSkillInMode(ptGame, hUnit, ptStats->Skmode[0], ptStats->Skill[0], hTarget, 0, 0);
			return;
		}
		if (StatsGetState(hTarget, STATE_FINGERMAGECURSE))
		{
			AiWalkToTarget(ptGame, hUnit, hTarget, 0);
			return;
		}
		AiStand(ptGame, hUnit, ptStats->aip8[ptGame->bDifficultyLevel]);
		return;
	}
	if (nDist < ptStats->aip7[ptGame->bDifficultyLevel])
	{
		AiWalkToTarget(ptGame, hUnit, hTarget, AIMOVE_ALL);
		return;
	}
	AiStand(ptGame, hUnit, 15);
}

static UNIT *__fastcall AiMonFindCorpseFn(GAME *ptGame, UNIT *hUnit, UNIT *hCandidate, AIFINDRECORD *ptFind)
{
	int nDist;

	if (hUnit != hCandidate && UnitGetType(hCandidate) == UNIT_MONSTER && !UnitReadFlag0(hCandidate, UNITFLAG0_200) && UnitReadFlag0(hCandidate, 2) && MonsterUnitTestFieldC(hCandidate) && !StatsUnitTestStateGroupC(hCandidate) && !StatsUnitGetAlignment(hCandidate) && MonStats2ReadFlag(UnitGetClass(hCandidate), MONSTATS2TXT_FLAG_soft))
	{
		nDist = AiSquareDistance(hUnit, hCandidate);
		if (nDist <= ptFind->tUnit.nDist)
		{
			ptFind->tUnit.hUnit = hCandidate;
			ptFind->tUnit.nDist = nDist;
		}
	}
	return NULL;
}

__inline void AiMonResetParams(AIGENERAL *ptAi)
{
	ptAi->anParam[0] = 0;
	ptAi->anParam[1] = 0;
	ptAi->anParam[2] = 0;
}

void __fastcall AiMonRegurgitator(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	UNIT *hTarget;
	AIGENERAL *ptAi;
	MONSTATS *ptStats;
	D2SEED *ptSeed;
	BOOL fInReach;
	UNIT *hCorpse;
	AIFINDRECORD tFind;
	int nRange;

	fInReach = ptParms->fTargetInReach;
	hTarget = ptParms->hTarget;
	ptStats = ptParms->ptMonStats;
	ptSeed = &hUnit->tSeed;
	ptAi = ptParms->ptAi;
	if (ptAi->anParam[0] == 5)
	{
		AiWalkAway(ptGame, hUnit, hTarget, 16, TRUE);
		ptAi->anParam[0] = 0;
		return;
	}
	if (ptAi->anParam[0] == 2)
	{
		hCorpse = SUnitFind(ptGame, UNIT_MONSTER, ptAi->anParam[1]);
		if (hCorpse && UnitGetMode(hCorpse) == MONMODE_DEAD)
		{
			if (AiSquareDistance(hUnit, hCorpse) > 4)
			{
				if (ptAi->anParam[2] < 6)
				{
					AiWalkToTargetStep(ptGame, hUnit, hCorpse, 1);
					ptAi->anParam[2]++;
				}
				else
				{
					AiMonResetParams(ptAi);
					AiStepAside(ptGame, hUnit, 8);
					return;
				}
			}
			ptAi->anParam[0] = 3;
			AiStand(ptGame, hUnit, 8);
			return;
		}
		AiMonResetParams(ptAi);
		AiStepAside(ptGame, hUnit, 8);
		return;
	}
	if (ptAi->anParam[0] == 3)
	{
		hCorpse = SUnitFind(ptGame, UNIT_MONSTER, ptAi->anParam[1]);
		if (ptStats->Skill[0] >= 0 && hCorpse && UnitGetMode(hCorpse) == MONMODE_DEAD)
		{
			AiUseSkillInMode(ptGame, hUnit, ptStats->Skmode[0], ptStats->Skill[0], hCorpse, 0, 0);
			ptAi->anParam[0] = 4;
			return;
		}
		AiMonResetParams(ptAi);
		AiStepAside(ptGame, hUnit, 8);
		return;
	}
	if (ptAi->anParam[0] == 4)
	{
		if (fInReach == FALSE)
		{
			AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK2, hTarget);
			ptAi->anParam[0] = 5;
			return;
		}
		AiWalkAway(ptGame, hUnit, hTarget, 8, TRUE);
		return;
	}
	tFind.tUnit.hUnit = NULL;
	nRange = ptStats->aip6[ptGame->bDifficultyLevel];
	tFind.tUnit.nDist = nRange * nRange;
	AiFind(ptGame, hUnit, &tFind, AiMonFindCorpseFn, 1);
	hCorpse = tFind.tUnit.hUnit;
	if (ptAi->anParam[0] == 1)
	{
		if (hCorpse)
		{
			ptAi->anParam[1] = UnitGetId(hCorpse);
			if (AiSquareDistance(hUnit, hCorpse) > 2)
			{
				AiWalkToTargetStep(ptGame, hUnit, hCorpse, 1);
				ptAi->anParam[0] = 2;
				ptAi->anParam[2] = 0;
				return;
			}
			AiStand(ptGame, hUnit, 8);
			ptAi->anParam[0] = 3;
			ptAi->anParam[2] = 0;
			return;
		}
		if (SeedRoll(ptSeed, 100) < 20)
		{
			AiMonResetParams(ptAi);
			return;
		}
		AiStepAside(ptGame, hUnit, 8);
		return;
	}
	if (hCorpse)
	{
		if (AiSquareDistance(hUnit, hCorpse) < 9 && SeedRoll(ptSeed, 100) < ptStats->aip2[ptGame->bDifficultyLevel])
		{
			AiWalkToTargetStep(ptGame, hUnit, hCorpse, 1);
			ptAi->anParam[0] = 2;
			ptAi->anParam[1] = UnitGetId(hCorpse);
			ptAi->anParam[2] = 0;
			return;
		}
		if (SeedRoll(ptSeed, 100) < ptStats->aip5[ptGame->bDifficultyLevel])
		{
			AiWalkToTargetStep(ptGame, hUnit, hCorpse, 1);
			ptAi->anParam[0] = 2;
			ptAi->anParam[1] = UnitGetId(hCorpse);
			ptAi->anParam[2] = 0;
			return;
		}
	}
	if (fInReach)
	{
		if (SeedRoll(ptSeed, 100) < ptStats->aip1[ptGame->bDifficultyLevel])
			AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hTarget);
		else
			AiStand(ptGame, hUnit, 15);
		return;
	}
	if (SeedRoll(ptSeed, 100) < ptStats->aip3[ptGame->bDifficultyLevel])
	{
		AiWalkToTarget(ptGame, hUnit, hTarget, 0);
		return;
	}
	if (hCorpse && SeedRoll(ptSeed, 100) < ptStats->aip4[ptGame->bDifficultyLevel])
	{
		AiWalkToTargetStep(ptGame, hUnit, hCorpse, 1);
		ptAi->anParam[0] = 2;
		ptAi->anParam[1] = UnitGetId(hCorpse);
		ptAi->anParam[2] = 0;
		return;
	}
	AiStand(ptGame, hUnit, 8);
}

void __fastcall AiMonDoomKnight(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	UNIT *hTarget;
	MONSTATS *ptStats;

	hTarget = ptParms->hTarget;
	ptStats = ptParms->ptMonStats;
	if (ptParms->fTargetInReach)
	{
		if (SeedRoll(&hUnit->tSeed, 100) < ptStats->aip1[ptGame->bDifficultyLevel])
		{
			AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hTarget);
			return;
		}
		AiStand(ptGame, hUnit, ptStats->aip2[ptGame->bDifficultyLevel]);
		return;
	}
	if (SeedRoll(&hUnit->tSeed, 100) < ptStats->aip3[ptGame->bDifficultyLevel])
	{
		AiChargeTarget(ptGame, hUnit, hTarget, AIMOVE_ALL);
		return;
	}
	AiStand(ptGame, hUnit, ptStats->aip4[ptGame->bDifficultyLevel]);
}

void __fastcall AiMonAbyssKnight(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	UNIT *hTarget;
	AIGENERAL *ptAi;
	MONSTATS *ptStats;
	D2SEED *ptSeed;
	BOOL fInReach;
	int nDist;
	int nLife;
	SKILLSTXT *ptSkill;

	nDist = ptParms->nDist;
	fInReach = ptParms->fTargetInReach;
	hTarget = ptParms->hTarget;
	ptStats = ptParms->ptMonStats;
	ptSeed = &hUnit->tSeed;
	ptAi = ptParms->ptAi;
	nLife = UnitCalcLifePercent(hUnit);
	if (ptStats->Skill[1] >= 0)
	{
		ptSkill = SkillsGetRec(ptStats->Skill[1]);
		if (ptSkill && ptSkill->aurastate >= 0 && !StatsGetState(hUnit, ptSkill->aurastate) && nLife < ptStats->aip1[ptGame->bDifficultyLevel] && SeedRoll(ptSeed, 100) < ptStats->aip2[ptGame->bDifficultyLevel])
		{
			AiUseSkillInMode(ptGame, hUnit, ptStats->Skmode[1], ptStats->Skill[1], NULL, 0, 0);
			return;
		}
	}
	if (fInReach)
	{
		if (SeedRoll(ptSeed, 100) < ptStats->aip3[ptGame->bDifficultyLevel])
		{
			AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hTarget);
			return;
		}
		AiStand(ptGame, hUnit, ptStats->aip4[ptGame->bDifficultyLevel]);
		return;
	}
	if (nDist < ptStats->aip5[ptGame->bDifficultyLevel] && ptAi->anParam[0] <= 0)
		ptAi->anParam[0] = ptStats->aip6[ptGame->bDifficultyLevel];
	if (ptStats->Skill[0] >= 0 && !ptAi->anParam[0] && MonsterReadComponent(hUnit, 10) < 4)
	{
		AiUseSkillInMode(ptGame, hUnit, ptStats->Skmode[0], ptStats->Skill[0], hTarget, 0, 0);
		ptAi->anParam[0] = ptStats->aip6[ptGame->bDifficultyLevel];
		return;
	}
	if (ptAi->anParam[0] > 0)
		ptAi->anParam[0]--;
	if (SeedRoll(ptSeed, 100) < ptStats->aip7[ptGame->bDifficultyLevel])
	{
		AiSetVelocity(hUnit, 2, 0, (BYTE)(SeedRoll(ptSeed, 2) + 6));
		AiWalkToTarget(ptGame, hUnit, hTarget, AIMOVE_ALL);
		return;
	}
	if (nDist < ptStats->aip8[ptGame->bDifficultyLevel])
	{
		AiWalkToTargetFast(ptGame, hUnit, hTarget, 3, FALSE);
		return;
	}
	AiStand(ptGame, hUnit, 15);
}

static UNIT *__fastcall AiMonFindKnightFn(GAME *ptGame, UNIT *hUnit, UNIT *hCandidate, AIFINDRECORD *ptFind)
{
	AIMONKNIGHTS *ptKnights = (AIMONKNIGHTS *)ptFind;
	int nDist;

	if (hCandidate == hUnit || UnitGetType(hCandidate) != UNIT_MONSTER)
		return NULL;
	if (MonsterUnitTestFieldC(hCandidate) || !UnitReadFlag0(hCandidate, 2))
		return NULL;
	if (MonStatsCheckClass(MonsterGetClassBase(hCandidate)) != 310)
		return NULL;
	nDist = AiSquareDistance(hUnit, hCandidate);
	if (nDist > ptKnights->nMaxDist)
		return NULL;
	if (!StatsUnitsTestSameAlignment(hUnit, hCandidate))
		return NULL;
	if (StatsUnitGetAlignment(hCandidate))
		return NULL;
	if (nDist < ptKnights->nKnightDist)
	{
		ptKnights->hKnight = hCandidate;
		ptKnights->nKnightDist = nDist;
	}
	if (nDist < ptKnights->nWeakDist && UnitCalcLifePercent(hCandidate) < 40)
	{
		ptKnights->hWeak = hCandidate;
		ptKnights->nWeakDist = nDist;
	}
	return NULL;
}

void __fastcall AiMonOblivionKnight(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	UNIT *hTarget;
	AIGENERAL *ptAi;
	MONSTATS *ptStats;
	D2SEED *ptSeed;
	int nDist;
	int nNearDist;
	UNIT *hKnight;
	UNIT *hNear;
	SKILLSTXT *ptSkill;
	AIMONFIND tFind;
	AIMONKNIGHTS *ptKnights;

	hTarget = ptParms->hTarget;
	nDist = ptParms->nDist;
	ptStats = ptParms->ptMonStats;
	ptAi = ptParms->ptAi;
	ptSeed = &hUnit->tSeed;
	ptKnights = &tFind.tKnights;
	ptKnights->hKnight = NULL;
	ptKnights->hWeak = NULL;
	ptKnights->nMaxDist = 2500;
	ptKnights->nKnightDist = 2147483647;
	ptKnights->nWeakDist = 2147483647;
	AiFind(ptGame, hUnit, &tFind.tFind, AiMonFindKnightFn, 1);
	hKnight = ptKnights->hKnight;
	if (nDist < ptStats->aip1[ptGame->bDifficultyLevel])
	{
		if (ptStats->Skill[3] > 0)
		{
			ptSkill = SkillsGetRec(ptStats->Skill[3]);
			if (ptSkill && ptSkill->auratargetstate > 0 && !StatsGetState(hTarget, ptSkill->auratargetstate))
			{
				AiUseSkillInMode(ptGame, hUnit, ptStats->Skmode[3], ptStats->Skill[3], hTarget, 0, 0);
				ptAi->anParam[0] = ptGame->nFrame + ptStats->aip3[ptGame->bDifficultyLevel];
				return;
			}
		}
		if (hKnight && AiSquareDistance(hKnight, hTarget) > nDist * nDist && AiWalkToTarget(ptGame, hUnit, hKnight, 4))
			return;
		AiSetVelocity(hUnit, 2, 50, 0);
		if (AiWalkAway(ptGame, hUnit, hTarget, 10, TRUE))
			return;
		if (ptStats->Skill[2] >= 0)
		{
			AiUseSkillInMode(ptGame, hUnit, ptStats->Skmode[2], ptStats->Skill[2], hTarget, 0, 0);
			return;
		}
	}
	hNear = AiFindTargetInSight(ptGame, hUnit, &nNearDist, NULL);
	if (hNear && nNearDist < ptStats->aip2[ptGame->bDifficultyLevel])
	{
		if (ptStats->Skill[5] > 0 && ptGame->nFrame > ptAi->anParam[0] && SeedRoll(ptSeed, 100) < ptStats->aip4[ptGame->bDifficultyLevel])
		{
			AiUseSkillInMode(ptGame, hUnit, ptStats->Skmode[5], ptStats->Skill[5], hTarget, 0, 0);
			ptAi->anParam[0] = ptGame->nFrame + ptStats->aip3[ptGame->bDifficultyLevel];
			return;
		}
		if (SeedRoll(ptSeed, 100) < ptStats->aip5[ptGame->bDifficultyLevel])
		{
			if (ptStats->Skill[2] >= 0 && SeedRoll(ptSeed, 100) < ptStats->aip6[ptGame->bDifficultyLevel])
			{
				AiUseSkillInMode(ptGame, hUnit, ptStats->Skmode[2], ptStats->Skill[2], hNear, 0, 0);
				return;
			}
			if (ptStats->Skill[0] >= 0 && MonsterReadComponent(hUnit, 10) < 4)
			{
				AiUseSkillInMode(ptGame, hUnit, ptStats->Skmode[0], ptStats->Skill[0], hNear, 0, 0);
				return;
			}
		}
	}
	if (nDist > ptStats->aip8[ptGame->bDifficultyLevel] && SeedRoll(ptSeed, 100) < ptStats->aip7[ptGame->bDifficultyLevel])
	{
		AiWalkAround(ptGame, hUnit, hTarget, 6);
		return;
	}
	if (SeedRoll(ptSeed, 100) < 70)
		AiWalkToTargetFast(ptGame, hUnit, hTarget, 3, FALSE);
	else
		AiStand(ptGame, hUnit, 10);
}

void __fastcall AiMonQuillMother(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	UNIT *hTarget;
	MONSTATS *ptStats;
	BOOL fInReach;
	AICOMMAND tCommand;

	ptStats = ptParms->ptMonStats;
	fInReach = ptParms->fTargetInReach;
	hTarget = ptParms->hTarget;
	if (MonsterTestPrevModeGetHit(hUnit))
	{
		tCommand.nCommand = 1;
		tCommand.nArg1 = UnitGetType(hTarget);
		tCommand.nArg2 = UnitGetId(hTarget);
		AiCommandMinions(ptGame, hUnit, &tCommand);
		if (fInReach)
		{
			AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hTarget);
			return;
		}
		AiWalkToTarget(ptGame, hUnit, hTarget, AIMOVE_ALL);
		return;
	}
	if (fInReach)
	{
		if (SeedRoll(&hUnit->tSeed, 100) < ptStats->aip1[ptGame->bDifficultyLevel])
		{
			AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hTarget);
			return;
		}
		AiStand(ptGame, hUnit, ptStats->aip3[ptGame->bDifficultyLevel]);
		return;
	}
	if (SeedRoll(&hUnit->tSeed, 100) < ptStats->aip2[ptGame->bDifficultyLevel])
	{
		AiWalkToTarget(ptGame, hUnit, hTarget, AIMOVE_ALL);
		return;
	}
	AiStand(ptGame, hUnit, ptStats->aip4[ptGame->bDifficultyLevel]);
}

void __fastcall AiMonEvilHole(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	AIGENERAL *ptAi;
	MONSTATS *ptStats;
	int nDist;
	int eMode;
	int nClass;
	int nX;
	int nY;
	int nMode;
	GAMEROOM *hRoom;
	UNIT *hSpawn;

	nDist = ptParms->nDist;
	ptStats = ptParms->ptMonStats;
	ptAi = ptParms->ptAi;
	eMode = UnitGetMode(hUnit);
	if (ptAi->anParam[0] <= 0)
	{
		ptAi->anParam[0] = ptStats->aip2[ptGame->bDifficultyLevel] + ptGame->nFrame;
		ptAi->anParam[1] = ptStats->aip1[ptGame->bDifficultyLevel];
	}
	if (eMode == MONMODE_NEUTRAL)
	{
		if (nDist > 5)
		{
			AiStand(ptGame, hUnit, 5);
			return;
		}
		AiSetModeAtPoint(ptGame, hUnit, MONMODE_SKILL3, 0, 0);
		AiThinkIn(ptGame, hUnit, 20);
		return;
	}
	if (eMode == MONMODE_SKILL3)
	{
		AiSetModeAtPoint(ptGame, hUnit, MONMODE_SKILL4, 0, 0);
		AiThinkIn(ptGame, hUnit, 20);
		return;
	}
	if (eMode == MONMODE_SKILL4 && ptAi->anParam[1] > 0)
	{
		if (ptGame->nFrame > ptAi->anParam[0])
		{
			ptAi->anParam[0] = ptStats->aip2[ptGame->bDifficultyLevel] + ptGame->nFrame;
			MonsterGetSpecialPosition(hUnit, &nClass, &nX, &nY, &nMode, 0, 0);
			hRoom = RoomFindAt(UnitGetPathRoom(hUnit), nX, nY);
			if (hRoom)
			{
				hSpawn = MonsterSpawn(ptGame, hRoom, nX, nY, nClass, nMode, 2, 66);
				if (hSpawn)
				{
					ptAi->anParam[1]--;
					hSpawn->dwFlags0 |= 67239936;
				}
			}
		}
		AiThinkIn(ptGame, hUnit, ptStats->aip2[ptGame->bDifficultyLevel]);
		return;
	}
	AiSetModeAtPoint(ptGame, hUnit, MONMODE_DEATH, 0, 0);
}

void __fastcall AiMonTrapMissile(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	UNIT *hTarget;
	AIGENERAL *ptAi;
	MONSTATS *ptStats;
	int nDist;

	nDist = ptParms->nDist;
	hTarget = ptParms->hTarget;
	ptStats = ptParms->ptMonStats;
	ptAi = ptParms->ptAi;
	if (hTarget == NULL)
	{
		AiMonDie(ptGame, hUnit);
		return;
	}
	if (nDist > ptStats->aip1[ptGame->bDifficultyLevel])
	{
		AiMonDie(ptGame, hUnit);
		return;
	}
	if (ptAi->anParam[0] >= ptStats->aip2[ptGame->bDifficultyLevel])
	{
		AiMonDie(ptGame, hUnit);
		return;
	}
	if (!ptAi->anParam[1])
	{
		AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hTarget);
		ptAi->anParam[0]++;
		ptAi->anParam[1] = 1;
		return;
	}
	ptAi->anParam[1] = 0;
	AiStand(ptGame, hUnit, ptStats->aip3[ptGame->bDifficultyLevel]);
}

extern int AiMonTrapKind(GAME *ptGame, UNIT *hUnit);
__inline int AiMonTrapKind(GAME *ptGame, UNIT *hUnit)
{
	int nLevel;
	GAMEROOM *hRoom;
	MONREGION *ptRegion;

	hRoom = UnitGetPathRoom(hUnit);
	nLevel = DungeonRoomGetLevelId(hRoom);
	ptRegion = MonsterRegionGet(ptGame->aptMonRegions, nLevel);
	if (ptRegion->nTrapRoll < 0)
	{
		if (nLevel < 40)
			ptRegion->nTrapRoll = 0;
		else
			ptRegion->nTrapRoll = SeedBetween(&hUnit->tSeed, 0, 3);
	}
	return ptRegion->nTrapRoll;
}

void __fastcall AiMonTrapRightArrow(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	UNIT *hTarget;
	AIGENERAL *ptAi;
	MONSTATS *ptStats;
	int nDist;
	GAMECOORD tPos;
	GAMECOORD tTargetPos;

	nDist = ptParms->nDist;
	hTarget = ptParms->hTarget;
	ptStats = ptParms->ptMonStats;
	ptAi = ptParms->ptAi;
	if (nDist < ptStats->aip1[ptGame->bDifficultyLevel] || nDist > ptStats->aip2[ptGame->bDifficultyLevel])
	{
		AiStand(ptGame, hUnit, 40);
		return;
	}
	UnitGetPosition(hUnit, &tPos);
	UnitGetPosition(hTarget, &tTargetPos);
	if (ABS(tPos.dwX - tTargetPos.dwX) <= 2 && ptGame->nFrame > ptAi->anParam[0])
	{
		ptAi->anParam[0] = ptStats->aip3[ptGame->bDifficultyLevel] + ptGame->nFrame;
		switch (AiMonTrapKind(ptGame, hUnit))
		{
		case 1:
			if (ptStats->Skill[0] >= 0)
			{
				ptAi->anParam[2] = ptStats->aip4[ptGame->bDifficultyLevel] + ptGame->nFrame;
				AiUseSkillInMode(ptGame, hUnit, ptStats->Skmode[0], ptStats->Skill[0], hTarget, 0, 0);
				return;
			}
			break;
		default:
			AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hTarget);
			return;
		}
	}
	AiStand(ptGame, hUnit, 30);
}

void __fastcall AiMonTrapLeftArrow(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	UNIT *hTarget;
	AIGENERAL *ptAi;
	MONSTATS *ptStats;
	int nDist;
	GAMECOORD tPos;
	GAMECOORD tTargetPos;

	nDist = ptParms->nDist;
	hTarget = ptParms->hTarget;
	ptStats = ptParms->ptMonStats;
	ptAi = ptParms->ptAi;
	if (nDist < ptStats->aip1[ptGame->bDifficultyLevel] || nDist > ptStats->aip2[ptGame->bDifficultyLevel])
	{
		AiStand(ptGame, hUnit, 40);
		return;
	}
	UnitGetPosition(hUnit, &tPos);
	UnitGetPosition(hTarget, &tTargetPos);
	if (ABS(tPos.dwY - tTargetPos.dwY) <= 2 && ptGame->nFrame > ptAi->anParam[0])
	{
		ptAi->anParam[0] = ptStats->aip3[ptGame->bDifficultyLevel] + ptGame->nFrame;
		switch (AiMonTrapKind(ptGame, hUnit))
		{
		case 1:
			if (ptStats->Skill[0] >= 0)
			{
				ptAi->anParam[2] = ptStats->aip4[ptGame->bDifficultyLevel] + ptGame->nFrame;
				AiUseSkillInMode(ptGame, hUnit, ptStats->Skmode[0], ptStats->Skill[0], hTarget, 0, 0);
				return;
			}
			break;
		default:
			AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hTarget);
			return;
		}
	}
	AiStand(ptGame, hUnit, 30);
}

void __fastcall AiMonTrapPoison(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	UNIT *hTarget;
	AIGENERAL *ptAi;
	MONSTATS *ptStats;
	int nDist;

	nDist = ptParms->nDist;
	hTarget = ptParms->hTarget;
	ptStats = ptParms->ptMonStats;
	ptAi = ptParms->ptAi;
	if (hTarget == NULL)
	{
		AiMonDie(ptGame, hUnit);
		return;
	}
	if (nDist > ptStats->aip1[ptGame->bDifficultyLevel])
	{
		AiMonDie(ptGame, hUnit);
		return;
	}
	if (ptAi->anParam[0] >= ptStats->aip2[ptGame->bDifficultyLevel])
	{
		AiMonDie(ptGame, hUnit);
		return;
	}
	if (ptStats->Skill[0] >= 0 && !ptAi->anParam[1])
	{
		AiUseSkillInMode(ptGame, hUnit, ptStats->Skmode[0], ptStats->Skill[0], hTarget, 0, 0);
		ptAi->anParam[0]++;
		ptAi->anParam[1] = 1;
		return;
	}
	ptAi->anParam[1] = 0;
	AiStand(ptGame, hUnit, ptStats->aip3[ptGame->bDifficultyLevel]);
}

void __fastcall AiMonTrapNova(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	UNIT *hTarget;
	AIGENERAL *ptAi;
	MONSTATS *ptStats;
	int nDist;

	nDist = ptParms->nDist;
	hTarget = ptParms->hTarget;
	ptStats = ptParms->ptMonStats;
	ptAi = ptParms->ptAi;
	if (hTarget == NULL)
	{
		AiMonDie(ptGame, hUnit);
		return;
	}
	if (nDist > ptStats->aip1[ptGame->bDifficultyLevel])
	{
		AiMonDie(ptGame, hUnit);
		return;
	}
	if (ptAi->anParam[0] >= ptStats->aip2[ptGame->bDifficultyLevel])
	{
		AiMonDie(ptGame, hUnit);
		return;
	}
	if (ptStats->Skill[0] >= 0 && !ptAi->anParam[1])
	{
		AiUseSkillInMode(ptGame, hUnit, ptStats->Skmode[0], ptStats->Skill[0], hTarget, 0, 0);
		ptAi->anParam[0]++;
		ptAi->anParam[1] = 1;
		return;
	}
	ptAi->anParam[1] = 0;
	AiStand(ptGame, hUnit, ptStats->aip3[ptGame->bDifficultyLevel]);
}

void __fastcall AiMonTrapMelee(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	UNIT *hTarget;
	MONSTATS *ptStats;

	hTarget = ptParms->hTarget;
	ptStats = ptParms->ptMonStats;
	if (ptParms->fTargetInReach)
	{
		if (SeedRoll(&hUnit->tSeed, 100) < ptStats->aip1[ptGame->bDifficultyLevel])
		{
			AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hTarget);
			return;
		}
		AiStand(ptGame, hUnit, ptStats->aip2[ptGame->bDifficultyLevel]);
		return;
	}
	AiStand(ptGame, hUnit, 40);
}

void __fastcall AiMonInvisoSpawner(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	AIGENERAL *ptAi;
	MONSTATS *ptStats;
	int nDist;
	GAMEROOM *hRoom;
	int nClass;
	int nX;
	int nY;

	nDist = ptParms->nDist;
	ptStats = ptParms->ptMonStats;
	ptAi = ptParms->ptAi;
	if (!ptAi->anParam[0])
		ptAi->anParam[1] = ptStats->aip1[ptGame->bDifficultyLevel];
	if (nDist <= ptStats->aip2[ptGame->bDifficultyLevel])
	{
		if (ptAi->anParam[1] <= 0)
		{
			AiSetModeAtPoint(ptGame, hUnit, MONMODE_DEATH, 0, 0);
			return;
		}
		if (ptAi->anParam[0] <= ptGame->nFrame)
		{
			hRoom = UnitGetPathRoom(hUnit);
			nClass = MonsterResolvePopulationIndex(hRoom, MonStatsCheckClass(96));
			if (MonsterFindSpawnPoint(ptGame, hRoom, NULL, nClass, &nX, &nY, FALSE) && MonsterSpawn(ptGame, hRoom, nX, nY, nClass, MONMODE_NEUTRAL, 2, 66))
			{
				ptAi->anParam[1]--;
				ptAi->anParam[0] = ptGame->nFrame + ptStats->aip3[ptGame->bDifficultyLevel];
			}
			AiStand(ptGame, hUnit, 15);
			return;
		}
	}
	AiStand(ptGame, hUnit, 15);
}

void __fastcall AiMonMosquitoNest(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	UNIT *hTarget;
	AIGENERAL *ptAi;
	MONSTATS *ptStats;

	hTarget = ptParms->hTarget;
	ptAi = ptParms->ptAi;
	ptStats = ptParms->ptMonStats;
	if (ptParms->nDist <= ptStats->aip2[ptGame->bDifficultyLevel])
	{
		if (ptAi->anParam[1] > ptStats->aip1[ptGame->bDifficultyLevel])
		{
			AiMonDie(ptGame, hUnit);
			return;
		}
		if (ptStats->Skill[0] >= 0 && ptGame->nFrame > ptAi->anParam[0] && MonsterHasRoom(MonStatsCheckClass(334), UnitGetPathRoom(hUnit), UnitReadX(hUnit), UnitReadY(hUnit), FALSE))
		{
			ptAi->anParam[0] = ptGame->nFrame + ptStats->aip3[ptGame->bDifficultyLevel];
			ptAi->anParam[1]++;
			AiUseSkillInMode(ptGame, hUnit, ptStats->Skmode[0], ptStats->Skill[0], hTarget, 0, 0);
			return;
		}
		AiStand(ptGame, hUnit, 25);
		return;
	}
	AiStand(ptGame, hUnit, 25);
}

void __fastcall AiMonBoneWallInit(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	AIGENERAL *ptAi;

	ptAi = ptParms->ptAi;
	if (ptParms->ptMonStats == NULL || ptParms->ptMonStats->Skill[0] <= 0)
		return;
	ptAi->anParam[0] = ptGame->nFrame + SkillsReadParamTwo(ptParms->ptMonStats->Skill[0]);
}

void __fastcall AiMonBoneWall(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	if (ptParms->ptAi->anParam[0] < ptGame->nFrame)
	{
		AiSetModeAtPoint(ptGame, hUnit, MONMODE_DEATH, 0, 0);
		return;
	}
	AiStand(ptGame, hUnit, 15);
}

static UNIT *__fastcall AiMonFindWoundedFn(GAME *ptGame, UNIT *hUnit, UNIT *hCandidate, AIFINDRECORD *ptFind)
{
	AIMONWOUNDED *ptWounded = (AIMONWOUNDED *)ptFind;
	int nLife;

	if (UnitGetType(hCandidate) == UNIT_MONSTER && !MonsterUnitTestFieldC(hCandidate) && StatsUnitsTestSameAlignment(hUnit, hCandidate) && !StatsUnitGetAlignment(hCandidate) && AiSquareDistance(hUnit, hCandidate) <= ptWounded->nMaxDist)
	{
		nLife = UnitCalcLifePercent(hCandidate);
		if (nLife <= 75 && nLife < ptWounded->nLife)
		{
			ptWounded->nLife = nLife;
			ptWounded->hFound = hCandidate;
		}
	}
	return NULL;
}

static const int ganAiMonPriestAim[4][2] = { { -5, -5 }, { 5, -5 }, { 5, 5 }, { -5, 5 } };

void __fastcall AiMonHighPriest(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	UNIT *hTarget;
	AIGENERAL *ptAi;
	MONSTATS *ptStats;
	D2SEED *ptSeed;
	int nDist;
	int nSide;
	int nX;
	int nRoll;
	MISSILESTXT *ptMissile;
	BOOL fReach;

	nDist = ptParms->nDist;
	fReach = ptParms->fTargetInReach;
	hTarget = ptParms->hTarget;
	ptStats = ptParms->ptMonStats;
	ptSeed = &hUnit->tSeed;
	ptAi = ptParms->ptAi;
	if (!ptAi->anParam[0])
	{
		if (fReach)
		{
			nRoll = SeedRoll(ptSeed, 100);
			if (nRoll < ptStats->aip1[ptGame->bDifficultyLevel])
			{
				ptAi->anParam[0] = 1;
				AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hTarget);
				return;
			}
			AiWalkAway(ptGame, hUnit, hTarget, 6, TRUE);
			return;
		}
		if (ptStats->Skill[1] >= 0 && ptGame->nFrame > ptAi->anParam[1])
		{
			if (SeedRoll(ptSeed, 100) < ptStats->aip2[ptGame->bDifficultyLevel])
			{
				AIMONFIND tFind;
				UNIT *hWounded;

				tFind.tWounded.hFound = NULL;
				tFind.tWounded.nLife = 75;
				tFind.tWounded.nMaxDist = 2500;
				AiFind(ptGame, hUnit, &tFind.tFind, AiMonFindWoundedFn, 1);
				hWounded = tFind.tWounded.hFound;
				if (hWounded)
				{
					ptAi->anParam[1] = ptStats->aip3[ptGame->bDifficultyLevel] + ptGame->nFrame;
					AiUseSkillInMode(ptGame, hUnit, ptStats->Skmode[1], ptStats->Skill[1], hWounded, 0, 0);
					return;
				}
			}
		}
		if (ptStats->Skill[0] >= 0 && ptGame->nFrame > ptAi->anParam[1] && nDist < ptStats->aip8[ptGame->bDifficultyLevel])
		{
			if (SeedRoll(ptSeed, 100) < ptStats->aip4[ptGame->bDifficultyLevel])
			{
				nSide = SeedRoll(ptSeed, 4);
				nX = UnitReadX(hTarget) + ganAiMonPriestAim[nSide][0];
				AiUseSkillInMode(ptGame, hUnit, ptStats->Skmode[0], ptStats->Skill[0], hTarget, nX, UnitReadY(hTarget) + ganAiMonPriestAim[nSide][1]);
				ptAi->anParam[1] = ptGame->nFrame + 100;
				return;
			}
		}
		if (ptStats->aip5[ptGame->bDifficultyLevel] > 0 && ptStats->MissS[0] > 0)
		{
			ptMissile = MissilesGetRec(ptStats->MissS[0]);
			if (ptMissile && nDist < ptMissile->nRange - 2 && SeedRoll(ptSeed, 100) < ptStats->aip5[ptGame->bDifficultyLevel])
			{
				AiSetModeOnTarget(ptGame, hUnit, MONMODE_SKILL1, hTarget);
				return;
			}
		}
		nRoll = SeedRoll(ptSeed, 100);
		if (nRoll < 80)
		{
			if (nDist > ptStats->aip8[ptGame->bDifficultyLevel])
			{
				AiWalkToTargetStep(ptGame, hUnit, hTarget, 6);
				return;
			}
			AiWalkToTargetFast(ptGame, hUnit, hTarget, 3, FALSE);
			return;
		}
	}
	ptAi->anParam[0] = 1;
	if (fReach)
	{
		nRoll = SeedRoll(ptSeed, 100);
		if (nRoll < ptStats->aip7[ptGame->bDifficultyLevel])
		{
			AiSetModeOnTarget(ptGame, hUnit, MONMODE_SKILL1, hTarget);
			return;
		}
		nRoll = SeedRoll(ptSeed, 100);
		if (nRoll < ptStats->aip6[ptGame->bDifficultyLevel])
		{
			AiWalkAway(ptGame, hUnit, hTarget, 6, TRUE);
			ptAi->anParam[0] = 0;
			return;
		}
		nRoll = SeedRoll(ptSeed, 100);
		if (nRoll < 90)
		{
			AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hTarget);
			return;
		}
		AiStand(ptGame, hUnit, 10);
		return;
	}
	if (nDist < 6 && SeedRoll(ptSeed, 100) < ptStats->aip7[ptGame->bDifficultyLevel])
	{
		AiSetModeOnTarget(ptGame, hUnit, MONMODE_SKILL1, hTarget);
		return;
	}
	nRoll = SeedRoll(ptSeed, 100);
	if (nRoll < ptStats->aip6[ptGame->bDifficultyLevel])
	{
		ptAi->anParam[0] = 0;
		AiStand(ptGame, hUnit, 10);
		return;
	}
	nRoll = SeedRoll(ptSeed, 100);
	if (nRoll < 70)
	{
		AiWalkToTarget(ptGame, hUnit, hTarget, AIMOVE_ALL);
		return;
	}
	AiStepAside(ptGame, hUnit, 12);
}

static const int ganAiMonTurretNext[8][8] = {
	{ 0, 0, 1, 2, 5, 6, 7, 0 },
	{ 1, 1, 1, 2, 3, 6, 7, 0 },
	{ 1, 2, 2, 2, 3, 4, 7, 0 },
	{ 1, 2, 3, 3, 3, 4, 5, 6 },
	{ 1, 2, 3, 4, 4, 4, 5, 6 },
	{ 7, 2, 3, 4, 5, 5, 5, 6 },
	{ 7, 0, 3, 4, 5, 6, 6, 6 },
	{ 7, 0, 1, 4, 5, 6, 7, 7 },
};
static const int ganAiMonTurretAim[8][2] = {
	{ 1, 1 },
	{ 0, 1 },
	{ -1, 1 },
	{ -1, 0 },
	{ -1, -1 },
	{ 0, -1 },
	{ 1, -1 },
	{ 1, 0 },
};

void __fastcall AiMonDesertTurret(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	UNIT *hTarget;
	AIGENERAL *ptAi;
	MONSTATS *ptStats;
	int nDist;
	int nTargetX;
	int nTargetY;
	int nX;
	int nY;
	int nLast;
	int nSide;
	int nSpread;
	int nShotX;
	int nShotY;
	DWORD bDir;

	nDist = ptParms->nDist;
	hTarget = ptParms->hTarget;
	ptStats = ptParms->ptMonStats;
	ptAi = ptParms->ptAi;
	if (ptStats->Skill[0] >= 0 && !ptAi->anParam[0])
	{
		AiUseSkillInMode(ptGame, hUnit, ptStats->Skmode[0], ptStats->Skill[0], NULL, 0, 0);
		ptAi->anParam[2] = 0;
		ptAi->anParam[0] = ptGame->nFrame;
		return;
	}
	if (ptGame->nFrame < ptAi->anParam[0])
	{
		AiStand(ptGame, hUnit, 10);
		return;
	}
	if (nDist > ptStats->aip4[ptGame->bDifficultyLevel])
	{
		if (ptAi->anParam[1] > 0)
			ptAi->anParam[1]--;
		AiStand(ptGame, hUnit, 15);
		return;
	}
	nTargetX = UnitReadX(hTarget);
	nTargetY = UnitReadY(hTarget);
	nX = UnitReadX(hUnit);
	nY = UnitReadY(hUnit);
	bDir = UnitSetPositionExtra(hUnit, nTargetX, nTargetY);
	nLast = ptAi->anParam[2] % 8;
	nSide = MonsterRegionLookupTableB(bDir) % 8;
	ptAi->anParam[2] = ganAiMonTurretNext[nSide][nLast];
	nSpread = ptStats->aip5[ptGame->bDifficultyLevel];
	nShotX = nX + nSpread * ganAiMonTurretAim[ptAi->anParam[2]][0];
	nShotY = nY + nSpread * ganAiMonTurretAim[ptAi->anParam[2]][1];
	UnitSetTarget(hUnit, hTarget);
	if (ptStats->Skill[0] >= 0 && MonsterCanUseSkill(ptGame, hUnit, ptStats->Skill[0], hTarget, nShotX, nShotY) && MonsterCanUseSkill(ptGame, hUnit, ptStats->Skill[0], hTarget, UnitReadX(hTarget), UnitReadY(hTarget)))
	{
		AiUseSkillInMode(ptGame, hUnit, ptStats->Skmode[0], ptStats->Skill[0], NULL, nShotX, nShotY);
		PathSetTargetCoord(hUnit->ptPath, nShotX, nShotY);
		ptAi->anParam[1]++;
		if (ptAi->anParam[1] > ptStats->aip2[ptGame->bDifficultyLevel])
		{
			ptAi->anParam[0] = ptGame->nFrame + ptStats->aip3[ptGame->bDifficultyLevel];
			ptAi->anParam[1] = 0;
		}
		else
			ptAi->anParam[0] = ptGame->nFrame + ptStats->aip1[ptGame->bDifficultyLevel];
		return;
	}
	if (ptAi->anParam[1] > 0)
		ptAi->anParam[1]--;
	AiStand(ptGame, hUnit, 10);
}

void __fastcall AiMonMegademon(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	UNIT *hTarget;
	AIGENERAL *ptAi;
	MONSTATS *ptStats;
	D2SEED *ptSeed;
	BOOL fInReach;
	BOOL fInferno;
	int nDist;
	int nReach;
	void *hSkill;

	nDist = ptParms->nDist;
	fInReach = ptParms->fTargetInReach;
	ptStats = ptParms->ptMonStats;
	hTarget = ptParms->hTarget;
	ptAi = ptParms->ptAi;
	ptSeed = &hUnit->tSeed;
	hSkill = ptStats->Skill[0] >= 0 ? SkillsFindByKey(hUnit, ptStats->Skill[0], -1) : NULL;
	nReach = hSkill ? SkillsCalcNodeLevel(hUnit, hSkill, 1) : 0;
	if (nReach <= 0)
		nReach = 1;
	fInferno = StatsGetState(hUnit, STATE_INFERNO);
	if (ptStats->Skill[0] >= 0 && fInReach == FALSE && nDist < nReach && fInferno == FALSE)
	{
		if (ptGame->nFrame > ptAi->anParam[0])
		{
			if (SeedRoll(ptSeed, 100) < ptStats->aip1[ptGame->bDifficultyLevel])
			{
				ptAi->anParam[0] = ptStats->aip6[ptGame->bDifficultyLevel] + ptGame->nFrame;
				AiUseSkillInMode(ptGame, hUnit, ptStats->Skmode[0], ptStats->Skill[0], hTarget, 0, 0);
				return;
			}
		}
	}
	else if (fInferno)
		StatsUnitSetActiveStateBit(hUnit, STATE_INFERNO, 0);
	if (fInReach)
	{
		if (ptStats->Skill[0] >= 0 && ptGame->nFrame > ptAi->anParam[0] && SeedRoll(ptSeed, 100) < ptStats->aip2[ptGame->bDifficultyLevel])
		{
			ptAi->anParam[0] = ptStats->aip6[ptGame->bDifficultyLevel] + ptGame->nFrame;
			AiUseSkillInMode(ptGame, hUnit, ptStats->Skmode[0], ptStats->Skill[0], hTarget, 0, 0);
			return;
		}
		if (SeedRoll(ptSeed, 100) < ptStats->aip3[ptGame->bDifficultyLevel])
		{
			AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hTarget);
			return;
		}
		if (SeedRoll(ptSeed, 100) < ptStats->aip5[ptGame->bDifficultyLevel])
		{
			AiWalkToTargetFast(ptGame, hUnit, hTarget, 3, FALSE);
			return;
		}
		AiStand(ptGame, hUnit, 5);
		return;
	}
	if (SeedRoll(ptSeed, 100) < ptStats->aip4[ptGame->bDifficultyLevel])
	{
		AiWalkToTarget(ptGame, hUnit, hTarget, AIMOVE_ALL);
		return;
	}
	AiStand(ptGame, hUnit, 10);
}

void __fastcall AiMonArcaneTower(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	UNIT *hTarget;
	AIGENERAL *ptAi;
	MONSTATS *ptStats;

	hTarget = ptParms->hTarget;
	ptStats = ptParms->ptMonStats;
	ptAi = ptParms->ptAi;
	if (!ptAi->anParam[1])
		ptAi->anParam[1] = ptStats->aip1[ptGame->bDifficultyLevel];
	if (ptGame->nFrame < ptAi->anParam[2])
	{
		AiStand(ptGame, hUnit, 10);
		return;
	}
	if (ptStats->Skill[0] >= 0 && !ptAi->anParam[0])
	{
		AiUseSkillInMode(ptGame, hUnit, ptStats->Skmode[0], ptStats->Skill[0], hTarget, 0, 0);
		ptAi->anParam[1]--;
		if (ptAi->anParam[1] <= 0)
		{
			ptAi->anParam[0] = 1;
			ptAi->anParam[1] = ptStats->aip4[ptGame->bDifficultyLevel];
			ptAi->anParam[2] = ptStats->aip3[ptGame->bDifficultyLevel] + ptGame->nFrame;
			return;
		}
		ptAi->anParam[2] = ptStats->aip2[ptGame->bDifficultyLevel] + ptGame->nFrame;
		return;
	}
	AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hTarget);
	ptAi->anParam[1]--;
	if (ptAi->anParam[1] <= 0)
	{
		ptAi->anParam[0] = 0;
		ptAi->anParam[1] = ptStats->aip1[ptGame->bDifficultyLevel];
		ptAi->anParam[2] = ptStats->aip5[ptGame->bDifficultyLevel] + ptGame->nFrame;
		return;
	}
	ptAi->anParam[2] = ptStats->aip6[ptGame->bDifficultyLevel] + ptGame->nFrame;
}

void __fastcall AiMonPantherJavelin(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	UNIT *hTarget;
	UNIT *hNear;
	MONSTATS *ptStats;
	int nDist;
	AIFINDRECORD tFind;

	ptStats = ptParms->ptMonStats;
	nDist = ptParms->nDist;
	hTarget = ptParms->hTarget;
	hNear = AiFindTargetInSight(ptGame, hUnit, &nDist, NULL);
	if (nDist < 8 && SeedRoll(&hUnit->tSeed, 100) < ptStats->aip4[ptGame->bDifficultyLevel])
	{
		AiWalkAway(ptGame, hUnit, hTarget, 16, TRUE);
		return;
	}
	if (nDist > ptStats->aip6[ptGame->bDifficultyLevel] - 6 && SeedRoll(&hUnit->tSeed, 100) < ptStats->aip1[ptGame->bDifficultyLevel])
	{
		AiWalkAround(ptGame, hUnit, hTarget, 4);
		return;
	}
	if (hNear == NULL || nDist >= ptStats->aip6[ptGame->bDifficultyLevel])
	{
		tFind.tUnit.hUnit = NULL;
		tFind.tUnit.nDist = 2147483647;
		AiFind(ptGame, hUnit, &tFind, AiFindFamilyFn, 1);
		if (tFind.tUnit.hUnit && tFind.tUnit.nDist > ptStats->aip3[ptGame->bDifficultyLevel])
		{
			AiWalkToTarget(ptGame, hUnit, tFind.tUnit.hUnit, AIMOVE_ALL);
			return;
		}
		AiStand(ptGame, hUnit, ptStats->aip5[ptGame->bDifficultyLevel]);
		return;
	}
	if (SeedRoll(&hUnit->tSeed, 100) < ptStats->aip2[ptGame->bDifficultyLevel])
	{
		AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hNear);
		return;
	}
	AiStand(ptGame, hUnit, ptStats->aip5[ptGame->bDifficultyLevel]);
}

void __fastcall AiMonFetishBlowgun(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	UNIT *hTarget;
	AIGENERAL *ptAi;
	MONSTATS *ptStats;
	D2SEED *ptSeed;
	BOOL fInReach;
	int nDist;
	int nNearDist;
	UNIT *hNear;
	UNIT *hOther;
	AICOMMAND *ptCommand;

	ptAi = ptParms->ptAi;
	nDist = ptParms->nDist;
	fInReach = ptParms->fTargetInReach;
	hTarget = ptParms->hTarget;
	ptStats = ptParms->ptMonStats;
	ptSeed = &hUnit->tSeed;
	ptCommand = AiGetCommand(hUnit);
	if (ptCommand)
	{
		if (ptCommand->nCommand == 1)
		{
			hOther = SUnitFind(ptGame, ptCommand->nArg2, ptCommand->nArg1);
			if (hOther)
			{
				ptAi->anParam[0] = 0;
				ptAi->anParam[1] = 0;
				AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hOther);
				AiPopCommand(ptGame, hUnit);
				return;
			}
		}
		if (ptCommand->nCommand == 14)
		{
			hOther = SUnitFind(ptGame, ptCommand->nArg2, ptCommand->nArg1);
			if (hOther)
			{
				ptAi->anParam[0] = 0;
				ptAi->anParam[1] = 0;
				AiSetVelocity(hUnit, 13, 50, 0);
				AiWalkToTarget(ptGame, hUnit, hOther, 0);
				AiPopCommand(ptGame, hUnit);
				return;
			}
		}
		AiPopCommand(ptGame, hUnit);
	}
	if (fInReach == FALSE && nDist > ptStats->aip1[ptGame->bDifficultyLevel])
	{
		AiSetVelocity(hUnit, 0, 50, 0);
		AiWalkAround(ptGame, hUnit, hTarget, 6);
		return;
	}
	if ((fInReach || nDist < 6) && SeedRoll(ptSeed, 100) < ptStats->aip2[ptGame->bDifficultyLevel])
		ptAi->anParam[0] = 2;
	hNear = AiFindTargetInSight(ptGame, hUnit, &nNearDist, NULL);
	switch (ptAi->anParam[0])
	{
	case 0:
		ptAi->anParam[1]++;
		if (ptAi->anParam[1] > (SeedRoll(ptSeed, 3) + 3))
		{
			ptAi->anParam[0] = 1;
			ptAi->anParam[1] = 0;
		}
		if (hNear)
			AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hNear);
		else
			AiWalkToTargetFast(ptGame, hUnit, hTarget, 4, FALSE);
		return;
	case 1:
		ptAi->anParam[0] = 0;
		ptAi->anParam[1] = 0;
		AiSetVelocity(hUnit, 0, 50, 0);
		if (!AiWalkToTargetFast(ptGame, hUnit, hTarget, 6, TRUE))
			AiStand(ptGame, hUnit, 10);
		return;
	case 2:
		if (nDist > 12)
		{
			if (SeedRoll(ptSeed, 100) >= 20 || !AiWalkToTargetFast(ptGame, hUnit, hTarget, 4, TRUE))
			{
				ptAi->anParam[0] = 0;
				ptAi->anParam[1] = 0;
				AiStand(ptGame, hUnit, 10);
			}
		}
		else
		{
			AiSetVelocity(hUnit, 2, 50, 0);
			if (!AiWalkAway(ptGame, hUnit, hTarget, 14, TRUE))
			{
				AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hNear);
				ptAi->anParam[0] = 0;
				ptAi->anParam[1] = 0;
			}
		}
		return;
	default:
		AiStand(ptGame, hUnit, 10);
		return;
	}
}

void __fastcall AiMonReanimatedHorde(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	UNIT *hTarget;
	MONSTATS *ptStats;
	D2SEED *ptSeed;
	BOOL fInReach;
	int nDist;

	nDist = ptParms->nDist;
	fInReach = ptParms->fTargetInReach;
	hTarget = ptParms->hTarget;
	ptStats = ptParms->ptMonStats;
	ptSeed = &hUnit->tSeed;
	UnitSetFlag0(hUnit, 14);
	if (fInReach)
	{
		if (SeedRoll(ptSeed, 100) < ptStats->aip1[ptGame->bDifficultyLevel])
		{
			AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hTarget);
			return;
		}
		AiStand(ptGame, hUnit, ptStats->aip2[ptGame->bDifficultyLevel]);
		return;
	}
	if (ptStats->Skill[1] >= 0 && AiThinkSees(hUnit, hTarget) && nDist < ptStats->aip3[ptGame->bDifficultyLevel] && nDist > 5 && SeedRoll(ptSeed, 100) < ptStats->aip4[ptGame->bDifficultyLevel])
	{
		AiUseSkillInMode(ptGame, hUnit, ptStats->Skmode[1], ptStats->Skill[1], hTarget, 0, 0);
		return;
	}
	if (SeedRoll(ptSeed, 100) < ptStats->aip5[ptGame->bDifficultyLevel])
	{
		AiWalkToTarget(ptGame, hUnit, hTarget, 0);
		return;
	}
	if (SeedRoll(ptSeed, 100) < ptStats->aip6[ptGame->bDifficultyLevel])
	{
		AiWalkToDistance(ptGame, hUnit, hTarget, 4, 0);
		return;
	}
	AiStand(ptGame, hUnit, ptStats->aip7[ptGame->bDifficultyLevel]);
}

static UNIT *__fastcall AiMonFindImpFn(GAME *ptGame, UNIT *hUnit, UNIT *hCandidate, AIFINDRECORD *ptFind)
{
	if (hUnit == hCandidate)
		return NULL;
	if (UnitGetType(hCandidate) != UNIT_MONSTER)
		return NULL;
	if (MonsterUnitTestFieldC(hCandidate))
		return NULL;
	if (MonsterGetClassBase(hCandidate) != MonStatsCheckClass(492))
		return NULL;
	if (!StatsUnitsTestSameAlignment(hUnit, hCandidate))
		return NULL;
	if (StatsUnitGetAlignment(hCandidate))
		return NULL;
	if (SUnitGetOwner(ptGame, hUnit))
		return NULL;
	if (MonsterReadAi(hCandidate)->anParam[0] != -1)
		return NULL;
	if (AiSquareDistance(hUnit, hCandidate) > (int)ptFind->dwMax)
		return NULL;
	return hCandidate;
}

static void AiMonOfferMount(UNIT *hImp, UNIT *hMount);	/* FIT: static (extern before) only for the fold order of the link; its word has no witness */
static __inline void AiMonOfferMount(UNIT *hImp, UNIT *hMount)
{
	AIGENERAL *ptAi;
	UNIT *hOther;

	ptAi = MonsterReadAi(hImp);
	if (hMount)
	{
		hOther = SUnitFind(SUnitGetGame(hImp), UNIT_MONSTER, ptAi->anParam[0]);
		if (hOther && AiSquareDistance(hImp, hMount) > AiSquareDistance(hImp, hOther))
			return;
		ptAi->anParam[0] = UnitGetId(hMount);
		return;
	}
	ptAi->anParam[0] = -1;
}

void __fastcall AiMonSiegeTower(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	UNIT *hTarget;
	UNIT *hRider;
	UNIT *hImp;
	MONSTATS *ptStats;
	AIFINDRECORD tFind;

	hTarget = ptParms->hTarget;
	ptStats = ptParms->ptMonStats;
	hRider = SUnitGetOwner(ptGame, hUnit);
	if ((hRider == NULL || SUnitIsDead(hRider)) && hTarget)
	{
		tFind.adwRecord[0] = 400;
		tFind.adwRecord[1] = 0;
		hImp = AiFind(ptGame, hUnit, &tFind, AiMonFindImpFn, 1);
		if (hImp)
		{
			AiMonOfferMount(hImp, hUnit);
			AiStand(ptGame, hUnit, ptStats->aip1[ptGame->bDifficultyLevel]);
		}
	}
	AiStand(ptGame, hUnit, ptStats->aip1[ptGame->bDifficultyLevel]);
}

void __fastcall AiMonSiegeBeast(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	UNIT *hTarget;
	UNIT *hRider;
	UNIT *hImp;
	MONSTATS *ptStats;
	D2SEED *ptSeed;
	int nDist;
	BOOL fInReach;
	int nRange;
	int nHaste;
	AIFINDRECORD tFind;

	nDist = ptParms->nDist;
	fInReach = ptParms->fTargetInReach;
	hTarget = ptParms->hTarget;
	ptStats = ptParms->ptMonStats;
	ptSeed = &hUnit->tSeed;
	hRider = SUnitGetOwner(ptGame, hUnit);
	if (MonsterUnitTestFieldC(hUnit))
		return;
	if (hRider == NULL && !StatsUnitGetAlignment(hUnit))
	{
		nRange = ptStats->aip1[ptGame->bDifficultyLevel];
		tFind.dwMax = nRange * nRange;
		hImp = AiFind(ptGame, hUnit, &tFind, AiMonFindImpFn, 1);
		if (hImp)
			AiMonOfferMount(hImp, hUnit);
	}
	if (fInReach)
	{
		if (ptStats->Skill[0] >= 0 && SeedRoll(ptSeed, 100) < ptStats->aip3[ptGame->bDifficultyLevel])
		{
			AiUseSkillInMode(ptGame, hUnit, ptStats->Skmode[0], ptStats->Skill[0], NULL, 0, 0);
			return;
		}
		if (SeedRoll(ptSeed, 100) < ptStats->aip2[ptGame->bDifficultyLevel])
		{
			AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hTarget);
			return;
		}
		AiStand(ptGame, hUnit, ptStats->aip4[ptGame->bDifficultyLevel]);
		return;
	}
	else if (ptStats->Skill[0] >= 0 && nDist < SkillsReadParamFive(ptStats->Skill[0]) && SeedRoll(ptSeed, 100) < ptStats->aip5[ptGame->bDifficultyLevel])
	{
		AiUseSkillInMode(ptGame, hUnit, ptStats->Skmode[0], ptStats->Skill[0], NULL, 0, 0);
		return;
	}
	if (AiThinkSees(hUnit, hTarget) && SeedRoll(ptSeed, 100) < ptStats->aip6[ptGame->bDifficultyLevel])
	{
		nHaste = ptStats->aip7[ptGame->bDifficultyLevel];
		AiSetVelocity(hUnit, 0, AiLimit(nHaste, 0, 127), 0);
		AiWalkToDistance(ptGame, hUnit, hTarget, 12, 0);
		return;
	}
	AiWalkToDistance(ptGame, hUnit, hTarget, 12, 0);
}

void __fastcall AiMonMinion(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	UNIT *hTarget;
	UNIT *hOther;
	MONSTATS *ptStats;
	BOOL fInReach;
	BOOL fOrdered;
	AICOMMAND *ptCommand;

	fInReach = ptParms->fTargetInReach;
	hTarget = ptParms->hTarget;
	ptStats = ptParms->ptMonStats;
	fOrdered = FALSE;
	ptCommand = AiGetCommand(hUnit);
	if (ptCommand)
	{
		if (ptCommand->nCommand != 1 || ptCommand->nArg3 <= ptGame->nFrame)
			AiPopCommand(ptGame, hUnit);
		else
		{
			hOther = SUnitFind(ptGame, ptCommand->nArg1, ptCommand->nArg2);
			if (hOther == NULL || SUnitIsDead(hOther))
				AiPopCommand(ptGame, hUnit);
			else
			{
				fOrdered = TRUE;
				if (hTarget != hOther)
				{
					hTarget = hOther;
					UnitGetProximityMetric(hUnit, hOther);
					fInReach = UnitTestPositionClear(hUnit, hOther, 0);
				}
			}
		}
	}
	if (fInReach)
	{
		if (fOrdered == FALSE && SeedRoll(&hUnit->tSeed, 100) >= ptStats->aip1[ptGame->bDifficultyLevel])
		{
			AiStand(ptGame, hUnit, ptStats->aip2[ptGame->bDifficultyLevel]);
			return;
		}
		if (SeedRoll(&hUnit->tSeed, 100) < ptStats->aip2[ptGame->bDifficultyLevel])
		{
			AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK2, hTarget);
			return;
		}
		AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hTarget);
		return;
	}
	if (fOrdered == FALSE && SeedRoll(&hUnit->tSeed, 100) >= ptStats->aip3[ptGame->bDifficultyLevel])
	{
		AiStand(ptGame, hUnit, ptStats->aip4[ptGame->bDifficultyLevel]);
		return;
	}
	AiWalkToTarget(ptGame, hUnit, hTarget, 0);
}

void __fastcall AiMonSuicideMinion(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	UNIT *hTarget;
	AIGENERAL *ptAi;
	MONSTATS *ptStats;
	BOOL fInReach;

	ptStats = ptParms->ptMonStats;
	fInReach = ptParms->fTargetInReach;
	hTarget = ptParms->hTarget;
	ptAi = ptParms->ptAi;
	if (ptAi->anParam[0] && ptGame->nFrame > ptAi->anParam[0])
	{
		AiSetModeOnTarget(ptGame, hUnit, MONMODE_DEATH, hTarget);
		return;
	}
	if (!ptAi->anParam[0])
	{
		if (fInReach)
		{
			ptAi->anParam[0] = ptStats->aip5[ptGame->bDifficultyLevel] + ptGame->nFrame;
			AiStand(ptGame, hUnit, ptStats->aip2[ptGame->bDifficultyLevel]);
			return;
		}
		if (SeedRoll(&hUnit->tSeed, 100) < ptStats->aip3[ptGame->bDifficultyLevel])
		{
			AiWalkToTarget(ptGame, hUnit, hTarget, 0);
			return;
		}
		AiStand(ptGame, hUnit, ptStats->aip2[ptGame->bDifficultyLevel]);
		return;
	}
	AiStand(ptGame, hUnit, ptStats->aip2[ptGame->bDifficultyLevel]);
}

void __fastcall AiMonSuccubus(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	UNIT *hTarget;
	UNIT *hNear;
	MONSTATS *ptStats;
	D2SEED *ptSeed;
	BOOL fInReach;
	int nDist;

	nDist = ptParms->nDist;
	fInReach = ptParms->fTargetInReach;
	hTarget = ptParms->hTarget;
	ptStats = ptParms->ptMonStats;
	ptSeed = &hUnit->tSeed;
	if (!StatsFindListByMask(hTarget, 32) && nDist < ptStats->aip4[ptGame->bDifficultyLevel] && SeedRoll(ptSeed, 100) < ptStats->aip3[ptGame->bDifficultyLevel])
	{
		if (ptStats->Skill[0] > 0 && UnitCalcLifePercent(hTarget) >= ptStats->aip7[ptGame->bDifficultyLevel])
		{
			AiUseSkillInMode(ptGame, hUnit, ptStats->Skmode[0], ptStats->Skill[0], hTarget, 0, 0);
			return;
		}
		if (ptStats->Skill[1] > 0 && UnitCalcLifePercent(hUnit) <= ptStats->aip8[ptGame->bDifficultyLevel])
		{
			AiUseSkillInMode(ptGame, hUnit, ptStats->Skmode[1], ptStats->Skill[1], hTarget, 0, 0);
			return;
		}
		if (ptStats->Skill[2] > 0 && (StatsUnitCalcMaxHp(hTarget) > StatsUnitCalcMaxMana(hTarget) || UnitGetType(hTarget) != UNIT_PLAYER))
		{
			AiUseSkillInMode(ptGame, hUnit, ptStats->Skmode[2], ptStats->Skill[2], hTarget, 0, 0);
			return;
		}
		if (ptStats->Skill[3] > 0 && UnitGetType(hTarget) == UNIT_PLAYER)
		{
			AiUseSkillInMode(ptGame, hUnit, ptStats->Skmode[3], ptStats->Skill[3], hTarget, 0, 0);
			return;
		}
	}
	if (fInReach)
	{
		if (SeedRoll(ptSeed, 100) < ptStats->aip1[ptGame->bDifficultyLevel])
		{
			AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hTarget);
			return;
		}
		AiStand(ptGame, hUnit, ptStats->aip5[ptGame->bDifficultyLevel]);
		return;
	}
	if (ptStats->Skill[4] > 0 && ptStats->aip8[ptGame->bDifficultyLevel] > 0)
	{
		hNear = AiFindTargetInSight(ptGame, hUnit, &nDist, NULL);
		if (hNear && SeedRoll(ptSeed, 100) < ptStats->aip8[ptGame->bDifficultyLevel])
		{
			AiUseSkillInMode(ptGame, hUnit, ptStats->Skmode[4], ptStats->Skill[4], hNear, 0, 0);
			return;
		}
	}
	if (SeedRoll(ptSeed, 100) < ptStats->aip2[ptGame->bDifficultyLevel])
	{
		AiWalkToTarget(ptGame, hUnit, hTarget, 0);
		return;
	}
	AiStand(ptGame, hUnit, ptStats->aip6[ptGame->bDifficultyLevel]);
}

void __fastcall AiMonSuccubusWitch(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	UNIT *hTarget;
	MONSTATS *ptStats;
	D2SEED *ptSeed;
	BOOL fInReach;
	int nDist;

	nDist = ptParms->nDist;
	fInReach = ptParms->fTargetInReach;
	hTarget = ptParms->hTarget;
	ptStats = ptParms->ptMonStats;
	ptSeed = &hUnit->tSeed;
	if (hTarget && !StatsFindListByMask(hTarget, 32) && nDist < ptStats->aip4[ptGame->bDifficultyLevel] && SeedRoll(ptSeed, 100) < ptStats->aip3[ptGame->bDifficultyLevel])
	{
		if (ptStats->Skill[0] > 0 && UnitCalcLifePercent(hTarget) >= ptStats->aip7[ptGame->bDifficultyLevel])
		{
			AiUseSkillInMode(ptGame, hUnit, ptStats->Skmode[0], ptStats->Skill[0], hTarget, 0, 0);
			return;
		}
		if (ptStats->Skill[1] > 0 && UnitCalcLifePercent(hUnit) <= ptStats->aip8[ptGame->bDifficultyLevel])
		{
			AiUseSkillInMode(ptGame, hUnit, ptStats->Skmode[1], ptStats->Skill[1], hTarget, 0, 0);
			return;
		}
		if (ptStats->Skill[2] > 0 && (StatsUnitCalcMaxHp(hTarget) > StatsUnitCalcMaxMana(hTarget) || UnitGetType(hTarget) != UNIT_PLAYER))
		{
			AiUseSkillInMode(ptGame, hUnit, ptStats->Skmode[2], ptStats->Skill[2], hTarget, 0, 0);
			return;
		}
		if (ptStats->Skill[3] > 0 && UnitGetType(hTarget) == UNIT_PLAYER)
		{
			AiUseSkillInMode(ptGame, hUnit, ptStats->Skmode[3], ptStats->Skill[3], hTarget, 0, 0);
			return;
		}
	}
	if (fInReach)
	{
		if (SeedRoll(ptSeed, 100) < ptStats->aip3[ptGame->bDifficultyLevel] && AiWalkAway(ptGame, hUnit, hTarget, (BYTE)ptStats->aip4[ptGame->bDifficultyLevel], TRUE))
			return;
		if (SeedRoll(ptSeed, 100) < ptStats->aip1[ptGame->bDifficultyLevel])
		{
			AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hTarget);
			return;
		}
		AiStand(ptGame, hUnit, ptStats->aip6[ptGame->bDifficultyLevel]);
		return;
	}
	if (ptStats->Skill[4] >= 0 && ptStats->aip8[ptGame->bDifficultyLevel] > 0 && SeedRoll(ptSeed, 100) < ptStats->aip5[ptGame->bDifficultyLevel])
	{
		UNIT *hNear;

		hNear = AiFindTargetInSight(ptGame, hUnit, &nDist, NULL);
		if (hNear && SeedRoll(ptSeed, 100) < ptStats->aip8[ptGame->bDifficultyLevel])
		{
			AiUseSkillInMode(ptGame, hUnit, ptStats->Skmode[4], ptStats->Skill[4], hNear, 0, 0);
			return;
		}
	}
	if (nDist < ptStats->aip4[ptGame->bDifficultyLevel] && SeedRoll(ptSeed, 100) < ptStats->aip3[ptGame->bDifficultyLevel] && AiWalkAway(ptGame, hUnit, hTarget, (BYTE)ptStats->aip4[ptGame->bDifficultyLevel], TRUE))
		return;
	if (ptStats->Skill[4] < 0)
	{
		UNIT *hNear;

		hNear = AiFindTargetInSight(ptGame, hUnit, &nDist, NULL);
		if (hNear && SeedRoll(ptSeed, 100) < ptStats->aip5[ptGame->bDifficultyLevel])
		{
			AiSetModeOnTarget(ptGame, hUnit, MONMODE_SKILL2, hNear);
			return;
		}
	}
	if (SeedRoll(ptSeed, 100) < ptStats->aip2[ptGame->bDifficultyLevel])
	{
		AiWalkToTarget(ptGame, hUnit, hTarget, 0);
		return;
	}
	if (SeedRoll(ptSeed, 100) >= 50 || !AiWalkToTargetFast(ptGame, hUnit, hTarget, 6, TRUE))
		AiStand(ptGame, hUnit, ptStats->aip6[ptGame->bDifficultyLevel]);
}

void __fastcall AiMonSpecialFrenzy(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	UNIT *hTarget;
	D2SEED *ptSeed;

	hTarget = ptParms->hTarget;
	ptSeed = &hUnit->tSeed;
	if (ptParms->fTargetInReach)
	{
		if (SeedRoll(ptSeed, 100) < 95)
		{
			if (SeedRoll(ptSeed, 1))
				AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hTarget);
			else
				AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK2, hTarget);
			return;
		}
		AiStand(ptGame, hUnit, 10);
		return;
	}
	if (SeedRoll(ptSeed, 100) < 89)
	{
		AiWalkToTarget(ptGame, hUnit, hTarget, 0);
		return;
	}
	AiStand(ptGame, hUnit, 10);
}

static UNIT *__fastcall AiMonFindMinionFn(GAME *ptGame, UNIT *hUnit, UNIT *hCandidate, AIFINDRECORD *ptFind)
{
	AIMONMINIONS *ptMinions = (AIMONMINIONS *)ptFind;

	if (hUnit != hCandidate && UnitGetType(hCandidate) == UNIT_MONSTER && MonStatsCheckClass(MonsterGetClassBase(hCandidate)) == 453 && !MonsterUnitTestFieldC(hCandidate) && !SUnitIsHostile(ptGame, hUnit, hCandidate) && !StatsGetState(hCandidate, STATE_BLOODLUST))
	{
		ptMinions->nCount++;
		if (ptMinions->hWeak == NULL && AiSquareDistance(hUnit, hCandidate) <= ptMinions->nWeakDist && UnitCalcLifePercent(hCandidate) < ptMinions->nLife)
			ptMinions->hWeak = hCandidate;
		if (ptMinions->hFrenzy == NULL && AiSquareDistance(hUnit, hCandidate) <= ptMinions->nFrenzyDist && !MonsterUniqueTestFlags(hCandidate, MONUNIQUE_UNIQUE))
			ptMinions->hFrenzy = hCandidate;
	}
	return NULL;
}

void __fastcall AiMonOverseer(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	UNIT *hTarget;
	UNIT *hAttacker;
	UNIT *hWeak;
	UNIT *hFrenzy;
	AIGENERAL *ptAi;
	MONSTATS *ptStats;
	D2SEED *ptSeed;
	BOOL fInReach;
	int nDist;
	int nCount;
	AIMONFIND tFind;

	nDist = ptParms->nDist;
	fInReach = ptParms->fTargetInReach;
	hTarget = ptParms->hTarget;
	ptStats = ptParms->ptMonStats;
	ptSeed = &hUnit->tSeed;
	ptAi = ptParms->ptAi;
	A5Q1MonsterSeen(ptGame, hUnit);
	hAttacker = AiGetHostileAttacker(ptGame, hUnit);
	if (ptStats->Skill[0] >= 0 && MonsterTestPrevModeGetHit(hUnit) && ptGame->nFrame > ptAi->anParam[0] && hAttacker && MonsterHasSkill(hUnit, ptStats->Skill[0]))
	{
		AiUseSkillInMode(ptGame, hUnit, ptStats->Skmode[0], ptStats->Skill[0], hAttacker, 0, 0);
		ptAi->anParam[0] = ptGame->nFrame + ptStats->aip1[ptGame->bDifficultyLevel];
		return;
	}
	if (fInReach && SeedRoll(ptSeed, 100) < ptStats->aip6[ptGame->bDifficultyLevel])
	{
		if (SeedRoll(ptSeed, 100) < ptStats->aip7[ptGame->bDifficultyLevel])
			AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK2, hTarget);
		else
			AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hTarget);
		return;
	}
	tFind.tMinions.nWeakDist = 576;
	tFind.tMinions.nFrenzyDist = 400;
	tFind.tMinions.nLife = 50;
	tFind.tMinions.hWeak = NULL;
	tFind.tMinions.hFrenzy = NULL;
	tFind.tMinions.nCount = 0;
	AiFind(ptGame, hUnit, &tFind.tFind, AiMonFindMinionFn, 1);
	hWeak = tFind.tMinions.hWeak;
	hFrenzy = tFind.tMinions.hFrenzy;
	nCount = tFind.tMinions.nCount;
	if (ptStats->Skill[1] >= 0 && hWeak && SeedRoll(ptSeed, 100) < ptStats->aip2[ptGame->bDifficultyLevel] && MonsterHasSkill(hUnit, ptStats->Skill[1]))
	{
		AiUseSkillInMode(ptGame, hUnit, ptStats->Skmode[1], ptStats->Skill[1], hWeak, 0, 0);
		return;
	}
	if (ptStats->Skill[2] && hFrenzy && SeedRoll(ptSeed, 100) < ptStats->aip3[ptGame->bDifficultyLevel] && StatsUnitGetAlignment(hUnit) != 2 && MonsterHasSkill(hUnit, ptStats->Skill[2]))
	{
		AiUseSkillInMode(ptGame, hUnit, ptStats->Skmode[2], ptStats->Skill[2], hFrenzy, 0, 0);
		return;
	}
	if (nCount)
	{
		if (nDist < ptStats->aip4[ptGame->bDifficultyLevel] - ptStats->aip5[ptGame->bDifficultyLevel])
		{
			AiWalkAway(ptGame, hUnit, hTarget, (BYTE)(ptStats->aip4[ptGame->bDifficultyLevel] - nDist), FALSE);
			return;
		}
		if (nDist > ptStats->aip5[ptGame->bDifficultyLevel] + ptStats->aip4[ptGame->bDifficultyLevel])
		{
			AiWalkToTarget(ptGame, hUnit, hTarget, 0);
			return;
		}
		if (SeedRoll(ptSeed, 100) < 50)
		{
			AiWalkToTargetFast(ptGame, hUnit, hTarget, 5, FALSE);
			return;
		}
		AiStand(ptGame, hUnit, 10);
		return;
	}
	if (SeedRoll(ptSeed, 100) < 60)
	{
		AiWalkToTarget(ptGame, hUnit, hTarget, 0);
		return;
	}
	AiStand(ptGame, hUnit, 10);
}

static UNIT *__fastcall AiMonCountMinionsFn(GAME *ptGame, UNIT *hUnit, UNIT *hCandidate, AIFINDRECORD *ptFind)
{
	if (hUnit != hCandidate && UnitGetType(hCandidate) == UNIT_MONSTER && !MonsterUnitTestFieldC(hCandidate))
	{
		switch (MonStatsCheckClass(MonsterGetClassBase(hCandidate)))
		{
		case 453:
		case 461:
			if (!StatsUnitGetAlignment(hCandidate))
				ptFind->nCount++;
			break;
		}
	}
	return NULL;
}

void __fastcall AiMonMinionSpawner(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	UNIT *hTarget;
	AIGENERAL *ptAi;
	MONSTATS *ptStats;
	AIFINDRECORD tFind;

	hTarget = ptParms->hTarget;
	ptAi = ptParms->ptAi;
	ptStats = ptParms->ptMonStats;
	if (ptAi->anParam[1] >= ptStats->aip1[ptGame->bDifficultyLevel])
		return;
	if (ptParms->nDist > ptStats->aip4[ptGame->bDifficultyLevel])
	{
		AiStand(ptGame, hUnit, ptStats->aip2[ptGame->bDifficultyLevel]);
		return;
	}
	if (ptGame->nFrame < ptAi->anParam[0])
	{
		AiStand(ptGame, hUnit, ptStats->aip2[ptGame->bDifficultyLevel]);
		return;
	}
	tFind.nCount = 0;
	AiFind(ptGame, hUnit, &tFind, AiMonCountMinionsFn, 1);
	if (ptStats->Skill[0] >= 0 && tFind.nCount < ptStats->aip2[ptGame->bDifficultyLevel])
	{
		ptAi->anParam[0] = ptStats->aip3[ptGame->bDifficultyLevel] + ptGame->nFrame;
		ptAi->anParam[1]++;
		AiUseSkillInMode(ptGame, hUnit, ptStats->Skmode[0], ptStats->Skill[0], hTarget, 0, 0);
		return;
	}
	AiStand(ptGame, hUnit, ptStats->aip2[ptGame->bDifficultyLevel]);
}

static const int ganAiMonRiderSkills[2][2] = { { 2, 0 }, { 4, 0 } }; extern const int gnAiMonRiderSkills = sizeof(ganAiMonRiderSkills) / sizeof(ganAiMonRiderSkills[0]);

void __fastcall AiMonSpecialRiderInit(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	int nPick;
	int i;

	nPick = SeedRoll(&hUnit->tSeed, 2);
	for (i = 0; i < 2; i++)
	{
		nPick = (nPick + 1) % 2;
		if (SkillsFindByKey(hUnit, ptParms->ptMonStats->Skill[ganAiMonRiderSkills[nPick][0]], -1))
		{
			ptParms->ptAi->anParam[1] = ganAiMonRiderSkills[nPick][0];
			ptParms->ptAi->anParam[2] = ganAiMonRiderSkills[nPick][1];
			return;
		}
	}
	ptParms->ptAi->anParam[1] = 0;
	ptParms->ptAi->anParam[2] = 0;
}

__inline void AiRiderLeave(GAME *ptGame, UNIT *hUnit, MONSTATS *ptImp)
{
	AiUseSkillNearby(hUnit, ptImp->aip2[ptGame->bDifficultyLevel], ptImp->Skill[0], ptImp->Skmode[0]);
	MonsterReadAi(hUnit)->anParam[0] = -1;
}

void __fastcall AiMonSpecialRider(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	UNIT *hTarget;
	UNIT *hMount;
	AIGENERAL *ptAi;
	D2SEED *ptSeed;
	int nDist;
	int nSkill;
	int fScatter;
	int nX;
	int nY;
	MONSTATS *aptStats[2];

	nDist = ptParms->nDist;
	hTarget = ptParms->hTarget;
	ptAi = ptParms->ptAi;
	hMount = SUnitGetOwner(ptGame, hUnit);
	if (!StatsGetState(hUnit, 143) || hMount == NULL)
	{
		AiThinkSet(ptGame, hUnit, MonsterReadAi(hUnit), 0);
		AiStand(ptGame, hUnit, 1);
		return;
	}
	aptStats[0] = MonStatsGetRec(492);
	aptStats[1] = MonStatsGetRec(493);
	ptSeed = &hUnit->tSeed;
	if (nDist > 24 || SUnitIsDead(hMount) || StatsUnitGetAlignment(hMount))
	{
		AiRiderLeave(ptGame, hUnit, aptStats[0]);
		return;
	}
	if (!ptAi->anParam[1])
	{
		AiRiderLeave(ptGame, hUnit, aptStats[0]);
		return;
	}
	if (nDist < aptStats[1]->aip2[ptGame->bDifficultyLevel] && SeedRoll(ptSeed, 100) < aptStats[1]->aip3[ptGame->bDifficultyLevel])
	{
		nSkill = ptParms->ptAi->anParam[1];
		fScatter = ptParms->ptAi->anParam[2];
		nX = UnitReadX(hTarget);
		nY = UnitReadY(hTarget);
		if (fScatter)
		{
			nX += SeedRoll(ptSeed, aptStats[1]->aip4[ptGame->bDifficultyLevel] * 2);
			nY += SeedRoll(ptSeed, aptStats[1]->aip4[ptGame->bDifficultyLevel] * 2);
		}
		if (aptStats[0]->Skill[nSkill] >= 0)
		{
			AiUseSkillInMode(ptGame, hUnit, aptStats[0]->Skmode[nSkill], aptStats[0]->Skill[nSkill], hTarget, 0, 0);
			return;
		}
	}
	else if (SeedRoll(ptSeed, 100) < 50)
	{
		AiSetModeOnTarget(ptGame, hUnit, MONMODE_SKILL1, hTarget);
		return;
	}
	AiStand(ptGame, hUnit, 20);
}

void __fastcall AiMonImpInit(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	ptParms->ptAi->anParam[0] = -1;
}

__inline BOOL AiImpFlee(GAME *ptGame, UNIT *hUnit, MONSTATS *ptStats, MONSTATS *ptImp)
{
	if (ptStats->Skill[0] >= 0 && MonsterGetLifePercent(hUnit) < ptImp->aip1[ptGame->bDifficultyLevel])
	{
		AiUseSkillNearby(hUnit, ptImp->aip2[ptGame->bDifficultyLevel], ptStats->Skill[0], ptStats->Skmode[0]);
		return TRUE;
	}
	return FALSE;
}

__inline int AiImpReadMountId(AIGENERAL *ptAi)
{
	return ptAi->anParam[0];
}

void __fastcall AiMonImp(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	UNIT *hMount;
	UNIT *hNear;
	int nDist = ptParms->nDist;
	BOOL fInReach = ptParms->fTargetInReach;
	UNIT *hTarget = ptParms->hTarget;
	D2SEED *ptSeed = &hUnit->tSeed;
	AIGENERAL *ptAi = ptParms->ptAi;
	MONSTATS *ptStats = ptParms->ptMonStats;
	MONSTATS *aptStats[4];

	aptStats[0] = MonStatsGetRec(492);
	aptStats[1] = MonStatsGetRec(493);
	aptStats[2] = MonStatsGetRec(494);
	aptStats[3] = MonStatsGetRec(495);
	if (AiImpReadMountId(ptAi) != -1 && !StatsUnitGetAlignment(hUnit))
	{
		hMount = SUnitFind(ptGame, UNIT_MONSTER, AiImpReadMountId(ptAi));
		if (hMount && !SUnitIsDead(hMount) && !SUnitGetOwner(ptGame, hMount) && !StatsUnitGetAlignment(hMount))
		{
			if (AiSquareDistance(hUnit, hMount) > aptStats[1]->aip1[ptGame->bDifficultyLevel] * aptStats[1]->aip1[ptGame->bDifficultyLevel])
			{
				AiWalkToTarget(ptGame, hUnit, hMount, 0);
				return;
			}
			if (ptStats->Skill[0] >= 0)
			{
				AiUseSkillInMode(ptGame, hUnit, ptStats->Skmode[0], ptStats->Skill[0], hMount, 0, 0);
				return;
			}
		}
		else
			MonsterReadAi(hUnit)->anParam[0] = -1;
	}
	if (fInReach)
	{
		if (AiImpFlee(ptGame, hUnit, ptStats, aptStats[0]))
			return;
		if (SeedRoll(ptSeed, 100) < aptStats[2]->aip2[ptGame->bDifficultyLevel] && AiWalkAway(ptGame, hUnit, hTarget, 5, TRUE))
			return;
	}
	if (ptStats->Skill[0] >= 0 && SeedRoll(ptSeed, 100) < aptStats[0]->aip3[ptGame->bDifficultyLevel])
	{
		AiUseSkillNearby(hUnit, aptStats[0]->aip2[ptGame->bDifficultyLevel], ptStats->Skill[0], ptStats->Skmode[0]);
		return;
	}
	if (nDist < aptStats[2]->aip1[ptGame->bDifficultyLevel] && SeedRoll(ptSeed, 100) < aptStats[2]->aip2[ptGame->bDifficultyLevel])
	{
		AiWalkAway(ptGame, hUnit, hTarget, 5, FALSE);
		return;
	}
	if (ptStats->Skill[3] >= 0)
	{
		hNear = AiFindTargetInSight(ptGame, hUnit, &nDist, NULL);
		if (hNear)
		{
			if (nDist < aptStats[2]->aip3[ptGame->bDifficultyLevel])
			{
				if (SeedRoll(ptSeed, 100) < aptStats[2]->aip4[ptGame->bDifficultyLevel])
				{
					AiUseSkillInMode(ptGame, hUnit, ptStats->Skmode[3], ptStats->Skill[3], hNear, 0, 0);
					return;
				}
			}
			else if (nDist < aptStats[3]->aip3[ptGame->bDifficultyLevel] && SeedRoll(ptSeed, 100) < aptStats[3]->aip4[ptGame->bDifficultyLevel])
			{
				AiUseSkillInMode(ptGame, hUnit, ptStats->Skmode[3], ptStats->Skill[3], hNear, 0, 0);
				return;
			}
		}
	}
	if (SeedRoll(ptSeed, 100) < 33)
	{
		AiWalkToTargetStep(ptGame, hUnit, hTarget, 4);
		return;
	}
	if (SeedRoll(ptSeed, 100) < 20)
	{
		AiStepAside(ptGame, hUnit, 8);
		return;
	}
	AiStand(ptGame, hUnit, 10);
}

void __fastcall AiMonCatapult(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	MONSTATS *ptStats;

	ptStats = ptParms->ptMonStats;
	if (SeedRoll(&hUnit->tSeed, 100) < ptStats->aip1[ptGame->bDifficultyLevel])
	{
		AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, NULL);
		return;
	}
	AiStand(ptGame, hUnit, 15);
}

void __fastcall AiMonFrozenHorror(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	UNIT *hTarget;
	MONSTATS *ptStats;
	BOOL fInReach;
	int nDist;
	int nReach;
	void *hSkill;

	nDist = ptParms->nDist;
	fInReach = ptParms->fTargetInReach;
	hTarget = ptParms->hTarget;
	ptStats = ptParms->ptMonStats;
	nReach = 0;
	if (ptStats->Skill[0] >= 0)
	{
		hSkill = SkillsFindByKeyAnyItem(hUnit, ptStats->Skill[0]);
		if (hSkill)
			nReach = SkillsCalcNodeLevel(hUnit, hSkill, 1);
	}
	if (nReach < 0)
		nReach = 0;
	if (ptStats->Skill[0] >= 0 && nDist < nReach && SeedRoll(&hUnit->tSeed, 100) < ptStats->aip3[ptGame->bDifficultyLevel] && !StatsGetState(hUnit, STATE_INFERNO))
	{
		AiUseSkillInMode(ptGame, hUnit, ptStats->Skmode[0], ptStats->Skill[0], hTarget, 0, 0);
		return;
	}
	if (StatsGetState(hUnit, STATE_INFERNO))
		StatsUnitSetActiveStateBit(hUnit, STATE_INFERNO, 0);
	if (fInReach)
	{
		if (SeedRoll(&hUnit->tSeed, 100) < ptStats->aip1[ptGame->bDifficultyLevel])
		{
			AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hTarget);
			return;
		}
		AiStand(ptGame, hUnit, ptStats->aip4[ptGame->bDifficultyLevel]);
		return;
	}
	if (SeedRoll(&hUnit->tSeed, 100) < ptStats->aip2[ptGame->bDifficultyLevel])
	{
		AiWalkToTargetPlain(ptGame, hUnit, hTarget);
		return;
	}
	AiStand(ptGame, hUnit, ptStats->aip4[ptGame->bDifficultyLevel]);
}

void __fastcall AiMonBloodLord(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	UNIT *hTarget;
	D2SEED *ptSeed;
	MONSTATS *ptStats;

	hTarget = ptParms->hTarget;
	ptStats = ptParms->ptMonStats;
	ptSeed = &hUnit->tSeed;
	if (ptParms->fTargetInReach)
	{
		if (SeedRoll(ptSeed, 100) < ptStats->aip1[ptGame->bDifficultyLevel])
		{
			if (SeedRoll(ptSeed, 100) < ptStats->aip3[ptGame->bDifficultyLevel])
			{
				AiUseSkillInMode(ptGame, hUnit, MONMODE_ATTACK2, ptStats->Skill[0], hTarget, 0, 0);
				return;
			}
			AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hTarget);
			return;
		}
		AiStand(ptGame, hUnit, ptStats->aip4[ptGame->bDifficultyLevel]);
		return;
	}
	if (SeedRoll(ptSeed, 100) < ptStats->aip2[ptGame->bDifficultyLevel])
	{
		AiWalkToTargetPlain(ptGame, hUnit, hTarget);
		return;
	}
	AiStand(ptGame, hUnit, ptStats->aip4[ptGame->bDifficultyLevel]);
}

void __fastcall AiThinkAttackOnce(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	UNIT *hTarget;
	BOOL bInReach;
	AIGENERAL *ptAi;

	hTarget = ptParms->hTarget;
	bInReach = ptParms->fTargetInReach;
	ptAi = ptParms->ptAi;
	if (ptAi->anParam[0])
	{
		AiStand(ptGame, hUnit, 50);
		return;
	}
	if (bInReach)
	{
		ptAi->anParam[0] = 1;
		AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hTarget);
		return;
	}
	AiStand(ptGame, hUnit, 10);
}

void __fastcall AiThinkTheSmith(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	UNIT *hTarget;
	int nLife;

	hTarget = ptParms->hTarget;
	if (ptParms->fTargetInReach)
	{
		AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hTarget);
		return;
	}
	nLife = UnitCalcLifePercent(hUnit);
	if (nLife < 0)
		nLife = 0;
	else if (nLife > 100)
		nLife = 100;
	AiSetVelocity(hUnit, 0, (100 - nLife) >> 1, 0);
	AiWalkToTarget(ptGame, hUnit, hTarget, AIMOVE_ALL);
}

void __fastcall AiMonNecroPet(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	EventRemoveByType(ptGame, hUnit, EVENT_RUN_AI, 0);
	if (ptParms->ptAi->anParam[0])
	{
		AiMonPetCast(ptGame, hUnit, ptParms);
		return;
	}
	AiMonPetMelee(ptGame, hUnit, ptParms);
}

static const BYTE gabAiMonHirelingSide[8] = { 4, 3, 2, 1, 0, 7, 6, 5 };
static const BYTE gabAiMonPetSide[8] = { 4, 3, 2, 1, 0, 7, 6, 5 };

__inline MONMODEDATA *AiReadModeData(UNIT *hUnit)
{
	if (UnitGetType(hUnit) == UNIT_MONSTER)
	{
		if (hUnit->uTypeData.ptMonsterData)
			return hUnit->uTypeData.ptMonsterData->ptModeData;
		return NULL;
	}
	return NULL;
}

BOOL __fastcall AiMonPetMove(GAME *ptGame, UNIT *hOwner, UNIT *hUnit, int nAction, BOOL fRun, int nVel, BYTE bRange)
{
	void *ptPath;
	int eOwnerMode;
	PLRINFO *ptInfo;
	int nTargetX;
	int nTargetY;
	int nUnitX;
	int nUnitY;
	int nOwnerX;
	int nOwnerY;
	DWORD nX;
	DWORD nY;
	int nStep;
	GAMEROOM *hRoom;
	GAMEROOM *hNewRoom;
	MONMODEDATA *ptModeData;
	BOOL fOverride;
	BYTE bTrail;
	int i;
	int nSpeed;
	D2SEED *ptSeed;

	ptSeed = &hUnit->tSeed;
	ptPath = hOwner->ptPath;
	eOwnerMode = UnitGetMode(hOwner);
	nX = 0;
	nY = 0;
	ptInfo = UnitGetPlrInfo(hOwner);
	nTargetX = PathGetEndX(ptPath);
	nTargetY = PathGetEndY(ptPath);
	nUnitX = UnitReadX(hUnit);
	nUnitY = UnitReadY(hUnit);
	nOwnerX = UnitReadX(hOwner);
	nOwnerY = UnitReadY(hOwner);
	switch (nAction)
	{
	case 0:
	{
		int nDX;
		int nDY;
		BYTE bDir;
		int nLogic;
		int nTry;

		bDir = UnitSetPositionExtra(hOwner, nTargetX, nTargetY);
		bDir = MonsterRegionLookupTableB(bDir);
		nLogic = DungeonGetLogicValue(UnitGetPathRoom(hOwner), UnitReadX(hOwner), UnitReadY(hOwner));
		for (nTry = 0; nTry < 8; nTry++)
		{
			MonsterRegionGetOffsetPair(gabAiMonPetSide[bDir], &nDX, &nDY);
			nX = nTargetX + nDX * 8;
			nY = nTargetY + nDY * 8;
			if (DungeonGetLogicValue(UnitGetPathRoom(hOwner), nX, nY) == nLogic)
			{
				AiSetVelocity(hUnit, 0, nVel, 40);
				if (fRun)
				{
					if (AiRunToPointDelete(ptGame, hUnit, nX, nY))
						return TRUE;
					if (AiRunToPointDelete(ptGame, hUnit, (nX + nUnitX) / 2, (nY + nUnitY) / 2))
						return TRUE;
				}
				else
				{
					if (AiWalkToPointDelete(ptGame, hUnit, nX, nY))
						return TRUE;
					if (AiWalkToPointDelete(ptGame, hUnit, (nX + nUnitX) / 2, (nY + nUnitY) / 2))
						return TRUE;
				}
			}
			bDir = (BYTE)((bDir + 1) & 7);
		}
		EventRemoveByType(ptGame, hUnit, EVENT_RUN_AI, 0);
		if (AiStepAsideOther(ptGame, hUnit, hOwner, 4))
			return TRUE;
		if (fRun && AiRunToPointDelete(ptGame, hUnit, (nOwnerX + nUnitX) / 2, (nOwnerY + nUnitY) / 2))
			return TRUE;
		if (AiWalkToPointDelete(ptGame, hUnit, (nOwnerX + nUnitX) / 2, (nOwnerY + nUnitY) / 2))
			return TRUE;
		return AiWalkToPoint(ptGame, hUnit, nOwnerX, nOwnerY);
	}
	case 1:
	{

		if (eOwnerMode == PLRMODE_WALK)
		{
			AiSetVelocity(hUnit, 0, 0, 100);
			if (AiWalkToPointDelete(ptGame, hUnit, nTargetX, nTargetY))
				return TRUE;
			if (AiWalkToPointDelete(ptGame, hUnit, (nTargetX + nUnitX) / 2, (nTargetY + nUnitY) / 2))
				return TRUE;
		}
		if (nVel)
			nSpeed = nVel;
		else
			nSpeed = SeedRoll(ptSeed, 40) + 40;
		bTrail = ptInfo->bTrail;
		ptModeData = AiReadModeData(hUnit);
		fOverride = FALSE;
		for (i = 0; i < PLR_TRAIL_POINTS; i++)
		{
			if (!bTrail)
				bTrail = PLR_TRAIL_POINTS - 1;
			else
				bTrail--;
			nX = ptInfo->atTrail[bTrail].nX;
			nY = ptInfo->atTrail[bTrail].nY;
			if (nX && nY && (DWORD)AiThinkPointDistance(hUnit, nX, nY) > 5)
			{
				AiSetVelocity(hUnit, 0, nSpeed, 100);
				if (fRun)
				{
					if (AiRunToPoint(ptGame, hUnit, nX, nY))
						return TRUE;
				}
				else
				{
					if (AiWalkToPointDelete(ptGame, hUnit, nX, nY))
						return TRUE;
				}
				EventRemoveByType(ptGame, hUnit, EVENT_RUN_AI, 0);
				AiSetVelocity(hUnit, 15, nSpeed, 100);
				if (fRun)
				{
					if (AiRunToPointDelete(ptGame, hUnit, nX, nY))
						return TRUE;
				}
				else
				{
					if (AiWalkToPointDelete(ptGame, hUnit, nX, nY))
						return TRUE;
				}
				if (fOverride == FALSE)
				{
					fOverride = TRUE;
					MonsterModeSetOverride(ptModeData, 1, nSpeed, 100);
					if (fRun)
					{
						if (AiRunToPointDelete(ptGame, hUnit, nX, nY))
							return TRUE;
					}
					else
					{
						if (AiWalkToPointDelete(ptGame, hUnit, nX, nY))
							return TRUE;
					}
				}
			}
		}
		nStep = ((DWORD)AiThinkDistance(hUnit, hOwner) >> 2);
		if (nStep < 4)
			nStep = 4;
		AiSetVelocity(hUnit, 0, 15, 0);
		if (AiStepAsideOther(ptGame, hUnit, hOwner, (BYTE)nStep))
			return TRUE;
		break;
	}
	case 2:
		if (SeedRoll(ptSeed, 100) < 10)
		{
			if (AiStepAsideOther(ptGame, hUnit, hOwner, (BYTE)(SeedRoll(ptSeed, 3) + 3)))
				return TRUE;
			EventRemoveByType(ptGame, hUnit, EVENT_RUN_AI, 0);
			AiSetVelocity(hUnit, 0, 0, 40);
			if (AiWalkToPointDelete(ptGame, hUnit, nTargetX, nTargetY))
				return TRUE;
		}
		AiStand(ptGame, hUnit, 15);
		return TRUE;
	case 3:
	{
		int nSpawnX;
		int nSpawnY;
		DRLGLOGICNODE *ptNode;

		hRoom = UnitGetPathRoom(hOwner);
		ptNode = DungeonRoomGetLogicNode(hRoom, UnitReadX(hOwner), UnitReadY(hOwner));
		if (!MonsterFindSpawnPoint(ptGame, hRoom, ptNode, MonStatsCheckClass(363), &nSpawnX, &nSpawnY, FALSE))
			return FALSE;
		hNewRoom = RoomFindAt(hRoom, nSpawnX, nSpawnY);
		if (hNewRoom == NULL || !SUnitMoveToRoom(ptGame, hUnit, hNewRoom, nSpawnX, nSpawnY, FALSE, FALSE))
			return FALSE;
		UnitRoomAddToChangedList(hUnit);
		UnitSetFlag(hUnit, 65536);
		AiStand(ptGame, hUnit, 5);
		return TRUE;
	}
	case 4:
	{
		AIMONPETNEAR tNear;

		tNear.hUnit = hUnit;
		tNear.nCount = 0;
		PlayerPetsForEach(ptGame, hOwner, AiMonCountNearPet, &tNear);
		if (tNear.nCount >= 1)
		{
			EventRemoveByType(ptGame, hUnit, EVENT_RUN_AI, 0);
			if (AiWalkAway(ptGame, hUnit, hOwner, bRange, TRUE))
				return TRUE;
			EventRemoveByType(ptGame, hUnit, EVENT_RUN_AI, 0);
			if (AiStepAsideOther(ptGame, hUnit, hOwner, bRange))
				return TRUE;
		}
		AiStand(ptGame, hUnit, 15);
		return TRUE;
	}
	case 5:
		AiSetVelocity(hUnit, 7, 0, 0);
		if (AiWalkAround(ptGame, hUnit, hOwner, bRange))
			return TRUE;
		EventRemoveByType(ptGame, hUnit, EVENT_RUN_AI, 0);
		if (AiWalkAway(ptGame, hUnit, hOwner, bRange, TRUE))
			return TRUE;
		AiSetVelocity(hUnit, 0, 0, 40);
		if (AiWalkToPointDelete(ptGame, hUnit, nTargetX, nTargetY))
			return TRUE;
		break;
	}
	return FALSE;
}

void __fastcall AiMonCountNearPet(GAME *ptGame, UNIT *hOwner, UNIT *hPet, void *pArg)
{
	AIMONPETNEAR *ptNear;

	ptNear = (AIMONPETNEAR *)pArg;
	if (ptNear->hUnit == hPet)
		return;
	if (AiThinkDistance(ptNear->hUnit, hPet) > 1)
		return;
	ptNear->hPet = hPet;
	ptNear->nCount++;
}

BOOL __fastcall AiMonPetFollow(GAME *ptGame, UNIT *hUnit, UNIT *hTarget, UNIT *hOwner, DWORD dwInReach, AIPARMS *ptParms, BOOL fStay, int nRange)
{
	void *ptPath;
	int nOwnerDist;
	int eOwnerMode;
	PLRINFO *ptInfo;
	int nOwnerLogic;
	int nUnitLogic;
	int nPathX;
	int nPathY;
	int nTargetX;
	int nTargetY;
	int nCase;

	ptPath = hOwner->ptPath;
	nOwnerDist = AiThinkDistance(hUnit, hOwner);
	eOwnerMode = UnitGetMode(hOwner);
	ptInfo = UnitGetPlrInfo(hOwner);
	nRange += PlayerPetsCount(hOwner) >> 1;
	if (nRange > 36)
		nRange = 36;
	if (nOwnerDist <= 1 && eOwnerMode == PLRMODE_NEUTRAL && !dwInReach)
		return AiMonPetMove(ptGame, hOwner, hUnit, 5, FALSE, 0, (BYTE)nRange);
	if (hTarget && !DungeonRoomIsTown(UnitGetPathRoom(hUnit)))
	{
		if (nOwnerDist > 80)
			return AiMonPetMove(ptGame, hOwner, hUnit, 3, FALSE, 0, (BYTE)nRange);
		return FALSE;
	}
	nOwnerLogic = DungeonGetLogicValue(UnitGetPathRoom(hOwner), UnitReadX(hOwner), UnitReadY(hOwner));
	nUnitLogic = DungeonGetLogicValue(UnitGetPathRoom(hUnit), UnitReadX(hUnit), UnitReadY(hUnit));
	nPathX = PathGetTargetX(ptPath);
	nPathY = PathGetTargetY(ptPath);
	nTargetX = PathGetEndX(ptPath);
	nTargetY = PathGetEndY(ptPath);
	nCase = 2;
	if (eOwnerMode == PLRMODE_WALK || eOwnerMode == PLRMODE_TOWN_WALK || eOwnerMode == PLRMODE_RUN)
		nCase = 0;
	if (nPathX != nTargetX && nPathY != nTargetY)
		nCase = 0;
	if (nOwnerLogic != nUnitLogic)
		nCase = 1;
	if (nOwnerDist > nRange)
		nCase = 1;
	if (nOwnerDist > 50)
		nCase = 3;
	if ((DWORD)AiThinkPointDistance(hUnit, ptInfo->tWarp.nX, ptInfo->tWarp.nY) < 28)
	{
		if ((nCase == 1 && nOwnerDist < 30) || nCase == 2)
			nCase = 4;
	}
	if (fStay && nCase == 2)
		return FALSE;
	return AiMonPetMove(ptGame, hOwner, hUnit, nCase, FALSE, 0, (BYTE)nRange);
}

void __fastcall AiMonPetMelee(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	AIGENERAL *ptAi;
	MONSTATS *ptStats;
	UNIT *hOwner;
	UNIT *hFound;
	UNIT *hNear;
	int nOwnerDist;
	DWORD dwOwnerDir;
	int nNearDist;
	DWORD dwNearDir;
	D2SEED *ptSeed;
	int nDist;
	int nVel;

	ptSeed = &hUnit->tSeed;
	ptAi = ptParms->ptAi;
	hOwner = AiGetOwner(hUnit);
	if (hOwner == NULL)
	{
		if (ptAi->anParam[2])
		{
			hOwner = SUnitFind(ptGame, UNIT_PLAYER, ptAi->anParam[2]);
			if (hOwner)
			{
				AiMonPetMove(ptGame, hOwner, hUnit, 3, FALSE, 0, 0);
				return;
			}
		}
		AiStand(ptGame, hUnit, 10);
		return;
	}
	ptAi->anParam[2] = UnitGetId(hOwner);
	ptStats = ptParms->ptMonStats;
	nDist = AiThinkDistance(hUnit, hOwner);
	if (nDist > 50)
	{
		AiMonPetMove(ptGame, hOwner, hUnit, 3, FALSE, 0, 0);
		return;
	}
	if (ptStats->nVelocity > 0)
	{
		nVel = ptStats->Run * 100 / ptStats->nVelocity - 100;
		if (nVel >= 100)
			nVel = 100;
	}
	else
		nVel = 100;
	if (nDist > 28)
	{
		AiMonPetMove(ptGame, hOwner, hUnit, 0, FALSE, nVel, 0);
		return;
	}
	hFound = AiFindTarget(ptGame, hOwner, ptAi, &nOwnerDist, &dwOwnerDir);
	if (hFound && UnitReadFlag0(hFound, 1073741824))
		hFound = NULL;
	hNear = AiTryWithin(ptGame, hUnit, ptAi, &nNearDist, &dwNearDir, 24);
	if (hNear == NULL || nNearDist > 6)
	{
		hNear = NULL;
		if (hFound)
		{
			nNearDist = AiThinkDistance(hUnit, hFound);
			if (nNearDist < 36)
				hNear = hFound;
		}
	}
	if (!AiThinkSees(hUnit, hNear))
		hNear = NULL;
	if (SeedRoll(ptSeed, 100) < 15)
	{
		if (AiMonPetFollow(ptGame, hUnit, hNear, hOwner, dwNearDir, ptParms, TRUE, 8))
			return;
	}
	else if (AiMonPetFollow(ptGame, hUnit, hNear, hOwner, dwNearDir, ptParms, FALSE, 7))
		return;
	if ((hNear == NULL && hOwner) || DungeonRoomIsTown(UnitGetPathRoom(hUnit)))
		AiStepAsideOther(ptGame, hUnit, hOwner, 4);
	else if (hNear && !DungeonRoomIsTown(UnitGetPathRoom(hUnit)))
	{
		if (dwNearDir)
		{
			if (SeedRoll(ptSeed, 100) < 80)
			{
				AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hNear);
				return;
			}
			AiStand(ptGame, hUnit, 10);
			return;
		}
		AiSetVelocity(hUnit, 0, 0, 12);
		AiChargeTarget(ptGame, hUnit, hNear, AIMOVE_ALL);
		return;
	}
	else
		AiStand(ptGame, hUnit, 20);
}

__inline void __fastcall AiMonPetCast(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	AIGENERAL *ptAi;
	MONSTATS *ptStats;
	UNIT *hOwner;
	UNIT *hFound;
	UNIT *hNear;
	int nOwnerDist;
	DWORD dwOwnerDir;
	int nNearDist;
	DWORD dwNearDir;
	BOOL fMoved;

	ptStats = ptParms->ptMonStats;
	ptAi = ptParms->ptAi;
	hOwner = AiGetOwner(hUnit);
	if (hOwner == NULL)
	{
		if (ptAi->anParam[2])
		{
			hOwner = SUnitFind(ptGame, UNIT_PLAYER, ptAi->anParam[2]);
			if (hOwner)
			{
				AiMonPetMove(ptGame, hOwner, hUnit, 3, FALSE, 0, 0);
				return;
			}
		}
		AiStand(ptGame, hUnit, 10);
		return;
	}
	ptAi->anParam[2] = UnitGetId(hOwner);
	AiThinkDistance(hUnit, hOwner);
	hFound = AiFindTarget(ptGame, hOwner, ptAi, &nOwnerDist, &dwOwnerDir);
	if (hFound && UnitReadFlag0(hFound, 1073741824))
		hFound = NULL;
	hNear = AiFindTargetInSight(ptGame, hUnit, &nNearDist, &dwNearDir);
	if (hNear == NULL || nNearDist > 15)
	{
		hNear = NULL;
		if (hFound && !UnitTestLineBlocked(hUnit, hFound, 4))
		{
			nNearDist = AiThinkDistance(hUnit, hFound);
			if (nNearDist < 20)
				hNear = hFound;
		}
	}
	if (SeedRoll(&hUnit->tSeed, 100) < 15)
	{
		fMoved = AiMonPetFollow(ptGame, hUnit, hNear, hOwner, dwNearDir, ptParms, TRUE, 8);
		if (fMoved)
			return;
	}
	else
	{
		fMoved = AiMonPetFollow(ptGame, hUnit, hNear, hOwner, dwNearDir, ptParms, FALSE, 7);
		if (fMoved)
			return;
	}
	if (hNear && DungeonRoomIsTown(UnitGetPathRoom(hUnit)))
	{
		AiStepAsideOther(ptGame, hUnit, hOwner, 4);
		return;
	}
	if (hNear == NULL)
	{
		AiStepAsideOther(ptGame, hUnit, hOwner, 4);
		return;
	}
	if (!DungeonRoomIsTown(UnitGetPathRoom(hUnit)))
	{
		if (SeedRoll(&hUnit->tSeed, 100) < 80)
		{
			AiUseSkillInMode(ptGame, hUnit, ptStats->Skmode[0], ptStats->Skill[0], hNear, 0, 0);
			return;
		}
		if (SeedRoll(&hUnit->tSeed, 100) < 75)
		{
			AiStand(ptGame, hUnit, 10);
			return;
		}
		AiWalkToTargetFast(ptGame, hUnit, hNear, 3, FALSE);
		return;
	}
	AiStand(ptGame, hUnit, 20);
}

__inline void AiMonHirelingAlone(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms, int nClass)
{
	if (nClass == 271)
		AiThinkSet(ptGame, hUnit, ptParms->ptAi, 5);
	else
		AiThinkSet(ptGame, hUnit, ptParms->ptAi, 6);
	AiStand(ptGame, hUnit, 10);
}

void __fastcall AiMonHireableOut(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	AIGENERAL *ptAi;

	AIPARMS *ptAiParms = ptParms;
	ptAi = ptParms->ptAi;
	if (StatsGetState(hUnit, STATE_INFERNO))
		StatsUnitSetActiveStateBit(hUnit, STATE_INFERNO, 0);
	AiThinkSet(ptGame, hUnit, ptAiParms->ptAi, ptAi->nThinkKind);
	AiStand(ptGame, hUnit, 1);
}

void __fastcall AiMonHireable(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	int nClass;
	AIGENERAL *ptAi;
	UNIT *hOwner;
	int eMode;
	int nParam;
	int nStep;
	DWORD dwFar;
	DWORD dwNear;
	DWORD dwDist;
	int eOwnerMode;
	D2SEED *ptSeed;
	UNIT *hTarget;
	DWORD dwSize;
	BOOL bRanged;
	BOOL bBlocked;
	int nChance;
	int nLogic;

	nClass = UnitGetClass(hUnit);
	ptSeed = &hUnit->tSeed;
	hOwner = AiGetOwner(hUnit);
	if (hOwner == NULL)
	{
		AiMonHirelingAlone(ptGame, hUnit, ptParms, nClass);
		return;
	}
	if (UnitGetType(hOwner) != UNIT_PLAYER)
	{
		AiMonHirelingAlone(ptGame, hUnit, ptParms, nClass);
		return;
	}
	if (StatsGetState(hUnit, STATE_INFERNO))
		StatsUnitSetActiveStateBit(hUnit, STATE_INFERNO, 0);
	eMode = UnitGetMode(hUnit);
	if (eMode == 2 || eMode == 15)
		return;
	ptAi = ptParms->ptAi;
	AiGetCommand(hUnit);
	nParam = ptAi->anParam[0];
	if (nParam > 16 && nParam < 20)
	{
		dwFar = nParam * 2;
		dwNear = nParam;
		nStep = nParam >> 1;
	}
	else
	{
		dwFar = 24;
		dwNear = 16;
		nStep = 5;
	}
	dwDist = AiThinkDistance(hUnit, hOwner);
	eOwnerMode = UnitGetMode(hOwner);
	if (dwDist > 100)
	{
		AiMonHirelingMove(ptGame, hOwner, hUnit, 3, FALSE, 0, 0);
		return;
	}
	if (dwDist > dwFar)
	{
		AiMonHirelingMove(ptGame, hOwner, hUnit, 1, TRUE, 60, 0);
		return;
	}
	if (dwDist > dwNear)
	{
		if (eOwnerMode == PLRMODE_WALK || eOwnerMode == PLRMODE_TOWN_WALK)
		{
			AiMonHirelingMove(ptGame, hOwner, hUnit, 0, FALSE, 0, 0);
			return;
		}
		if (eOwnerMode == PLRMODE_RUN)
		{
			AiMonHirelingMove(ptGame, hOwner, hUnit, 0, TRUE, 60, 0);
			return;
		}
	}
	if (eMode != 1)
	{
		EventRemoveByType(ptGame, hUnit, EVENT_RUN_AI, 0);
		AiStand(ptGame, hUnit, 5);
		return;
	}
	switch (nClass)
	{
		case 338:
		case 560:
		case 561:
			bRanged = FALSE;
			break;
		default:
			bRanged = TRUE;
			break;
	}
	bBlocked = FALSE;
	dwSize = PathGetCollisionPatternByUnit(hUnit);
	if (CollisnTestPatternAny(UnitGetPathRoom(hUnit), UnitReadX(hUnit), UnitReadY(hUnit), dwSize, 64))
	{
		bBlocked = TRUE;
		nChance = 6;
		if (bRanged)
			nChance = 12;
		if (SeedRoll(ptSeed, 128) < nChance)
		{
			AiStepAside(ptGame, hUnit, 5);
			return;
		}
	}
	if (!DungeonRoomIsTown(UnitGetPathRoom(hUnit)))
	{ DWORD dwDir;
		hTarget = AiFindTargetInSight(ptGame, hUnit, (int *)&dwDist, &dwDir);
		if (hTarget && dwDist < 25)
		{
			AiMonHirelingFight(ptGame, hUnit, nClass, hOwner, hTarget, ptSeed, ptParms);
			return;
		}
	}
	if (bBlocked)
	{
		AiStepAside(ptGame, hUnit, 5);
		return;
	}
	nLogic = DungeonGetLogicValue(UnitGetPathRoom(hOwner), UnitReadX(hOwner), UnitReadY(hOwner));
	if (DungeonGetLogicValue(UnitGetPathRoom(hUnit), UnitReadX(hUnit), UnitReadY(hUnit)) != nLogic)
	{
		AiMonHirelingMove(ptGame, hOwner, hUnit, 0, TRUE, 60, 0);
		return;
	}
	dwDist = AiThinkDistance(hUnit, hOwner);
	if (dwDist <= 1)
	{
		AiMonHirelingMove(ptGame, hOwner, hUnit, 5, FALSE, 0, (BYTE)(nStep - 1));
		return;
	}
	if (SeedRoll(ptSeed, 100) < 5)
	{
		AiWalkAround(ptGame, hUnit, hOwner, (BYTE)dwNear);
		return;
	}
	AiStand(ptGame, hUnit, 5);
}

BOOL __fastcall AiMonHirelingMove(GAME *ptGame, UNIT *hOwner, UNIT *hUnit, int nAction, BOOL fRun, int nVel, BYTE bRange)
{
	void *ptPath;
	int eOwnerMode;
	PLRINFO *ptInfo;
	int nTargetX;
	int nTargetY;
	int nX;
	int nY;
	int nStep;
	GAMEROOM *hRoom;
	GAMEROOM *hNewRoom;
	MONMODEDATA *ptModeData;
	BOOL fOverride;
	BYTE bTrail;
	int i;
	int nSpeed;
	D2SEED *ptSeed;

	ptSeed = &hUnit->tSeed;
	eOwnerMode = hOwner->dwMode;
	ptPath = hOwner->ptPath;
	ptInfo = UnitGetPlrInfo(hOwner);
	nTargetX = PathGetEndX(ptPath);
	nTargetY = PathGetEndY(ptPath);
	switch (nAction)
	{
	case 0:
		{
			int nDX;
			int nDY;
			BYTE bDir;
			int nLogic;
			int nTry;

			bDir = UnitSetPositionExtra(hOwner, nTargetX, nTargetY);
			bDir = MonsterRegionLookupTableB(bDir);
			nLogic = DungeonGetLogicValue(UnitGetPathRoom(hOwner), UnitReadX(hOwner), UnitReadY(hOwner));
			for (nTry = 0; nTry < 8; nTry++)
			{
				MonsterRegionGetOffsetPair(gabAiMonHirelingSide[bDir], &nDX, &nDY);
				nX = nTargetX + nDX * 8;
				nY = nTargetY + nDY * 8;
				if (DungeonGetLogicValue(UnitGetPathRoom(hOwner), nX, nY) == nLogic)
				{
					AiSetVelocity(hUnit, 0, nVel, 40);
					if (fRun)
					{
						if (AiWalkToPointDelete(ptGame, hUnit, nX, nY))
							return TRUE;
					}
					else
					{
						if (AiWalkToPointDelete(ptGame, hUnit, nX, nY))
							return TRUE;
					}
				}
				bDir = (BYTE)((bDir + 1) & 7);
			}
			EventRemoveByType(ptGame, hUnit, EVENT_RUN_AI, 0);
			AiStepAsideOther(ptGame, hUnit, hOwner, 4);
			return TRUE;
		}
	case 1:
		if (eOwnerMode == PLRMODE_WALK)
		{
			AiSetVelocity(hUnit, 0, 0, 100);
			AiWalkToPoint(ptGame, hUnit, nTargetX, nTargetY);
			return TRUE;
		}
		if (nVel)
			nSpeed = nVel;
		else
			nSpeed = SeedRoll(ptSeed, 15) + 50;
		bTrail = ptInfo->bTrail;
		ptModeData = AiReadModeData(hUnit);
		fOverride = FALSE;
		for (i = 0; i < PLR_TRAIL_POINTS; i++)
		{
			if (!bTrail)
				bTrail = PLR_TRAIL_POINTS - 1;
			else
				bTrail--;
			nX = ptInfo->atTrail[bTrail].nX;
			nY = ptInfo->atTrail[bTrail].nY;
			if ((DWORD)AiThinkPointDistance(hUnit, nX, nY) > 5)
			{
				AiSetVelocity(hUnit, 0, nSpeed, 100);
				if (fRun)
				{
					if (AiWalkToPointDelete(ptGame, hUnit, nX, nY))
						return TRUE;
				}
				else
				{
					if (AiWalkToPointDelete(ptGame, hUnit, nX, nY))
						return TRUE;
				}
				EventRemoveByType(ptGame, hUnit, EVENT_RUN_AI, 0);
				AiSetVelocity(hUnit, 15, nSpeed, 100);
				if (fRun)
				{
					if (AiRunToPoint(ptGame, hUnit, nX, nY))
						return TRUE;
				}
				else
				{
					if (AiWalkToPointDelete(ptGame, hUnit, nX, nY))
						return TRUE;
				}
				EventRemoveByType(ptGame, hUnit, EVENT_RUN_AI, 0);
				if (fOverride == FALSE)
				{
					fOverride = TRUE;
					MonsterModeSetOverride(ptModeData, 1, nSpeed, 100);
					if (fRun)
					{
						if (AiRunToPoint(ptGame, hUnit, nX, nY))
							return TRUE;
					}
					else
					{
						if (AiWalkToPointDelete(ptGame, hUnit, nX, nY))
							return TRUE;
					}
					EventRemoveByType(ptGame, hUnit, EVENT_RUN_AI, 0);
				}
			}
		}
		nStep = ((DWORD)AiThinkDistance(hUnit, hOwner) >> 2);
		if (nStep < 4)
			nStep = 4;
		AiSetVelocity(hUnit, 0, 15, 0);
		AiStepAsideOther(ptGame, hUnit, hOwner, (BYTE)nStep);
		return TRUE;
	case 2:
		if (SeedRoll(ptSeed, 100) < 10)
		{
			if (AiStepAsideOther(ptGame, hUnit, hOwner, (BYTE)(SeedRoll(ptSeed, 3) + 3)))
				return TRUE;
			EventRemoveByType(ptGame, hUnit, EVENT_RUN_AI, 0);
			AiSetVelocity(hUnit, 0, 0, 40);
			AiWalkToPoint(ptGame, hUnit, nTargetX, nTargetY);
			return TRUE;
		}
		AiStand(ptGame, hUnit, 15);
		return TRUE;
	case 3:
		{
			int nSpawnX;
			int nSpawnY;
			DRLGLOGICNODE *ptNode;

			hRoom = UnitGetPathRoom(hOwner);
			ptNode = DungeonRoomGetLogicNode(hRoom, UnitReadX(hOwner), UnitReadY(hOwner));
			if (!MonsterFindSpawnPoint(ptGame, hRoom, ptNode, MonStatsCheckClass(363), &nSpawnX, &nSpawnY, FALSE))
				return FALSE;
			hNewRoom = RoomFindAt(hRoom, nSpawnX, nSpawnY);
			if (hNewRoom == NULL || !SUnitMoveToRoom(ptGame, hUnit, hNewRoom, nSpawnX, nSpawnY, FALSE, FALSE))
				return FALSE;
			UnitRoomAddToChangedList(hUnit);
			UnitSetFlag(hUnit, 65536);
			AiStand(ptGame, hUnit, 5);
			return TRUE;
		}
	case 4:
		{
			AIMONPETNEAR tNear;

			tNear.hUnit = hUnit;
			tNear.nCount = 0;
			PlayerPetsForEach(ptGame, hOwner, AiMonCountNearPet, &tNear);
			if (tNear.nCount >= 1)
			{
				EventRemoveByType(ptGame, hUnit, EVENT_RUN_AI, 0);
				if (AiWalkAway(ptGame, hUnit, hOwner, bRange, TRUE))
					return TRUE;
				EventRemoveByType(ptGame, hUnit, EVENT_RUN_AI, 0);
				AiStepAsideOther(ptGame, hUnit, hOwner, bRange);
				return TRUE;
			}
			AiStand(ptGame, hUnit, 15);
			return TRUE;
		}
	case 5:
		AiSetVelocity(hUnit, 7, 0, 0);
		if (AiWalkAround(ptGame, hUnit, hOwner, bRange))
			return TRUE;
		EventRemoveByType(ptGame, hUnit, EVENT_RUN_AI, 0);
		if (AiWalkAway(ptGame, hUnit, hOwner, bRange, TRUE))
			return TRUE;
		AiSetVelocity(hUnit, 0, 0, 40);
		AiWalkToPoint(ptGame, hUnit, nTargetX, nTargetY);
		return TRUE;
	}
	return FALSE;
}

void __fastcall AiMonHirelingFight(GAME *ptGame, UNIT *hUnit, int nClass, UNIT *hOwner, UNIT *hTarget, D2SEED *ptSeed, AIPARMS *ptParms)
{
	MONSTATS *ptStats;
	AIGENERAL *ptAi;
	DWORD dwChance;
	PETDATA *ptPet;
	int nDist;
	BOOL bAct;
	DWORD dwPetSeed;

	ptStats = ptParms->ptMonStats;
	ptAi = ptParms->ptAi;
	switch (nClass)
	{
		case 338:
		case 560:
		case 561:
			dwChance = 98;
			break;
		default:
			dwChance = ptAi->anParam[0] + 40;
			dwChance += StatsUnitGetValue(hUnit, STATS_LEVEL, 0) * 2;
			if ((int)dwChance >= 95)
				dwChance = 95;
			break;
	}
	nDist = AiThinkDistance(hUnit, hTarget);
	ptPet = PlayerPetsGetData(hOwner, UnitGetId(hUnit));
	if (ptPet == NULL)
	{
		AiStand(ptGame, hUnit, 10);
		return;
	}
	dwPetSeed = ptPet->dwField08New;
	bAct = FALSE;
	if (SeedRoll(ptSeed, 100) < (int)dwChance)
	{
		bAct = TRUE;
		ptAi->anParam[0] = 0;
	}
	else
		ptAi->anParam[0] += 10;
	if (!ptStats->aip1[ptGame->bDifficultyLevel])
	{
		if (nDist < 4 && SeedRoll(ptSeed, 100) < 50)
		{
			if (AiWalkAround(ptGame, hUnit, hOwner, 4))
				return;
			EventRemoveByType(ptGame, hUnit, EVENT_RUN_AI, 0);
			if (AiWalkAway(ptGame, hUnit, hTarget, 4, TRUE))
				return;
			goto skill;
		}
		else if (bAct)
		{
skill:
			AiMonHirelingSkill(ptGame, hUnit, nClass, dwPetSeed, hTarget, ptSeed);
			return;
		}
		else
		{
			AiStand(ptGame, hUnit, 10);
			return;
		}
	}
	if (nDist < 3 && UnitTestPositionClear(hUnit, hTarget, 0))
	{
		if (bAct)
		{
			AiMonHirelingSkill(ptGame, hUnit, nClass, dwPetSeed, hTarget, ptSeed);
			return;
		}
		AiStand(ptGame, hUnit, 10);
		return;
	}
	PathSetStopDistance(hUnit->ptPath, ptParms->ptMonStats2->MeleeRng);
	AiRunToTargetFlags(ptGame, hUnit, hTarget, 1);
}

void __fastcall AiMonHirelingSkill(GAME *ptGame, UNIT *hUnit, int nClass, DWORD dwHire, UNIT *hTarget, D2SEED *ptSeed)
{
	MONSTATS *ptStats;
	HIRELINGTXT *ptHire;
	SKILLSTXT *ptSkill;
	int anChance[6];
	void *hSkill;
	int nLevel;
	int nLevels;
	int nTotal;
	int nSkill;
	int nRoll;
	int i;

	ptStats = MonStatsGetRec(nClass);
	if (ptStats == NULL)
		return;
	nLevel = StatsUnitGetValue(hUnit, STATS_LEVEL, 0);
	ptHire = MonsterTblsGetHireling(ptGame->fExpansion, dwHire, nLevel);
	if (ptHire == NULL)
		return;
	nTotal = ptHire->defaultchance;
	nLevels = nLevel - ptHire->level;
	if (nLevels < 0)
		nLevels = 0;
	for (i = 0; i < 6; i++)
	{
		if (ptHire->skill[i] <= 0 || ptHire->skill[i] >= sgptDataTables->nNumSkills)
			break;
		nSkill = ptHire->skill[i];
		ptSkill = SkillsGetRec(nSkill);
		if (ptSkill == NULL)
			continue;
		anChance[i] = 0;
		hSkill = SkillsFindByKey(hUnit, nSkill, -1);
		if (hSkill == NULL || SkillsCalcNodeLevel(hUnit, hSkill, 1) <= 0)
			continue;
		if (ptSkill->aitype == 1 && ptSkill->aurastate >= 0 && ptSkill->aurastate < sgptDataTables->nNumStates && StatsGetState(hUnit, ptSkill->aurastate))
			continue;
		if (nSkill == SKILL_INFERNO)
		{
			hSkill = SkillsFindByKey(hUnit, nSkill, -1);
			if (hTarget && UnitGetProximityMetric(hUnit, hTarget) > SkillsCalcNodeLevel(hUnit, hSkill, 1) / 2 + 4)
				continue;
		}
		nTotal += ptHire->chance[i] + nLevels * ptHire->chanceperlvl[i] / 4;
		anChance[i] = nTotal;
	}
	nRoll = SeedRoll(ptSeed, nTotal + 1);
	if (nRoll >= ptHire->defaultchance)
	{
		i = 0;
		while (nRoll > anChance[i] && i < 6)
			i++;
		if (i < 6)
		{
			nSkill = ptHire->skill[i];
			if (nSkill > 0)
			{
				ptSkill = SkillsGetRec(nSkill);
				if (ptSkill->abFlags[0] & gdwBitMasks[5])
				{
					SkillsSetCurrent(hUnit, FALSE, nSkill, -1);
					AiStand(ptGame, hUnit, 10);
					return;
				}
				AiUseSkillInMode(ptGame, hUnit, ptHire->mode[i], nSkill, hTarget, 0, 0);
				return;
			}
		}
	}
	switch (MonStatsCheckClass(nClass))
	{
	case 271:
		AiUseSkillInMode(ptGame, hUnit, ptStats->Skmode[0], ptStats->Skill[0], hTarget, 0, 0);
		return;
	case 338:
	case 359:
	case 560:
	case 561:
		if (UnitTestPositionClear(hUnit, hTarget, 0))
		{
			AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hTarget);
			return;
		}
		break;
	}
	AiStand(ptGame, hUnit, 10);
}

void __fastcall AiThinkPatrolInit(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	UNIT *hOwner;
	int nOwnerX;
	int nOwnerY;
	int nX;
	int nY;
	AIGENERAL *ptAi;

	hOwner = AiGetOwner(hUnit);
	if (hOwner == NULL)
	{
#line 10973
		D2ASSERT(0);
	}
	nOwnerX = UnitReadX(hOwner);
	nOwnerY = UnitReadY(hOwner);
	nX = UnitReadX(hUnit);
	nY = UnitReadY(hUnit);
	ptAi = ptParms->ptAi;
	ptAi->anParam[0] = nX - nOwnerX;
	ptAi->anParam[1] = nY - nOwnerY;
	if (hOwner == hUnit)
		ptAi->anParam[2] = SeedRoll(&hUnit->tSeed, 100);
}

void __fastcall AiMonSpecialPatrol(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	AIGENERAL *ptAi;
	AICOMMAND *ptCommand;
	BOOL bBroken;
	AICOMMAND tCommand;
	int nStep;
	int nX;
	int nY;
	int nAside;
	int nToX;
	int nToY;
	D2SEED *ptSeed;

	ptAi = ptParms->ptAi;
	ptCommand = AiGetCommand(hUnit);
	if (ptCommand && ptCommand->nCommand == 8)
	{
		AiRemoveFromOwner(hUnit);
		AiThinkSet(ptGame, hUnit, ptParms->ptAi, 0);
		AiStand(ptGame, hUnit, 10);
		return;
	}
	bBroken = FALSE;
	AiForEachMinion(hUnit, (DWORD)&bBroken, 0, AiThinkPatrolOnMinion);
	if (!MonsterTestPrevModeGetHit(hUnit) && !bBroken)
	{
		if (AiGetOwner(hUnit) == hUnit)
		{
			ptSeed = &hUnit->tSeed;
			if (SeedRoll(ptSeed, 100) < 30)
			{
				AiStand(ptGame, hUnit, 10);
				return;
			}
			nStep = ptAi->anParam[2] + 1;
			if (nStep >= 100)
				nStep = 0;
			nX = UnitReadX(hUnit);
			nToX = nX;
			nY = UnitReadY(hUnit);
			nToY = nY;
			nAside = SeedRoll(ptSeed, 10);
			if (nStep < 25)
			{
				if (SeedStep(ptSeed) & 1)
					nAside = -nAside;
				nToX += nAside;
				nToY -= 5;
			}
			else if (nStep < 50)
			{
				if (SeedStep(ptSeed) & 1)
					nAside = -nAside;
				nToX += 5;
				nToY += nAside;
			}
			if (nStep >= 50 && nStep < 75)
			{
				if (SeedStep(ptSeed) & 1)
					nAside = -nAside;
				nToX += nAside;
				nToY += 5;
			}
			if (nStep >= 75)
			{
				if (SeedStep(ptSeed) & 1)
					nAside = -nAside;
				nToX -= 5;
				nToY += nAside;
			}
			if (AiWalkToPointDelete(ptGame, hUnit, nToX, nToY))
			{
				tCommand.nCommand = 2;
				tCommand.nArg1 = nToX;
				tCommand.nArg2 = nToY;
				AiCommandMinions(ptGame, hUnit, &tCommand);
			}
			else
				nStep += 25;
			ptAi->anParam[2] = nStep;
			return;
		}
		if (ptCommand == NULL)
		{
			AiStand(ptGame, hUnit, 15);
			return;
		}
		nX = (ptCommand->nArg1 + ptAi->anParam[0]);
		nY = (ptCommand->nArg2 + ptAi->anParam[1]);
		AiPopCommand(ptGame, hUnit);
		AiWalkToPoint(ptGame, hUnit, nX, nY);
		return;
	}
	tCommand.nCommand = 8;
	AiCommandMinions(ptGame, hUnit, &tCommand);
	AiRemoveFromOwner(hUnit);
	AiThinkSet(ptGame, hUnit, ptParms->ptAi, 0);
	AiStand(ptGame, hUnit, 10);
}

void __fastcall AiThinkPatrolOnMinion(UNIT *hMinion, DWORD dwFlag, DWORD dwUnused)
{
	if (hMinion == NULL || MonsterUnitTestFieldC(hMinion))
		*(BOOL *)dwFlag = TRUE;
}

void __fastcall AiMonGriswold(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	UNIT *hTarget;
	D2SEED *ptSeed;

	hTarget = ptParms->hTarget;
	ptSeed = &hUnit->tSeed;
	if (ptParms->fTargetInReach)
	{
		if (SeedRoll(ptSeed, 100) < 80)
		{
			AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hTarget);
			return;
		}
		AiStand(ptGame, hUnit, 10);
		return;
	}
	if (SeedRoll(ptSeed, 100) < 50)
	{
		AiWalkToTarget(ptGame, hUnit, hTarget, AIMOVE_ALL);
		return;
	}
	AiStand(ptGame, hUnit, 10);
}

void __fastcall AiMonSpecialGuard(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	UNIT *hTarget;
	MONSTATS *ptStats;
	D2SEED *ptSeed;
	GAMEROOM *hRoom;
	AICOMMAND *ptPlace;
	AICOMMAND tCommand;
	BOOL fInReach;
	int nDist;
	int nLogic;

	ptSeed = &hUnit->tSeed;
	ptStats = ptParms->ptMonStats;
	if (ptStats == NULL)
		return;
	hRoom = UnitGetPathRoom(hUnit);
	if (hRoom == NULL)
		return;
	hTarget = ptParms->hTarget;
	nDist = ptParms->nDist;
	fInReach = ptParms->fTargetInReach;
	ptPlace = AiFindCommand(hUnit, 10, FALSE);
	if (ptPlace == NULL)
	{
		tCommand.nCommand = 10;
		tCommand.nArg1 = UnitReadX(hUnit);
		tCommand.nArg2 = UnitReadY(hUnit);
		AiPushCommand(ptGame, hUnit, &tCommand);
		ptPlace = AiFindCommand(hUnit, 10, FALSE);
	}
	if (!ptPlace->nArg1 || !ptPlace->nArg2)
	{
		ptPlace->nArg1 = UnitReadX(hUnit);
		ptPlace->nArg2 = UnitReadY(hUnit);
	}
	nLogic = DungeonGetLogicValue(hRoom, ptPlace->nArg1, ptPlace->nArg2);
	if (nLogic != DungeonGetLogicValue(hRoom, UnitReadX(hUnit), UnitReadY(hUnit)))
	{
		MonsterModeSetOverride(MonsterReadModeData(hUnit), 1, 0, 0);
		if (AiRunToPoint(ptGame, hUnit, ptPlace->nArg1, ptPlace->nArg2))
			return;
		EventRemoveByType(ptGame, hUnit, EVENT_RUN_AI, 0);
	}
	if (nLogic != DungeonGetLogicValue(hRoom, UnitReadX(hTarget), UnitReadY(hTarget)))
	{
		if (UnitReadX(hUnit) == ptPlace->nArg1 && UnitReadY(hUnit) == ptPlace->nArg2)
		{
			if (nDist < 25 && AiMonGuardLine(ptGame, hUnit, ptParms))
				return;
			AiStand(ptGame, hUnit, 10);
			return;
		}
		MonsterModeSetOverride(MonsterReadModeData(hUnit), 1, 0, 0);
		if (AiRunToPoint(ptGame, hUnit, ptPlace->nArg1, ptPlace->nArg2))
			return;
		EventRemoveByType(ptGame, hUnit, EVENT_RUN_AI, 0);
	}
	if ((DWORD)AiThinkPointDistance(hUnit, ptPlace->nArg1, ptPlace->nArg2) > 40)
	{
		MonsterModeSetOverride(MonsterReadModeData(hUnit), 1, 0, 0);
		if (AiRunToPoint(ptGame, hUnit, ptPlace->nArg1, ptPlace->nArg2))
			return;
		EventRemoveByType(ptGame, hUnit, EVENT_RUN_AI, 0);
	}
	if (AiMonGuardLine(ptGame, hUnit, ptParms))
		return;
	if (fInReach)
	{
		if (SeedRoll(ptSeed, 100) < ptStats->aip3[ptGame->bDifficultyLevel] + 10)
		{
			AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hTarget);
			return;
		}
		AiStand(ptGame, hUnit, ptStats->aip2[ptGame->bDifficultyLevel]);
		return;
	}
	if (SeedRoll(ptSeed, 100) < ptStats->aip1[ptGame->bDifficultyLevel])
	{
		AiSetVelocity(hUnit, 0, 100, 0);
		AiRunToTarget(ptGame, hUnit, hTarget);
		return;
	}
	AiStand(ptGame, hUnit, ptStats->aip2[ptGame->bDifficultyLevel]);
}

BOOL __fastcall AiMonGuardLine(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	AIGENERAL *ptAi;
	PRESETFILELIST *ptLine;
	MONSTATS *ptStats;
	int nPlace;
	int nSkill;

	ptAi = ptParms->ptAi;
	ptLine = ptAi->pCell;
	if (ptLine && (nPlace = ptAi->anParam[0]) < ptLine->nNodes)
	{
		ptStats = MonStatsGetRec(UnitGetClass(hUnit));
		if (ptStats)
		{
			nSkill = ptStats->Skill[0];
			if (nSkill >= 0 && nSkill < sgptDataTables->nNumSkills)
			{
				AiUseSkillInMode(ptGame, hUnit, MONMODE_ATTACK1, nSkill, NULL, ptLine->pArray[nPlace].nX, ptLine->pArray[nPlace].nY);
				ptAi->anParam[0]++;
				ptAi->anParam[1] = ptGame->nFrame;
				return TRUE;
			}
		}
	}
	else if (ABS(ptGame->nFrame - ptAi->anParam[1]) > 700)
		ptAi->anParam[0] = 0;
	return FALSE;
}

void __fastcall AiMonGenericSpawnerInit(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	AIGENERAL *ptAi;

	ptAi = ptParms->ptAi;
	ptAi->anParam[0] = ptGame->nFrame;
	ptAi->anParam[1] = 0;
	ptParms->ptAi->nSpawnClass = -1;
}

static BOOL AiMonPickSpawnClass(GAME *ptGame, UNIT *hUnit, int *pnClass);	/* FIT: static (extern before) only for the fold order of the link; its word has no witness */
static __inline BOOL AiMonPickSpawnClass(GAME *ptGame, UNIT *hUnit, int *pnClass)
{
	MONREGION *ptRegion;
	int nClass;
	int i;

	*pnClass = MonStatsCheckClass(453);
	ptRegion = MonsterRegionGet(ptGame->aptMonRegions, MonsterGetLevelId(hUnit));
	nClass = ptRegion->atSlots[SeedRoll(&hUnit->tSeed, ptRegion->bNumLevelSlots)].nClass;
	if (nClass >= 0 && nClass < sgptDataTables->nMonsterStats && MonStatsReadFlag(nClass, MONSTATS_FLAG_genericSpawn))
	{
		*pnClass = nClass;
		return TRUE;
	}
	for (i = 0; i < ptRegion->bNumLevelSlots; i++)
	{
		nClass = ptRegion->atSlots[i].nClass;
		if (nClass >= 0 && nClass < sgptDataTables->nMonsterStats && MonStatsReadFlag(nClass, MONSTATS_FLAG_genericSpawn))
		{
			*pnClass = nClass;
			return TRUE;
		}
	}
	*pnClass = MonStatsCheckClass(496);
	return TRUE;
}

void __fastcall AiMonGenericSpawner(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	UNIT *hTarget;
	AIGENERAL *ptAi;
	MONSTATS *ptStats;
	int nDist;

	hTarget = ptParms->hTarget;
	nDist = ptParms->nDist;
	ptStats = ptParms->ptMonStats;
	ptAi = ptParms->ptAi;
	if (hTarget)
	{
		if (ptAi->nSpawnClass == -1 && !AiMonPickSpawnClass(ptGame, hUnit, &ptAi->nSpawnClass))
		{
			AiMonDie(ptGame, hUnit);
			return;
		}
		if (nDist <= 20)
		{
			if (ptAi->anParam[1] >= ptStats->aip3[ptGame->bDifficultyLevel])
			{
				AiMonDie(ptGame, hUnit);
				return;
			}
			if (ABS(ptGame->nFrame - ptAi->anParam[0]) >= ptStats->aip1[ptGame->bDifficultyLevel])
			{
				ptAi->anParam[0] = ptGame->nFrame;
				if (MonsterHasRoom(MonStatsCheckClass(528), UnitGetPathRoom(hUnit), UnitReadX(hUnit), UnitReadY(hUnit), FALSE))
				{
					ptAi->anParam[1]++;
					AiUseSkill(ptGame, hUnit, SKILL_NEST, hTarget, 0, 0);
					return;
				}
			}
			AiStand(ptGame, hUnit, 20);
			return;
		}
		AiStand(ptGame, hUnit, 20);
		return;
	}
	AiStand(ptGame, hUnit, 20);
}

void __fastcall AiThinkBloodravenInit(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	ptParms->ptAi->anParam[2] = 0;
}

__inline BOOL AiRavenRunHome(GAME *ptGame, UNIT *hUnit, AICOMMAND *ptCommand)
{
	AiSetVelocity(hUnit, 7, 100, 0);
	if (AiRunToPoint(ptGame, hUnit, ptCommand->nArg1, ptCommand->nArg2))
		return TRUE;
	EventRemoveByType(ptGame, hUnit, EVENT_RUN_AI, 0);
	return FALSE;
}

void __fastcall AiMonBloodRaven(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	UNIT *hTarget;
	int nDist;
	BOOL bInReach;
	AICOMMAND *ptCommand;
	AICOMMAND tCommand;
	AIGENERAL *ptAi;
	int nPlaceDist;
	MONSTATS *ptStats;
	int nLimit;
	DWORD nOffX;
	DWORD nOffY;
	UNIT *hFound;
	D2SEED *ptSeed;

	hTarget = ptParms->hTarget;
	nDist = ptParms->nDist;
	bInReach = ptParms->fTargetInReach;
	ptStats = ptParms->ptMonStats;
	ptCommand = AiFindCommand(hUnit, 10, FALSE);
	if (ptCommand == NULL)
	{
		tCommand.nCommand = 10;
		tCommand.nArg1 = UnitReadX(hUnit);
		tCommand.nArg2 = UnitReadY(hUnit);
		AiPushCommand(ptGame, hUnit, &tCommand);
		ptCommand = AiFindCommand(hUnit, 10, FALSE);
	}
	ptAi = ptParms->ptAi;
	nPlaceDist = 0;
	if (ptCommand)
	{
		nPlaceDist = AiThinkEdgeDistance(hTarget, ptCommand->nArg1, ptCommand->nArg2);
		if (nDist > 45)
		{
			AiStand(ptGame, hUnit, 5);
			return;
		}
		if (nPlaceDist >= 50 || (DWORD)AiThinkEdgeDistance(hUnit, ptCommand->nArg1, ptCommand->nArg2) > 50)
		{
			ptAi->anParam[2] = 1;
			if (AiRavenRunHome(ptGame, hUnit, ptCommand))
				return;
		}
		if (ptAi->anParam[2] && (DWORD)AiThinkEdgeDistance(hUnit, ptCommand->nArg1, ptCommand->nArg2) > 5)
		{
			if (AiRavenRunHome(ptGame, hUnit, ptCommand))
				return;
		}
		ptAi->anParam[2] = 0;
	}
	if (nDist > 20 && nPlaceDist < 50)
	{
		nDist >>= 1;
		if (nDist < 12)
			nDist = 12;
		AiSetVelocity(hUnit, 7, 100, 0);
		if (AiRunAround(ptGame, hUnit, hTarget, (BYTE)nDist))
			return;
		EventRemoveByType(ptGame, hUnit, EVENT_RUN_AI, 0);
	}
	ptSeed = &hUnit->tSeed;
	nLimit = ptGame->bDifficultyLevel * 2 + 8;
	ptAi->anParam[0] += 3;
	if (ptStats->Skill[0] < 0 || bInReach || ptAi->anParam[1] >= nLimit || SeedRoll(ptSeed, 100) >= ptAi->anParam[0])
	{
		if (nDist > 5)
		{
			int nFoundDist;
			DWORD dwFoundDir;
			if (SeedRoll(ptSeed, 100) < 5 && nPlaceDist < 50)
			{
				AiSetVelocity(hUnit, 7, 100, 0);
				AiRunAround(ptGame, hUnit, hTarget, 12);
				return;
			}
			hFound = AiFindTargetInSight(ptGame, hUnit, &nFoundDist, &dwFoundDir);
			if (hFound && !MonsterTestPrevModeGetHit(hUnit) && SeedRoll(ptSeed, 100) < 80)
			{
				nLimit = (ptGame->bDifficultyLevel + 4) * 10;
				if (ptStats->Skill[1] >= 0 && SeedRoll(ptSeed, 100) < nLimit)
				{
					AiUseSkillInMode(ptGame, hUnit, ptStats->Skmode[1], ptStats->Skill[1], hFound, 0, 0);
					return;
				}
				AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hFound);
				return;
			}
			AiSetVelocity(hUnit, 0, 50, 0);
			if (AiWalkToTargetFast(ptGame, hUnit, hTarget, 4, TRUE))
				return;
		}
		if (SeedRoll(ptSeed, 100) < 30 && nDist < 12)
		{
			AiSetVelocity(hUnit, 7, 100, 0);
			if (AiRunAway(ptGame, hUnit, hTarget, (BYTE)(12 - nDist), FALSE))
				return;
			EventRemoveByType(ptGame, hUnit, EVENT_RUN_AI, 0);
		}
		AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hTarget);
		return;
	}
	nDist = SeedRoll(ptSeed, 15) + 5;
	if (SeedStep(ptSeed) & 1)
	{
		nOffX = nDist;
		nOffY = SeedRoll(ptSeed, nDist);
	}
	else
	{
		nOffX = SeedRoll(ptSeed, nDist);
		nOffY = nDist;
	}
	if (SeedStep(ptSeed) & 1)
		nOffX = -nOffX;
	if (SeedStep(ptSeed) & 1)
		nOffY = -nOffY;

	AiUseSkillInMode(ptGame, hUnit, ptStats->Skmode[0], ptStats->Skill[0], NULL, UnitReadX(hTarget) + nOffX, UnitReadY(hTarget) + nOffY);
	ptAi->anParam[1]++;
	ptAi->anParam[0] = 0;
}

extern bool AiMonNpcMarkHome(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
__inline bool AiMonNpcMarkHome(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	AICOMMAND *ptHome;

	ptHome = AiFindOrAddCommand(ptGame, hUnit, 10, FALSE);
	if (ptHome && !ptHome->nArg1 && !ptHome->nArg2)
	{
		ptHome->nArg1 = UnitReadX(hUnit);
		ptHome->nArg2 = UnitReadY(hUnit);
		AiStand(ptGame, hUnit, 20);
		return TRUE;
	}
	return FALSE;
}

static bool AiMonNpcGoHome(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms, int nMax);	/* FIT: static (extern before) only for the fold order of the link; its word has no witness */
static __inline bool AiMonNpcGoHome(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms, int nMax)
{
	AICOMMAND *ptHome;
	AICOMMAND *ptWalk;

	ptHome = AiFindCommand(hUnit, 10, FALSE);
	if (ptHome == NULL)
		return AiMonNpcMarkHome(ptGame, hUnit, ptParms);
	if (AiThinkPointDistance(hUnit, ptHome->nArg1, ptHome->nArg2) > (DWORD)nMax)
	{
		ptWalk = AiFindOrAddCommand(ptGame, hUnit, 4, FALSE);
		if (ptWalk)
		{
			ptWalk->nArg1 = ptHome->nArg1;
			ptWalk->nArg2 = ptHome->nArg2;
			ptWalk->nArg3 = 12;
			ptWalk->nArg4 = 10;
		}
		AiStand(ptGame, hUnit, 10);
		return TRUE;
	}
	return FALSE;
}

BYTE __fastcall AiMonNpcPlayer(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	BOOL bClose;
	UNIT *hPlayer;
	int nDist;
	THREATNODE **pptThreats;
	BOOL bThreat;
	BOOL bHasThreats;
	AIGENERAL *ptAi;
	MONSTERDATA *ptMonster;

	bClose = FALSE;
	hPlayer = AiFindNearPlayer(ptGame, hUnit, &bClose);
	nDist = AiThinkDistance(hUnit, hPlayer);
	ptMonster = UnitReadMonsterData(hUnit);
	pptThreats = ptMonster != NULL ? ptMonster->pptThreats : NULL;
	if (!pptThreats)
		return FALSE;
	bThreat = MonsterAIIsThreat(pptThreats, hPlayer);
	if (UnitGetType(hPlayer) == UNIT_PLAYER && PlayerIsBusy(hPlayer) == TRUE)
		bThreat = TRUE;
	bHasThreats = MonsterAIHasThreats(pptThreats);
	ptAi = ptParms->ptAi;
	if (!bHasThreats && !bThreat && ptAi->anParam[0] <= 0)
	{
		if (hPlayer == NULL || hPlayer == hUnit)
			return FALSE;
		if (nDist > 2 && nDist < 24)
		{
			if (!AiMonNpcGoHome(ptGame, hUnit, ptParms, 16))
			{
			AiSetVelocity(hUnit, 1, 0, 0);
			if (nDist >= 5)
				AiWalkToDistance(ptGame, hUnit, hPlayer, 3, 2);
			else
				AiWalkToDistance(ptGame, hUnit, hPlayer, nDist - 2, 2);
			}
			return TRUE;
		}
		PathClearSteps(hUnit->ptPath);
		if (!ptAi->anParam[1])
		{
			ptAi->anParam[1] = 60;
			if (UnitGetType(hPlayer) == UNIT_PLAYER)
			{
				SUnitSetEvent(hUnit, 18, hPlayer);
				AiStand(ptGame, hUnit, 20);
				return TRUE;
			}
			AiStand(ptGame, hUnit, 20);
			return TRUE;
		}
		if (ptAi->anParam[1] < 0)
			ptAi->anParam[1] = 0;
		if (ptAi->anParam[1] > 0)
			ptAi->anParam[1]--;
		AiStand(ptGame, hUnit, 20);
		return TRUE;
	}
	if ((DWORD)AiThinkPointDistance(hUnit, ptAi->anParam[1], ptAi->anParam[2]) > 2 && ptAi->anParam[0] > 36)
		AiWalkToPoint(ptGame, hUnit, ptAi->anParam[1], ptAi->anParam[2]);
	else if (ptAi->anParam[0] > 0)
	{
		if (hUnit->ptPath)
			PathClearSteps(hUnit->ptPath);
		AiStand(ptGame, hUnit, 8);
	}
	if (ptAi->anParam[0] < 0)
		ptAi->anParam[0] = 0;
	else
		ptAi->anParam[0]--;
	return TRUE;
}

BYTE __fastcall AiThinkNpcOnWalkPoint(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms, PRESETPATHNODE *ptNode)
{
	AICOMMAND *ptCommand;
	BYTE bWalked;

	bWalked = FALSE;
	if (hUnit && ptNode && ptNode->nX && ptNode->nY && (DWORD)AiThinkPointDistance(hUnit, ptNode->nX, ptNode->nY) > 0)
	{
		AiSetVelocity(hUnit, 7, 0, 0);
		AiWalkToPointZeroStop(ptGame, hUnit, ptNode->nX, ptNode->nY);
		ptCommand = AiFindOrAddCommand(ptGame, hUnit, 4, FALSE);
		if (ptCommand)
		{
			ptCommand->nArg1 = ptNode->nX;
			ptCommand->nArg2 = ptNode->nY;
			ptCommand->nArg3 = 12;
			ptCommand->nArg4 = 10;
		}
		bWalked = TRUE;
	}
	return bWalked;
}

BYTE __fastcall AiThinkNpcOnHoldPoint(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms, PRESETPATHNODE *ptNode)
{
	BYTE bWalked;
	BYTE bResult;
	AICOMMAND *ptCommand;

	bResult = FALSE;
	if (hUnit && ptNode && ptNode->nX && ptNode->nY)
	{
		bWalked = FALSE;
		if ((DWORD)AiThinkPointDistance(hUnit, ptNode->nX, ptNode->nY) > 0)
		{
			AiSetVelocity(hUnit, 7, 0, 0);
			AiWalkToPointZeroStop(ptGame, hUnit, ptNode->nX, ptNode->nY);
			ptCommand = AiFindOrAddCommand(ptGame, hUnit, 4, FALSE);
			if (ptCommand)
			{
				ptCommand->nArg1 = ptNode->nX;
				ptCommand->nArg2 = ptNode->nY;
				ptCommand->nArg3 = 12;
				ptCommand->nArg4 = 10;
			}
			bWalked = TRUE;
		}
		ptCommand = AiFindOrAddCommand(ptGame, hUnit, 4, FALSE);
		if (ptCommand)
		{
			ptCommand->nArg1 = ptNode->nX;
			ptCommand->nArg2 = ptNode->nY;
			ptCommand->nArg3 = 20;
			ptCommand->nArg4 = 10;
			bResult = bWalked;
			return bResult;
		}
		bResult = bWalked;
	}
	return bResult;
}

BYTE __fastcall AiMonNpcFirstSkillPoint(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms, PRESETPATHNODE *ptNode)
{
	BYTE bWalked;
	BYTE bResult;
	AICOMMAND *ptCommand;

	bResult = FALSE;
	if (hUnit && ptNode && ptNode->nX && ptNode->nY)
	{
		bWalked = FALSE;
		if ((DWORD)AiThinkPointDistance(hUnit, ptNode->nX, ptNode->nY) > 0)
		{
			AiSetVelocity(hUnit, 7, 0, 0);
			AiWalkToPointZeroStop(ptGame, hUnit, ptNode->nX, ptNode->nY);
			ptCommand = AiFindOrAddCommand(ptGame, hUnit, 4, FALSE);
			if (ptCommand)
			{
				ptCommand->nArg1 = ptNode->nX;
				ptCommand->nArg2 = ptNode->nY;
				ptCommand->nArg3 = 12;
				ptCommand->nArg4 = 10;
			}
			bWalked = TRUE;
		}
		ptCommand = AiFindOrAddCommand(ptGame, hUnit, 7, FALSE);
		if (ptCommand)
		{
			if (MonStats2ReadMode(UnitGetClass(hUnit), MONSTATS2TXT_FLAG_mS1))
				ptCommand->nArg1 = MONMODE_SKILL1;
			else
			{
				ErrorManagerLog("NPC: %d tried to skill1", UnitGetClass(hUnit));
				ptCommand->nArg1 = 1;
			}
			ptCommand->nArg2 = ptNode->nX;
			ptCommand->nArg3 = ptNode->nY;
			ptCommand->nArg4 = 4;
		}
		ptCommand = AiFindOrAddCommand(ptGame, hUnit, 4, FALSE);
		if (ptCommand)
		{
			ptCommand->nArg1 = ptNode->nX;
			ptCommand->nArg2 = ptNode->nY;
			ptCommand->nArg3 = 12;
			ptCommand->nArg4 = 10;
		}
		bResult = bWalked;
	}
	return bResult;
}

BYTE __fastcall AiMonNpcSecondSkillPoint(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms, PRESETPATHNODE *ptNode)
{
	BYTE bWalked;
	BYTE bResult;
	AICOMMAND *ptCommand;

	bResult = FALSE;
	if (hUnit && ptNode && ptNode->nX && ptNode->nY)
	{
		bWalked = FALSE;
		if ((DWORD)AiThinkPointDistance(hUnit, ptNode->nX, ptNode->nY) > 0)
		{
			AiSetVelocity(hUnit, 7, 0, 0);
			AiWalkToPointZeroStop(ptGame, hUnit, ptNode->nX, ptNode->nY);
			ptCommand = AiFindOrAddCommand(ptGame, hUnit, 4, FALSE);
			if (ptCommand)
			{
				ptCommand->nArg1 = ptNode->nX;
				ptCommand->nArg2 = ptNode->nY;
				ptCommand->nArg3 = 12;
				ptCommand->nArg4 = 10;
			}
			bWalked = TRUE;
		}
		ptCommand = AiFindOrAddCommand(ptGame, hUnit, 7, FALSE);
		if (ptCommand)
		{
			if (MonStats2ReadMode(UnitGetClass(hUnit), MONSTATS2TXT_FLAG_mS2))
				ptCommand->nArg1 = MONMODE_SKILL2;
			else
			{
				ErrorManagerLog("NPC: %d tried to skill1", UnitGetClass(hUnit));
				ptCommand->nArg1 = 1;
			}
			ptCommand->nArg2 = ptNode->nX;
			ptCommand->nArg3 = ptNode->nY;
			ptCommand->nArg4 = 4;
		}
		ptCommand = AiFindOrAddCommand(ptGame, hUnit, 4, FALSE);
		if (ptCommand)
		{
			ptCommand->nArg1 = ptNode->nX;
			ptCommand->nArg2 = ptNode->nY;
			ptCommand->nArg3 = 12;
			ptCommand->nArg4 = 10;
		}
		bResult = bWalked;
	}
	return bResult;
}

static PFNAINPCNODE sgapfnAiThinkNpcNode[7] = {
	NULL, AiThinkNpcOnWalkPoint, AiThinkNpcOnHoldPoint, AiThinkNpcOnWalkPoint, AiMonNpcFirstSkillPoint,
		AiMonNpcSecondSkillPoint, NULL,
};

static void __fastcall AiThinkNpcBarbInit(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
static void __fastcall AiThinkNihlathakInit(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);

static AITHINKROW sgatAiThinks[AITHINK_ROWS] =
{
	{
		0,
		NULL,
		AiThinkNone,
		NULL,
	},
	{
		0,
		NULL,
		AiThinkWait,
		NULL,
	},
	{
		1,
		NULL,
		AiMonSkeleton,
		NULL,
	},
	{
		1,
		NULL,
		AiMonZombie,
		NULL,
	},
	{
		1,
		NULL,
		AiMonBighead,
		NULL,
	},
	{
		1,
		NULL,
		AiMonBloodHawk,
		NULL,
	},
	{
		1,
		NULL,
		AiMonFallen,
		NULL,
	},
	{
		1,
		NULL,
		AiMonBrute,
		NULL,
	},
	{
		1,
		NULL,
		AiMonSandRaider,
		NULL,
	},
	{
		1,
		NULL,
		AiMonWraith,
		NULL,
	},
	{
		1,
		NULL,
		AiMonCorruptRogue,
		NULL,
	},
	{
		1,
		NULL,
		AiMonBaboon,
		NULL,
	},
	{
		1,
		NULL,
		AiMonGoatman,
		NULL,
	},
	{
		1,
		NULL,
		AiMonFallenShaman,
		NULL,
	},
	{
		1,
		NULL,
		AiMonQuillRat,
		NULL,
	},
	{
		4,
		NULL,
		AiMonSandMaggot,
		AiMonSandMaggotEnd,
	},
	{
		1,
		NULL,
		AiMonClawViper,
		NULL,
	},
	{
		1,
		NULL,
		AiMonSandLeaper,
		NULL,
	},
	{
		1,
		NULL,
		AiMonPantherWoman,
		NULL,
	},
	{
		1,
		NULL,
		AiMonSwarm,
		NULL,
	},
	{
		1,
		NULL,
		AiMonScarab,
		NULL,
	},
	{
		1,
		NULL,
		AiMonMummy,
		NULL,
	},
	{
		1,
		NULL,
		AiMonGreaterMummy,
		NULL,
	},
	{
		1,
		NULL,
		AiMonVulture,
		NULL,
	},
	{
		1,
		NULL,
		AiMonMosquito,
		NULL,
	},
	{
		1,
		NULL,
		AiMonWillOWisp,
		NULL,
	},
	{
		1,
		NULL,
		AiMonArach,
		NULL,
	},
	{
		1,
		NULL,
		AiMonThornHulk,
		NULL,
	},
	{
		1,
		NULL,
		AiMonVampire,
		NULL,
	},
	{
		1,
		NULL,
		AiMonBatDemon,
		AiMonBatDemonEnd,
	},
	{
		1,
		NULL,
		AiMonFetish,
		NULL,
	},
	{
		0,
		NULL,
		AiThinkDeckardCain,
		NULL,
	},
	{
		0,
		NULL,
		AiThinkNpc,
		NULL,
	},
	{
		1,
		NULL,
		AiMonHellMeteor,
		NULL,
	},
	{
		1,
		NULL,
		AiMonAndariel,
		NULL,
	},
	{
		1,
		NULL,
		AiMonCorruptArcher,
		NULL,
	},
	{
		1,
		NULL,
		AiMonCorruptLancer,
		NULL,
	},
	{
		1,
		NULL,
		AiMonSkeletonBow,
		NULL,
	},
	{
		1,
		NULL,
		AiMonMaggotLarva,
		NULL,
	},
	{
		1,
		NULL,
		AiMonPinHead,
		NULL,
	},
	{
		1,
		NULL,
		AiMonMaggotEgg,
		NULL,
	},
	{
		0,
		NULL,
		AiThinkNpcCommandOrPath,
		NULL,
	},
	{
		0,
		NULL,
		AiThinkStandOrSkillMode,
		NULL,
	},
	{
		1,
		AiMonNestStart,
		AiMonFoulCrowNest,
		NULL,
	},
	{
		1,
		NULL,
		AiMonDuriel,
		NULL,
	},
	{
		1,
		AiMonNestStart,
		AiMonSarcophagus,
		NULL,
	},
	{
		1,
		NULL,
		AiMonElementalBeast,
		NULL,
	},
	{
		1,
		NULL,
		AiMonFlyingScimitar,
		NULL,
	},
	{
		1,
		NULL,
		AiMonZakarumZealot,
		NULL,
	},
	{
		1,
		NULL,
		AiMonZakarumPriest,
		NULL,
	},
	{
		1,
		NULL,
		AiMonMephisto,
		NULL,
	},
	{
		1,
		NULL,
		AiThinkDiablo,
		AiThinkDiabloOut,
	},
	{
		5,
		NULL,
		AiMonFrogDemon,
		AiMonFrogDemonEnd,
	},
	{
		1,
		NULL,
		AiMonSummoner,
		NULL,
	},
	{
		0,
		NULL,
		AiThinkTyrael,
		NULL,
	},
	{
		1,
		NULL,
		AiMonIzual,
		NULL,
	},
	{
		2,
		NULL,
		AiMonTentacle,
		NULL,
	},
	{
		2,
		NULL,
		AiMonTentacleHead,
		NULL,
	},
	{
		0,
		NULL,
		AiThinkNavi,
		NULL,
	},
	{
		1,
		AiThinkBloodravenInit,
		AiMonBloodRaven,
		NULL,
	},
	{
		0,
		NULL,
		AiThinkRogueScout,
		NULL,
	},
	{
		0,
		NULL,
		AiMonHireable,
		AiMonHireableOut,
	},
	{
		1,
		NULL,
		AiThinkAttackInSight,
		NULL,
	},
	{
		1,
		NULL,
		AiMonGargoyleTrap,
		NULL,
	},
	{
		1,
		NULL,
		AiMonSkeletonMage,
		NULL,
	},
	{
		1,
		NULL,
		AiMonFetishShaman,
		AiThinkResetThinkOut,
	},
	{
		0,
		NULL,
		AiMonSandMaggotQueen,
		NULL,
	},
	{
		0,
		NULL,
		AiMonNecroPet,
		NULL,
	},
	{
		1,
		NULL,
		AiMonVileMother,
		NULL,
	},
	{
		1,
		NULL,
		AiMonVileDog,
		NULL,
	},
	{
		1,
		NULL,
		AiMonFingerMage,
		NULL,
	},
	{
		1,
		NULL,
		AiMonRegurgitator,
		NULL,
	},
	{
		1,
		NULL,
		AiMonDoomKnight,
		NULL,
	},
	{
		1,
		NULL,
		AiMonAbyssKnight,
		NULL,
	},
	{
		1,
		NULL,
		AiMonOblivionKnight,
		NULL,
	},
	{
		1,
		NULL,
		AiMonQuillMother,
		NULL,
	},
	{
		1,
		NULL,
		AiMonEvilHole,
		NULL,
	},
	{
		2,
		NULL,
		AiMonTrapMissile,
		NULL,
	},
	{
		1,
		NULL,
		AiMonTrapRightArrow,
		NULL,
	},
	{
		1,
		NULL,
		AiMonTrapLeftArrow,
		NULL,
	},
	{
		2,
		NULL,
		AiMonTrapPoison,
		NULL,
	},
	{
		0,
		NULL,
		AiThinkKaelan,
		NULL,
	},
	{
		1,
		NULL,
		AiMonInvisoSpawner,
		NULL,
	},
	{
		0,
		NULL,
		AiMonMosquitoNest,
		NULL,
	},
	{
		0,
		AiMonBoneWallInit,
		AiMonBoneWall,
		NULL,
	},
	{
		1,
		NULL,
		AiMonHighPriest,
		NULL,
	},
	{
		2,
		NULL,
		AiThinkHydra,
		NULL,
	},
	{
		1,
		NULL,
		AiMonTrapMelee,
		NULL,
	},
	{
		1,
		NULL,
		AiThinkAttackOnceThenDie,
		NULL,
	},
	{
		1,
		NULL,
		AiMonMegademon,
		NULL,
	},
	{
		1,
		NULL,
		AiMonGriswold,
		NULL,
	},
	{
		1,
		NULL,
		AiThinkYoungdiablo,
		NULL,
	},
	{
		1,
		NULL,
		AiMonTrapNova,
		NULL,
	},
	{
		1,
		NULL,
		AiMonArcaneTower,
		NULL,
	},
	{
		1,
		NULL,
		AiMonDesertTurret,
		NULL,
	},
	{
		1,
		NULL,
		AiMonPantherJavelin,
		NULL,
	},
	{
		1,
		NULL,
		AiMonFetishBlowgun,
		NULL,
	},
	{
		1,
		NULL,
		AiThinkAttackOnce,
		NULL,
	},
	{
		1,
		NULL,
		AiThinkTheSmith,
		NULL,
	},
	{
		1,
		NULL,
		AiThinkTrappedSoul,
		NULL,
	},
	{
		0,
		NULL,
		AiThinkBuffy,
		NULL,
	},
	{
		0,
		AiThinkSentryInit,
		AiThinkAssassinSentry,
		NULL,
	},
	{
		0,
		AiThinkBladeCreeperInit,
		AiThinkBladeCreeper,
		NULL,
	},
	{
		0,
		NULL,
		AiThinkInvisoPet,
		NULL,
	},
	{
		0,
		AiThinkSentryInit,
		AiThinkDeathSentry,
		NULL,
	},
	{
		2,
		AiThinkShadowWarriorInit,
		AiThinkShadowWarrior,
		NULL,
	},
	{
		2,
		AiThinkShadowMasterInit,
		AiThinkShadowMaster,
		NULL,
	},
	{
		2,
		AiThinkRavenInit,
		AiThinkRaven,
		NULL,
	},
	{
		0,
		NULL,
		AiThinkDruidWolf,
		NULL,
	},
	{
		0,
		NULL,
		AiThinkTotem,
		NULL,
	},
	{
		2,
		AiThinkVinesInit,
		AiThinkVines,
		NULL,
	},
	{
		2,
		AiThinkVinesInit,
		AiThinkCycleOfLife,
		NULL,
	},
	{
		0,
		NULL,
		AiThinkDruidBear,
		NULL,
	},
	{
		1,
		NULL,
		AiMonSiegeTower,
		NULL,
	},
	{
		1,
		NULL,
		AiMonReanimatedHorde,
		NULL,
	},
	{
		1,
		NULL,
		AiMonSiegeBeast,
		NULL,
	},
	{
		1,
		NULL,
		AiMonMinion,
		NULL,
	},
	{
		1,
		NULL,
		AiMonSuicideMinion,
		NULL,
	},
	{
		1,
		NULL,
		AiMonSuccubus,
		NULL,
	},
	{
		1,
		NULL,
		AiMonSuccubusWitch,
		NULL,
	},
	{
		1,
		NULL,
		AiMonOverseer,
		NULL,
	},
	{
		1,
		AiMonNestStart,
		AiMonMinionSpawner,
		NULL,
	},
	{
		1,
		AiMonImpInit,
		AiMonImp,
		NULL,
	},
	{
		1,
		NULL,
		AiMonCatapult,
		NULL,
	},
	{
		1,
		NULL,
		AiMonFrozenHorror,
		NULL,
	},
	{
		1,
		NULL,
		AiMonBloodLord,
		NULL,
	},
	{
		1,
		NULL,
		AiThinkCatapultSpotter,
		NULL,
	},
	{
		2,
		AiThinkNpcBarbInit,
		AiThinkNpcBarb,
		NULL,
	},
	{
		2,
		AiThinkNihlathakInit,
		AiThinkNihlathak,
		AiMonHireableOut,
	},
	{
		1,
		AiMonGenericSpawnerInit,
		AiMonGenericSpawner,
		NULL,
	},
	{
		1,
		NULL,
		AiThinkDeathMauler,
		NULL,
	},
	{
		2,
		NULL,
		AiThinkWussie,
		NULL,
	},
	{
		0,
		NULL,
		AiThinkAncientStatue,
		NULL,
	},
	{
		2,
		NULL,
		AiThinkAncient,
		NULL,
	},
	{
		2,
		AiThinkBaalThroneInit,
		AiThinkBaalThrone,
		NULL,
	},
	{
		0,
		NULL,
		AiThinkBaal,
		AiThinkBaalOut,
	},
	{
		1,
		NULL,
		AiThinkBaalTaunt,
		NULL,
	},
	{
		1,
		NULL,
		AiThinkPutridDefiler,
		NULL,
	},
	{
		1,
		NULL,
		AiThinkBaalToStairs,
		NULL,
	},
	{
		1,
		NULL,
		AiThinkBaalTentacle,
		NULL,
	},
	{
		0,
		NULL,
		AiThinkRow263,
		AiThinkBaalOut,
	},
	{
		1,
		NULL,
		AiThinkBaalMinion,
		NULL,
	},
	{
		1,
		NULL,
		AiMonClawViperEx,
		NULL,
	},
	{
		2,
		AiThinkShadowMasterNoInitInit,
		AiThinkShadowMaster,
		NULL,
	},
};

static AITHINKROW sgatAiThinkSpecials[AITHINK_SPECIALS] =
{
	{
		0,
		NULL,
		NULL,
		NULL,
	},
	{
		0,
		NULL,
		AiThinkWait,
		NULL,
	},
	{
		1,
		NULL,
		AiMonCircle,
		NULL,
	},
	{
		1,
		AiThinkPatrolInit,
		AiMonSpecialPatrol,
		NULL,
	},
	{
		0,
		NULL,
		AiMonHireable,
		AiMonHireableOut,
	},
	{
		0,
		NULL,
		AiThinkRogueScout,
		NULL,
	},
	{
		0,
		NULL,
		AiThinkFightOutOfTown,
		NULL,
	},
	{
		0,
		NULL,
		AiMonNecroPet,
		NULL,
	},
	{
		1,
		NULL,
		AiThinkSpecialAttackInSight,
		NULL,
	},
	{
		1,
		NULL,
		AiThinkGroupMember,
		NULL,
	},
	{
		1,
		NULL,
		AiThinkAttackOrStepAside,
		NULL,
	},
	{
		1,
		AiThinkFleeInit,
		AiThinkFlee,
		NULL,
	},
	{
		0,
		NULL,
		AiThinkChargeUnit,
		NULL,
	},
	{
		1,
		NULL,
		AiMonSpecialGuard,
		NULL,
	},
	{
		1,
		NULL,
		AiMonSpecialFrenzy,
		NULL,
	},
	{
		1,
		NULL,
		AiMonSuicideMinion,
		NULL,
	},
	{
		1,
		AiMonSpecialRiderInit,
		AiMonSpecialRider,
		NULL,
	},
	{
		2,
		NULL,
		AiThinkAttackOrStepAside,
		NULL,
	},
};

extern const int sgnAiThinkNpcNode = sizeof(sgapfnAiThinkNpcNode) / sizeof(sgapfnAiThinkNpcNode[0]);
static const int sganCatapultSkills[5] = { 287, 288, 303, 304, 305 };	  extern const int sgnCatapultSkills = sizeof(sganCatapultSkills) / sizeof(sganCatapultSkills[0]);
static const int sganThroneWaves[5] = { 61, 62, 63, 64, 65 };	  extern const int sgnThroneWaves = sizeof(sganThroneWaves) / sizeof(sganThroneWaves[0]);

void __fastcall AiThinkNpc(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	AICOMMAND *ptCommand;
	DWORD dwBusy;
	DWORD dwIdle;
	GAMECOORD tCoord;

	ptCommand = AiFindOrAddCommand(ptGame, hUnit, 10, FALSE);
	if (ptCommand && !ptCommand->nArg1 && !ptCommand->nArg2)
	{
		ptCommand->nArg1 = UnitReadX(hUnit);
		ptCommand->nArg2 = UnitReadY(hUnit);
		AiStand(ptGame, hUnit, 20);
		return;
	}
	switch (UnitGetClass(hUnit))
	{
	case 265:
		if (A1Q4GetCainWalkSpot(ptGame, hUnit, &tCoord))
		{
			if ((DWORD)AiThinkPointDistance(hUnit, tCoord.dwX, tCoord.dwY) > 2)
			{
				AiWalkToPoint(ptGame, hUnit, tCoord.dwX, tCoord.dwY);
				return;
			}
			A1Q4SetCainArrived(ptGame, hUnit);
		}
		break;
	case 201:
		if (!A2Q4NotWaiting(ptGame))
		{
			AiStand(ptGame, hUnit, 40);
			return;
		}
		A2Q4MonsterThink(ptGame, hUnit, &dwIdle, &dwBusy);
		if (dwBusy)
			AiStand(ptGame, hUnit, 20);
		if (!dwIdle)
			return;
		if (A2Q4TakeArrived(ptGame, hUnit))
		{
			ptCommand = AiFindOrAddCommand(ptGame, hUnit, 10, FALSE);
			if (ptCommand)
			{
				ptCommand->nArg1 = UnitReadX(hUnit) + 9;
				ptCommand->nArg2 = UnitReadY(hUnit);
				AiStand(ptGame, hUnit, 50);
				return;
			}
		}
		break;
	case 254:
		if (A3Q4TestFlag(ptGame))
		{
			AiSetModeAtPoint(ptGame, hUnit, MONMODE_SKILL1, 0, 0);
			A3Q4ClearFlag(ptGame);
			return;
		}
		break;
	case 255:
		if (A3Q3GetSpot(ptGame, &tCoord))
		{
			if ((DWORD)AiThinkPointDistance(hUnit, tCoord.dwX, tCoord.dwY) > 3)
			{
				AiWalkToPoint(ptGame, hUnit, tCoord.dwX, tCoord.dwY);
				return;
			}
			AiSetModeAtPoint(ptGame, hUnit, MONMODE_SKILL1, 0, 0);
			A3Q3OpenGate(ptGame);
			return;
		}
		break;
	case 512:
		A5Q4OpenPortal(ptGame, hUnit);
		break;
	}
	if (!AiMonNpcPlayer(ptGame, hUnit, ptParms) && !AiThinkNpcCommand(ptGame, hUnit, ptParms) && !AiThinkNpcPath(ptGame, hUnit, ptParms))
		AiStand(ptGame, hUnit, 8);
}

BYTE __fastcall AiThinkNpcCommand(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	AICOMMAND *ptCommand;
	int nDist;

	ptCommand = AiFindCommand(hUnit, 4, FALSE);
	if (ptCommand && ptCommand->nArg3 > 0)
	{
		if (ptCommand->nArg1 && ptCommand->nArg2 && (DWORD)AiThinkPointDistance(hUnit, ptCommand->nArg1, ptCommand->nArg2) > 3)
		{
			if (gnAiThinkNpcWalks % 4 == 0)
			{
				AiSetVelocity(hUnit, 5, 0, 0);
				AiWalkToPointZeroStop(ptGame, hUnit, ptCommand->nArg1, ptCommand->nArg2);
			}
			else
			{
				AiSetVelocity(hUnit, 1, 0, 0);
				AiWalkToPointZeroStop(ptGame, hUnit, ptCommand->nArg1, ptCommand->nArg2);
			}
			gnAiThinkNpcWalks++;
			ptCommand->nArg3--;
			return TRUE;
		}
		AiStand(ptGame, hUnit, ptCommand->nArg4);
		ptCommand->nArg3--;
		return TRUE;
	}
	ptCommand = AiFindCommand(hUnit, 5, FALSE);
	if (ptCommand)
	{
		if (ptCommand->nArg1 > 0)
		{
			if (ptCommand->nArg1 % 2)
			{
				AiStepAside(ptGame, hUnit, (BYTE)ptCommand->nArg2);
				ptCommand->nArg1--;
				return TRUE;
			}
			if (ptCommand->nArg3 > 0)
			{
				AiStand(ptGame, hUnit, ptCommand->nArg4);
				ptCommand->nArg1--;
				ptCommand->nArg3--;
				return TRUE;
			}
			ptCommand->nArg1--;
		}
		else if (ptCommand->nArg3 > 0)
		{
			AiStand(ptGame, hUnit, ptCommand->nArg4);
			ptCommand->nArg3--;
			return TRUE;
		}
	}
	ptCommand = AiFindCommand(hUnit, 7, FALSE);
	if (ptCommand == NULL || !ptCommand->nArg1)
		return FALSE;
	if (ptCommand->nArg1 != MONMODE_SKILL1 && ptCommand->nArg1 != MONMODE_SKILL2 && ptCommand->nArg1 != 10 && ptCommand->nArg1 != 11)
	{
		ptCommand->nArg1 = 0;
		AiStand(ptGame, hUnit, 50);
		return TRUE;
	}
	nDist = AiThinkPointDistance(hUnit, ptCommand->nArg2, ptCommand->nArg3);
	if (nDist > 0)
	{
		if (ptCommand->nArg4 > 0)
		{
			AiSetVelocity(hUnit, 7, 0, 0);
			if (!AiWalkToPointZeroStop(ptGame, hUnit, ptCommand->nArg2, ptCommand->nArg3))
				AiStand(ptGame, hUnit, 25);
			ptCommand->nArg4--;
			return TRUE;
		}
		if (nDist > 1)
			ptCommand->nArg1 = 0;
	}
	if (UnitGetClass(hUnit) == 154)
		PathSetFacingSmoothed(hUnit->ptPath, 56);
	if (UnitGetClass(hUnit) == 155)
		PathSetFacingSmoothed(hUnit->ptPath, 52);
	if (UnitGetClass(hUnit) == 178)
		PathSetFacingSmoothed(hUnit->ptPath, 4);
	if (UnitGetClass(hUnit) == 405)
	{
		if (ptCommand->nArg1 == MONMODE_SKILL1)
			PathSetFacingSmoothed(hUnit->ptPath, 52);
		if (ptCommand->nArg1 == MONMODE_SKILL2)
			PathSetFacingSmoothed(hUnit->ptPath, 48);
	}
	if (UnitGetClass(hUnit) == 511 && SeedRoll(&hUnit->tSeed, 100) > 4)
	{
		ptCommand->nArg1 = 0;
		AiStand(ptGame, hUnit, 50);
		return TRUE;
	}
	if (ptCommand->nArg1)
	{
		if (UnitGetMode(hUnit) == ptCommand->nArg1)
		{
			AiStand(ptGame, hUnit, 50);
			return TRUE;
		}
		AiSetModeOnTarget(ptGame, hUnit, ptCommand->nArg1, hUnit);
		ptCommand->nArg1 = 0;
		return TRUE;
	}
	if (UnitGetClass(hUnit) == 178 && SeedRoll(&hUnit->tSeed, 100) < 66)
		ptCommand->nArg1 = MONMODE_SKILL1;
	return FALSE;
}

BYTE __fastcall AiThinkNpcPath(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	BYTE bDone;
	PRESETFILELIST *ptPresetPath = NULL;
	PRESETPATHNODE *ptNode = NULL;
	PFNAINPCNODE pfnNode = NULL;

	bDone = FALSE;
	ptPresetPath = ptParms->ptAi->pCell;
	if (ptPresetPath)
	{
		if (SeedRoll(&hUnit->tSeed, 100) < 66)
		{
			if (!ptPresetPath->nNodes)
				return FALSE;
			ptNode = &ptPresetPath->pArray[SeedRoll(&hUnit->tSeed, ptPresetPath->nNodes)];
			if (ptNode->nAction < 0 || ptNode->nAction >= 7)
				return FALSE;
			pfnNode = sgapfnAiThinkNpcNode[ptNode->nAction];
			if (pfnNode)
			{
				bDone = pfnNode(ptGame, hUnit, ptParms, ptNode);
			}
		}
	}
	return bDone;
}

void __fastcall AiThinkTyrael(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	BOOL bClose;
	UNIT *hPlayer;
	int nDist;
	THREATNODE **pptThreats;
	AIGENERAL *ptAi;
	DWORD dwCount;

	bClose = FALSE;
	hPlayer = AiFindNearPlayer(ptGame, hUnit, &bClose);
	if (hPlayer && hPlayer != hUnit)
	{
		nDist = AiThinkDistance(hUnit, hPlayer);
		pptThreats = MonsterReadThreats(hUnit);
		if (UnitGetType(hPlayer) == UNIT_PLAYER && PlayerIsBusy(hPlayer) == TRUE)
		{
			AiStand(ptGame, hUnit, 10);
			return;
		}
		if (MonsterAIHasThreats(pptThreats))
		{
			AiStand(ptGame, hUnit, 10);
			return;
		}
		ptAi = ptParms->ptAi;
		if (nDist < 24)
		{
			dwCount = ptAi->anParam[1];
			if (!dwCount)
			{
				ptAi->anParam[1] = 60;
				if (UnitGetType(hPlayer) == UNIT_PLAYER)
					SUnitSetEvent(hUnit, 18, hPlayer);
			}
			else
				ptAi->anParam[1] = dwCount - 1;
		}
		else
		{
			if (ptAi->anParam[1] <= 0)
				ptAi->anParam[1] = 60;
			ptAi->anParam[1]--;
		}
	}
	else if (UnitGetClass(hUnit) == 251)
	{
		if (A2Q6MonsterTest(ptGame, hUnit) && !MonsterAIHasThreats(MonsterReadThreats(hUnit)))
		{
			AiSetModeAtPoint(ptGame, hUnit, MONMODE_DEATH, 0, 0);
			AiSetModeAtPoint(ptGame, hUnit, MONMODE_DEATH, 0, 0);
			A2Q6EventAll(ptGame);
			return;
		}
	}
	else if (UnitGetClass(hUnit) == 406)
	{
		if (A4Q1NoPlayerNear(ptGame, hUnit) && !MonsterAIHasThreats(MonsterReadThreats(hUnit)))
		{
			AiSetModeAtPoint(ptGame, hUnit, MONMODE_DEATH, 0, 0);
			AiSetModeAtPoint(ptGame, hUnit, MONMODE_DEATH, 0, 0);
			A4Q1UnitEvents(ptGame);
			return;
		}
	}
	AiStand(ptGame, hUnit, 20);
}

void __fastcall AiThinkNpcCommandOrPath(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	AICOMMAND *ptCommand;

	ptCommand = AiFindOrAddCommand(ptGame, hUnit, 10, FALSE);
	if (ptCommand && !ptCommand->nArg1 && !ptCommand->nArg2)
	{
		ptCommand->nArg1 = UnitReadX(hUnit);
		ptCommand->nArg2 = UnitReadY(hUnit);
		AiStand(ptGame, hUnit, 20);
		return;
	}
	if (!AiThinkNpcCommand(ptGame, hUnit, ptParms) && !AiThinkNpcPath(ptGame, hUnit, ptParms))
		AiStand(ptGame, hUnit, 12);
}

void __fastcall AiThinkKaelan(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	AICOMMAND *ptCommand;

	BOOL bOwnSpot;

	UNIT *hPlayer;
	int nDist;

	ptCommand = AiFindOrAddCommand(ptGame, hUnit, 10, FALSE);
	if (ptCommand && !ptCommand->nArg1 && !ptCommand->nArg2)
	{
		ptCommand->nArg1 = UnitReadX(hUnit);
		ptCommand->nArg2 = UnitReadY(hUnit);
		AiStand(ptGame, hUnit, 20);
		return;
	}
	ptCommand = AiFindCommand(hUnit, 10, FALSE);
	if (!A2Q4ObjectIdle(ptGame))
	{ GAMECOORD tCoord;
		tCoord.dwX = ptCommand->nArg1;
		tCoord.dwY = ptCommand->nArg2;
		bOwnSpot = TRUE;
		if (A2Q4GetSpot(ptGame, &tCoord))
			bOwnSpot = FALSE;
		if (ptCommand->nArg4 < ptGame->nFrame && ptGame->nFrame - ptCommand->nArg4 < 200)
		{
			AiStand(ptGame, hUnit, 20);
			return;
		}
		if ((DWORD)AiThinkPointDistance(hUnit, tCoord.dwX, tCoord.dwY) > 1)
		{
			AiWalkToPoint(ptGame, hUnit, tCoord.dwX, tCoord.dwY);
			ptCommand->nArg4 = ptGame->nFrame;
			return;
		}
		if (bOwnSpot)
		{
			if (!AiMonNpcPlayer(ptGame, hUnit, ptParms))
			{
				AiStand(ptGame, hUnit, 20);
				return;
			}
			ptCommand->nArg4 = ptGame->nFrame;
			return;
		}
		AiStand(ptGame, hUnit, 20);
		return;
	}
	if (ptCommand)
	{ BOOL bClose;
		hPlayer = AiFindNearPlayer(ptGame, hUnit, &bClose);
		nDist = AiThinkDistance(hUnit, hPlayer);
		if (A2Q4ObjectOpen(ptGame) && (DWORD)AiThinkPointDistance(hUnit, ptCommand->nArg1, ptCommand->nArg2 - 3) > 2)
		{
			AiWalkToPoint(ptGame, hUnit, ptCommand->nArg1, ptCommand->nArg2 - 3);
			return;
		}
		if ((DWORD)AiThinkPointDistance(hUnit, ptCommand->nArg1, ptCommand->nArg2 - 3) > 7)
		{
			AiWalkToPoint(ptGame, hUnit, ptCommand->nArg1, ptCommand->nArg2 - 3);
			return;
		}
		if (!AiMonNpcPlayer(ptGame, hUnit, ptParms) && hPlayer && hPlayer != hUnit)
		{
			if (UnitGetType(hPlayer) == UNIT_PLAYER)
			{
				if (nDist < 12)
				{
					if (SeedRoll(&hUnit->tSeed, 1000) < 100)
						AiWalkAround(ptGame, hUnit, hPlayer, 2);
					AiStand(ptGame, hUnit, 200);
					return;
				}
				AiStand(ptGame, hUnit, 20);
			}
			if (SeedRoll(&hUnit->tSeed, 1000) < 50)
				AiStepAside(ptGame, hUnit, 3);
		}
	}
	AiStand(ptGame, hUnit, 120);
}

void __fastcall AiThinkDeckardCain(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	AICOMMAND *ptCommand;
	MONSTERDATA *ptData;
	GAMECOORD tCoord;
	BYTE bAnya;
	PFNAIQUESTGETSPOT pfnGetSpot;
	PFNAIQUESTARRIVED pfnArrived;
	PFNAIQUESTSPOT pfnCreate;

	bAnya = FALSE;
	if (UnitGetClass(hUnit) == 527)
		bAnya = TRUE;
	if (AiThinkWalkToQuestSpotStart(ptGame, hUnit, ptParms))
		return;
	if (bAnya)
		A5Q3NpcSeen(ptGame);
	ptData = UnitReadMonsterData(hUnit);
	if (ptData != NULL ? MonsterAIHasThreats(ptData->pptThreats) : MonsterAIHasThreats(NULL))
		goto lStand;
	ptCommand = AiFindCommand(hUnit, 3, FALSE);
	if (UnitGetMode(hUnit) == 12)
		return;
	AiMonNpcPlayer(ptGame, hUnit, ptParms);
	if (ptCommand)
	{
	if (ptCommand->nArg3 >= 2)
	{
		ptCommand->nArg3++;
		pfnGetSpot = A1Q4GetObjectSpot;
		pfnArrived = A1Q4UnitArrived;
		if (bAnya)
		{
			pfnGetSpot = A5Q3GetObjectSpot;
			pfnArrived = A5Q3UnitArrived;
		}
		if (pfnGetSpot(ptGame, hUnit, &tCoord))
		{
			if (ptCommand->nArg3 < 8 && (DWORD)AiThinkPointDistance(hUnit, tCoord.dwX, tCoord.dwY) > 0)
			{
				AiWalkToPoint(ptGame, hUnit, tCoord.dwX, tCoord.dwY);
				return;
			}
			pfnArrived(ptGame, hUnit);
			StatsUnitSetValue(hUnit, STATS_HITPOINTS, 0, 0);
			AiSetModeAtPoint(ptGame, hUnit, MONMODE_DEAD, UnitReadX(hUnit), UnitReadY(hUnit));
			return;
		}
	}
	else
	{
		if (AiThinkPointDistance(hUnit, ptCommand->nArg1, ptCommand->nArg2) > 1 && ptCommand->nArg4 <= 5)
		{
			ptCommand->nArg4++;
			if (bAnya && A5Q3TestWaiting(ptGame))
			{
				AiStand(ptGame, hUnit, 20);
				ptCommand->nArg4 = 0;
				return;
			}
			AiWalkToPoint(ptGame, hUnit, ptCommand->nArg1, ptCommand->nArg2);
			return;
		}
		if (ptCommand->nArg3 == 1)
		{
			pfnCreate = A1Q4CreateObject;
			if (bAnya)
				pfnCreate = A5Q3CreateObject;
			if (!pfnCreate(ptGame, hUnit))
			{
				ptCommand->nArg3 = 1;
				ptCommand->nArg4 = 1;
				AiStand(ptGame, hUnit, 20);
				return;
			}
			ptCommand->nArg3 = 2;
		}
	}
	AiStand(ptGame, hUnit, 20);
	}
	else
	{
		AiThinkWalkToQuestSpotStart(ptGame, hUnit, ptParms);
lStand:
		AiStand(ptGame, hUnit, 40);
	}
}

BOOL __fastcall AiThinkWalkToQuestSpotStart(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	AICOMMAND *ptCommand;
	BOOL bStarted;
	PFNAIQUESTSPOT pfnSetSpot;
	PFNAIQUESTARRIVED pfnArrived;

	bStarted = FALSE;
	ptCommand = AiFindOrAddCommand(ptGame, hUnit, 3, FALSE);
	if (ptCommand && !ptCommand->nArg1 && !ptCommand->nArg2)
	{
		ptCommand->nArg1 = UnitReadX(hUnit) + 3;
		ptCommand->nArg2 = UnitReadY(hUnit) + 3;
		pfnSetSpot = A1Q4SetSpot;
		pfnArrived = A1Q4UnitArrived;
		if (UnitGetClass(hUnit) == 527)
		{
			pfnSetSpot = A5Q3SetSpot;
			pfnArrived = A5Q3UnitArrived;
		}
		if (!pfnSetSpot(ptGame, hUnit))
		{
			pfnArrived(ptGame, hUnit);
			StatsUnitSetValue(hUnit, STATS_HITPOINTS, 0, 0);
			AiSetModeAtPoint(ptGame, hUnit, MONMODE_DEAD, UnitReadX(hUnit), UnitReadY(hUnit));
		}
		ptCommand->nArg3 = 1;
		ptCommand->nArg4 = 0;
		AiStand(ptGame, hUnit, 1);
		bStarted = TRUE;
	}
	return bStarted;
}

void __fastcall AiThinkRogueScout(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	int nDist;
	DWORD dwDir;
	UNIT *hTarget;
	MONSTATS *ptMonStats;
	D2SEED *ptSeed;

	ptMonStats = ptParms->ptMonStats;
	if (UnitGetMode(hUnit) != 1)
	{
		AiStand(ptGame, hUnit, 5);
		return;
	}
	ptSeed = &hUnit->tSeed;
	if (!DungeonRoomIsTown(UnitGetPathRoom(hUnit)))
	{
		hTarget = AiFindTargetInSight(ptGame, hUnit, &nDist, &dwDir);
		if (hTarget && nDist < 20)
		{
			if (SeedRoll(ptSeed, 100) < 30)
			{
				if (UnitGetClass(hUnit) == 271)
				{
					AiUseSkillInMode(ptGame, hUnit, ptMonStats->Skmode[0], ptMonStats->Skill[0], hTarget, 0, 0);
					return;
				}
				AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hTarget);
				return;
			}
			if (SeedRoll(ptSeed, 100) < 30)
			{
				AiWalkToTargetFast(ptGame, hUnit, hTarget, 4, 0);
				return;
			}
			AiStand(ptGame, hUnit, 10);
			return;
		}
	}
	if (SeedRoll(ptSeed, 100) < 20)
	{
		AiStepAside(ptGame, hUnit, 5);
		return;
	}
	AiStand(ptGame, hUnit, 10);
}

void __fastcall AiThinkFightOutOfTown(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{

	UNIT *hTarget;
	D2SEED *ptSeed;

	if (UnitGetMode(hUnit) != 1)
	{
		AiStand(ptGame, hUnit, 5);
		return;
	}
	ptSeed = &hUnit->tSeed;
	if (!DungeonRoomIsTown(UnitGetPathRoom(hUnit)))
	{ int nDist; DWORD dwReach;
		hTarget = AiFindTarget(ptGame, hUnit, ptParms->ptAi, &nDist, &dwReach);
		if (hTarget)
		{
			if (dwReach)
			{
				if (SeedRoll(ptSeed, 100) < 80)
				{
					AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hTarget);
					return;
				}
				AiStand(ptGame, hUnit, 10);
				return;
			}
			if (SeedRoll(ptSeed, 100) < 30)
			{
				AiWalkToTarget(ptGame, hUnit, hTarget, 7);
				return;
			}
			AiStand(ptGame, hUnit, 10);
			return;
		}
	}
	if (SeedRoll(ptSeed, 100) < 20)
	{
		AiStepAside(ptGame, hUnit, 5);
		return;
	}
	AiStand(ptGame, hUnit, 10);
}

void __fastcall AiThinkAttackInSight(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	int nDist;
	DWORD dwDir;
	UNIT *hTarget;

	nDist = ptParms->nDist;
	dwDir = ptParms->fTargetInReach;
	hTarget = AiFindTargetInSight(ptGame, hUnit, &nDist, &dwDir);
	if (hTarget && nDist < 25)
	{
		AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hTarget);
		return;
	}
	AiStand(ptGame, hUnit, 50);
}

void __fastcall AiThinkSpecialAttackInSight(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	int nDist;
	DWORD dwDir;
	UNIT *hTarget;

	nDist = ptParms->nDist;
	dwDir = ptParms->fTargetInReach;
	hTarget = AiFindTargetInSight(ptGame, hUnit, &nDist, &dwDir);
	if (hTarget && nDist < 25)
	{
		AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hTarget);
		return;
	}
	AiStand(ptGame, hUnit, 50);
}

void __fastcall AiThinkNavi(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	BOOL bClose;
	UNIT *hPlayer;
	AIGENERAL *ptAi;
	int nDist;
	DWORD dwDir;
	UNIT *hTarget;

	if (MonsterAIHasThreats(MonsterReadThreats(hUnit)))
	{
		AiStand(ptGame, hUnit, 10);
		return;
	}
	hPlayer = AiFindNearPlayer(ptGame, hUnit, &bClose);
	if (UnitGetType(hPlayer) == UNIT_PLAYER && !PlayerIsBusy(hPlayer) && SeedRoll(&hUnit->tSeed, 3) && bClose)
	{
		ptAi = ptParms->ptAi;
		if (!ptAi->anParam[1])
		{
			ptAi->anParam[1] = 60;
			if (UnitGetType(hPlayer) == UNIT_PLAYER)
			{
				SUnitSetEvent(hUnit, 18, hPlayer);
				AiStand(ptGame, hUnit, 20);
				return;
			}
		}
		else
		{
			if (ptAi->anParam[1] < 0)
				ptAi->anParam[1] = 0;
			if (ptAi->anParam[1] > 0)
				ptAi->anParam[1]--;
		}
		AiStand(ptGame, hUnit, 20);
		return;
	}
	hTarget = AiFindTargetInSight(ptGame, hUnit, &nDist, &dwDir);
	if (hTarget && nDist < 25)
	{
		AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hTarget);
		return;
	}
	AiStand(ptGame, hUnit, 50);
}

void __fastcall AiThinkBuffy(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	if (UnitGetPathRoom(hUnit))
		AiStand(ptGame, hUnit, 200);
}

void __fastcall AiThinkGroupMember(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	int nDist;
	AICOMMAND *ptCommand;
	BOOL bBroken;
	AICOMMAND tCommand;

	nDist = ptParms->nDist;
	ptCommand = AiGetCommand(hUnit);
	if (ptCommand && ptCommand->nCommand == 8)
	{
		AiRemoveFromOwner(hUnit);
		AiThinkSet(ptGame, hUnit, ptParms->ptAi, 0);
		AiStand(ptGame, hUnit, 10);
		return;
	}
	{
		bBroken = FALSE;
		AiForEachMinion(hUnit, (DWORD)&bBroken, 0, AiThinkPatrolOnMinion);
		if (!MonsterTestPrevModeGetHit(hUnit) && !bBroken && nDist >= 20)
		{
			AiStand(ptGame, hUnit, 10);
			return;
		}
		tCommand.nCommand = 8;
		AiCommandMinions(ptGame, hUnit, &tCommand);
	}
	AiRemoveFromOwner(hUnit);
	AiThinkSet(ptGame, hUnit, ptParms->ptAi, 0);
	AiStand(ptGame, hUnit, 10);
}

void __fastcall AiThinkAttackOrStepAside(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	UNIT *hTarget;
	D2SEED *ptSeed;
	hTarget = ptParms->hTarget;
	ptSeed = &hUnit->tSeed;
	if (ptParms->fTargetInReach && !MonStatsReadFlag(UnitGetClass(hUnit), MONSTATS_FLAG_interact) && MonStats2ReadMode(UnitGetClass(hUnit), MONSTATS2TXT_FLAG_mA1))
	{
		AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hTarget);
		return;
	}
	if (SeedRoll(ptSeed, 100) < 20)
	{
		AiStepAside(ptGame, hUnit, 3);
		return;
	}
	AiStand(ptGame, hUnit, 10);
}

void __fastcall AiThinkFleeInit(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	UNIT *hTarget;
	int nCmd;

	hTarget = SUnitGetTarget(ptGame, hUnit);
	if (hTarget == NULL)
		return;
	switch (UnitGetType(hTarget))
	{
	case UNIT_PLAYER:
		nCmd = 1;
		break;
	case UNIT_MONSTER:
		nCmd = 2;
		break;
	case UNIT_MISSILE:
		nCmd = 4;
		break;
	default:
		return;
	}
	MonsterAISetTargetCmd(hUnit, nCmd, UnitGetId(hTarget));
}

void __fastcall AiThinkFlee(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	UNIT *hTarget;
	AIGENERAL *ptAi;
	int nDist;
	BOOL bReach;
	int nLimit;
	MONSTATS *ptMonStats;
	int nVel;

	hTarget = ptParms->hTarget;
	nDist = ptParms->nDist;
	bReach = ptParms->fTargetInReach;
	ptAi = ptParms->ptAi;
	if (!StatsGetState(hUnit, STATE_TERROR))
	{
		AiThinkSet(ptGame, hUnit, ptParms->ptAi, 0);
		EventRemoveByType(ptGame, hUnit, EVENT_RUN_AI, 0);
		EventAdd(ptGame, hUnit, EVENT_RUN_AI, ptGame->nFrame + 1, 0, 0);
		return;
	}
	nLimit = ptAi->anParam[0];
	if (!nLimit)
		nLimit = 30;
	if (nDist > nLimit)
	{
		AiStand(ptGame, hUnit, 10);
		return;
	}
	ptMonStats = ptParms->ptMonStats;
	if (ptMonStats->nVelocity > 0)
		nVel = ptMonStats->Run * 100 / ptMonStats->nVelocity;
	else
		nVel = 0;
	if (nVel < 100)
		nVel = 0;
	else
	{
		nVel -= 100;
		if (nVel > 120)
			nVel = 120;
	}

	if (!ptAi->anParam[2])
	{
		ptAi->anParam[2] = 1;
		MonsterAIClearTargetCmd(hUnit);
		EventRemoveByType(ptGame, hUnit, EVENT_RUN_AI, 0);
		AiSetVelocity(hUnit, 2, nVel, 0);
		if (MonStats2ReadMode(UnitGetClass(hUnit), MONSTATS2TXT_FLAG_mRN))
			AiRunAway(ptGame, hUnit, hTarget, 30, FALSE);
		else
			AiWalkAway(ptGame, hUnit, hTarget, 30, FALSE);
		return;
	}
	if (bReach && !MonStatsReadFlag(UnitGetClass(hUnit), MONSTATS_FLAG_interact) && MonStats2ReadMode(UnitGetClass(hUnit), MONSTATS2TXT_FLAG_mA1))
	{
		AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hTarget);
		return;
	}
	AiSetVelocity(hUnit, 2, nVel, 0);
	if (MonStats2ReadMode(UnitGetClass(hUnit), MONSTATS2TXT_FLAG_mRN))
	{
		if (AiRunAway(ptGame, hUnit, hTarget, 30, TRUE))
			return;
	}
	else if (AiWalkAway(ptGame, hUnit, hTarget, 30, TRUE))
		return;
	AiStepAside(ptGame, hUnit, 6);
}

void __fastcall AiThinkChargeUnit(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	UNIT *hTarget;
	AIGENERAL *ptAi;
	DWORD dwReach;
	int nParam;
	UNIT *hOther;

	hTarget = SUnitGetTarget(ptGame, hUnit);
	if (hTarget == NULL || DungeonRoomIsTown(UnitGetPathRoom(hTarget)))
	{
		AiThinkSet(ptGame, hUnit, MonsterReadAi(hUnit), 0);
		EventRemoveByType(ptGame, hUnit, EVENT_RUN_AI, 0);
		EventAdd(ptGame, hUnit, EVENT_RUN_AI, ptGame->nFrame + 1, 0, 0);
		return;
	}
	ptAi = ptParms->ptAi;
	if (!ptAi->anParam[0])
	{
		ptAi->anParam[0] = 1;
		AiChargeTarget(ptGame, hUnit, hTarget, 7);
		return;
	}
	dwReach = UnitTestPositionClear(hUnit, hTarget, 0);
	if (dwReach)
	{
		AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hTarget);
		return;
	}
	hOther = AiIdleByParam(ptGame, hUnit, ptParms->ptAi, &nParam, &dwReach);
	if (hOther && dwReach)
	{
		ptAi->anParam[0] = 0;
		AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hOther);
		return;
	}
	ptAi->anParam[0] = 1;
	UnitSetTarget(hUnit, hTarget);
	AiChargeTarget(ptGame, hUnit, hTarget, 7);
}

static void __fastcall AiThinkDiabloOut(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{

	AIGENERAL *ptAi;
	AICOMMAND *ptCommand;
	DWORD dwY;
	DWORD dwX;
	AICOMMAND tCommand;

	ptAi = ptParms->ptAi;
	dwY = 0;
	dwX = 0;
	ptCommand = AiFindCommand(hUnit, 10, FALSE);
	if (ptCommand)
	{
		dwX = ptCommand->nArg1;
		dwY = ptCommand->nArg2;
	}
	if (StatsGetState(hUnit, STATE_INFERNO))
		StatsUnitSetActiveStateBit(hUnit, STATE_INFERNO, 0);
	AiThinkSet(ptGame, hUnit, ptParms->ptAi, ptAi->nThinkKind);
	if (!AiFindCommand(hUnit, 10, FALSE) && dwX && dwY)
	{
		tCommand.nCommand = 10;
		tCommand.nArg1 = dwX;
		tCommand.nArg2 = dwY;
		AiPushCommand(ptGame, hUnit, &tCommand); }
	AiStand(ptGame, hUnit, 1);
}

int __fastcall AiThinkCalcFoeScore(GAME *ptGame, UNIT *hUnit, UNIT *hOther, AICOMMAND *ptCommand)
{
	BOOL bReach;
	int nPlace;
	int nDamageResist;
	int nFireResist;
	int nLightResist;
	int nMagicResist;
	int nColdResist;
	int nDefence;
	int nMaxDamage;
	int nMaxFire;
	int nMaxLight;
	int nMaxMagic;
	int nMaxCold;
	int nAttack;
	int nState;
	int nLow;
	void *hSkill;
	int nLevelL;
	int nLevelR;
	BYTE bRankL;
	BYTE bRankR;
	int nSkills;
	int nLine;
	MONSTATS *ptMonStats;
	int nScore;

	bReach = UnitTestPositionClear(hUnit, hOther, 0);
	nPlace = 0;
	if (ptCommand && AiThinkEdgeDistance(hUnit, ptCommand->nArg1, ptCommand->nArg2) > 85 && AiThinkEdgeDistance(hOther, ptCommand->nArg1, ptCommand->nArg2) < 85)
		nPlace = 100;
	nDamageResist = StatsUnitGetValue(hOther, STATS_DAMAGERESIST, 0);
	nFireResist = StatsUnitGetValue(hOther, STATS_FIRERESIST, 0);
	nLightResist = StatsUnitGetValue(hOther, STATS_LIGHTRESIST, 0);
	nMagicResist = StatsUnitGetValue(hOther, STATS_MAGICRESIST, 0);
	if (!bReach)
		nColdResist = 0;
	else
		nColdResist = StatsUnitGetValue(hOther, STATS_COLDRESIST, 0);
	nDefence = (nColdResist + (nDamageResist + nMagicResist * 2) * 4 + nLightResist + nFireResist) / 15;
	nMaxDamage = StatsUnitGetValue(hOther, STATS_MAXDAMAGE, 0);
	nMaxFire = StatsUnitGetValue(hOther, STATS_FIREMAXDAM, 0);
	nMaxLight = StatsUnitGetValue(hOther, STATS_LIGHTMAXDAM, 0);
	nMaxMagic = StatsUnitGetValue(hOther, STATS_MAGICMAXDAM, 0);
	nMaxCold = StatsUnitGetValue(hOther, STATS_COLDMAXDAM, 0);
	nAttack = ((StatsUnitGetValue(hOther, STATS_POISONMAXDAM, 0) >> 8) + nMaxCold + nMaxMagic + nMaxLight + nMaxFire + nMaxDamage) / 2;
	if (StatsGetState(hOther, STATE_COLD))
		nState = 100;
	else
		nState = 0;
	if (UnitCalcLifePercent(hOther) < 20)
		nLow = 100;
	else
		nLow = 0;
	nLevelL = nLevelR = 0;
	bRankL = bRankR = 0;
	hSkill = UnitGetLeftSkill(hOther);
	if (hSkill)
	{
		nLevelL = SkillsCalcNodeLevel(hOther, hSkill, 1);
#line 13261
		bRankL = (SkillsGetRec(SkillsGetNodeType(hSkill, D2_THIS_FILE, __LINE__)))->AttackRank;
	}
	hSkill = UnitGetRightSkill(hOther);
	if (hSkill)
	{
		nLevelR = SkillsCalcNodeLevel(hOther, hSkill, 1);
#line 13267
		bRankR = (SkillsGetRec(SkillsGetNodeType(hSkill, D2_THIS_FILE, __LINE__)))->AttackRank;
	}
	nSkills = (bRankR * nLevelR + bRankL * nLevelL) / 4;
	nLine = 0;
	if (bReach)
		nLine = 100;
	else if (UnitLineClear(hUnit, hOther))
		nLine = 75;
	if (UnitGetType(hOther) == UNIT_MONSTER)
	{
		ptMonStats = MonStatsGetRec(UnitGetClass(hOther));
		if (ptMonStats == NULL)
			return 0;
		if (ptMonStats->threat <= 1)
			return 0;
	}
	nScore = ((nPlace + nLine) * 5 + nDefence + (nSkills + nState * 2 + nAttack) * 2 + nLow * 3) / 22;
	if (!nScore)
		nScore = 1;
	return nScore;
}

__inline int __fastcall AiThinkRollCommand(AIGENERAL *ptAi, UNIT *hUnit, UNIT *hBest, int nBest, int nCount, AICOMMAND *ptCommand)
{
	GAME *ptGame;
	UNIT *hPortal;
	BOOL bPortalNear;
	BOOL bSkill;
	void *hSkill;
	DWORD dwNodeType;
	BOOL bFar;
	BOOL bVeryFar;
	int nDist;
	BOOL bReach;
	BOOL bLine;
	int nFireResist;
	int nLightResist;
	D2SEED *ptSeed;
	BOOL bDone;
	int anWeight[17];
	MONSTERSCALE tScale;
	int nTotal;
	int nPick;
	int *pnWeight;
	int i;

	if (ptAi->anParam[0])
		return ptAi->anParam[0];
	if (hBest == NULL)
	{
		if (CollisnTestPatternAny(UnitGetPathRoom(hUnit), UnitReadX(hUnit), UnitReadY(hUnit), 2, 64))
			return 16;
		if (SeedRoll(&hUnit->tSeed, 1000) < 1)
			return 4;
		return 11;
	}
	ptGame = SUnitGetGame(hBest);
	if (ptGame == NULL)
		ptGame = SUnitGetGame(hUnit);
	hPortal = NULL;
	bPortalNear = FALSE;
	if (UnitGetType(hBest) == UNIT_PLAYER)
	{
		hPortal = SUnitFind(ptGame, UNIT_OBJECT, PlayerGetPortalId(hBest));
		if (hPortal && DungeonRoomGetLevelId(UnitGetPathRoom(hPortal)) == 108 && UnitUtilGetDistance(hPortal, ptCommand->nArg1, ptCommand->nArg2) < 85)
			bPortalNear = TRUE;
	}
	bSkill = FALSE;
	hSkill = UnitGetLeftSkill(hBest);
	if (hSkill)
	{
#line 13351
		dwNodeType = SkillsGetNodeType(hSkill, D2_THIS_FILE, __LINE__);
		if (dwNodeType == 59 || dwNodeType == 56)
			bSkill = TRUE;
		if (dwNodeType == 51)
		{
			if (SkillsCalcNodeLevel(hBest, hSkill, 1) > 3)
				bSkill = TRUE;
		}
		else if (dwNodeType == 27 && SkillsCalcNodeLevel(hBest, hSkill, 1) > 7)
			bSkill = TRUE;
	}
	hSkill = UnitGetRightSkill(hBest);
	if (hSkill)
	{
#line 13358
		dwNodeType = SkillsGetNodeType(hSkill, D2_THIS_FILE, __LINE__);
		if (dwNodeType == 59 || dwNodeType == 56)
			bSkill = TRUE;
		if (dwNodeType == 51)
		{
			if (SkillsCalcNodeLevel(hBest, hSkill, 1) > 3)
				bSkill = TRUE;
		}
		else if (dwNodeType == 27 && SkillsCalcNodeLevel(hBest, hSkill, 1) > 7)
			bSkill = TRUE;
	}
	bVeryFar = FALSE;
	bFar = FALSE;
	if (ptCommand)
	{
		nDist = AiThinkEdgeDistance(hBest, ptCommand->nArg1, ptCommand->nArg2);
		if (nDist > 85)
			bFar = TRUE;
		if (nDist > 105)
			bVeryFar = TRUE;
	}
	bReach = UnitTestPositionClear(hUnit, hBest, 0);
	bLine = UnitLineClear(hUnit, hBest);
	nFireResist = StatsUnitGetValue(hBest, STATS_FIRERESIST, 0);
	nLightResist = StatsUnitGetValue(hBest, STATS_LIGHTRESIST, 0);
	ptSeed = &hUnit->tSeed;
	bDone = FALSE;
	if (bReach)
	{
		int anSet[17] = { 0, 0, 40, 70, 0, 40, 24, 40, 15, 0, 0, 0, 0, 0, 0, 0, 0 };

		memcpy(anWeight, anSet, sizeof(anWeight));
		if (UnitCalcLifePercent(hBest) < 20)
			anWeight[2] = 50;
		if (StatsGetState(hBest, STATE_COLD))
		{
			anWeight[7] = 0;
			anWeight[8] = 0;
		}
		if (nFireResist > nLightResist)
			anWeight[6] -= 10;
		if (nFireResist < nLightResist)
			anWeight[6] += 10;
		if (!bLine)
		{
			anWeight[5] = 0;
			anWeight[6] = 0;
		}
		if (bPortalNear)
			anWeight[15] = 10;
		bDone = TRUE;
	}
	if (!bLine)
	{
		if (!bDone)
		{
			int anSet[17] = { 0, 0, 0, 0, 5, 0, 25, 0, 25, 40, 0, 0, 25, 0, 0, 0, 0 };

			memcpy(anWeight, anSet, sizeof(anWeight));
			if (nCount < 2)
			{
				anWeight[6] = 0;
				anWeight[1] = 25;
				anWeight[8] -= 5;
				anWeight[9] = 0;
			}
			if (bSkill && !bFar)
				anWeight[13] = 15;
			else if (bSkill || bFar)
			{
				anWeight[13] = 25;
				anWeight[1] = 0;
				anWeight[12] = 15;
				if (!anWeight[9])
					anWeight[9] = 20;
				if (nCount < 2)
					anWeight[9] -= 5;
			}
			if (bVeryFar)
				anWeight[14] = 60;
			if (bPortalNear)
				anWeight[15] = 20;
		}
	}
	else if (!bDone)
	{
		int anSet[17] = { 0, 0, 0, 0, 0, 25, 25, 0, 15, 20, 10, 0, 20, 0, 0, 0, 0 };

		memcpy(anWeight, anSet, sizeof(anWeight));
		if ((DWORD)AiThinkDistance(hUnit, hBest) > 25)
		{
			anWeight[10] = 20;
			anWeight[5] = 0;
			anWeight[8] -= 5;
		}
		if (nFireResist > nLightResist)
		{
			anWeight[6] -= 10;
			anWeight[8] -= 10;
		}
		if (nFireResist < nLightResist)
		{
			anWeight[6] += 10;
			anWeight[8] += 10;
		}
		if (nCount < 2)
			anWeight[6] -= 10;
		if (nCount > 3)
			anWeight[6] += 5;
		if ((DWORD)nBest > 60)
			anWeight[9] += 10;
		MonsterGetScale(ptGame, &tScale, UnitGetPathRoom(hUnit), hUnit);
		if (nCount < 2 && tScale.nDifficulty < 2)
			anWeight[9] = 0;
		if (bSkill && !bFar)
		{
			anWeight[10] = 30;
			anWeight[13] = 15;
			anWeight[6] += 10;
		}
		else if (bSkill || bFar)
		{
			anWeight[1] = 0;
			anWeight[12] = 10;
			anWeight[10] = 0;
			anWeight[13] = 15;
			if (!anWeight[9])
				anWeight[9] = 10;
		}
		if (bVeryFar)
		{
			anWeight[9] = 20;
			anWeight[14] = 60;
		}
		if (bPortalNear)
			anWeight[15] = 15;
	}
	if (MonsterCanUseSkill(ptGame, hUnit, 199, hBest, 0, 0))
		anWeight[9] = 0;
	if (anWeight[15] && hPortal && !MonsterCanUseSkill(ptGame, hUnit, 199, hPortal, 0, 0))
		anWeight[15] = 0;
	pnWeight = anWeight;
	nTotal = 0;
	for (i = 0; i < 17; i++)
		nTotal += *pnWeight++;
	nPick = SeedRoll(ptSeed, nTotal);
	nTotal = 0;
	for (pnWeight = anWeight, i = 0; i < 17; pnWeight++, i++)
	{
		nTotal += *pnWeight;
		if (nPick < nTotal)
			return i;
	}
	return 11;
}

static BOOL __fastcall AiThinkFoeInRange(UNIT *hUnit, UNIT *hTarget)
{
#line 13588
	D2ASSERT(hUnit);
	D2ASSERT(hTarget);
	if (hUnit->bAct != hTarget->bAct)
		return FALSE;
	return (DWORD)AiThinkUnitPointDistance(hTarget, UnitReadX(hUnit), UnitReadY(hUnit)) < 55;
}

UNIT *__fastcall AiThinkFindFoe(GAME *ptGame, UNIT *hUnit, int *pnBest, int *pnCount, AICOMMAND *ptCommand, PFNAICULL pfnCull)
{
	TARGET *ptTargetNode;
	TARGET **pptList;
	UNIT *hOther;
	UNIT *hBest;
	int nBest;
	int nCount;
	UNIT *hBest2;
	int nBest2;
	int nX;
	int nY;
	int nScore;
	int i;
	BYTE bAct;
	void *ptPath;

#line 13602
	D2ASSERT(pfnCull);
	UnitGetPathRoom(hUnit);
	hBest = NULL;
	nCount = 0;
	nBest = 0;
	pptList = ptGame->aptTargetList;
	ptTargetNode = *pptList;
	nX = UnitReadX(hUnit);
	nY = UnitReadY(hUnit);
	bAct = hUnit->bAct;
	for (i = 0; i < 8; ptTargetNode = *++pptList, i++)
	{
		if (ptTargetNode == NULL)
			continue;
		hOther = ptTargetNode->hUnit;
#line 13629
		D2ASSERT(UnitGetType (ptTargetNode->hUnit) == UNIT_PLAYER);
		if (!pfnCull(hUnit, hOther))
			continue;
		if (UnitGetMode(hOther) == 17 || !UnitGetMode(hOther))
			nScore = 0;
		else
			nScore = AiThinkCalcFoeScore(ptGame, hUnit, hOther, ptCommand);
		for (;;)
		{
			if (nBest < nScore)
			{
				nBest = nScore;
				hBest = hOther;
			}
			nCount++;
			ptTargetNode = ptTargetNode->ptNext;
			if (ptTargetNode == NULL)
				break;
			hOther = ptTargetNode->hUnit;
			nScore = AiThinkCalcFoeScore(ptGame, hUnit, hOther, ptCommand);
		}
	}
	for (; ptTargetNode; ptTargetNode = ptTargetNode->ptNext)
	{
		hOther = ptTargetNode->hUnit;
		if (bAct != hOther->bAct)
			continue;
		nScore = AiThinkCalcFoeScore(ptGame, hUnit, hOther, ptCommand);
		if (nBest < nScore)
		{
			nBest = nScore;
			hBest = hOther;
		}
		nCount++;
	}
	ptTargetNode = pptList[1];
	hBest2 = NULL;
	nBest2 = 0;
	for (; ptTargetNode; ptTargetNode = ptTargetNode->ptNext)
	{
		hOther = ptTargetNode->hUnit;
		if (bAct != hOther->bAct)
			continue;
		nScore = AiThinkCalcFoeScore(ptGame, hUnit, hOther, ptCommand);
		if (nBest2 < nScore)
		{
			nBest2 = nScore;
			hBest2 = hOther;
		}
	}
	if (hBest2)
	{
		if (AiThinkUnitPointDistance(hBest2, nX, nY) < 5 && !UnitTestPositionClear(hUnit, hBest, 0))
		{
			ptPath = hUnit->ptPath;
			PathSetTarget(ptPath, hBest);
			PathSetType(ptPath, 2);
			PathCompute(ptPath, hUnit, 0);
			if (!PathGetStepCount(ptPath))
			{
				hBest = hBest2;
				nBest = nBest2;
			}
		}
	}
	*pnCount = nCount;
	*pnBest = nBest;
	return hBest;
}

void __fastcall AiThinkDiablo(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	AICOMMAND *ptCommand;
	AICOMMAND tCommand;
	UNIT *hBest;
	int nBest;
	int nCount;
	AIGENERAL *ptAi;
	MONSTATS *ptMonStats;
	SKILLSTXT *ptSkill;
	int eCmd;
	int nWalkX;
	int nWalkY;
	int nCmdX;
	int nCmdY;
	int nPointDist;
	int nSignX;
	int nSignY;
	DWORD dwPortal;
	int nDelay;
	BOOL bKeep;

	ptMonStats = ptParms->ptMonStats;
	ptCommand = AiFindCommand(hUnit, 10, FALSE);
	if (ptCommand == NULL)
	{
		tCommand.nCommand = 10;
		tCommand.nArg1 = UnitReadX(hUnit);
		tCommand.nArg2 = UnitReadY(hUnit);
		AiPushCommand(ptGame, hUnit, &tCommand);
		ptCommand = AiFindCommand(hUnit, 10, FALSE);
	}
	hBest = AiThinkFindFoe(ptGame, hUnit, &nBest, &nCount, ptCommand, AiThinkFoeInRange);
	ptAi = ptParms->ptAi;
	eCmd = AiThinkRollCommand(ptAi, hUnit, hBest, nBest, nCount, ptCommand);
	if (eCmd != 5 && ptMonStats->Skill[7] >= 0)
	{
		ptSkill = SkillsGetRec(ptMonStats->Skill[7]);
		if (ptSkill && ptSkill->aurastate >= 0 && !StatsGetState(hUnit, ptSkill->aurastate) && AiUseSkillInMode(ptGame, hUnit, ptMonStats->Skmode[7], ptMonStats->Skill[7], hBest, 0, 0))
		{
			ptAi->anParam[0] = 0;
			return;
		}
	}
	bKeep = FALSE;
	switch (eCmd)
	{
	case 1:
		AiSetVelocity(hUnit, 0, 20, 0);
		AiWalkToPoint(ptGame, hUnit, UnitReadX(hBest), UnitReadY(hBest));
		break;
	case 2:
		AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hBest);
		break;
	case 3:
		AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK2, hBest);
		break;
	case 4:
		AiSetModeOnTarget(ptGame, hUnit, MONMODE_SKILL4, hBest);
		break;
	case 5:
		if (ptMonStats->Skill[0] >= 0)
		{
			if (StatsGetState(hUnit, STATE_INFERNO))
			{
				StatsUnitSetActiveStateBit(hUnit, STATE_INFERNO, 0);
				AiStand(ptGame, hUnit, 2);
				break;
			}
			AiUseSkillInMode(ptGame, hUnit, ptMonStats->Skmode[0], ptMonStats->Skill[0], hBest, 0, 0);
			bKeep = TRUE;
		}
		else
			AiStand(ptGame, hUnit, 2);
		break;
	case 6:
		if (ptMonStats->Skill[2] >= 0)
			AiUseSkillInMode(ptGame, hUnit, ptMonStats->Skmode[2], ptMonStats->Skill[2], hBest, 0, 0);
		else
			AiStand(ptGame, hUnit, 2);
		break;
	case 7:
		if (ptMonStats->Skill[1] >= 0)
			AiUseSkillInMode(ptGame, hUnit, ptMonStats->Skmode[1], ptMonStats->Skill[1], hBest, 0, 0);
		else
			AiStand(ptGame, hUnit, 2);
		break;
	case 8:
		if (ptMonStats->Skill[3] >= 0)
			AiUseSkillInMode(ptGame, hUnit, ptMonStats->Skmode[3], ptMonStats->Skill[3], hBest, 0, 0);
		else
			AiStand(ptGame, hUnit, 2);
		break;
	case 13:
		if (ptMonStats->Skill[5] >= 0)
			AiUseSkillInMode(ptGame, hUnit, ptMonStats->Skmode[5], ptMonStats->Skill[5], hBest, 0, 0);
		else
			AiStand(ptGame, hUnit, 2);
		break;
	case 9:
		if (ptMonStats->Skill[6] >= 0)
			AiUseSkillInMode(ptGame, hUnit, ptMonStats->Skmode[6], ptMonStats->Skill[6], hBest, 0, 0);
		else
			AiStand(ptGame, hUnit, 2);
		break;
	case 10:
		if (ptMonStats->Skill[4] >= 0)
			AiUseSkillInMode(ptGame, hUnit, ptMonStats->Skmode[4], ptMonStats->Skill[4], hBest, 0, 0);
		else
			AiStand(ptGame, hUnit, 2);
		break;
	case 12:
		AiWalkToTargetFast(ptGame, hUnit, hBest, 4, 0);
		break;
	case 14:
		AiSetVelocity(hUnit, 0, 50, 100);
		if (!AiWalkToPointDelete(ptGame, hUnit, ptCommand->nArg1, ptCommand->nArg2))
		{
			EventRemoveByType(ptGame, hUnit, EVENT_RUN_AI, 0);
			nWalkX = UnitReadX(hUnit);
			nWalkY = UnitReadY(hUnit);
			nCmdX = ptCommand->nArg1;
			nCmdY = ptCommand->nArg2;
			nPointDist = AiThinkPointDistance(hUnit, nCmdX, nCmdY);
			nSignX = 0;
			nSignY = 0;
			if (nWalkX < nCmdX)
				nSignX = -1;
			if (nWalkX > nCmdX)
				nSignX = 1;
			if (nWalkY < nCmdY)
				nSignY = -1;
			if (nWalkY > nCmdY)
				nSignY = 1;
			AiSetVelocity(hUnit, 0, 50, 100);
			if (!AiWalkToPointDelete(ptGame, hUnit, nCmdX + (nPointDist >> 1) * nSignX, nCmdY + (nPointDist >> 1) * nSignY))
			{
				EventRemoveByType(ptGame, hUnit, EVENT_RUN_AI, 0);
				AiStand(ptGame, hUnit, 2);
			}
		}
		break;
	case 15:
		if (UnitGetType(hBest) != UNIT_PLAYER)
		{
			AiStand(ptGame, hUnit, 3);
			break;
		}
		dwPortal = PlayerGetPortalId(hBest);
		if (!SUnitFind(ptGame, UNIT_OBJECT, dwPortal))
		{
			AiStand(ptGame, hUnit, 2);
			break;
		}
		if (ptMonStats->Skill[6] >= 0)
		{
			AiUseSkillInMode(ptGame, hUnit, ptMonStats->Skmode[6], ptMonStats->Skill[6], NULL, dwPortal, 2);
			break;
		}
		AiStand(ptGame, hUnit, 2);
		break;
	case 16:
		AiSetVelocity(hUnit, 0, 20, 0);
		AiStepAside(ptGame, hUnit, 5);
		break;
	default:
		nDelay = 12;
		switch (ptGame->bDifficultyLevel)
		{
		case 1:
			nDelay = 8;
			break;
		case 2:
			nDelay = 4;
			break;
		}
		AiStand(ptGame, hUnit, nDelay);
		break;
	}
	if (!bKeep)
		ptAi->anParam[0] = 0;
	else
		ptAi->anParam[0] = eCmd;
}

void __fastcall AiThinkStandOrSkillMode(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	if (SeedRoll(&hUnit->tSeed, 100) < 20)
	{
		AiSetModeAtPoint(ptGame, hUnit, MONMODE_SKILL1, 0, 0);
		return;
	}
	AiStand(ptGame, hUnit, 30);
}

void __fastcall AiThinkHydra(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	MONSTATS *ptMonStats;
	UNIT *hTarget;

	ptMonStats = ptParms->ptMonStats;
	if (ptParms->ptAi->anParam[0] < ptGame->nFrame)
	{
		AiSetModeAtPoint(ptGame, hUnit, MONMODE_DEATH, 0, 0);
		return;
	}
	hTarget = ptParms->hTarget;
	if (hTarget == NULL)
	{
		AiStand(ptGame, hUnit, 10);
		return;
	}
	if (ptParms->nDist < 25 && SeedRoll(&hUnit->tSeed, 100) < 60)
	{
		AiUseSkillInMode(ptGame, hUnit, ptMonStats->Skmode[0], ptMonStats->Skill[0], hTarget, 0, 0);
		return;
	}
	AiStand(ptGame, hUnit, 10);
}

void __fastcall AiThinkTrappedSoul(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	UNIT *hTarget;
	AIGENERAL *ptAi;
	int nDist;
	BOOL bReach;
	GAMECOORD tPos;
	GAMECOORD tTargetPos;

	hTarget = ptParms->hTarget;
	ptAi = ptParms->ptAi;
	nDist = ptParms->nDist;
	bReach = ptParms->fTargetInReach;
	UnitSetFlag0(hUnit, 131072);
	UnitGetPosition(hUnit, &tPos);
	if (hTarget && nDist < 5)
	{
		if (!ptAi->anParam[0])
		{
			ptAi->anParam[0] = 1;
			ptAi->anParam[1] = ptGame->nFrame;
			AiSetModeOnTarget(ptGame, hUnit, MONMODE_SKILL2, hTarget);
			return;
		}
		if (bReach && ptGame->nFrame > ptAi->anParam[1])
		{
			UnitGetPosition(hTarget, &tTargetPos);
			if (tPos.dwX >= tTargetPos.dwX && tPos.dwY <= tTargetPos.dwY)
			{
				AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hTarget);
				ptAi->anParam[1] = ptGame->nFrame + 35;
				return;
			}
			if (tPos.dwX <= tTargetPos.dwX && tPos.dwY >= tTargetPos.dwY)
			{
				AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK2, hTarget);
				ptAi->anParam[1] = ptGame->nFrame + 35;
				return;
			}
			AiSetModeOnTarget(ptGame, hUnit, MONMODE_SKILL1, hTarget);
			ptAi->anParam[1] = ptGame->nFrame + 5;
			return;
		}
		AiSetModeOnTarget(ptGame, hUnit, MONMODE_SKILL1, hTarget);
		return;
	}
	if (ptAi->anParam[0])
	{
		AiSetModeOnTarget(ptGame, hUnit, MONMODE_SKILL1, hTarget);
		return;
	}
	AiStand(ptGame, hUnit, 15);
}

void __fastcall AiThinkAttackOnceThenDie(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	AIGENERAL *ptAi;

	ptAi = ptParms->ptAi;
	if (ptAi->anParam[1] == 1)
	{
		UnitSetFlag0(hUnit, 131072);
		AiSetModeAtPoint(ptGame, hUnit, MONMODE_DEATH, 0, 0);
		return;
	}
	AiSetModeAtPoint(ptGame, hUnit, MONMODE_ATTACK1, UnitReadX(hUnit) - 10, UnitReadY(hUnit));
	ptAi->anParam[1] = 1;
}

void __fastcall AiThinkYoungdiablo(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	UNIT *hTarget;
	AIGENERAL *ptAi;
	int nDist;
	GAMECOORD tSpot;

	hTarget = ptParms->hTarget;
	nDist = ptParms->nDist;
	ptAi = ptParms->ptAi;
	if (!A3Q7GetSpot(ptGame, hUnit, &tSpot))
	{
		AiStand(ptGame, hUnit, 10);
		return;
	}
	if (!ptAi->anParam[0])
	{
		ptAi->anParam[0] = 1;
		ptAi->anParam[1] = 0;
		ptAi->anParam[2] = 0;
	}
	if (hTarget == NULL)
	{
		AiStand(ptGame, hUnit, 10);
		return;
	}
	if (nDist >= 20)
	{
		AiStand(ptGame, hUnit, 40);
		return;
	}
	if (ptAi->anParam[0] == 1)
	{
		AiWalkToPoint(ptGame, hUnit, tSpot.dwX, tSpot.dwY);
		ptAi->anParam[0] = 2;
		return;
	}
	if (ptAi->anParam[0] == 2)
	{
		if ((DWORD)AiThinkPointDistance(hUnit, tSpot.dwX, tSpot.dwY) < 2)
		{
			UnitSetFlag0(hUnit, 131072);
			AiSetModeAtPoint(ptGame, hUnit, MONMODE_DEATH, 0, 0);
			A3Q7StartTimer(ptGame, hUnit);
			return;
		}
		if (ptAi->anParam[1] < 3)
		{
			ptAi->anParam[1]++;
			AiSetVelocity(hUnit, 1, 0, 0);
			AiWalkToPoint(ptGame, hUnit, tSpot.dwX, tSpot.dwY);
			return;
		}
		UnitSetFlag0(hUnit, 131072);
		AiSetModeAtPoint(ptGame, hUnit, MONMODE_DEATH, 0, 0);
		A3Q7StartTimer(ptGame, hUnit);
		return;
	}
	AiStand(ptGame, hUnit, 40);
}

void __fastcall AiThinkSentryInit(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	AIGENERAL *ptAi;

	ptAi = ptParms->ptAi;
	ptAi->anParam[0] = ptGame->nFrame;
	ptAi->anParam[1] = -1;
}

void __fastcall AiThinkAssassinSentry(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	MONSTATS *ptMonStats;
	int nRange;
	int nSkill;
	void *hSkill;
	UNIT *hTarget;
	int nDist;
	DWORD dwDir;

	ptMonStats = ptParms->ptMonStats;
	nSkill = ptMonStats->Skill[0];
	nRange = ptMonStats->aip4[ptGame->bDifficultyLevel];
	if (AiThinkSentrySpent(ptGame, hUnit, ptParms, FALSE))
		return;
	hSkill = SkillsFindByKeyAnyItem(hUnit, nSkill);
	if (hSkill == NULL)
	{
		AiSetModeAtPoint(ptGame, hUnit, MONMODE_DEATH, 0, 0);
		return;
	}
	if (StatsGetState(hUnit, STATE_INFERNO))
		StatsUnitSetActiveStateBit(hUnit, STATE_INFERNO, FALSE);
	hTarget = AiFindTargetInSight(ptGame, hUnit, &nDist, &dwDir);
	if (hTarget && nDist < nRange)
	{
		if (SeedRoll(&hUnit->tSeed, 100) < ptMonStats->aip1[ptGame->bDifficultyLevel])
		{
			if (AiThinkSentrySpent(ptGame, hUnit, ptParms, TRUE))
				return;
			EventRemoveByType(ptGame, hUnit, EVENT_RUN_AI, 0);
			AiUseSkillInMode(ptGame, hUnit, (BYTE)SkillsGetNodeMode(hSkill), nSkill, hTarget, 0, 0);
			return;
		}
		AiStand(ptGame, hUnit, ptMonStats->aip2[ptGame->bDifficultyLevel]);
		return;
	}
	AiStand(ptGame, hUnit, ptMonStats->aip3[ptGame->bDifficultyLevel]);
}

__inline BOOL AiInTown(UNIT *hUnit)
{
	GAMEROOM *hRoom;

	if (hUnit == NULL)
		return TRUE;
	hRoom = UnitGetPathRoom(hUnit);
	if (hRoom == NULL)
		return TRUE;
	if (DungeonRoomIsTown(hRoom))
		return TRUE;
	return FALSE;
}

BOOL __fastcall AiThinkSentrySpent(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms, BOOL fUse)
{
	UNIT *hOwner;
	AIGENERAL *ptAi;
	SKILLSTXT *ptSkill;
	void *hSkill;
	int nSkill;
	int nLevel;
	AIGENERAL *ptSet;

	hOwner = AiGetOwner(hUnit);
	if (hOwner == NULL)
	{
		AiSetModeAtPoint(ptGame, hUnit, MONMODE_DEATH, 0, 0);
		return TRUE;
	}
	if (AiInTown(hOwner))
	{
		AiSetModeAtPoint(ptGame, hUnit, MONMODE_DEATH, 0, 0);
		return TRUE;
	}
	ptAi = ptParms->ptAi;
	if (ptAi->anParam[1] < 0)
	{
		nSkill = ptParms->ptMonStats->Skill[0];
		ptSkill = SkillsGetRec(nSkill);
		if (ptSkill == NULL)
		{
			AiSetModeAtPoint(ptGame, hUnit, MONMODE_DEATH, 0, 0);
			return TRUE;
		}
		hSkill = SkillsFindByKeyAnyItem(hUnit, nSkill);
		if (hSkill == NULL)
		{
			AiSetModeAtPoint(ptGame, hUnit, MONMODE_DEATH, 0, 0);
			return TRUE;
		}
		nLevel = SkillsCalcNodeLevel(hUnit, hSkill, 1);
		ptSet = ptParms->ptAi;
		ptSet->anParam[1] = SkillsCalcSkillsFormula(hUnit, ptSkill->calc[3], nSkill, nLevel);
	}
	if (ptAi->anParam[1] <= 0)
	{
		AiSetModeAtPoint(ptGame, hUnit, MONMODE_DEATH, 0, 0);
		return TRUE;
	}
	if (fUse)
		ptAi->anParam[1]--;
	return FALSE;
}

void __fastcall AiThinkBladeCreeperInit(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	AIGENERAL *ptAi;

	ptAi = ptParms->ptAi;
	ptAi->anParam[0] = -1;
	ptAi->anParam[1] = 1;
	ptAi->anParam[2] = 0;
}

void __fastcall AiThinkBladeCreeper(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	AIGENERAL *ptAi;
	AICOMMAND *ptCommand;
	SKILLSTXT *ptSkill;
	void *hSkill;
	int nSkill;
	int nLevel;
	int nBonus;
	UNIT *hOwner;
	UNIT *hMissile;
	UNIT *hWeapon;

	ptAi = ptParms->ptAi;
	nSkill = ptParms->ptMonStats->Skill[0];
	ptSkill = SkillsGetRec(nSkill);
	if (ptSkill == NULL)
	{
		AiSetModeAtPoint(ptGame, hUnit, MONMODE_DEATH, 0, 0);
		return;
	}
	hSkill = SkillsFindByKeyAnyItem(hUnit, nSkill);
	if (hSkill == NULL)
	{
		AiSetModeAtPoint(ptGame, hUnit, MONMODE_DEATH, 0, 0);
		return;
	}
	nLevel = SkillsCalcNodeLevel(hUnit, hSkill, 1);
	if (ptAi->anParam[0] < 0)
		ptAi->anParam[0] = SkillsCalcSkillsFormula(hUnit, ptSkill->calc[3], nSkill, nLevel) + ptGame->nFrame;
	if (ptAi->anParam[0] < ptGame->nFrame)
	{
		AiSetModeAtPoint(ptGame, hUnit, MONMODE_DEATH, 0, 0);
		return;
	}
	if (!ptAi->anParam[2] && ptSkill->srvmissilea >= 0 && ptSkill->srvmissilea < sgptDataTables->nNumMissiles)
	{
		hOwner = AiGetOwner(hUnit);
		if (hOwner == NULL)
			hOwner = hUnit;
		hMissile = SkillsCreateMissileAt(ptGame, hOwner, nSkill, nLevel, ptSkill->srvmissilea, UnitReadX(hUnit), UnitReadY(hUnit));
		if (hMissile)
		{
			UnitSetLinkedUnit(hMissile, hUnit);
			nBonus = UnitGetAttackerIndexedValue(hOwner);
			StatsUnitAddValue(hUnit, STATS_TOHIT, nBonus, 0);
			nBonus = StatsUnitGetValue(hOwner, STATS_ITEM_TOHIT_PERCENT, 0);
			hWeapon = PlayerGetSkillWeapon(hOwner);
			if (hWeapon)
				nBonus += SkillsGetItemSkillValueAny(hOwner, hWeapon, 0, 0);
			StatsUnitAddValue(hUnit, STATS_ITEM_TOHIT_PERCENT, nBonus, 0);
		}
		ptAi->anParam[2] = 1;
	}
	ptCommand = AiGetCommand(hUnit);
	if (ptCommand == NULL)
	{
		AiStand(ptGame, hUnit, 3);
		return;
	}
	AiSetVelocity(hUnit, 15, 0, 20);
	if (ptAi->anParam[1])
	{
		if (AiWalkToPointDelete(ptGame, hUnit, ptCommand->nArg3, ptCommand->nArg4))
			return;
		ptAi->anParam[1] = !ptAi->anParam[1];
		if (AiWalkToPointDelete(ptGame, hUnit, ptCommand->nArg1, ptCommand->nArg2))
			return;
	}
	else
	{
		if (AiWalkToPointDelete(ptGame, hUnit, ptCommand->nArg1, ptCommand->nArg2))
			return;
		ptAi->anParam[1] = !ptAi->anParam[1];
		if (AiWalkToPointDelete(ptGame, hUnit, ptCommand->nArg3, ptCommand->nArg4))
			return;
	}
	hOwner = AiGetOwner(hUnit);
	if (AiWalkAround(ptGame, hUnit, hOwner, 5))
		return;
	AiStand(ptGame, hUnit, 5);
}

void __fastcall AiThinkInvisoPet(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	MONSTATS *ptMonStats;
	AIGENERAL *ptAi;
	UNIT *hOwner;
	int nRange;
	BOOL fRun;
	int nX;
	int nY;

	ptMonStats = ptParms->ptMonStats;
	ptAi = ptParms->ptAi;
	hOwner = AiGetOwner(hUnit);
	nRange = ptMonStats->aip1[ptGame->bDifficultyLevel];
	fRun = UnitGetMode(hOwner) == PLRMODE_RUN;
	if (fRun)
		nRange /= 2;
	if (ptAi->anParam[0] >= ptGame->nFrame && fRun == FALSE && !MonsterTestPrevModeGetHit(hUnit))
	{
		AiStand(ptGame, hUnit, ptMonStats->aip2[ptGame->bDifficultyLevel]);
		return;
	}
	nX = UnitReadX(hOwner) + (SeedRoll(&hUnit->tSeed, nRange * 2) - nRange);
	nY = UnitReadY(hOwner) + (SeedRoll(&hUnit->tSeed, nRange * 2) - nRange);
	AiUseSkillInMode(ptGame, hUnit, MONMODE_SKILL2, SKILL_TELEPORT_2, NULL, nX, nY);
	ptAi->anParam[0] = ptMonStats->aip2[ptGame->bDifficultyLevel] + ptGame->nFrame;
}

void __fastcall AiThinkDeathSentry(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	MONSTATS *ptMonStats;
	int nSkill;
	int nLevel;
	void *hSkill;
	UNIT *hCorpse;
	DWORD dwLastId;
	int nRange;
	UNIT *hTarget;
	int nDist;
	DWORD dwDir;

	if (AiThinkSentrySpent(ptGame, hUnit, ptParms, FALSE))
		return;
	ptMonStats = ptParms->ptMonStats;
	nSkill = ptMonStats->Skill[0];
	hSkill = SkillsFindByKeyAnyItem(hUnit, nSkill);
	if (hSkill == NULL)
		return;
	nLevel = SkillsCalcNodeLevel(hUnit, hSkill, 1);
	if (nLevel <= 0)
		return;
	hTarget = AiFindTargetInSight(ptGame, hUnit, &nDist, &dwDir);
	if (hTarget == NULL)
	{
		AiStand(ptGame, hUnit, ptMonStats->aip2[ptGame->bDifficultyLevel]);
		return;
	}
	hCorpse = SkillsFindCorpseNear(hUnit, hTarget, nSkill, nLevel);
	dwLastId = ptParms->ptAi->anParam[0];
	nRange = SkillsReadParamThreeByLevel(nSkill, nLevel) / 2;
	if (hCorpse && UnitGetId(hCorpse) != dwLastId && UnitGetProximityMetric(hTarget, hCorpse) < nRange)
	{
		if (AiThinkSentrySpent(ptGame, hUnit, ptParms, TRUE))
			return;
		ptParms->ptAi->anParam[0] = UnitGetId(hCorpse);
		AiUseSkillInMode(ptGame, hUnit, MONMODE_SKILL2, nSkill, hCorpse, 0, 0);
		return;
	}
	if (nDist < ptMonStats->aip4[ptGame->bDifficultyLevel] && SeedRoll(&hUnit->tSeed, 100) < ptMonStats->aip3[ptGame->bDifficultyLevel])
	{
		if (AiThinkSentrySpent(ptGame, hUnit, ptParms, TRUE))
			return;
		AiUseSkillInMode(ptGame, hUnit, MONMODE_SEQUENCE, ptMonStats->Skill[1], hTarget, 0, 0);
		return;
	}
	AiStand(ptGame, hUnit, ptMonStats->aip2[ptGame->bDifficultyLevel]);
}

static int AiThinkShadowLevel(UNIT *hUnit, UNIT *hOwner, void *hSkill, AIPARMS *ptParms);	/* FIT: static (extern before) only for the fold order of the link; its word has no witness */
static __inline int AiThinkShadowLevel(UNIT *hUnit, UNIT *hOwner, void *hSkill, AIPARMS *ptParms)
{
	int nLevel;

	nLevel = 1;
	if (hOwner)
		nLevel = SkillsCalcNodeLevel(hOwner, hSkill, 1);
	nLevel = ptParms->ptAi->anParam[2] / 3 + nLevel / 2;
	if (nLevel > 1)
		return nLevel;
	return 1;
}

void __fastcall AiThinkShadowWarriorInit(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	AIGENERAL *ptAi;
	UNIT *hOwner;
	void *hSkill;

	ptAi = ptParms->ptAi;
	ptAi->anParam[2] = 1;
	hOwner = AiGetOwner(hUnit);
	if (hOwner)
	{
		hSkill = SkillsFindByKeyAnyItem(hOwner, ptParms->ptMonStats->aip8[0]);
		if (hSkill)
			ptAi->anParam[2] = SkillsCalcNodeLevel(hOwner, hSkill, 1);
	}
}

void __fastcall AiThinkShadowWarrior(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	UNIT *hTarget;
	BOOL fReach;
	int nDist;
	MONSTATS *ptMonStats;
	SKILLSTXT *ptSkill;
	UNIT *hOwner;
	int nMax;
	int nOwnerDist;
	void *hRight;
	void *hLeft;
	void *hMyRight;
	void *hMyLeft;
	int nRight;
	int nLeft;
	void *hSkill;
	int nSkill;
	int nRightLevel;
	int nLeftLevel;
	int nMastery;
	int nChance;
	int nLevel;

	ptMonStats = ptParms->ptMonStats;
	hTarget = ptParms->hTarget;
	fReach = ptParms->fTargetInReach;
	nDist = ptParms->nDist;
	EventRemoveByType(ptGame, hUnit, EVENT_RUN_AI, 0);
	hOwner = AiGetOwner(hUnit);
	if (hOwner == NULL)
	{
		AiStand(ptGame, hUnit, 100);
		return;
	}
	nMax = ptParms->ptMonStats->aip8[2];
	nMax = D2Clamp(nMax, 1, 256);
	ptParms->ptAi->anParam[1] += -1 - ptMonStats->aip4[ptGame->bDifficultyLevel];
	if (ptParms->ptAi->anParam[1] < 0 || ptParms->ptAi->anParam[1] > nMax * 64)
		ptParms->ptAi->anParam[1] = 0;
	nOwnerDist = UnitGetProximityMetric(hUnit, hOwner);
	if (nDist > ptMonStats->aip1[ptGame->bDifficultyLevel] || nOwnerDist > ptMonStats->aip2[ptGame->bDifficultyLevel])
		hTarget = NULL;
	if (AiMonPetFollow(ptGame, hUnit, hTarget, hOwner, fReach, ptParms, FALSE, 6))
		return;
	if (hTarget == NULL)
	{
		AiStand(ptGame, hUnit, 25);
		return;
	}
	hRight = UnitGetRightSkill(hOwner);
	hLeft = UnitGetLeftSkill(hOwner);
	if (hRight && hLeft)
	{
#line 14981
		nRight = SkillsGetNodeType(hRight, D2_THIS_FILE, __LINE__);
		nLeft = SkillsGetNodeType(hLeft, D2_THIS_FILE, __LINE__);
		nRightLevel = AiThinkShadowLevel(hUnit, hOwner, hRight, ptParms);
		nLeftLevel = AiThinkShadowLevel(hUnit, hOwner, hLeft, ptParms);
#line 14987
		SkillsSetSkillLevel(hUnit, nRight, nRightLevel, 0, D2_THIS_FILE, __LINE__);
		SkillsSetSkillLevel(hUnit, nLeft, nLeftLevel, 0, D2_THIS_FILE, __LINE__);
		hMyRight = SkillsFindByKey(hUnit, nRight, -1);
		hMyLeft = SkillsFindByKey(hUnit, nLeft, -1);
		if (hMyRight && hMyLeft)
		{
			if (SeedRoll(&hUnit->tSeed, 2))
				hSkill = hMyLeft;
			else
				hSkill = hMyRight;
#line 15000
			nSkill = SkillsGetNodeType(hSkill, D2_THIS_FILE, __LINE__);
			nMastery = D2Max(ptParms->ptAi->anParam[2], 1);
			nChance = ptMonStats->aip3[ptGame->bDifficultyLevel] - nMastery * 2;
			nChance = D2Clamp(nChance, 5, 100);
			if (fReach && SeedRoll(&hUnit->tSeed, 100) < nChance)
			{
				hSkill = SkillsFindByKey(hUnit, 0, -1);
				nSkill = 0;
			}
			if (!AiThinkShadowCanCast(ptGame, hUnit, hOwner, hSkill, nSkill, fReach, ptParms))
			{
				hSkill = hSkill == hMyLeft ? hMyRight : hMyLeft;
#line 15019
				nSkill = SkillsGetNodeType(hSkill, D2_THIS_FILE, __LINE__);
				if (!AiThinkShadowCanCast(ptGame, hUnit, hOwner, hSkill, nSkill, fReach, ptParms))
				{
					hSkill = SkillsFindByKey(hUnit, 0, -1);
					if (hSkill == NULL)
					{
#line 15027
						SkillsSetSkillLevel(hUnit, 0, 1, 0, D2_THIS_FILE, __LINE__);
						hSkill = SkillsFindByKey(hUnit, 0, -1);
					}
				}
			}
			if (hSkill)
			{
#line 15041
				nSkill = SkillsGetNodeType(hSkill, D2_THIS_FILE, __LINE__);
				if (SkillsGetNodeRangeForUnit(hUnit, hSkill) == 1)
				{
					if (fReach)
					{
#line 15048
						AiUseSkillInMode(ptGame, hUnit, (BYTE)SkillsGetNodeMode(hSkill), SkillsGetNodeType(hSkill, D2_THIS_FILE, __LINE__), hTarget, 0, 0);
						ptSkill = SkillsGetRec(nSkill);
						nLevel = SkillsCalcNodeLevel(hUnit, hSkill, 1);
						if (nLevel <= 1)
							nLevel = 1;
						ptParms->ptAi->anParam[0] = SkillsCalcSkillsFormula(hUnit, ptSkill->Delay, nSkill, nLevel) / 3 + ptGame->nFrame + 18;
						return;
					}
					AiRunToTarget(ptGame, hUnit, hTarget);
					return;
				}
				else
				{
#line 15066
					AiUseSkillInMode(ptGame, hUnit, (BYTE)SkillsGetNodeMode(hSkill), SkillsGetNodeType(hSkill, D2_THIS_FILE, __LINE__), hTarget, 0, 0);
					ptSkill = SkillsGetRec(nSkill);
				}
				nLevel = SkillsCalcNodeLevel(hUnit, hSkill, 1);
				if (nLevel <= 1)
					nLevel = 1;
				ptParms->ptAi->anParam[0] = SkillsCalcSkillsFormula(hUnit, ptSkill->Delay, nSkill, nLevel) / 3 + ptGame->nFrame + 18;
				return;
			}
		}
	}
	AiStand(ptGame, hUnit, 25);
}

__inline BOOL AiThinkShadowSkillFits(GAME *ptGame, UNIT *hOwner, UNIT *hUnit, int nSkill, AIPARMS *ptParms)
{
	BOOL fInReach;
	UNIT *hTarget;
	SKILLSTXT *ptSkill;
	void *ptList;

	hTarget = ptParms->hTarget;
	fInReach = ptParms->fTargetInReach;
	ptSkill = SkillsGetRec(nSkill);
	if (ptSkill == NULL)
		return FALSE;
	if (!AiThinkShadowMaySummon(ptGame, hOwner, hUnit, nSkill))
		return FALSE;
	if (fInReach)
	{
		if (ptSkill->aitype != 4 && ptSkill->aitype != 13)
			return FALSE;
	}
	else
	{
		if (ptSkill->aitype == 4)
			return FALSE;
		if (ptSkill->aitype == 13)
			return FALSE;
	}
	if (ptSkill->aitype == 1 && ptSkill->aurastate > 0 && StatsGetState(hUnit, ptSkill->aurastate))
		return FALSE;
	if (hTarget == NULL)
	{
		switch (ptSkill->aitype)
		{
		case 2:
		case 4:
		case 5:
		case 11:
		case 12:
		case 13:
			return FALSE;
		}
	}
	if (ptSkill->aitype == 2)
	{
		if (ptSkill->aurastate > 0 && StatsGetState(hUnit, ptSkill->aurastate))
			return FALSE;
		if (ptSkill->auratargetstate > 0 && StatsGetState(hTarget, ptSkill->auratargetstate))
			return FALSE;
	}
	if ((gdwBitMasks[2] & ptSkill->abFlags[0]) && ptSkill->aurastate > 0 && StatsGetState(hUnit, ptSkill->aurastate))
	{
		ptList = StatsFindListByState(hUnit, ptSkill->aurastate);
		if (ptList && StatsListGetValueA(ptList, ptSkill->aurastat[0], 0) >= 3)
			return FALSE;
	}
	return TRUE;
}

BOOL __fastcall AiThinkShadowCanCast(GAME *ptGame, UNIT *hUnit, UNIT *hOwner, void *hSkill, int nSkill, BOOL fReach, AIPARMS *ptParms)
{
	AIGENERAL *ptAi;
	int nClass;
	int nLevel;
	int nMana;
	int nChance;
	int nMin;
	int nMax;

	if (hSkill == NULL || hOwner == NULL || ptParms == NULL)
		return FALSE;
	ptAi = ptParms->ptAi;
	if (ptAi == NULL)
		return FALSE;
	nClass = UnitGetClass(hOwner);
	if (SkillsGetTypeCharClass(nSkill) != nClass)
		return FALSE;
	if (!AiThinkShadowSkillFits(ptGame, hOwner, hUnit, nSkill, ptParms))
		return FALSE;
	nLevel = SkillsCalcNodeLevel(hUnit, hSkill, 1);
	if (nSkill)
	{
	nMana = SkillsCalcManaPoints(nSkill, nLevel);
	nChance = 100 - nMana * 160 / 100;
	if (SeedRoll(&hUnit->tSeed, 100) > nChance)
		return FALSE;
	if (ptAi->anParam[0] > ptGame->nFrame)
		return FALSE;
	nMin = D2Clamp(ptParms->ptMonStats->aip8[1], 1, 128);
	nMax = D2Clamp(ptParms->ptMonStats->aip8[2], 1, 256);
	if (ptAi->anParam[1] < nMin || ptAi->anParam[1] > nMax * 32)
		ptAi->anParam[1] = nMin;
	if (SeedRoll(&hUnit->tSeed, ptAi->anParam[1]) > SeedRoll(&hUnit->tSeed, 100))
		return FALSE;
	ptAi->anParam[1] += (320 - ptAi->anParam[2]) * nMana / (ptAi->anParam[2] + 100);
	}
	return TRUE;
}

__inline BOOL __fastcall AiThinkShadowMaySummon(GAME *ptGame, UNIT *hOwner, UNIT *hUnit, int nSkill)
{
	SKILLSTXT *ptSkill;
	int nPetType;

	ptSkill = SkillsGetRec(nSkill);
	if (ptSkill == NULL)
		return FALSE;
	if (!ptSkill->summon)
		return TRUE;
	if (ptSkill->summon == (WORD)UnitGetClass(hUnit))
		return FALSE;
	nPetType = ptSkill->pettype;
	if (nPetType >= 0 && nPetType < sgptDataTables->nNumPetTypes && hOwner)
		{
		if (PlayerPetsGetType(hOwner, UnitGetId(hUnit)) != nPetType)
			return TRUE;
		return FALSE;
	}
	return TRUE;
}

void __fastcall AiThinkShadowMasterInit(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	AIGENERAL *ptAi;
	UNIT *hOwner;
	void *hSkill;
	int nMastery;
	int nSkill;
	int nLevel;
	int i;

	ptAi = ptParms->ptAi;
	ptAi->anParam[0] = 0;
	ptAi->anParam[1] = 0;
	ptAi->anParam[2] = 1;
	hOwner = AiGetOwner(hUnit);
	if (UnitGetType(hOwner) != UNIT_PLAYER)
		return;
	hSkill = SkillsFindByKeyAnyItem(hOwner, ptParms->ptMonStats->aip8[0]);
	if (hSkill)
		ptAi->anParam[2] = SkillsCalcNodeLevel(hOwner, hSkill, 1);
	nMastery = ptAi->anParam[2];
	if (!SkillsFindByKey(hUnit, 0, -1))
	{
#line 15136
		SkillsSetSkillLevel(hUnit, 0, 1, 0, D2_THIS_FILE, __LINE__);
	}
	SkillsCacheLeftSkill(hUnit, 0, -1);
	SkillsCacheRightSkill(hUnit, 0, -1);
	for (i = 0; i < SkillsGetCountByClass(UnitGetClass(hOwner)); i++)
	{
		nSkill = SkillsGetFirstByClass(UnitGetClass(hOwner), i);
		if (!AiThinkShadowMaySummon(ptGame, hOwner, hUnit, nSkill))
			continue;
		SkillsFindByKey(hUnit, nSkill, -1);
		nLevel = 1;
		hSkill = SkillsFindByKey(hOwner, nSkill, -1);
		if (hSkill)
			nLevel = SkillsCalcNodeLevel(hOwner, hSkill, 0);
		nLevel = nLevel / 2 + nMastery / 2;
		nLevel = D2Clamp(nLevel, 1, 24);
#line 15151
		SkillsSetSkillLevel(hUnit, nSkill, nLevel, 0, D2_THIS_FILE, __LINE__);
	}
}

void __fastcall AiThinkShadowMasterNoInitInit(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	AIGENERAL *ptAi;
	UNIT *hOwner;
	void *hSkill;

	ptAi = ptParms->ptAi;
	ptAi->anParam[2] = 1;
	hOwner = AiGetOwner(hUnit);
	if (UnitGetType(hOwner) != UNIT_PLAYER)
		return;
	hSkill = SkillsFindByKeyAnyItem(hOwner, ptParms->ptMonStats->aip8[0]);
	if (hSkill)
		ptAi->anParam[2] = SkillsCalcNodeLevel(hOwner, hSkill, 1);
	if (!SkillsFindByKey(hUnit, 0, -1))
#line 15183
		SkillsSetSkillLevel(hUnit, 0, 1, 0, D2_THIS_FILE, __LINE__);
	SkillsCacheLeftSkill(hUnit, 0, -1);
	SkillsCacheRightSkill(hUnit, 0, -1);
}

__inline int AiThinkDistanceSquare(UNIT *hUnit, UNIT *hOther)
{
	int nX;
	int nY;

	nX = UnitReadX(hUnit) - UnitReadX(hOther);
	nY = UnitReadY(hUnit) - (int)UnitReadY(hOther);
	return nY * nY + nX * nX;
}

__inline BOOL AiThinkMissileTooShort(SKILLSTXT *ptSkill, int nDistSquare)
{
	MISSILESTXT *ptMissile;

	if (ptSkill->srvmissile >= 0)
		return FALSE;
	ptMissile = MissilesGetRec(ptSkill->srvmissilea);
	return ptMissile && nDistSquare >= (ptMissile->nRange - 1) * (ptMissile->nRange - 1);
}

void __fastcall AiThinkShadowMaster(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	struct AISKILLCHOICE
	{
		UNIT *hTarget;
		int nSkill;
		int nScore;
		int nX;
		int nY;
	};
	MONSTATS *ptMonStats;
	MONSTATS *ptTargetStats;
	SKILLSTXT *ptSkill;
	AIGENERAL *ptAi;
	UNIT *hTarget;
	UNIT *hOwner;
	UNIT *hOwnerTarget;
	UNIT *hOther;
	UNIT *hSkillTarget;
	BOOL fReach;
	BOOL fCharged;
	BOOL fClear;
	int nDist;
	void *ptSkills;
	void *hSkill;
	void *ptList;
	int nSkill;
	int nId;
	void *hNode;
	int nMastery;
	int nChance;
	int nLife;
	int nFarSquare;
	int nCharges;
	int nCharge;
	int nChoices;
	int nRandom;
	int nRoll;
	int nBase;
	int nScore;
	int nResist;
	int nX;
	int nY;
	UNIT *hOwnerNear;
	int nMinions;
	int nInRange;
	int nClose;
	int nNear;
	int nOwnerClose;
	struct AIFINDSHADOW tFind;
	struct AISKILLCHOICE atChoice[48];
	D2SEED *ptSeed;

	ptMonStats = ptParms->ptMonStats;
	hTarget = ptParms->hTarget;
	fReach = ptParms->fTargetInReach;
	nDist = ptParms->nDist;
	ptAi = ptParms->ptAi;
	ptSkills = hUnit->ptSkills;
	ptSeed = &hUnit->tSeed;
	if (ptSkills == NULL)
	{
		AiStand(ptGame, hUnit, 100);
		return;
	}
	hOwner = AiGetOwner(hUnit);
	EventRemoveByType(ptGame, hUnit, EVENT_RUN_AI, 0);
	if (hOwner && AiThinkDistanceSquare(hUnit, hOwner) > ptMonStats->aip2[2] * ptMonStats->aip2[2] && AiMonPetFollow(ptGame, hUnit, NULL, hOwner, fReach, ptParms, FALSE, 6))
		return;
	if (ptAi->anParam[0] > 0)
	{
		hOther = SUnitGetTarget(ptGame, hUnit);
		if (hOther)
			hTarget = hOther;
		if (hTarget == NULL)
		{
			ptAi->anParam[0] = 0;
			ptAi->anParam[1] = 0;
		}
		else
		{
			ptAi->anParam[0]--;
			if (AiThinkShadowUseSkill(ptGame, hOwner, hUnit, ptAi->anParam[1], fReach, hTarget, 0, 0, ptParms))
				return;
		}
	}
	if (nDist > ptMonStats->aip2[1])
		hTarget = NULL;
	if (hTarget == NULL)
	{
		for (hSkill = SkillsHeadGetFirst(ptSkills); hSkill; hSkill = SkillsNodeGetNext(hSkill))
		{
#line 15517
			nSkill = SkillsGetNodeType(hSkill, D2_THIS_FILE, __LINE__);
			ptSkill = SkillsGetRec(nSkill);
			if (ptSkill)
			{
				switch (ptSkill->aitype)
				{
				case 1:
					if (ptSkill->aitype == 1 && ptSkill->aurastate > 0 && !StatsGetState(hUnit, ptSkill->aurastate))
					{
						if (AiThinkHasStateOfGroup(hUnit, ptSkill->aurastate))
							nRoll = SeedRoll(ptSeed, 100);
						else
							nRoll = 0;	/* FIT: the roll as a value of its own; `!group || roll < 4` gives other registers */
						if (nRoll < 4 && (int)(SeedStep(ptSeed) % 100) < 60 && AiThinkShadowUseSkill(ptGame, hOwner, hUnit, nSkill, fReach, NULL, 0, 0, ptParms))
							return;
					}
					break;
				case 6:
					if (!UnitGetLeftSkill(hUnit) && (int)(SeedStep(ptSeed) % 100) < 20)
						SkillsCacheLeftSkill(hUnit, nSkill, -1);
					break;
				}
			}
		}
	}
	hOwnerTarget = NULL;
	if (hOwner)
	{
		hOwnerTarget = SUnitGetTarget(ptGame, hOwner);
		if (hOwnerTarget)
		{
			if (!SUnitIsDead(hOwnerTarget) && SUnitIsHostile(ptGame, hUnit, hOwnerTarget))
				hTarget = hOwnerTarget;
			else
				hOwnerTarget = NULL;
		}
		if (AiThinkDistanceSquare(hUnit, hOwner) <= 144 && AiMonPetFollow(ptGame, hUnit, hTarget, hOwner, fReach, ptParms, FALSE, 6))
			return;
	}
	if (hTarget == NULL)
	{
		AiStand(ptGame, hUnit, 25);
		return;
	}
	nMastery = D2Max(ptParms->ptAi->anParam[2], 1);
	nChance = D2Clamp(ptMonStats->aip3[ptGame->bDifficultyLevel] - nMastery * 2, 5, 100);
	if (fReach && SeedRoll(ptSeed, 100) < nChance && AiThinkShadowUseSkill(ptGame, hOwner, hUnit, 0, fReach, hTarget, 0, 0, ptParms))
		return;
	memset(&tFind, 0, sizeof(tFind));
	tFind.hOwner = hOwner;
	tFind.nNear = 2147483647;
	tFind.nOwnerNear = 2147483647;
	AiFind(ptGame, hUnit, (AIFINDRECORD *)&tFind, AiFindForShadow, 1);
	if (fReach == FALSE)
	{
		if (hOwnerTarget)
			hTarget = hOwnerTarget;
		else if (tFind.hOwnerNear)
			hTarget = tFind.hOwnerNear;
		else if (tFind.hLeader)
		{
			hOther = tFind.hLeader;
			if (AiThinkDistanceSquare(hUnit, hOther) < 1024)
				hTarget = hOther;
		}
		if (!AiThinkIsLeader(hUnit, hTarget))
		{
			hOther = AiGetOwner(hTarget);
			if (hOther && !SUnitIsDead(hOther) && AiThinkDistanceSquare(hUnit, hOther) < 1024)
				hTarget = hOther;
		}
	}
	nLife = UnitCalcLifePercent(hUnit);
	nFarSquare = AiThinkDistanceSquare(hUnit, hTarget);
	if (ptMonStats->aip1[2] > 0 && StatsUnitTestLastSix(hUnit))
		fCharged = TRUE;
	else
		fCharged = FALSE;
	fClear = UnitTestLineBlocked(hUnit, hTarget, 4) == 0;
	hOwnerNear = tFind.hOwnerNear;
	nMinions = tFind.nMinions;
	nInRange = tFind.nInRange;
	nClose = tFind.nClose;
	nNear = tFind.nNear;
	nOwnerClose = tFind.nOwnerClose;
	if (nClose > 3 && SeedRoll(ptSeed, 32) < nClose * 2)
	{
		if (hOwner && AiThinkDistanceSquare(hUnit, hOwner) > 36)
		{
			AiRunToTarget(ptGame, hUnit, hOwner);
			return;
		}
		if (AiRunAway(ptGame, hUnit, hTarget, 8, TRUE))
			return;
	}
	nCharges = 0;
	atChoice[0].hTarget = hTarget;
	atChoice[0].nSkill = 0;
	atChoice[0].nScore = 0;
	atChoice[0].nX = 0;
	atChoice[0].nY = 0;
	nChoices = 1;
	nRandom = ptMonStats->aip2[0];
	for (hNode = SkillsHeadGetFirst(ptSkills); hNode; hNode = SkillsNodeGetNext(hNode))
	{
#line 15719
		nId = SkillsGetNodeType(hNode, D2_THIS_FILE, __LINE__);
		nResist = SkillsCalcNodeLevel(hUnit, hNode, 1);
		ptSkill = SkillsGetRec(nId);
		if (ptSkill)
		{
			hSkillTarget = hTarget;
			nScore = 0;
			nBase = ptSkill->aibonus;
			nBase += ptSkill->reqlevel / 4 + nResist;
			nResist = 0;
			switch (ptSkill->EType)
			{
			case 0:
				nResist = StatsUnitGetValue(hTarget, 36, 0);
				break;
			case 1:
				nResist = StatsUnitGetValue(hTarget, 39, 0);
				break;
			case 2:
				nResist = StatsUnitGetValue(hTarget, 41, 0);
				break;
			case 4:
			case 12:
				nResist = StatsUnitGetValue(hTarget, 43, 0);
				break;
			case 5:
				nResist = StatsUnitGetValue(hTarget, 45, 0);
				break;
			case 3:
				nResist = StatsUnitGetValue(hTarget, 37, 0);
				break;
			}
			nBase += nResist / -10;
			switch (ptSkill->aitype)
			{
			case 1:
				if (ptSkill->aurastate > 0 && !StatsGetState(hUnit, ptSkill->aurastate))
					break;
				if (nNear <= 25)
					nBase -= 6;
				if (AiThinkHasStateOfGroup(hUnit, ptSkill->aurastate))
					nBase -= 10;
				else
					nBase += 10;
				nScore = SeedRoll(ptSeed, nRandom) + nBase;
				hSkillTarget = hUnit;
				break;
			case 2:
				if (ptSkill->aurastate > 0 && StatsGetState(hUnit, ptSkill->aurastate))
					break;
				if (ptSkill->auratargetstate > 0 && StatsGetState(hTarget, ptSkill->auratargetstate))
					break;
				if (nNear <= 25)
					nBase -= 10;
				nScore = SeedRoll(ptSeed, nRandom) + nBase;
				break;
			case 3:
				if (nMinions > 5)
					nBase += nMinions * -2;
				if (nNear <= 25)
					nBase -= 7;
				if (nInRange < 3)
					nBase -= 10;
				nScore = SeedRoll(ptSeed, nRandom) + (nInRange - 3) * 3 + nBase;
				break;
			case 4:
				if (nFarSquare > ptMonStats->aip1[0] * ptMonStats->aip1[0])
					nBase -= 10;
				nBase += ptMonStats->aip1[1];
				if (fReach || nFarSquare <= 25)
					nBase += 10;
				if (ptSkill->abFlags[0] & gdwBitMasks[2])
				{
					ptList = NULL;
					if (ptSkill->aurastate > 0 && StatsGetState(hUnit, ptSkill->aurastate))
						ptList = StatsFindListByState(hUnit, ptSkill->aurastate);
					if (ptList)
					{
						nCharge = StatsListGetValueA(ptList, ptSkill->aurastat[0], 0);
						nCharges += nCharge;
						if (nCharge >= 3)
							break;
					}
					nBase += ptMonStats->aip1[2];
				}
				else if (ptMonStats->aip1[2] > 0 && fCharged == FALSE)
					nBase -= 10;
				else
					nBase += nCharges * 4 + 3;
				nScore = SeedRoll(ptSeed, nRandom) + nBase;
				break;
			case 5:
				if (fClear == FALSE || AiThinkMissileTooShort(ptSkill, nFarSquare))
					break;
				if (nNear <= 25)
					nBase -= 5;
				if (nFarSquare <= 25)
					nBase -= 5;
				if (fCharged)
					nBase -= 5;
				nScore = SeedRoll(ptSeed, nRandom) + nBase;
				break;
			case 6:
				if (!UnitGetLeftSkill(hUnit))
				{
					if (SeedRoll(ptSeed, 100) < 20)
						SkillsCacheLeftSkill(hUnit, nId, -1);
				}
				else if (SeedRoll(ptSeed, 100) < 6)
					SkillsCacheLeftSkill(hUnit, nId, -1);
				break;
			case 7:
				nScore = SeedRoll(ptSeed, nRandom) + nBase;
				if (nLife > 66)
				{
					nScore = 0;
					break;
				}
				hSkillTarget = NULL;
				if (hOwner == NULL)
				{
					nX = UnitReadX(hUnit);
					nX += SeedRoll(ptSeed, 40) - 20;
					nY = UnitReadX(hUnit);
					nY += SeedRoll(ptSeed, 40) - 20;
				}
				else
				{
					nX = UnitReadX(hTarget) - UnitReadX(hOwner);
					nY = UnitReadX(hTarget) - UnitReadX(hOwner);
					nX += UnitReadX(hOwner);
					nY += UnitReadY(hOwner);
				}
				nScore += 10;
				if (nLife < 45)
					nScore += 10;
				break;
			case 8:
				nScore = SeedRoll(ptSeed, nRandom) + nBase;
				if (nLife > 66)
				{
					nScore = 0;
					break;
				}
				hSkillTarget = hUnit;
				nScore *= 2;
				if (nLife < 45)
					nScore *= 2;
				break;
			case 11:
				if (fClear == FALSE || AiThinkMissileTooShort(ptSkill, nFarSquare))
					break;
				if (nNear <= 25)
					nBase -= 5;
				if (nFarSquare <= 25)
					nBase -= 5;
				if (fCharged)
					nBase -= 5;
				nScore = SeedRoll(ptSeed, nRandom) + nInRange * 3 + nBase;
				break;
			case 12:
				if (UnitGetType(hTarget) == UNIT_MONSTER)
				{
					ptTargetStats = MonsterReadStats(hTarget);
					if (ptTargetStats == NULL || ptTargetStats->Drain[ptGame->bDifficultyLevel] < 25)
						break;
				}
				if (nFarSquare > ptMonStats->aip1[0] * ptMonStats->aip1[0])
					nBase -= 10;
				nBase += ptMonStats->aip1[1];
				if (fReach || nFarSquare <= 25)
					nBase += 10;
				if (ptSkill->abFlags[0] & gdwBitMasks[2])
				{
					ptList = NULL;
					if (ptSkill->aurastate > 0 && StatsGetState(hUnit, ptSkill->aurastate))
						ptList = StatsFindListByState(hUnit, ptSkill->aurastate);
					if (ptList)
					{
						nCharge = StatsListGetValueA(ptList, ptSkill->aurastat[0], 0);
						nCharges += nCharge;
						if (nCharge >= 3)
							break;
					}
				}
				nScore = SeedRoll(ptSeed, nRandom) + nBase;
				if (nLife < 75)
					nScore += 8;
				if (nLife < 50)
					nScore += 12;
				break;
			case 13:
				nBase += ptMonStats->aip1[1];
				if (ptMonStats->aip1[2] > 0 && fCharged == FALSE)
					nBase -= 5;
				else
					nBase += nCharges;
				if ((nLife < 50 || nClose > 3) && hOwnerNear && nOwnerClose < 4 && AiThinkDistanceSquare(hUnit, hOwnerNear) > 25)
				{
					nBase += 20;
					hSkillTarget = hOwnerNear;
				}
				else
				{
					if (nFarSquare < 25)
						break;
					if (nFarSquare > 324)
						nBase += 10;
				}
				nScore = SeedRoll(ptSeed, nRandom) + nBase;
				break;
			}
			if (nScore > atChoice[nChoices - 1].nScore)
			{
				atChoice[nChoices].nSkill = nId;
				atChoice[nChoices].nScore = nScore;
				atChoice[nChoices].hTarget = hSkillTarget;
				atChoice[nChoices].nX = 0;
				atChoice[nChoices].nY = 0;
				nChoices++;
			}
		}
	}
	while (nChoices)
	{
		nChoices--;
		if (SeedRoll(ptSeed, 4))
		{
			hOther = atChoice[nChoices].hTarget;
			nSkill = atChoice[nChoices].nSkill;
			fClear = UnitTestPositionClear(hUnit, hOther, 0);
			if (AiThinkShadowUseSkill(ptGame, hOwner, hUnit, nSkill, fClear, hOther, atChoice[nChoices].nX, atChoice[nChoices].nY, ptParms))
			{
				ptSkill = SkillsGetRec(nSkill);
				if (ptSkill && ptSkill->srvdofunc == 19)
				{
					ptAi->anParam[1] = nSkill;
					ptAi->anParam[0] = 25;
				}
				return;
			}
		}
	}
	if (hTarget)
	{
		fClear = UnitTestPositionClear(hUnit, hTarget, 0);
		if (AiThinkShadowUseSkill(ptGame, hOwner, hUnit, 0, fClear, hTarget, 0, 0, ptParms))
			return;
	}
	AiStand(ptGame, hUnit, 15);
}

BOOL __fastcall AiThinkIsLeader(UNIT *hUnit, UNIT *hLeader)
{
	MONSTATS *ptMonStats;

	if (hLeader == NULL)
		return FALSE;
	if (hUnit == hLeader)
		return FALSE;
	if (UnitGetType(hLeader) != UNIT_MONSTER)
		return FALSE;
	if (SUnitIsDead(hLeader))
		return FALSE;
	ptMonStats = MonStatsGetRec(UnitGetClass(hLeader));
	if (ptMonStats == NULL)
		return FALSE;
	if (ptMonStats->abFlags[MONSTATS_FLAG_npc >> 3] & gdwBitMasks[MONSTATS_FLAG_npc & 7])
		return FALSE;
	if (!(ptMonStats->abFlags[MONSTATS_FLAG_killable >> 3] & gdwBitMasks[MONSTATS_FLAG_killable & 7]))
		return FALSE;
	if (UnitGetType(hLeader) == UNIT_PLAYER)
		return TRUE;
	if (MonsterRegionUnitIsBoss(0, hLeader))
		return TRUE;
	if (MonsterUnitTestBoss(hLeader))
		return TRUE;
	return MonsterUniqueTestFlags(hLeader, MONUNIQUE_SUPER | MONUNIQUE_CHAMPION | MONUNIQUE_UNIQUE) != 0;
}

UNIT *__fastcall AiFindForShadow(GAME *ptGame, UNIT *hUnit, UNIT *hCandidate, AIFINDRECORD *ptFind)
{
	struct AIFINDSHADOW *ptShadow;
	int nDist;

	ptShadow = (struct AIFINDSHADOW *)ptFind;
	if (hUnit == hCandidate)
		return NULL;
	if (SUnitIsDead(hCandidate) || hCandidate == NULL)
		return NULL;
	if (UnitGetType(hCandidate) == UNIT_MONSTER && StatsUnitsTestSameAlignment(hUnit, hCandidate))
	{
		switch ((DWORD)MonStatsCheckClass(MonsterGetClassBase(hCandidate)))
		{
		case 410:
		case 411:
		case 412:
		case 413:
		case 415:
		case 416:
			ptShadow->nMinions++;
			return NULL;
		}
	}
	if (!UnitReadFlag0(hCandidate, UNITFLAG0_TARGET))
		return NULL;
	if (!SUnitIsHostile(ptGame, hUnit, hCandidate))
		return NULL;
	if (ptShadow->hOwner)
	{
		nDist = AiThinkDistanceSquare(ptShadow->hOwner, hCandidate);
		if (nDist <= 100)
			ptShadow->nOwnerClose++;
		if (nDist < ptShadow->nOwnerNear)
		{
			ptShadow->hOwnerNear = hCandidate;
			ptShadow->nOwnerNear = nDist;
		}
	}
	nDist = AiThinkDistanceSquare(hUnit, hCandidate);
	if (nDist > 1024)
		return NULL;
	ptShadow->nInRange++;
	if (nDist <= 100)
		ptShadow->nClose++;
	if (nDist < ptShadow->nNear)
	{
		ptShadow->hNear = hCandidate;
		ptShadow->nNear = nDist;
	}
	if (AiThinkIsLeader(hUnit, hCandidate))
		ptShadow->hLeader = hCandidate;
	return NULL;
}

static __inline BOOL AiThinkHasStateOfGroup(UNIT *hUnit, int nState)
{
	STATESTXT *ptState;
	int nGroup;
	int nStates;
	BOOL fFound;
	int i;

	ptState = StatesGetRec(nState);
	if (ptState == NULL || !ptState->group)
		return FALSE;
	nGroup = ptState->group;
	nStates = sgptDataTables->nNumStates;
	fFound = FALSE;
	for (i = 0; i < nStates; i++)
	{
		if (i != nState && StatesGetRec(i)->group == nGroup && StatsGetState(hUnit, i))
			fFound = TRUE;
	}
	return fFound;
}

BOOL __fastcall AiThinkShadowUseSkill(GAME *ptGame, UNIT *hOwner, UNIT *hUnit, int nSkill, BOOL fReach, UNIT *hTarget, int nX, int nY, AIPARMS *ptParms)
{
	void *hSkill;

	if (hTarget && (hTarget == hOwner || hTarget == hUnit))
		return FALSE;
	hSkill = SkillsFindByKey(hUnit, nSkill, -1);
	if (hSkill == NULL)
		return FALSE;
	if (SkillsGetNodeRangeForUnit(hUnit, hSkill) == 1)
	{
		if (fReach)
			return AiUseSkillInMode(ptGame, hUnit, (BYTE)SkillsGetNodeMode(hSkill), nSkill, hTarget, nX, nY);
		return AiRunToTargetFlags(ptGame, hUnit, hTarget, 4);
	}
	return AiUseSkillInMode(ptGame, hUnit, (BYTE)SkillsGetNodeMode(hSkill), nSkill, hTarget, nX, nY);
}

void __fastcall AiThinkVinesInit(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	ptParms->ptAi->anParam[0] = 0;
}

void __fastcall AiThinkVines(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	AIGENERAL *ptAi;
	MONSTATS *ptMonStats;
	UNIT *hOwner;
	UNIT *hTarget;
	int nDist;
	DWORD dwReach;

	ptMonStats = ptParms->ptMonStats;
	ptAi = ptParms->ptAi;
	hOwner = AiGetOwner(hUnit);
	dwReach = 0;
	nDist = 0;
	if (hOwner == NULL)
	{
		AiStand(ptGame, hUnit, 25);
		return;
	}
	if (UnitGetProximityMetric(hUnit, hOwner) >= ptMonStats->aip5[ptGame->bDifficultyLevel] && AiMonPetMove(ptGame, hOwner, hUnit, 3, FALSE, 0, 6))
		return;
	if (DungeonRoomIsTown(UnitGetPathRoom(hUnit)))
	{
		if (AiMonPetFollow(ptGame, hUnit, NULL, hOwner, 0, ptParms, FALSE, 6))
			return;
		AiStand(ptGame, hUnit, ptMonStats->aip3[ptGame->bDifficultyLevel]);
		return;
	}
	hTarget = AiFindTargetInSight(ptGame, hUnit, &nDist, &dwReach);
	if (nDist >= ptMonStats->aip2[ptGame->bDifficultyLevel])
		hTarget = NULL;
	if (AiMonPetFollow(ptGame, hUnit, hTarget, hOwner, dwReach, ptParms, FALSE, 6))
		return;
	if (hTarget)
	{
		if (StatsGetState(hTarget, STATE_POISON) || StatsUnitGetValue(hTarget, STATS_POISONRESIST, 0) == 100)
		{
			AiWalkAway(ptGame, hUnit, hTarget, ptMonStats->aip4[ptGame->bDifficultyLevel], FALSE);
			return;
		}
		if (dwReach)
		{
			if (ptMonStats->Skill[0] >= 0 && (ptMonStats->aip1[ptGame->bDifficultyLevel] + ptAi->anParam[1]) < ptGame->nFrame)
			{
				AiUseSkillInMode(ptGame, hUnit, ptMonStats->Skmode[0], ptMonStats->Skill[0], hTarget, 0, 0);
				ptAi->anParam[1] = ptGame->nFrame;
				return;
			}
		}
		else
		{
			AiWalkToTarget(ptGame, hUnit, hTarget, AIMOVE_ALL);
			return;
		}
	}
	AiStand(ptGame, hUnit, ptMonStats->aip3[ptGame->bDifficultyLevel]);
}

void __fastcall AiThinkCycleOfLife(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	AIGENERAL *ptAi;
	MONSTATS *ptMonStats;
	UNIT *hOwner;
	UNIT *hTarget;
	BOOL fReach;
	UNIT *hCorpse;
	int nDist;
	int nRange;
	void *hSkill;
	SKILLSTXT *ptSkill;
	BOOL fClear;
	BOOL fNeeded;

	ptMonStats = ptParms->ptMonStats;
	ptAi = ptParms->ptAi;
	hOwner = AiGetOwner(hUnit);
	if (hOwner == NULL)
		return;
	hCorpse = NULL;
	fClear = FALSE;
	nDist = 0;
	hTarget = ptParms->hTarget;
	fReach = ptParms->fTargetInReach;
	fNeeded = TRUE;
	if (UnitGetProximityMetric(hUnit, hOwner) >= ptMonStats->aip5[ptGame->bDifficultyLevel] && AiMonPetMove(ptGame, hOwner, hUnit, 3, FALSE, 0, 6))
		return;
	if (hTarget && SUnitIsDead(hTarget))
	{
		hTarget = NULL;
		fReach = FALSE;
	}
	if (ptMonStats->Skill[0] > 0)
	{
		ptSkill = SkillsGetRec(ptMonStats->Skill[0]);
		hSkill = SkillsFindByKeyAnyItem(hUnit, ptMonStats->Skill[0]);
		if (ptSkill && hSkill)
		{
			nRange = SkillsCalcSkillsFormula(hUnit, ptSkill->aurarangecalc, ptMonStats->Skill[0], SkillsCalcNodeLevel(hUnit, hSkill, 1));
			if (nRange <= 5)
				nRange = 5;
			else if (nRange >= 50)
				nRange = 50;
			hCorpse = SkillsEMonstFindCorpse(ptGame, hUnit, hOwner, nRange);
			if (hCorpse)
				nDist = UnitGetProximityMetric(hUnit, hCorpse);
		}
	}
	if (nDist >= ptMonStats->aip2[ptGame->bDifficultyLevel])
		hCorpse = NULL;
	else if (hCorpse)
		fClear = UnitTestPositionClear(hUnit, hCorpse, 0);
	if (AiMonPetFollow(ptGame, hUnit, hCorpse, hOwner, fClear, ptParms, FALSE, 6))
		return;
	switch (UnitGetClass(hUnit))
	{
	case 427:
		{
			int nValue;

			nValue = StatsUnitGetValue(hOwner, STATS_MANA, 0);
			if (nValue >= StatsUnitCalcMaxMana(hOwner))
				fNeeded = FALSE;
			break;
		}
	case 426:
		{
			int nValue;

			nValue = StatsUnitGetValue(hOwner, STATS_HITPOINTS, 0);
			if (nValue >= StatsUnitCalcMaxHp(hOwner))
				fNeeded = FALSE;
			break;
		}
	}
	if (hCorpse && fClear && fNeeded && (ptMonStats->aip1[ptGame->bDifficultyLevel] + ptAi->anParam[1]) < ptGame->nFrame)
	{
		AiUseSkillInMode(ptGame, hUnit, MONMODE_SKILL1, ptMonStats->Skill[0], hCorpse, 0, 0);
		ptAi->anParam[1] = ptGame->nFrame;
		return;
	}
	if (fReach && hTarget && SeedRoll(&hUnit->tSeed, 100) < 25)
	{
		AiWalkAway(ptGame, hUnit, hTarget, ptMonStats->aip4[ptGame->bDifficultyLevel], FALSE);
		return;
	}
	if (hCorpse)
	{
		AiWalkToTarget(ptGame, hUnit, hCorpse, AIMOVE_ALL);
		return;
	}
	AiStand(ptGame, hUnit, ptMonStats->aip3[ptGame->bDifficultyLevel]);
}

void __fastcall AiThinkRavenInit(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	AIGENERAL *ptAi;
	MONSTATS *ptMonStats;

	ptMonStats = ptParms->ptMonStats;
	ptAi = ptParms->ptAi;
	ptAi->anParam[0] = -1;
	ptAi->anParam[1] = ptMonStats->aip3[ptGame->bDifficultyLevel] + 1;
	ptAi->anParam[2] = SeedRoll(&hUnit->tSeed, 2);
}

static __inline int AiThinkRunBonus(MONSTATS *ptMonStats)
{
	int nVel;

	if (ptMonStats->nVelocity > 0)
	{
		nVel = ptMonStats->Run * 100 / ptMonStats->nVelocity - 100;
		if (nVel < 100)
			return nVel;
	}
	return 100;
}

static BOOL AiThinkCircle(GAME *ptGame, UNIT *hUnit, UNIT *hTarget, BYTE bSteps, int nMode);	/* FIT: static (extern before) only for the fold order of the link; its word has no witness */
static __inline BOOL AiThinkCircle(GAME *ptGame, UNIT *hUnit, UNIT *hTarget, BYTE bSteps, int nMode)
{
	MONMODECHANGE tReq;

	AiSetVelocity(hUnit, nMode, 0, bSteps);
	MonsterModeInit(hUnit, MONMODE_WALK, &tReq);
	PathSetStopDistance(hUnit->ptPath, 1);
	tReq.hTarget = hTarget;
	return MonsterModeSet(ptGame, &tReq, TRUE);
}

void __fastcall AiThinkRaven(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	AIGENERAL *ptAi;
	UNIT *hOwner;
	MONSTATS *ptMonStats;
	int nOwnerDist;
	int nVel;
	int nLevel;
	UNIT *hFound;
	int nFoundDist;
	DWORD dwDir;
	UNIT *hTarget;
	BOOL fReach;
	int nDist;
	int nMiddle;
	BOOL fFailed;

	ptAi = ptParms->ptAi;
	hOwner = AiGetOwner(hUnit);
	if (hOwner == NULL)
	{
		AiStand(ptGame, hUnit, 10);
		return;
	}
	ptMonStats = ptParms->ptMonStats;
	if (ptMonStats == NULL)
	{
		AiStand(ptGame, hUnit, 10);
		return;
	}
	if (ptAi->anParam[0] == -1)
	{
		ptAi->anParam[0] = 3;
		if (ptMonStats->Skill[0] >= 0)
		{
			nLevel = SkillsCalcNodeLevel(hOwner, SkillsFindByKeyAnyItem(hOwner, ptMonStats->Skill[0]), 1);
			ptAi->anParam[0] = SkillsReadParamFiveByLevel(ptMonStats->Skill[0], nLevel);
		}
	}
	else if (!ptAi->anParam[0])
	{
		SUnitDmgKill(ptGame, hUnit, hUnit, TRUE);
		return;
	}
	nOwnerDist = AiThinkDistance(hUnit, hOwner);
	if (nOwnerDist > 50)
	{
		AiMonPetMove(ptGame, hOwner, hUnit, 3, FALSE, 0, 0);
		return;
	}
	nVel = AiThinkRunBonus(ptMonStats);
	if (nOwnerDist > 28)
	{
		AiMonPetMove(ptGame, hOwner, hUnit, 0, FALSE, nVel, 0);
		return;
	}
	hFound = AiFindTarget(ptGame, hOwner, ptParms->ptAi, &nFoundDist, &dwDir);
	if (hFound)
		nFoundDist = UnitGetProximityMetric(hUnit, hFound);
	hTarget = ptParms->hTarget;
	fReach = ptParms->fTargetInReach;
	nDist = ptParms->nDist;
	nMiddle = (ptMonStats->aip2[ptGame->bDifficultyLevel] + ptMonStats->aip1[ptGame->bDifficultyLevel]) / 2;
	if (hTarget && ptAi->anParam[1] < ptGame->nFrame)
	{
		if (SeedRoll(&hUnit->tSeed, 100) < ptMonStats->aip4[ptGame->bDifficultyLevel] && nDist < ptMonStats->aip5[ptGame->bDifficultyLevel])
		{
			if (fReach)
			{
				AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hTarget);
				ptAi->anParam[1] = ptMonStats->aip3[ptGame->bDifficultyLevel] * 10 + ptGame->nFrame;
				ptAi->anParam[0]--;
				return;
			}
			AiWalkToTarget(ptGame, hUnit, hTarget, 0);
			return;
		}
	}
	if (nOwnerDist > ptMonStats->aip1[ptGame->bDifficultyLevel])
		fFailed = !AiWalkToTargetPart(ptGame, hUnit, ptParms->ptAi, hOwner, nMiddle);
	else if (nOwnerDist < ptMonStats->aip2[ptGame->bDifficultyLevel])
		fFailed = !AiWalkToTargetPart(ptGame, hUnit, ptParms->ptAi, hOwner, nMiddle);
	else
	{
		if (ptAi->anParam[2] ? AiThinkCircle(ptGame, hUnit, hOwner, 4, 5) : AiThinkCircle(ptGame, hUnit, hOwner, 4, 6))
			return;
		ptAi->anParam[2] = !ptAi->anParam[2];
		if (ptAi->anParam[2] ? AiThinkCircle(ptGame, hUnit, hOwner, 4, 5) : AiThinkCircle(ptGame, hUnit, hOwner, 4, 6))
			return;
		fFailed = !AiWalkToTargetPart(ptGame, hUnit, ptParms->ptAi, hOwner, nMiddle);
	}
	if (fFailed)
		AiMonPetMove(ptGame, hOwner, hUnit, 1, FALSE, 0, 0);
}

static __inline void AiThinkJumpToOwner(GAME *ptGame, UNIT *hUnit, UNIT *hOwner, MONSTATS *ptMonStats, int nSlot, int nEventDelay, int nThinkDelay)
{
	AiUseSkillInMode(ptGame, hUnit, ptMonStats->Skmode[nSlot], ptMonStats->Skill[nSlot], NULL, UnitReadX(hOwner), UnitReadY(hOwner));
	EventAdd(ptGame, hUnit, EVENT_MODEFRAME, ptGame->nFrame + nEventDelay, 0, 0);
	AiThinkIn(ptGame, hUnit, nThinkDelay);
}

void __fastcall AiThinkDruidWolf(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	if (UnitGetClass(hUnit) == 420)
		AiThinkSpiritWolf(ptGame, hUnit, ptParms);
	else
		AiThinkDireWolf(ptGame, hUnit, ptParms);
}

void __fastcall AiThinkSpiritWolf(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	AIGENERAL *ptAi;
	UNIT *hOwner;
	MONSTATS *ptMonStats;
	int nRange;
	UNIT *hTarget;
	int nDist;
	DWORD dwReach;
	UNIT *hOwnerTarget;
	int nOwnerTargetDist;
	DWORD dwDir;
	int nVel;
	int nOwnerDist;
	int eOwnerMode;
	DWORD dwOwnerId;

	ptMonStats = ptParms->ptMonStats;
	ptAi = ptParms->ptAi;
	hOwner = AiGetOwner(hUnit);
	if (hOwner == NULL)
	{
		dwOwnerId = ptAi->anParam[2];
		if (dwOwnerId)
		{
			hOwner = SUnitFind(ptGame, UNIT_PLAYER, dwOwnerId);
			if (hOwner && ptMonStats->Skill[0] >= 0)
			{
				AiThinkJumpToOwner(ptGame, hUnit, hOwner, ptMonStats, 0, 6, 8);
				return;
			}
		}
		AiStand(ptGame, hUnit, 10);
		return;
	}
	ptAi->anParam[2] = UnitGetId(hOwner);
	if (DungeonRoomIsTown(UnitGetPathRoom(hUnit)))
	{
		if (AiMonPetFollow(ptGame, hUnit, NULL, hOwner, 0, ptParms, FALSE, 6))
			return;
		AiStand(ptGame, hUnit, 33);
		return;
	}
	nRange = ptMonStats->aip4[ptGame->bDifficultyLevel];
	hTarget = AiTryWithin(ptGame, hUnit, ptAi, &nDist, &dwReach, nRange);
	hOwnerTarget = AiFindTarget(ptGame, hOwner, ptAi, &nOwnerTargetDist, &dwDir);
	if (hTarget && !AiThinkSees(hUnit, hTarget))
		hTarget = NULL;
	if (hTarget == NULL && hOwnerTarget)
	{
		nDist = AiThinkDistance(hUnit, hOwnerTarget);
		if (nDist < nRange && !AiThinkSees(hUnit, hOwnerTarget))
			hTarget = hOwnerTarget;
	}
	if (ptMonStats->nVelocity <= 0 || (nVel = ptMonStats->Run * 100 / ptMonStats->nVelocity - 100) >= 100)
		nVel = 100;
	nOwnerDist = UnitGetProximityMetric(hOwner, hUnit);
	if (ptMonStats->Skill[0] >= 0 && nOwnerDist > 50)
	{
		AiThinkJumpToOwner(ptGame, hUnit, hOwner, ptMonStats, 0, 4, 10);
		return;
	}
	if (nOwnerDist > ptMonStats->aip5[ptGame->bDifficultyLevel] && AiMonPetMove(ptGame, hOwner, hUnit, 0, TRUE, 100, 0))
		return;
	eOwnerMode = UnitGetMode(hOwner);
	if (nOwnerDist > ptMonStats->aip3[ptGame->bDifficultyLevel])
	{
		if ((eOwnerMode == PLRMODE_WALK || eOwnerMode == PLRMODE_TOWN_WALK) && AiMonPetMove(ptGame, hOwner, hUnit, 0, FALSE, 0, 0))
			return;
		if (eOwnerMode == PLRMODE_RUN && AiMonPetMove(ptGame, hOwner, hUnit, 0, TRUE, 100, 0))
			return;
	}
	if (AiMonPetFollow(ptGame, hUnit, hTarget, hOwner, dwReach, ptParms, TRUE, 6))
		return;
	if (hTarget)
	{
		if (dwReach)
		{
			AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hTarget);
			AiThinkIn(ptGame, hUnit, ptMonStats->aip1[ptGame->bDifficultyLevel]);
			return;
		}
		if (UnitGetProximityMetric(hOwner, hTarget) < nRange)
		{
			AiSetVelocity(hUnit, 0, nVel, 0);
			AiRunToTarget(ptGame, hUnit, hTarget);
			return;
		}
		if (nOwnerDist > 10)
		{
			AiWalkToDistance(ptGame, hUnit, hOwner, 8, 6);
			return;
		}
		AiStand(ptGame, hUnit, 15);
		return;
	}
	if (SeedRoll(&hUnit->tSeed, 100) < ptMonStats->aip2[ptGame->bDifficultyLevel])
	{
		AiStepAside(ptGame, hUnit, 10);
		return;
	}
	AiStand(ptGame, hUnit, 15);
}

void __fastcall AiThinkDireWolf(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	AIGENERAL *ptAi;
	UNIT *hOwner;
	MONSTATS *ptMonStats;
	int nRange;
	UNIT *hTarget;
	int nDist;
	DWORD dwReach;
	UNIT *hOwnerTarget;
	int nOwnerTargetDist;
	DWORD dwDir;
	int nVel;
	int nOwnerDist;
	int eOwnerMode;
	DWORD dwOwnerId;
	UNIT *hCorpse;
	BOOL fFed;

	ptAi = ptParms->ptAi;
	ptMonStats = ptParms->ptMonStats;
	hOwner = AiGetOwner(hUnit);
	if (hOwner == NULL)
	{
		dwOwnerId = ptAi->anParam[2];
		if (dwOwnerId)
		{
			hOwner = SUnitFind(ptGame, UNIT_PLAYER, dwOwnerId);
			if (ptMonStats->Skill[1] >= 0 && hOwner)
			{
				AiThinkJumpToOwner(ptGame, hUnit, hOwner, ptMonStats, 1, 6, 8);
				return;
			}
		}
		AiStand(ptGame, hUnit, 10);
		return;
	}
	ptAi->anParam[2] = UnitGetId(hOwner);
	if (DungeonRoomIsTown(UnitGetPathRoom(hUnit)))
	{
		if (AiMonPetFollow(ptGame, hUnit, NULL, hOwner, 0, ptParms, FALSE, 6))
			return;
		AiStand(ptGame, hUnit, 33);
		return;
	}
	nRange = ptMonStats->aip4[ptGame->bDifficultyLevel];
	hTarget = AiTryWithin(ptGame, hUnit, ptAi, &nDist, &dwReach, nRange);
	hOwnerTarget = AiFindTarget(ptGame, hOwner, ptAi, &nOwnerTargetDist, &dwDir);
	if (hTarget && !AiThinkSees(hUnit, hTarget))
		hTarget = NULL;
	if (hTarget == NULL && hOwnerTarget && nOwnerTargetDist < nRange && AiThinkSees(hUnit, hOwnerTarget))
	{
		hTarget = hOwnerTarget;
		nDist = nOwnerTargetDist;
	}
	nOwnerDist = UnitGetProximityMetric(hOwner, hUnit);
	if (hTarget && nOwnerDist > nRange && UnitGetProximityMetric(hOwner, hTarget) > nRange)
		hTarget = NULL;
	nVel = AiThinkRunBonus(ptMonStats);
	if (ptMonStats->Skill[1] >= 0 && nOwnerDist > 50)
	{
		AiThinkJumpToOwner(ptGame, hUnit, hOwner, ptMonStats, 1, 2, 10);
		return;
	}
	if (nOwnerDist > ptMonStats->aip5[ptGame->bDifficultyLevel])
	{
		AiMonPetMove(ptGame, hOwner, hUnit, 0, TRUE, 100, 0);
		return;
	}
	eOwnerMode = UnitGetMode(hOwner);
	if (nOwnerDist > nRange && eOwnerMode == PLRMODE_RUN)
	{
		AiMonPetMove(ptGame, hOwner, hUnit, 0, TRUE, 100, 0);
		return;
	}
	if (nOwnerDist > nRange && (eOwnerMode == PLRMODE_WALK || eOwnerMode == PLRMODE_TOWN_WALK))
	{
		AiMonPetMove(ptGame, hOwner, hUnit, 0, FALSE, 0, 0);
		return;
	}
	if (AiMonPetFollow(ptGame, hUnit, hTarget, hOwner, dwReach, ptParms, TRUE, 6))
		return;
	fFed = StatsGetState(hUnit, STATE_FENRIS_RAGE);
	if (ptMonStats->Skill[0] >= 0 && fFed == FALSE && (SeedRoll(&hUnit->tSeed, 100) < ptMonStats->aip3[ptGame->bDifficultyLevel] || hTarget == NULL || ptParms->ptAi->anParam[0]))
	{
		hCorpse = SkillsEMonstFindCorpse(ptGame, hUnit, hOwner, 10);
		if (hCorpse && UnitGetProximityMetric(hCorpse, hUnit) < nRange / 2)
		{
			if (UnitTestPositionClear(hUnit, hCorpse, 0))
			{
				ptParms->ptAi->anParam[0] = 0;
				AiUseSkillInMode(ptGame, hUnit, ptMonStats->Skmode[0], ptMonStats->Skill[0], hCorpse, 0, 0);
				return;
			}
			if (!dwReach)
			{
				AiRunToTarget(ptGame, hUnit, hCorpse);
				ptParms->ptAi->anParam[0] = 1;
				ptParms->ptAi->anParam[1] = UnitGetId(hCorpse);
				return;
			}
		}
	}
	else
		ptParms->ptAi->anParam[0] = 0;
	if (dwReach)
	{
		AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hTarget);
		AiThinkIn(ptGame, hUnit, ptMonStats->aip1[ptGame->bDifficultyLevel]);
		return;
	}
	if (hTarget)
	{
		AiSetVelocity(hUnit, 0, nVel, 0);
		AiRunToTarget(ptGame, hUnit, hTarget);
		return;
	}
	if (SeedRoll(&hUnit->tSeed, 100) < ptMonStats->aip2[ptGame->bDifficultyLevel])
	{
		AiStepAside(ptGame, hUnit, 10);
		return;
	}
	AiStand(ptGame, hUnit, 15);
}

void __fastcall AiThinkDruidBear(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	AIGENERAL *ptAi;
	UNIT *hOwner;
	MONSTATS *ptMonStats;
	UNIT *hTarget;
	int nDist;
	DWORD dwReach;
	UNIT *hOwnerTarget;
	int nOwnerTargetDist;
	DWORD dwDir;
	int nVel;
	int nOwnerDist;
	int eOwnerMode;
	UNIT *hPlayer;

	ptAi = ptParms->ptAi;
	hOwner = AiGetOwner(hUnit);
	if (hOwner == NULL)
	{
		if (ptAi->anParam[2])
		{
			hPlayer = SUnitFind(ptGame, UNIT_PLAYER, ptAi->anParam[2]);
			if (hPlayer)
			{
				AiMonPetMove(ptGame, hPlayer, hUnit, 3, FALSE, 0, 0);
				return;
			}
		}
		AiStand(ptGame, hUnit, 10);
		return;
	}
	ptAi->anParam[2] = UnitGetId(hOwner);
	nOwnerDist = AiThinkDistance(hUnit, hOwner);
	eOwnerMode = UnitGetMode(hOwner);
	ptMonStats = ptParms->ptMonStats;
	if (nOwnerDist > 50)
	{
		AiMonPetMove(ptGame, hOwner, hUnit, 3, FALSE, 0, 0);
		return;
	}
	if (ptMonStats->nVelocity <= 0 || (nVel = ptMonStats->Run * 100 / ptMonStats->nVelocity - 100) >= 100)
		nVel = 100;
	if (nOwnerDist > 28)
	{
		AiMonPetMove(ptGame, hOwner, hUnit, 0, FALSE, 100, 0);
		return;
	}
	if (nOwnerDist > 18)
	{
		if ((eOwnerMode == PLRMODE_WALK || eOwnerMode == PLRMODE_TOWN_WALK) && AiMonPetMove(ptGame, hOwner, hUnit, 0, FALSE, 0, 0))
			return;
		if (eOwnerMode == PLRMODE_RUN && AiMonPetMove(ptGame, hOwner, hUnit, 0, FALSE, 100, 0))
			return;
	}
	hOwnerTarget = AiFindTarget(ptGame, hOwner, ptAi, &nOwnerTargetDist, &dwDir);
	hTarget = AiTryWithin(ptGame, hUnit, ptAi, &nDist, &dwReach, 28);
	if (hTarget && !AiThinkSees(hUnit, hTarget))
		hTarget = NULL;
	if (hTarget == NULL && hOwnerTarget)
	{
		nDist = AiThinkDistance(hUnit, hOwnerTarget);
		if (nDist < 28 && AiThinkSees(hUnit, hOwnerTarget))
			hTarget = hOwnerTarget;
	}
	if (dwReach && hTarget)
	{
		if (SeedRoll(&hUnit->tSeed, 100) < ptMonStats->aip3[ptGame->bDifficultyLevel])
		{
			AiUseSkill(ptGame, hUnit, ptMonStats->Skill[0], hTarget, 0, 0);
			return;
		}
		AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hTarget);
		AiThinkIn(ptGame, hUnit, ptMonStats->aip1[ptGame->bDifficultyLevel]);
		return;
	}
	if (!dwReach && hTarget)
	{
		if (SeedRoll(&hUnit->tSeed, 100) < ptMonStats->aip2[ptGame->bDifficultyLevel])
			AiSetVelocity(hUnit, 0, nVel, 40);
		AiWalkToTargetPlain(ptGame, hUnit, hTarget);
		return;
	}
	if (nOwnerDist > 16)
	{
		AiMonPetMove(ptGame, hOwner, hUnit, 0, FALSE, 0, 0);
		return;
	}
	AiStand(ptGame, hUnit, 15);
}

void __fastcall AiThinkTotem(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	UNIT *hOwner;
	AIGENERAL *ptAi;
	MONSTATS *ptMonStats;
	UNIT *hTarget;
	int nDist;
	DWORD dwReach;
	int nOwnerDist;
	int eOwnerMode;

	hOwner = AiGetOwner(hUnit);
	if (hOwner == NULL)
	{
		AiStand(ptGame, hUnit, 10);
		return;
	}
	ptAi = ptParms->ptAi;
	ptMonStats = ptParms->ptMonStats;
	hTarget = AiTryWithin(ptGame, hUnit, ptAi, &nDist, &dwReach, 24);
	if (dwReach && hTarget && SeedRoll(&hUnit->tSeed, 100) < ptMonStats->aip1[ptGame->bDifficultyLevel] && AiWalkAway(ptGame, hUnit, hTarget, 6, TRUE))
		return;
	if (SeedRoll(&hUnit->tSeed, 100) < ptMonStats->aip2[ptGame->bDifficultyLevel])
	{
		hTarget = NULL;
		dwReach = 0;
	}
	nOwnerDist = UnitGetProximityMetric(hUnit, hOwner);
	if (nOwnerDist > ptMonStats->aip3[ptGame->bDifficultyLevel] && SUnitMoveToRoom(ptGame, hUnit, UnitGetPathRoom(hOwner), UnitReadX(hOwner), UnitReadY(hOwner), FALSE, FALSE))
	{
		AiStand(ptGame, hUnit, 25);
		return;
	}
	eOwnerMode = UnitGetMode(hOwner);
	if (nOwnerDist > ptMonStats->aip4[ptGame->bDifficultyLevel])
	{
		if ((eOwnerMode == PLRMODE_WALK || eOwnerMode == PLRMODE_TOWN_WALK) && AiMonPetMove(ptGame, hOwner, hUnit, 0, FALSE, 0, 0))
			return;
		if (eOwnerMode == PLRMODE_RUN && AiMonPetMove(ptGame, hOwner, hUnit, 0, FALSE, 60, 0))
			return;
	}
	if (AiMonPetFollow(ptGame, hUnit, hTarget, hOwner, dwReach, ptParms, FALSE, 6))
		return;
	AiStand(ptGame, hUnit, 25);
}

/* STAND-IN: dead function: no caller in 1.10, dropped by the link; 1.14d still has it here (005edc00) */
void __fastcall AiThinkSetPoint(AIPARMS *ptParms, AIGENERAL *ptAi, int nX, int nY)
{
#line 17121
	D2ASSERT(ptAi);
	ptAi->anParam[1] = nX;
	ptAi->anParam[2] = nY;
}

static void __fastcall AiThinkNpcBarbInit(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
}

void __fastcall AiThinkNpcBarb(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	UNIT *hTarget;
	BOOL fReach;
	int nDist;
	MONSTATS *ptMonStats;
	D2SEED *ptSeed;
	int nX;
	int nY;
	int nSide;
	int nSign;
	int nNewX;
	int nNewY;

	fReach = ptParms->fTargetInReach;
	hTarget = ptParms->hTarget;
	nDist = ptParms->nDist;
	ptMonStats = ptParms->ptMonStats;
	ptSeed = &hUnit->tSeed;
	if (hUnit->nTargetListNo == 11)
		TargetsAddToFurtherList(ptGame, hUnit, 0, 8);
	if (hTarget)
	{
		if (fReach)
		{
			AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hTarget);
			AiThinkIn(ptGame, hUnit, ptMonStats->aip1[ptGame->bDifficultyLevel]);
			return;
		}
		if (nDist < ptMonStats->aip3[ptGame->bDifficultyLevel] && SeedRoll(ptSeed, 100) < ptMonStats->aip2[ptGame->bDifficultyLevel])
		{
			AiSetVelocity(hUnit, 0, 100, 0);
			AiRunToTarget(ptGame, hUnit, hTarget);
			return;
		}
	}
	nX = UnitReadX(hUnit);
	nY = UnitReadY(hUnit);
	nNewX = SeedRoll(ptSeed, 20) + nX - 30 - 10;
	nNewY = SeedRoll(ptSeed, 20) + nY - 10;
	if (AiWalkToPointDelete(ptGame, hUnit, nNewX, nNewY))
		return;
	nSide = SeedRoll(ptSeed, 2);
	nSign = nSide ? 1 : -1;
	nNewX = SeedRoll(ptSeed, 20) + nX - 10;
	nNewY = SeedRoll(ptSeed, 20) + nY - nSign * 30 - 10;
	if (AiWalkToPointDelete(ptGame, hUnit, nNewX, nNewY))
		return;
	nSign = nSide ? -1 : 1;
	nNewX = SeedRoll(ptSeed, 20) + nX - 10;
	nNewY = SeedRoll(ptSeed, 20) + nY - nSign * 30 - 10;
	if (AiWalkToPointDelete(ptGame, hUnit, nNewX, nNewY))
		return;
	AiStand(ptGame, hUnit, 15);
}

extern BOOL AiSpotterFindDead(GAME *ptGame, UNIT *hUnit);
__inline BOOL AiSpotterFindDead(GAME *ptGame, UNIT *hUnit)
{
	GAMERECT atRect[2];
	int nX;
	int nY;
	int nDX;
	int nDY;
	int i;
	GAMEROOM *hRoom;
	BOOL fDead;
	DWORD dwClassId;

	hRoom = UnitGetPathRoom(hUnit);
#line 17221
	D2ASSERT(hRoom);
	DungeonRoomCopyRects(hRoom, atRect);
	nX = atRect[0].nX;
	nY = atRect[0].nY;
	nDX = 0;
	nDY = 0;
	MonsterGetTypeDirection(hUnit, &nDX, &nDY);
	nDX = -nDX;
	nDY = -nDY;
	fDead = FALSE;
	dwClassId = UnitGetClass(hUnit) - 19;
	for (i = 0; fDead == FALSE && i < 3; i++)
	{
		nX += atRect[0].nWidth * nDX;
		nY += atRect[0].nHeight * nDY;
		fDead = SUnitInactiveFindDeadMonster(ptGame, hRoom, nX, nY, dwClassId);
	}
	return fDead;
}

void __fastcall AiThinkCatapultSpotter(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	AIGENERAL *ptAi;
	UNIT *hTarget;
	MONSTATS *ptMonStats;
	D2SEED *ptSeed;

	hTarget = ptParms->hTarget;
	ptMonStats = ptParms->ptMonStats;
	ptSeed = &hUnit->tSeed;
	ptAi = ptParms->ptAi;
	if ((!ptAi->anParam[2] || SeedRoll(ptSeed, 100) < 3) && AiSpotterFindDead(ptGame, hUnit))
	{
		AiSetModeOnTarget(ptGame, hUnit, MONMODE_DEATH, hTarget);
		return;
	}
	if (!ptAi->anParam[2])
		ptAi->anParam[2] = 1;
	if ((ptMonStats->aip2[ptGame->bDifficultyLevel] - ptGame->nFrame + ptAi->anParam[2]) <= 0)
	{
		if (hTarget && SeedRoll(ptSeed, 100) < ptMonStats->aip1[ptGame->bDifficultyLevel])
		{
			GAMECOORD tSpot;
			int nIndex;

			if (ptAi->anParam[1] <= 0)
			{
				nIndex = SeedRoll(ptSeed, 5);
				ptAi->anParam[0] = nIndex;
				ptAi->anParam[1] = ptMonStats->aip5[ptGame->bDifficultyLevel];
			}
			else
			{
				nIndex = ptAi->anParam[0];
				ptAi->anParam[1]--;
			}
			tSpot.dwX = UnitReadX(hTarget) + (SeedRoll(ptSeed, ptMonStats->aip4[ptGame->bDifficultyLevel] * 2) - ptMonStats->aip4[ptGame->bDifficultyLevel]);
			tSpot.dwY = UnitReadY(hTarget) + (SeedRoll(ptSeed, ptMonStats->aip4[ptGame->bDifficultyLevel] * 2) - ptMonStats->aip4[ptGame->bDifficultyLevel]);
			if (CollisnFindSpawnPointStep(UnitGetPathRoom(hUnit), &tSpot, 2, 2053, 3))
			{
				AiUseSkillInMode(ptGame, hUnit, MONMODE_ATTACK1, sganCatapultSkills[nIndex], NULL, tSpot.dwX, tSpot.dwY);
				ptAi->anParam[2] = ptGame->nFrame;
				return;
			}
			AiStand(ptGame, hUnit, 15);
		}
		else
			AiStand(ptGame, hUnit, ptMonStats->aip2[ptGame->bDifficultyLevel]);
		return;
	}
	AiStand(ptGame, hUnit, ptMonStats->aip2[ptGame->bDifficultyLevel]);
}

void __fastcall AiThinkDeathMauler(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	UNIT *hTarget;
	BOOL fReach;
	MONSTATS *ptMonStats;
	int nDist;
	D2SEED *ptSeed;

	hTarget = ptParms->hTarget;
	fReach = ptParms->fTargetInReach;
	ptMonStats = ptParms->ptMonStats;
	nDist = ptParms->nDist;
	ptSeed = &hUnit->tSeed;
	if (fReach)
	{
		if (SeedRoll(ptSeed, 100) < ptMonStats->aip1[ptGame->bDifficultyLevel])
		{
			AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hTarget);
			return;
		}
	}
	else
	{
		if (ptMonStats->Skill[0] >= 0 && nDist < ptMonStats->aip3[ptGame->bDifficultyLevel] && SeedRoll(ptSeed, 100) < ptMonStats->aip4[ptGame->bDifficultyLevel])
		{
			AiUseSkillInMode(ptGame, hUnit, ptMonStats->Skmode[0], ptMonStats->Skill[0], hTarget, 0, 0);
			return;
		}
		if (SeedRoll(ptSeed, 100) < ptMonStats->aip2[ptGame->bDifficultyLevel])
		{
			AiWalkToTarget(ptGame, hUnit, hTarget, 0);
			return;
		}
		AiStand(ptGame, hUnit, 15);
		return;
	}
	AiStand(ptGame, hUnit, 15);
}

void __fastcall AiThinkWussie(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	UNIT *hPortal;
	UNIT *hPlayer;
	BOOL fClose;
	SCMDNPCACTIVE tMsg;
	D2SEED *ptSeed;

	hPortal = NULL;
	ptSeed = &hUnit->tSeed;
	if (A5Q2GetPortal(ptGame, hUnit, &hPortal))
	{
		if (hPortal && (A5Q2RowStarted(ptGame, hUnit) || (DWORD)AiThinkPointDistance(hUnit, UnitReadX(hPortal), UnitReadY(hPortal)) < 4))
		{
			A5Q2PrisonerSaved(ptGame, NULL, hUnit);
			PathClearSteps(hUnit->ptPath);
			EventRemoveByType(ptGame, hUnit, EVENT_RUN_AI, 0);
			DungeonRoomAddNode(UnitGetPathRoom(hUnit), UnitGetType(hUnit), UnitGetId(hUnit));
			UnitClearCollision(hUnit);
			UnitRoomRemoveUnit(hUnit);
			SUnitFree(ptGame, hUnit);
			return;
		}
		if (hPortal)
		{
			if (SeedRoll(ptSeed, 100) < 70)
			{
				AiWalkToTarget(ptGame, hUnit, hPortal, AIMOVE_ALL);
				return;
			}
			if (SeedRoll(ptSeed, 100) < 10)
			{
				AiStepAside(ptGame, hUnit, 4);
				return;
			}
			AiStand(ptGame, hUnit, 10);
			return;
		}
	}
	else
	{
		fClose = FALSE;
		hPlayer = AiFindNearPlayer(ptGame, hUnit, &fClose);
		if (UnitGetType(hPlayer) == UNIT_PLAYER)
		{
			if (A5Q2PrisonDoorDead(ptGame, hPlayer, hUnit))
			{
				A5Q2OpenPortal(ptGame, hPlayer, hUnit);
				if (hUnit->nTargetListNo == 11)
					TargetsAddToFurtherList(ptGame, hUnit, 0, 8);
			}
			else
			{
				A5Q2PrisonersSeen(ptGame, hPlayer, hUnit);
				if (SeedRoll(ptSeed, 1000) < 100)
				{
					tMsg.bCmd = 138;
					tMsg.bActive = 1;
					tMsg.dwUnitId = UnitGetId(hUnit);
#line 17450
					SCmdSendNpcActive(SUnitGetClient(hPlayer, D2_THIS_FILE, __LINE__), &tMsg);
				}
			}
		}
	}
	AiStand(ptGame, hUnit, 25);
}

static void __fastcall AiThinkNihlathakInit(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
}

void __fastcall AiThinkNihlathak(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	MONSTATS *ptMonStats;
	UNIT *hTarget;
	int nDist;
	BOOL fReach;
	void *hSkill;
	UNIT *hCorpse;
	AIFINDRECORD tFind;
	struct AIFINDCALM *ptCalm;
	D2SEED *ptSeed;

	ptMonStats = ptParms->ptMonStats;
	hTarget = ptParms->hTarget;
	fReach = ptParms->fTargetInReach;
	nDist = ptParms->nDist;
	ptSeed = &hUnit->tSeed;
	A5Q4NpcSeen(ptGame, hUnit);
	if (StatsGetState(hUnit, STATE_INFERNO))
		StatsUnitSetActiveStateBit(hUnit, STATE_INFERNO, FALSE);
	if (hTarget == NULL)
	{
		hSkill = SkillsFindByKeyAnyItem(hUnit, ptMonStats->Skill[0]);
		if (hSkill && MonsterTestPrevModeGetHit(hUnit))
		{
#line 17506
			AiUseSkillNearby(hUnit, ptMonStats->aip2[ptGame->bDifficultyLevel], SkillsGetNodeType(hSkill, D2_THIS_FILE, __LINE__), SkillsGetNodeMode(hSkill));
			return;
		}
		AiStand(ptGame, hUnit, 25);
		return;
	}
	hSkill = SkillsFindByKeyAnyItem(hUnit, ptMonStats->Skill[0]);
	if (hSkill && fReach && SeedRoll(ptSeed, 100) < ptMonStats->aip1[ptGame->bDifficultyLevel])
	{
#line 17519
		AiUseSkillNearby(hUnit, ptMonStats->aip2[ptGame->bDifficultyLevel], SkillsGetNodeType(hSkill, D2_THIS_FILE, __LINE__), SkillsGetNodeMode(hSkill));
		return;
	}
	if (nDist < ptMonStats->aip5[ptGame->bDifficultyLevel] && SeedRoll(ptSeed, 100) < 40 && AiWalkAway(ptGame, hUnit, hTarget, 5, TRUE))
		return;
	if (ptMonStats->Skill[2] > 0)
	{
		hSkill = SkillsFindByKeyAnyItem(hUnit, ptMonStats->Skill[2]);
		if (hSkill && SeedRoll(ptSeed, 100) < ptMonStats->aip3[ptGame->bDifficultyLevel])
		{
			hCorpse = SkillsFindCorpseNear(hUnit, hTarget, ptMonStats->Skill[2], SkillsCalcNodeLevel(hUnit, hSkill, 1));
			if (hCorpse && AiUseSkillInMode(ptGame, hUnit, ptMonStats->Skmode[2], ptMonStats->Skill[2], hCorpse, 0, 0))
				return;
		}
	}
	if (ptMonStats->Skill[3] > 0 && SkillsFindByKeyAnyItem(hUnit, ptMonStats->Skill[3]) && SeedRoll(ptSeed, 100) < 60 && nDist < 14)
	{
		AiUseSkillInMode(ptGame, hUnit, ptMonStats->Skmode[3], ptMonStats->Skill[3], hTarget, 0, 0);
		return;
	}
	if (ptMonStats->Skill[1] > 0 && SeedRoll(ptSeed, 100) < ptMonStats->aip4[ptGame->bDifficultyLevel] && MonsterHasSkill(hUnit, ptMonStats->Skill[1]))
	{
		ptCalm = (struct AIFINDCALM *)&tFind;
		ptCalm->nHurtMax = 0;
		ptCalm->nCalmMax = 625;
		ptCalm->nLife = 50;
		ptCalm->hHurt = NULL;
		ptCalm->hCalm = NULL;
		ptCalm->nCount = 0;
		AiFind(ptGame, hUnit, &tFind, AiMonFindMinionFn, 1);
		if (ptCalm->hCalm)
		{
			AiUseSkillInMode(ptGame, hUnit, ptMonStats->Skmode[1], ptMonStats->Skill[1], ptCalm->hCalm, 0, 0);
			return;
		}
		if (ptMonStats->Skill[4] > 0 && MonsterHasRoom(MonStatsCheckClass(528), UnitGetPathRoom(hUnit), UnitReadX(hUnit), UnitReadY(hUnit), FALSE))
		{
			ptParms->ptAi->nSpawnClass = MonsterResolvePopulationIndex(UnitGetPathRoom(hUnit), MonStatsCheckClass(453));
			AiUseSkillInMode(ptGame, hUnit, ptMonStats->Skmode[4], ptMonStats->Skill[4], hTarget, 0, 0);
			return;
		}
		AiStepAside(ptGame, hUnit, 6);
		return;
	}
	if (ptMonStats->Skill[3] > 0 && SkillsFindByKeyAnyItem(hUnit, ptMonStats->Skill[3]) && nDist < 14)
	{
		AiUseSkillInMode(ptGame, hUnit, ptMonStats->Skmode[3], ptMonStats->Skill[3], hTarget, 0, 0);
		return;
	}
	if (SeedRoll(ptSeed, 100) < 60)
		AiWalkToTargetPlain(ptGame, hUnit, hTarget);
	AiStand(ptGame, hUnit, 5);
}

void __fastcall AiThinkAncientStatue(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	if (A5Q5IsActivatable(ptGame) && !A5Q5GetPortals(ptGame) && !StatsGetState(hUnit, STATE_INVIS))
	{
		DungeonRoomSetHold(UnitGetPathRoom(hUnit), 0);
		AiUseSkillInMode(ptGame, hUnit, MONMODE_ATTACK1, SKILL_MINIONSPAWNER, NULL, UnitReadX(hUnit), UnitReadY(hUnit));
		return;
	}
	AiStand(ptGame, hUnit, 25);
}

static BOOL __fastcall AiThinkSameLevel(UNIT *hUnit, UNIT *hTarget)
{
#line 17653
	D2ASSERT(hUnit);
	D2ASSERT(hTarget);
	return DungeonRoomGetLevelId(UnitGetPathRoom(hUnit)) == DungeonRoomGetLevelId(UnitGetPathRoom(hTarget));
}

void __fastcall AiThinkKorlic(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	MONSTATS *ptMonStats;
	UNIT *hTarget;
	int nBest;
	int nCount;
	BOOL fReach;
	D2SEED *ptSeed;
	int nDist;
	BOOL fLeap;
	DWORD nX;
	DWORD nY;
	int nDX;
	int nDY;
	int nLength;
	int nDistance;
	MONMODECHANGE tReq;

	ptMonStats = ptParms->ptMonStats;
	ptSeed = &hUnit->tSeed;
	if (A5Q5NotActivatable(ptGame) || StatsGetState(hUnit, STATE_UNINTERRUPTABLE))
	{
		AiStand(ptGame, hUnit, 25);
		return;
	}
	hTarget = ptParms->hTarget;
	if (hTarget == NULL)
		hTarget = AiThinkFindFoe(ptGame, hUnit, &nBest, &nCount, NULL, AiThinkSameLevel);
	if (hTarget == NULL)
	{
		AiStand(ptGame, hUnit, 25);
		return;
	}
	fReach = UnitTestPositionClear(hUnit, hTarget, 0);
	nDist = UnitGetProximityMetric(hUnit, hTarget);
	fLeap = ptMonStats->Skill[0] > 0 && MonsterHasSkill(hUnit, ptMonStats->Skill[0]) && nDist < ptMonStats->aip1[ptGame->bDifficultyLevel] && ptMonStats->aip2[ptGame->bDifficultyLevel] > SeedRoll(ptSeed, 100);
	if (fLeap == FALSE)
	{
		if (fReach && SeedRoll(ptSeed, 100) < ptMonStats->aip3[ptGame->bDifficultyLevel])
		{
				if (SeedRoll(ptSeed, 2))
					AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hTarget);
				else
					AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK2, hTarget);
				return;
		}
		else if (fReach == FALSE)
		{
			AiWalkToTargetPlain(ptGame, hUnit, hTarget);
			AiThinkIn(ptGame, hUnit, 10);
		}
		else
			AiStand(ptGame, hUnit, 25);
		return;
	}
	nX = UnitReadX(hTarget);
	nY = UnitReadY(hTarget);
	nDX = nX - UnitReadX(hUnit);
	nDY = nY - UnitReadY(hUnit);
	nDistance = UnitUtilGetDistance(hUnit, nX, nY);
	nLength = nDistance ? nDistance : 1;
	nDX = ptMonStats->aip4[ptGame->bDifficultyLevel] * nDX / nLength;
	nDY = ptMonStats->aip4[ptGame->bDifficultyLevel] * nDY / nLength;
	MonsterModeInit(hUnit, ptMonStats->Skmode[0], &tReq);
	UnitSetSkillThirdCached(hUnit, SkillsFindByKeyAnyItem(hUnit, ptMonStats->Skill[0]));
	PathSetStopDistance(hUnit->ptPath, 1);
	tReq.bPathType = 100;
	tReq.nX = nDX + nX;
	tReq.nY = nDY + nY;
	MonsterModeSet(ptGame, &tReq, FALSE);
}

void __fastcall AiThinkMadawc(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	MONSTATS *ptMonStats;
	UNIT *hTarget;
	int nBest;
	int nCount;
	BOOL fReach;
	D2SEED *ptSeed;
	int nDist;
	int nSkill;
	SKILLSTXT *ptSkill;

	ptMonStats = ptParms->ptMonStats;
	ptSeed = &hUnit->tSeed;
	if (A5Q5NotActivatable(ptGame))
	{
		AiStand(ptGame, hUnit, 25);
		return;
	}
	hTarget = AiThinkFindFoe(ptGame, hUnit, &nBest, &nCount, NULL, AiThinkSameLevel);
	if (hTarget == NULL)
	{
		AiStand(ptGame, hUnit, 25);
		return;
	}
	fReach = UnitTestPositionClear(hUnit, hTarget, 0);
	nDist = UnitGetProximityMetric(hUnit, hTarget);
	if (fReach && SeedRoll(ptSeed, 100) < ptMonStats->aip4[ptGame->bDifficultyLevel] && AiWalkAway(ptGame, hUnit, hTarget, ptMonStats->aip5[ptGame->bDifficultyLevel], TRUE))
	{
		AiThinkIn(ptGame, hUnit, 25);
		return;
	}
	nSkill = ptMonStats->Skill[0];
	if (nSkill > 0)
	{
		ptSkill = SkillsGetRec(nSkill);
		if (ptSkill && !(ptSkill->aurastate > 0 && ptSkill->aurastate <= sgptDataTables->nNumStates && StatsGetState(hUnit, ptSkill->aurastate))
			&& !(ptSkill->auratargetstate > 0 && ptSkill->auratargetstate <= sgptDataTables->nNumStates && StatsGetState(hTarget, ptSkill->auratargetstate))
			&& SeedRoll(ptSeed, 100) < ptMonStats->aip3[ptGame->bDifficultyLevel] && AiUseSkillInMode(ptGame, hUnit, ptMonStats->Skmode[0], nSkill, NULL, 0, 0))
			return;
	}
	if (nDist < ptMonStats->aip1[ptGame->bDifficultyLevel] && SeedRoll(ptSeed, 100) < ptMonStats->aip2[ptGame->bDifficultyLevel] && AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hTarget))
		return;
	if (nDist >= ptMonStats->aip1[ptGame->bDifficultyLevel] && AiWalkToTargetStep(ptGame, hUnit, hTarget, (BYTE)(nDist - ptMonStats->aip1[ptGame->bDifficultyLevel])))
		return;
	AiStand(ptGame, hUnit, 10);
}

void __fastcall AiThinkTalic(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	MONSTATS *ptMonStats;
	UNIT *hTarget;
	int nBest;
	int nCount;
	BOOL fReach;
	int nDist;
	D2SEED *ptSeed;

	ptMonStats = ptParms->ptMonStats;
	ptSeed = &hUnit->tSeed;
	if (!A5Q5NotActivatable(ptGame))
	{
		hTarget = AiThinkFindFoe(ptGame, hUnit, &nBest, &nCount, NULL, AiThinkSameLevel);
		if (hTarget)
		{
			fReach = UnitTestPositionClear(hUnit, hTarget, 0);
			nDist = UnitGetProximityMetric(hUnit, hTarget);
			if (ptMonStats->Skill[0] > 0 && nDist < ptMonStats->aip1[ptGame->bDifficultyLevel] && SeedRoll(ptSeed, 100) < ptMonStats->aip2[ptGame->bDifficultyLevel] && MonsterHasSkill(hUnit, ptMonStats->Skill[0]))
			{
				AiUseSkill(ptGame, hUnit, ptMonStats->Skill[0], hTarget, 0, 0);
				return;
			}
			if (fReach)
			{
				if (SeedRoll(ptSeed, 100) < ptMonStats->aip3[ptGame->bDifficultyLevel])
				{
					if (SeedRoll(ptSeed, 2))
					{
						AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hTarget);
						return;
					}
					AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK2, hTarget);
					return;
				}
			}
			else
			{
				AiWalkToTargetPlain(ptGame, hUnit, hTarget);
				AiThinkIn(ptGame, hUnit, 10);
				return;
			}
		}
		AiStand(ptGame, hUnit, 25);
		return;
	}
	AiStand(ptGame, hUnit, 25);
}

void __fastcall AiThinkAncient(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	switch (UnitGetClass(hUnit))
	{
	case 540:
		AiThinkKorlic(ptGame, hUnit, ptParms);
		break;
	case 541:
		AiThinkMadawc(ptGame, hUnit, ptParms);
		break;
	case 542:
		AiThinkTalic(ptGame, hUnit, ptParms);
		break;
	}
}

__inline BOOL __fastcall AiThinkTestThroneFlag(AIPARMS *ptParms, DWORD dwFlag)
{
	return ptParms->ptAi->anParam[1] & dwFlag;
}

static void AiThinkSpawnWave(UNIT *hUnit, AIPARMS *ptParms, int nPreset);	/* FIT: static (extern before) only for the fold order of the link; its word has no witness */
static __inline void AiThinkSpawnWave(UNIT *hUnit, AIPARMS *ptParms, int nPreset)
{
	void *hSkill;
	GAME *ptGame;

#line 17963
	SkillsSetSkillLevel(hUnit, SKILL_BAAL_MONSTER_SPAWN, 1, 0, D2_THIS_FILE, __LINE__);
	hSkill = SkillsFindByKeyAnyItem(hUnit, 286);
	D2ASSERT(hSkill);
	SkillsSetNodeScratchC(hSkill, nPreset);
	ptGame = SUnitGetGame(hUnit);
	AiUseSkillInMode(ptGame, hUnit, MONMODE_SKILL3, SKILL_BAAL_MONSTER_SPAWN, NULL, UnitReadX(hUnit), UnitReadY(hUnit) + 13);
	ptParms->ptAi->anParam[0]++;
	ptParms->ptAi->anParam[2] = ptGame->nFrame + 100;
	AiThinkSetThroneFlag(ptParms, 2, TRUE);
	AiThinkSetThroneFlag(ptParms, 1, FALSE);
}

static __inline int AiThinkSuperUniqueRow(int nIndex)
{
	if (nIndex >= 0 && nIndex < NUM_SUPERUNIQUE_LOOKUPS)
		return sgptDataTables->pwSuperUniqueLookup[nIndex];
	return -1;
}

void __fastcall AiThinkBaalThrone(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	int nWave;
	AIFINDRECORD tFind;
	SUPERUNIQUESTXT *ptSuper;
	SKILLSTXT *ptSkill;
	int nClass;
	void *ptList;
	UNIT *hTarget;
	MONSTATS *ptMonStats;
	AIGENERAL *ptAi;

	ptMonStats = ptParms->ptMonStats;
	ptAi = ptParms->ptAi;
	if (ptMonStats == NULL)
	{
		AiStand(ptGame, hUnit, 10);
		return;
	}
	if (ptGame->nFrame < ptAi->anParam[2])
	{
		AiStand(ptGame, hUnit, ptGame->nFrame - ptAi->anParam[2]);
		return;
	}
	nWave = ptAi->anParam[0];
	tFind.tNearest.hUnit = NULL;
	tFind.tNearest.nMax = 64;
	tFind.tNearest.nCount = 0;
	tFind.tNearest.nDist = 64;
	AiFind(ptGame, hUnit, &tFind, NULL, 3);
	if (!tFind.tNearest.nCount)
	{
		if (!AiThinkTestThroneFlag(ptParms, 1))
		{
			if (nWave >= 0 && nWave < 5)
			{
				ptSuper = MonsterTblsGetSuperUnique(AiThinkSuperUniqueRow(sganThroneWaves[nWave]));
				if (ptSuper == NULL)
					return;
				nClass = ptSuper->Class;
				if (nClass < 0)
					return;
				SUnitMsgCmdA4(hUnit, nClass);
				switch (nClass)
				{
				case 62:
					SUnitMsgCmdA4(hUnit, 23);
					break;
				case 105:
					SUnitMsgCmdA4(hUnit, 381);
					break;
				}
			}
			AiUseSkillInMode(ptGame, hUnit, MONMODE_SKILL3, SKILL_BAAL_CORPSE_EXPLODE, hUnit, 0, 0);
			ptParms->ptAi->anParam[1] |= 1;
			ptParms->ptAi->anParam[2] = ptGame->nFrame + 250;
			SUnitSetEvent(hUnit, 16, NULL);
			return;
		}
		if (nWave >= 5)
		{
			MonsterChangeClass(ptGame, hUnit, 559, TRUE);
			AiThinkSet(ptGame, hUnit, MonsterReadAi(hUnit), 0);
			StatsUnitSetActiveStateBit(hUnit, STATE_CHANGECLASS, TRUE);
			ptList = StatsAllocList(ptGame->pMemPool, 0, 0, UnitGetType(hUnit), UnitGetId(hUnit));
			if (ptList)
			{
				StatsUnitLinkList(hUnit, ptList, TRUE);
				StatsSetListState(ptList, STATE_CHANGECLASS);
				StatsListSetValueB(ptList, STATS_SHORTPARAM1, 559, 0);
			}
			AiStand(ptGame, hUnit, 5);
			return;
		}
		AiThinkSpawnWave(hUnit, ptParms, MonsterTblsGetPresetId(2, AiThinkSuperUniqueRow(sganThroneWaves[nWave])));
		return;
	}
	hTarget = ptParms->hTarget;
	if (ptMonStats->Skill[0] > 0 && hTarget)
	{
		ptSkill = SkillsGetRec(ptMonStats->Skill[0]);
		if (ptSkill && !(ptSkill->aurastate >= 0 && ptSkill->aurastate < sgptDataTables->nNumStates && StatsGetState(hUnit, ptSkill->aurastate))
			&& !(ptSkill->auratargetstate >= 0 && ptSkill->auratargetstate < sgptDataTables->nNumStates && StatsGetState(hTarget, ptSkill->auratargetstate))
			&& SeedRoll(&hUnit->tSeed, 100) < ptMonStats->aip1[ptGame->bDifficultyLevel])
		{
			AiUseSkillInMode(ptGame, hUnit, ptMonStats->Skmode[0], ptMonStats->Skill[0], hTarget, 0, 0);
			return;
		}
	}
	AiStand(ptGame, hUnit, 10);
}

void __fastcall AiThinkSetThroneFlag(AIPARMS *ptParms, DWORD dwFlag, BOOL fSet)
{
	if (fSet)
		ptParms->ptAi->anParam[1] |= dwFlag;
	else
		ptParms->ptAi->anParam[1] &= ~dwFlag;
}

UNIT *__fastcall AiFindChamberPortal(GAME *ptGame, UNIT *hUnit, UNIT *hCandidate, AIFINDRECORD *ptFind)
{
	if (UnitGetType(hCandidate) != UNIT_OBJECT || UnitGetClass(hCandidate) != 563)
		return NULL;
	if (UnitGetProximityMetric(hCandidate, hUnit) > ptFind->tUnit.nDist)
		return NULL;
	return hCandidate;
}

void __fastcall AiThinkBaalToStairs(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	MONSTATS *ptMonStats;
	AIFINDRECORD tFind;
	UNIT *hFound;

	ptMonStats = ptParms->ptMonStats;
	tFind.tUnit.hUnit = NULL;
	tFind.tUnit.nDist = 25;
	hFound = AiFind(ptGame, hUnit, &tFind, AiFindChamberPortal, 1);
	if (hFound)
	{
		if (UnitGetProximityMetric(hUnit, hFound) < ptMonStats->aip1[ptGame->bDifficultyLevel])
		{
			A5Q6OpenChamber(ptGame);
			StatsUnitSetActiveStateBit(hUnit, STATE_INVIS, TRUE);
			PathClearSteps(hUnit->ptPath);
			EventRemoveByType(ptGame, hUnit, EVENT_RUN_AI, 0);
			DungeonRoomAddNode(UnitGetPathRoom(hUnit), UnitGetType(hUnit), UnitGetId(hUnit));
			UnitClearCollision(hUnit);
			UnitRoomRemoveUnit(hUnit);
			SUnitFree(ptGame, hUnit);
			return;
		}
		AiSetVelocity(hUnit, 1, 0, 0);
		AiWalkToTargetPlain(ptGame, hUnit, hFound);
		return;
	}
	AiStand(ptGame, hUnit, 25);
}

void __fastcall AiThinkBaalTaunt(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	UNIT *hTarget;
	int nDist;
	MONSTATS *ptMonStats;
	BOOL fNeutral;
	DWORD dwMode;
	BOOL fCast;

	hTarget = ptParms->hTarget;
	nDist = ptParms->nDist;
	ptMonStats = ptParms->ptMonStats;
	if (hTarget == NULL)
	{
		AiStand(ptGame, hUnit, 25);
		return;
	}
	dwMode = UnitGetMode(hTarget);
	fNeutral = FALSE;
	switch (UnitGetType(hTarget))
	{
	case UNIT_PLAYER:
		fNeutral = dwMode == PLRMODE_NEUTRAL;
		break;
	case UNIT_MONSTER:
		fNeutral = dwMode == MONMODE_NEUTRAL;
		break;
	}
	fCast = FALSE;
	if (fNeutral)
	{
		ptParms->ptAi->anParam[0]++;
		fCast = ptParms->ptAi->anParam[0] > ptMonStats->aip2[ptGame->bDifficultyLevel];
	}
	if (fNeutral == FALSE || fCast)
	{
		ptParms->ptAi->anParam[0] = 0;
		if (fCast)
		{
			AiUseSkillInMode(ptGame, hUnit, MONMODE_ATTACK1, SKILL_BAAL_TAUNT, hTarget, 0, 0);
			return;
		}
	}
	if ((nDist <= ptMonStats->aip3[ptGame->bDifficultyLevel] || !SUnitMoveToRoom(ptGame, hUnit, UnitGetPathRoom(hTarget), UnitReadX(hTarget), UnitReadY(hTarget), FALSE, FALSE)) && nDist > ptMonStats->aip1[ptGame->bDifficultyLevel])
	{
		AiWalkToTargetPlain(ptGame, hUnit, hTarget);
		return;
	}
	AiStand(ptGame, hUnit, 25);
}

void __fastcall AiThinkBaalTentacle(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	UNIT *hOwner;
	UNIT *hTarget;
	AIGENERAL *ptAi;
	BOOL fReach;
	MONSTATS *ptMonStats;
	int nRange;
	D2SEED *ptSeed;
	int nFrames;

	hOwner = SUnitGetOwner(ptGame, hUnit);
	if (hOwner == NULL || SUnitIsDead(hOwner))
	{
		SUnitDmgKill(ptGame, hUnit, NULL, TRUE);
		return;
	}
	hTarget = ptParms->hTarget;
	ptAi = ptParms->ptAi;
	ptMonStats = ptParms->ptMonStats;
	fReach = ptParms->fTargetInReach;
	ptSeed = &hUnit->tSeed;
	if (!ptAi->anParam[2])
	{
		nRange = ptMonStats->aip3[ptGame->bDifficultyLevel];
		nFrames = 25 * (SeedRoll(ptSeed, nRange) + nRange);
		ptParms->ptAi->anParam[2] = ptGame->nFrame + nFrames;
	}
	if (ptGame->nFrame > ptParms->ptAi->anParam[2])
	{
		SUnitDmgKill(ptGame, hUnit, NULL, TRUE);
		return;
	}
	if (fReach && SeedRoll(ptSeed, 100) < ptMonStats->aip1[ptGame->bDifficultyLevel])
	{
		AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hTarget);
		return;
	}
	AiStand(ptGame, hUnit, ptMonStats->aip2[ptGame->bDifficultyLevel]);
}

void __fastcall AiThinkBaalMinion(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	MONSTATS *ptMonStats;
	UNIT *hTarget;
	D2SEED *ptSeed;

	ptMonStats = ptParms->ptMonStats;
	hTarget = ptParms->hTarget;
	ptSeed = &hUnit->tSeed;
	if (hTarget && ptParms->fTargetInReach)
	{
		if (SeedRoll(ptSeed, 100) < ptMonStats->aip1[ptGame->bDifficultyLevel])
		{
			if (ptMonStats->Skill[0] >= 0 && SeedRoll(ptSeed, 100) < ptMonStats->aip3[ptGame->bDifficultyLevel])
				AiUseSkillInMode(ptGame, hUnit, ptMonStats->Skmode[0], ptMonStats->Skill[0], hTarget, 0, 0);
			else
				AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hTarget);
		}
		else
			AiStand(ptGame, hUnit, ptMonStats->aip3[ptGame->bDifficultyLevel]);
	}
	else if (SeedRoll(ptSeed, 100) < ptMonStats->aip2[ptGame->bDifficultyLevel])
		AiWalkToTargetPlain(ptGame, hUnit, hTarget);
	AiThinkIn(ptGame, hUnit, ptMonStats->aip4[ptGame->bDifficultyLevel]);
}

UNIT *__fastcall AiFindEMonstTarget(GAME *ptGame, UNIT *hUnit, UNIT *hCandidate, AIFINDRECORD *ptFind)
{
	DWORD dwDist;

	if (!SkillsEMonstValidTarget(hUnit, hCandidate))
		return NULL;
	dwDist = AiThinkDistance(hUnit, hCandidate);
	if (dwDist > 25)
		return NULL;
	return hCandidate;
}

void __fastcall AiThinkPutridDefiler(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	UNIT *hTarget;
	MONSTATS *ptMonStats;
	int nDist;
	AIFINDRECORD tFind;
	UNIT *hFound;

	hTarget = ptParms->hTarget;
	ptMonStats = ptParms->ptMonStats;
	nDist = ptParms->nDist;
	if (hTarget && ptParms->fTargetInReach)
	{
		AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hTarget);
		return;
	}
	tFind.tUnit.hUnit = NULL;
	tFind.tUnit.nDist = 25;
	hFound = AiFind(ptGame, hUnit, &tFind, AiFindEMonstTarget, 1);
	if (hFound)
	{
		if (UnitTestPositionClear(hUnit, hFound, 0))
		{
			AiUseSkillInMode(ptGame, hUnit, MONMODE_SKILL1, SKILL_IMPREGNATE, hFound, 0, 0);
			return;
		}
		AiWalkToTargetPlain(ptGame, hUnit, hFound);
		return;
	}
	if (nDist < ptMonStats->aip1[ptGame->bDifficultyLevel])
	{
		AiWalkAway(ptGame, hUnit, hTarget, ptMonStats->aip2[ptGame->bDifficultyLevel], FALSE);
		return;
	}
	AiStand(ptGame, hUnit, 25);
}

int __fastcall AiGetKind(AIGENERAL *ptAi)
{
	return ptAi->nThinkKind;
}

void __fastcall AiSetParams(AIGENERAL *ptAi, int nParam0, int nParam1, int nParam2)
{
	if (ptAi == NULL)
		return;
	if (nParam0 != AIPARAM_KEEP)
		ptAi->anParam[0] = nParam0;
	if (nParam1 != AIPARAM_KEEP)
		ptAi->anParam[1] = nParam1;
	if (nParam2 != AIPARAM_KEEP)
		ptAi->anParam[2] = nParam2;
}

__inline BOOL __fastcall AiThinkKindApplies(UNIT *hUnit, MONSTATS *ptMonStats, int nKind, BOOL bUnique)
{
	if (nKind == 0)
		return TRUE;
	if (nKind != 10 && nKind != 11 && nKind != 12)
		return TRUE;
	if (bUnique && MonsterUniqueTestFlags(hUnit, MONUNIQUE_SUPER))
		return FALSE;
	return UnitTestMonsterCombinedFlag(UnitGetClass(hUnit));
}

__inline const AITHINKROW *__fastcall AiThinkGetRow(UNIT *hUnit, int nKind)
{
	MONSTATS *ptMonStats;
	short nAi;

	ptMonStats = MonsterReadStats(hUnit);
	if (nKind != 0)
	{
		if (nKind == 10 || nKind == 11 || nKind == 12)
		{
			if (!UnitTestMonsterCombinedFlag(UnitGetClass(hUnit)))
				goto plain;
		}
		return &sgatAiThinkSpecials[nKind];
	}
plain:
	nAi = ptMonStats->AI;
	if (nAi >= 0 && nAi < sizeof(sgatAiThinks) / sizeof(sgatAiThinks[0]))
		return &sgatAiThinks[nAi];
	return &sgatAiThinks[0];
}

void __fastcall AiThinkSet(GAME *ptGame, UNIT *hUnit, AIGENERAL *ptAi, int nKind)
{
	const AITHINKROW *ptAiThink;
	PFNAITHINK pfnFunction;
	int nClass;

#line 18694
	D2WARN(! StatsGetState (hUnit, UNIT_STATE_UNINTERRUPTABLE));
	if (ptGame == NULL || hUnit == NULL || ptAi == NULL || nKind >= AITHINK_SPECIALS || UnitGetType(hUnit) != UNIT_MONSTER)
		return;
	nClass = UnitGetClass(hUnit);
	if (nClass >= sgptDataTables->nMonsterStats)
		nKind = 1;
	if (ptAi->pfnAi)
	{
		ptAiThink = AiThinkGetRow(hUnit, ptAi->nThinkKind);
		if (ptAi->pfnAi == ptAiThink->pfnThink && ptAiThink->pfnThinkOut)
		{
			ptAi->nThinkKind = nKind;
			ptAi->pfnAi = ptAiThink->pfnThinkOut;
			return;
		}
	}
	memset(ptAi->anParam, 0, sizeof(ptAi->anParam));
	AiClearCommands(ptGame, hUnit);
	ptAiThink = AiThinkGetRow(hUnit, nKind);
	if (ptAiThink == NULL)
		return;
	if (ptAiThink->pfnThinkInit)
	{
		AIPARMS tAiParms;

		memset(&tAiParms, 0, sizeof(tAiParms));
		tAiParms.ptAi = ptAi;
		tAiParms.ptMonStats = MonStatsGetRec(nClass);
		tAiParms.ptMonStats2 = MonStats2GetRec(nClass);
		if (tAiParms.ptMonStats == NULL || tAiParms.ptMonStats2 == NULL)
			return;
		ptAiThink->pfnThinkInit(ptGame, hUnit, &tAiParms);
	}
	pfnFunction = ptAiThink->pfnThink;
	if (pfnFunction == NULL)
		pfnFunction = AiThinkWait;
	ptAi->nThinkKind = nKind;
	ptAi->pfnAi = pfnFunction;
#line 18770
	D2ASSERTCODE(pfnFunction);
}

extern BOOL AiThinkOpenDoor(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
__inline BOOL AiThinkOpenDoor(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	AIFINDRECORD tFind;
	UNIT *hDoor;
	OBJECTSTXT *ptObject;

	if (ptParms->ptMonStats->abFlags[MONSTATS_FLAG_opendoors >> 3] & gdwBitMasks[MONSTATS_FLAG_opendoors & 7])
	{
		if (PathGetLineOfSight(hUnit->ptPath) & 2048)
		{
			tFind.tUnit.hUnit = NULL;
			tFind.tUnit.nDist = 9;
			AiFind(ptGame, hUnit, &tFind, NULL, 8);
			hDoor = tFind.tUnit.hUnit;
			if (hDoor == NULL)
				return FALSE;
			ptObject = ObjTblsGetObject(UnitGetClass(hDoor));
			if (ptObject->MonsterOK)
			{
				ObjectModeOperateInRange(ptGame, hUnit, 2, UnitGetId(hDoor));
				AiStand(ptGame, hUnit, 5);
				return TRUE;
			}
		}
	}
	return FALSE;
}

extern BOOL AiThinkLookForTarget(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
__inline BOOL AiThinkLookForTarget(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	const AITHINKROW *ptAiThink;
	UNIT *hTarget;

	ptAiThink = AiThinkGetRow(hUnit, ptParms->ptAi->nThinkKind);
	switch (ptAiThink->nTarget)
	{
	case 0:
		return FALSE;
	case 1:
		hTarget = AiIdleByParam(ptGame, hUnit, ptParms->ptAi, &ptParms->nDist, (DWORD *)&ptParms->fTargetInReach);
		ptParms->hTarget = hTarget;
		if (hTarget == NULL)
			return TRUE;
		return FALSE;
	case 2:
		hTarget = AiFindTarget(ptGame, hUnit, ptParms->ptAi, &ptParms->nDist, (DWORD *)&ptParms->fTargetInReach);
		ptParms->hTarget = hTarget;
		return FALSE;
	case 4:
		hTarget = AiIdle(ptGame, hUnit, ptParms->ptAi, &ptParms->nDist, (DWORD *)&ptParms->fTargetInReach);
		ptParms->hTarget = hTarget;
		if (hTarget == NULL)
			return TRUE;
		return FALSE;
	case 5:
		hTarget = AiIdle(ptGame, hUnit, ptParms->ptAi, &ptParms->nDist, (DWORD *)&ptParms->fTargetInReach);
		ptParms->hTarget = hTarget;
		return FALSE;
	}
	return TRUE;
}

__inline MONSTATS *AiUnitMonStats(UNIT *hUnit)
{
	return MonStatsGetRec(UnitGetClass(hUnit));
}

__inline MONSTATS2TXT *AiUnitMonStats2(UNIT *hUnit)
{
	return MonStats2GetRec(UnitGetClass(hUnit));
}

void __fastcall AiThinkProcess(GAME *ptGame, UNIT *hUnit, DWORD dwArg1, DWORD dwArg2)
{
	AIPARMS tAiParms;

	memset(&tAiParms, 0, sizeof(tAiParms));
	tAiParms.ptAi = MonsterReadAi(hUnit);
	tAiParms.ptMonStats = AiUnitMonStats(hUnit);
	tAiParms.ptMonStats2 = AiUnitMonStats2(hUnit);
	if (tAiParms.ptMonStats == NULL || tAiParms.ptMonStats2 == NULL)
		return;
	if (AiThinkPreempt(ptGame, hUnit, &tAiParms))
		return;
	if (AiThinkLookForTarget(ptGame, hUnit, &tAiParms))
		return;
	if (AiThinkReact(ptGame, hUnit, &tAiParms))
		return;
#line 19198
	D2ASSERTCODE(tAiParms.ptAi->pfnAi);
	tAiParms.ptAi->pfnAi(ptGame, hUnit, &tAiParms);
}

BOOL __fastcall AiThinkMindOwner(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	AIGENERAL *ptAi;
	UNIT *hRef;
	int nDist;

	ptAi = ptParms->ptAi;
	if (ptAi->dwRefUnitId == -1)
		return FALSE;
	if (!MonStats2ReadMode(UnitGetClass(hUnit), MONSTATS2TXT_FLAG_mWL))
		goto forget;
	hRef = SUnitFind(ptGame, ptAi->dwRefUnitType, ptAi->dwRefUnitId);
	if (hRef == NULL || SUnitIsDead(hRef))
		goto forget;
	nDist = AiThinkDistance(hUnit, hRef);
	if (nDist <= 1 && ptAi->dwRefUnitType == UNIT_PLAYER)
	{
		if (AiWalkAway(ptGame, hUnit, hRef, 19, TRUE))
			return TRUE;
		AiWalkAround(ptGame, hUnit, hRef, 19);
		return TRUE;
	}
	else
	{
		if (nDist <= 20)
			return FALSE;
		AiSetVelocity(hUnit, 7, 0, 40);
	}
	AiWalkAround(ptGame, hUnit, hRef, 19);
	return TRUE;
forget:
	ptAi->dwRefUnitId = (DWORD)-1;
	return FALSE;
}

static __inline BOOL AiThinkPreempt(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	BOOL fBusy;

	fBusy = StatsGetState(hUnit, 21);
	if (fBusy)
	{
		AiStand(ptGame, hUnit, 3);
		return TRUE;
	}
	if (AiThinkOpenDoor(ptGame, hUnit, ptParms))
		return TRUE;
	if (AiThinkMindOwner(ptGame, hUnit, ptParms))
		return TRUE;
	return FALSE;
}

extern BOOL AiThinkGreet(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
__inline BOOL AiThinkGreet(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	BOOL bBoss;
	BOOL fTest;

	fTest = MonsterUniqueTestFlags(hUnit, MONUNIQUE_UNIQUE);
	if (fTest == FALSE)
	{
		fTest = MonsterRegionUnitIsBoss(0, hUnit);
		if (fTest == FALSE)
		{
			bBoss = FALSE;
			goto near_player;
		}
	}
	bBoss = TRUE;
near_player:
	if ((MonStatsCheckClass(UnitGetClass(hUnit)) == 250 || bBoss) && (DWORD)ptParms->nDist < 20 && ptParms->hTarget && UnitGetType(ptParms->hTarget) == UNIT_PLAYER)
	{
		fTest = AiRecordTestFlags(ptParms->ptAi, 16);
		if (fTest == FALSE)
		{
			SUnitSetEvent(hUnit, 16, NULL);
			AiRecordSetFlags(ptParms->ptAi, 16, TRUE);
			AiStand(ptGame, hUnit, 20);
			return TRUE;
		}
	}
	return FALSE;
}

static BOOL AiThinkTeleport(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);	/* FIT: static (extern before) only for the fold order of the link; its word has no witness */
static __inline BOOL AiThinkTeleport(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	BOOL fTest;
	int nBase;
	int nRoll;
	int nClass;
	BOOL bMelee;
	int nLife;
	int nSpawnX;
	int nSpawnY;
	int nHeal;
	int nHp;
	int nMax;
	GAMEROOM *hRoom;
	GAMEROOM *hSpawn;
	DRLGLOGICNODE *ptArea;

	fTest = SUnitIsDead(hUnit);
	if (fTest)
		return FALSE;
	fTest = AiRecordTestFlags(ptParms->ptAi, AIFLAG_20);
	if (fTest == FALSE)
		return FALSE;
	nRoll = SeedStep(&hUnit->tSeed) % 100;
	if (nRoll >= 40)
		return FALSE;
	nBase = MonsterGetClassBase(hUnit);
	nClass = MonStatsCheckClass(nBase);
	bMelee = MonStatsReadFlag(UnitGetClass(hUnit), MONSTATS_FLAG_isMelee);
	if (nClass == 10 || nClass == 345 || nClass == 557)
		bMelee = TRUE;
	nLife = UnitCalcLifePercent(hUnit);
	if (nLife >= 30)
	{
		if (bMelee)
			return FALSE;
		if ((DWORD)ptParms->nDist >= 10)
			return FALSE;
	}
	if (SeedRoll(&hUnit->tSeed, 100) < 15)
	{
		hRoom = UnitGetPathRoom(hUnit);
		ptArea = DungeonRoomGetLogicNode(hRoom, UnitReadX(hUnit), UnitReadY(hUnit));
		if (MonsterFindSpawnPoint(ptGame, hRoom, ptArea, nClass, &nSpawnX, &nSpawnY, FALSE))
		{
			hSpawn = RoomFindAt(hRoom, nSpawnX, nSpawnY);
			if (hSpawn && !DungeonRoomIsTown(hSpawn))
			{
				if (nLife < 30 && SeedRoll(&hUnit->tSeed, 100) < 25 && !StatsGetState(hUnit, STATE_PREVENTHEAL))
				{
					nHeal = StatsUnitGetValue(hUnit, STATS_LEVEL, 0) << 8;
					nHp = StatsUnitGetValue(hUnit, STATS_HITPOINTS, 0);
					nMax = StatsUnitCalcMaxHp(hUnit);
					if (nHp + nHeal > nMax)
						nHeal = nMax - nHp;
					StatsUnitAddValue(hUnit, STATS_HITPOINTS, nHeal, 0);
				}
				AiUseSkillInMode(ptGame, hUnit, MONMODE_ATTACK1, SKILL_MONTELEPORT, NULL, nSpawnX, nSpawnY);
				return TRUE;
			}
		}
	}
	return FALSE;
}

__inline BOOL __fastcall AiThinkReact(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	GAMEROOM *hRoom;
	int nWalk;
	UNIT *hTarget;
	AIFINDRECORD tFind;

	if (ptParms->hTarget == NULL)
		return FALSE;
	if (AiThinkGreet(ptGame, hUnit, ptParms))
		return TRUE;
	if (AiThinkTeleport(ptGame, hUnit, ptParms))
		return TRUE;
	if (!MonStatsReadFlag(UnitGetClass(hUnit), MONSTATS_FLAG_isMelee) || !MonStats2ReadMode(UnitGetClass(hUnit), MONSTATS2TXT_FLAG_mWL))
		return FALSE;
	hRoom = UnitGetPathRoom(hUnit);
	if (hRoom == NULL)
		return FALSE;
	nWalk = (LvlTblsGetLevelData(DungeonRoomGetLevelId(hRoom)))->MonSpcWalk;
	if (nWalk <= 0 || ptParms->nDist <= (DWORD)nWalk)
		return FALSE;
	hTarget = ptParms->hTarget;
	if (AiThinkSees(hUnit, hTarget))
		return FALSE;
	tFind.tExcl.hUnit = NULL;
	tFind.tExcl.nDist = 2147483647;
	tFind.tExcl.hExclude = hTarget;
	AiFind(ptGame, hUnit, &tFind, NULL, 11);
	if (tFind.tExcl.hUnit == NULL)
	{
		AiStepAside(ptGame, hUnit, 4);
		return TRUE;
	}
	ptParms->hTarget = tFind.tExcl.hUnit;
	ptParms->nDist = tFind.tExcl.nDist;
	return FALSE;
}

UNIT *__fastcall AiThinkFindFoe(GAME *ptGame, UNIT *hUnit, int *pnBest, int *pnCount, AICOMMAND *ptCommand, PFNAICULL pfnCull);

BOOL __fastcall AiThinkIsLeader(UNIT *hUnit, UNIT *hLeader);

static BOOL __fastcall AiThinkSameLevel(UNIT *hUnit, UNIT *hTarget);

UNIT *__fastcall AiFindChamberPortal(GAME *ptGame, UNIT *hUnit, UNIT *hCandidate, AIFINDRECORD *ptFind);
UNIT *__fastcall AiFindEMonstTarget(GAME *ptGame, UNIT *hUnit, UNIT *hCandidate, AIFINDRECORD *ptFind);
