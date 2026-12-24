#ifndef D2RE_D2GAME_SKILLAMA_H
#define D2RE_D2GAME_SKILLAMA_H

#include "../D2game.h"

typedef BOOL(__fastcall *PFNSKILLFN)(GAME *ptGame, UNIT *hUnit, int nLevel);

#define SKILLCHART_NOMISSILE 65535

struct SKILLCHART
{
	PFNSKILLFN pfnStart;
	PFNSKILLFN pfnUse;
	int nMissile;
};
typedef struct SKILLCHART SKILLCHART;

BOOL __fastcall SkillsAmaBowStart(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsAmaJabStart(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsAmaElemStrikeStart(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsAmaImpaleStart(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsAmaStrafeStart(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsAmaFendStart(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsAmaLightningStrikeStart(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsAmaMultiHitStart(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsAmaAreaState(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsAmaJab(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsAmaMultipleShot(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsAmaGuidedArrow(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsAmaChargedStrike(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsAmaStrafe(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsAmaMultiHit(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsAmaLightningStrike(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsAmaDopplezon(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsAmaValkyrie(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel);
static void __fastcall SkillsStrafeModify(UNIT *hMissile, DWORD dwPercent);

__inline BOOL __fastcall SkillsInnerSight(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	return SkillsAmaAreaState(ptGame, hUnit, 8, nLevel);
}

__inline BOOL __fastcall SkillsSlowMissiles(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	return SkillsAmaAreaState(ptGame, hUnit, 17, nLevel);
}

#endif
