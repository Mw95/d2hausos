#define D2_THIS_FILE "C:\\Projects\\Diablo2\\Source\\D2Common\\DATATBLS\\Arena.cpp"
#include "../D2Common.h"
#include "../D2CommonFog.h"
#include "../D2CommonExt.h"
#include "D2Macros.h"
#include "DataTbls.h"
#include <stddef.h>

DWORD __fastcall ArenaGetZero(void)
{
	return 0;
}

typedef int CHARTEMPLATELEVELS[64];

static CHARTEMPLATELEVELS sgnCharTemplateLevel = { 0 };
static PTCHARTEMPLATETXT sgptCharTemplates = NULL;
static int sgnCharTemplates = 0;

static PTARENATXT sgptArenaTxt = NULL;

#define NUM_ARENA_TYPES 1

void __fastcall ArenaLoadArena(HD2ARCHIVE hArchive)
{
	EXCELCOLDESC tDesc[] =
	{
		{ "Suicide", EXCEL_TYPE_DWORD, 0, offsetof(ARENATXT, Suicide), NULL },
		{ "PlayerKill", EXCEL_TYPE_DWORD, 0, offsetof(ARENATXT, PlayerKill), NULL },
		{ "PlayerKillPercent", EXCEL_TYPE_DWORD, 0, offsetof(ARENATXT, PlayerKillPercent), NULL },
		{ "MonsterKill", EXCEL_TYPE_DWORD, 0, offsetof(ARENATXT, MonsterKill), NULL },
		{ "PlayerDeath", EXCEL_TYPE_DWORD, 0, offsetof(ARENATXT, PlayerDeath), NULL },
		{ "PlayerDeathPercent", EXCEL_TYPE_DWORD, 0, offsetof(ARENATXT, PlayerDeathPercent), NULL },
		{ "MonsterDeath", EXCEL_TYPE_DWORD, 0, offsetof(ARENATXT, MonsterDeath), NULL },
		{ "end", EXCEL_TYPE_END, 0, 0, NULL },
	};

	sgptArenaTxt = (PTARENATXT)DataTblsAllocAndTokenize(hArchive, "arena", tDesc, NULL, sizeof(ARENATXT));
}

PTARENATXT __fastcall ArenaGetArena(int nArenaType)
{
#line 63
	D2ASSERT(nArenaType < NUM_ARENA_TYPES);
	return &sgptArenaTxt[nArenaType];
}

void __fastcall ArenaFreeArena(void)
{
	DataTblsFreeBlock(sgptArenaTxt);
	sgptArenaTxt = NULL;
}

void __fastcall ArenaLoadCharTemplate(HD2ARCHIVE hArchive)
{
	EXCELCOLDESC tDesc[] =
	{
		{ "Name", EXCEL_TYPE_STRING, 29, offsetof(CHARTEMPLATETXT, Name), NULL },
		{ "class", EXCEL_TYPE_CODETOBYTE, 0, offsetof(CHARTEMPLATETXT, nClassId), &sgtDataTables.ptPlayerClassIndex },
		{ "act", EXCEL_TYPE_BYTE, 0, offsetof(CHARTEMPLATETXT, act), NULL },
		{ "level", EXCEL_TYPE_BYTE, 0, offsetof(CHARTEMPLATETXT, level), NULL },
		{ "str", EXCEL_TYPE_BYTE, 0, offsetof(CHARTEMPLATETXT, str), NULL },
		{ "dex", EXCEL_TYPE_BYTE, 0, offsetof(CHARTEMPLATETXT, dex), NULL },
		{ "vit", EXCEL_TYPE_BYTE, 0, offsetof(CHARTEMPLATETXT, vit), NULL },
		{ "int", EXCEL_TYPE_BYTE, 0, offsetof(CHARTEMPLATETXT, Int), NULL },
		{ "Hitpoints", EXCEL_TYPE_BYTE, 0, offsetof(CHARTEMPLATETXT, Hitpoints), NULL },
		{ "Mana", EXCEL_TYPE_BYTE, 0, offsetof(CHARTEMPLATETXT, Mana), NULL },
		{ "ManaRegenBonus", EXCEL_TYPE_BYTE, 0, offsetof(CHARTEMPLATETXT, ManaRegenBonus), NULL },
		{ "Velocity", EXCEL_TYPE_BYTE, 0, offsetof(CHARTEMPLATETXT, Velocity), NULL },
		{ "AttackRate", EXCEL_TYPE_BYTE, 0, offsetof(CHARTEMPLATETXT, AttackRate), NULL },
		{ "OtherRate", EXCEL_TYPE_BYTE, 0, offsetof(CHARTEMPLATETXT, OtherRate), NULL },
		{ "RightSkill", EXCEL_TYPE_DWORD, 0, offsetof(CHARTEMPLATETXT, RightSkill), NULL },
		{ "Skill1", EXCEL_TYPE_DWORD, 0, offsetof(CHARTEMPLATETXT, Skill[0]), NULL },
		{ "SkillLevel1", EXCEL_TYPE_DWORD, 0, offsetof(CHARTEMPLATETXT, SkillLevel[0]), NULL },
		{ "Skill2", EXCEL_TYPE_DWORD, 0, offsetof(CHARTEMPLATETXT, Skill[1]), NULL },
		{ "SkillLevel2", EXCEL_TYPE_DWORD, 0, offsetof(CHARTEMPLATETXT, SkillLevel[1]), NULL },
		{ "Skill3", EXCEL_TYPE_DWORD, 0, offsetof(CHARTEMPLATETXT, Skill[2]), NULL },
		{ "SkillLevel3", EXCEL_TYPE_DWORD, 0, offsetof(CHARTEMPLATETXT, SkillLevel[2]), NULL },
		{ "Skill4", EXCEL_TYPE_DWORD, 0, offsetof(CHARTEMPLATETXT, Skill[3]), NULL },
		{ "SkillLevel4", EXCEL_TYPE_DWORD, 0, offsetof(CHARTEMPLATETXT, SkillLevel[3]), NULL },
		{ "Skill5", EXCEL_TYPE_DWORD, 0, offsetof(CHARTEMPLATETXT, Skill[4]), NULL },
		{ "SkillLevel5", EXCEL_TYPE_DWORD, 0, offsetof(CHARTEMPLATETXT, SkillLevel[4]), NULL },
		{ "Skill6", EXCEL_TYPE_DWORD, 0, offsetof(CHARTEMPLATETXT, Skill[5]), NULL },
		{ "SkillLevel6", EXCEL_TYPE_DWORD, 0, offsetof(CHARTEMPLATETXT, SkillLevel[5]), NULL },
		{ "Skill7", EXCEL_TYPE_DWORD, 0, offsetof(CHARTEMPLATETXT, Skill[6]), NULL },
		{ "SkillLevel7", EXCEL_TYPE_DWORD, 0, offsetof(CHARTEMPLATETXT, SkillLevel[6]), NULL },
		{ "Skill8", EXCEL_TYPE_DWORD, 0, offsetof(CHARTEMPLATETXT, Skill[7]), NULL },
		{ "SkillLevel8", EXCEL_TYPE_DWORD, 0, offsetof(CHARTEMPLATETXT, SkillLevel[7]), NULL },
		{ "Skill9", EXCEL_TYPE_DWORD, 0, offsetof(CHARTEMPLATETXT, Skill[8]), NULL },
		{ "SkillLevel9", EXCEL_TYPE_DWORD, 0, offsetof(CHARTEMPLATETXT, SkillLevel[8]), NULL },
		{ "item1", EXCEL_TYPE_CODE, 0, offsetof(CHARTEMPLATETXT, item1), NULL },
		{ "item1loc", EXCEL_TYPE_BYTE, 0, offsetof(CHARTEMPLATETXT, item1loc), NULL },
		{ "item1count", EXCEL_TYPE_BYTE, 0, offsetof(CHARTEMPLATETXT, item1count), NULL },
		{ "item2", EXCEL_TYPE_CODE, 0, offsetof(CHARTEMPLATETXT, item2), NULL },
		{ "item2loc", EXCEL_TYPE_BYTE, 0, offsetof(CHARTEMPLATETXT, item2loc), NULL },
		{ "item2count", EXCEL_TYPE_BYTE, 0, offsetof(CHARTEMPLATETXT, item2count), NULL },
		{ "item3", EXCEL_TYPE_CODE, 0, offsetof(CHARTEMPLATETXT, item3), NULL },
		{ "item3loc", EXCEL_TYPE_BYTE, 0, offsetof(CHARTEMPLATETXT, item3loc), NULL },
		{ "item3count", EXCEL_TYPE_BYTE, 0, offsetof(CHARTEMPLATETXT, item3count), NULL },
		{ "item4", EXCEL_TYPE_CODE, 0, offsetof(CHARTEMPLATETXT, item4), NULL },
		{ "item4loc", EXCEL_TYPE_BYTE, 0, offsetof(CHARTEMPLATETXT, item4loc), NULL },
		{ "item4count", EXCEL_TYPE_BYTE, 0, offsetof(CHARTEMPLATETXT, item4count), NULL },
		{ "item5", EXCEL_TYPE_CODE, 0, offsetof(CHARTEMPLATETXT, item5), NULL },
		{ "item5loc", EXCEL_TYPE_BYTE, 0, offsetof(CHARTEMPLATETXT, item5loc), NULL },
		{ "item5count", EXCEL_TYPE_BYTE, 0, offsetof(CHARTEMPLATETXT, item5count), NULL },
		{ "item6", EXCEL_TYPE_CODE, 0, offsetof(CHARTEMPLATETXT, item6), NULL },
		{ "item6loc", EXCEL_TYPE_BYTE, 0, offsetof(CHARTEMPLATETXT, item6loc), NULL },
		{ "item6count", EXCEL_TYPE_BYTE, 0, offsetof(CHARTEMPLATETXT, item6count), NULL },
		{ "item7", EXCEL_TYPE_CODE, 0, offsetof(CHARTEMPLATETXT, item7), NULL },
		{ "item7loc", EXCEL_TYPE_BYTE, 0, offsetof(CHARTEMPLATETXT, item7loc), NULL },
		{ "item7count", EXCEL_TYPE_BYTE, 0, offsetof(CHARTEMPLATETXT, item7count), NULL },
		{ "item8", EXCEL_TYPE_CODE, 0, offsetof(CHARTEMPLATETXT, item8), NULL },
		{ "item8loc", EXCEL_TYPE_BYTE, 0, offsetof(CHARTEMPLATETXT, item8loc), NULL },
		{ "item8count", EXCEL_TYPE_BYTE, 0, offsetof(CHARTEMPLATETXT, item8count), NULL },
		{ "item9", EXCEL_TYPE_CODE, 0, offsetof(CHARTEMPLATETXT, item9), NULL },
		{ "item9loc", EXCEL_TYPE_BYTE, 0, offsetof(CHARTEMPLATETXT, item9loc), NULL },
		{ "item9count", EXCEL_TYPE_BYTE, 0, offsetof(CHARTEMPLATETXT, item9count), NULL },
		{ "item10", EXCEL_TYPE_CODE, 0, offsetof(CHARTEMPLATETXT, item10), NULL },
		{ "item10loc", EXCEL_TYPE_BYTE, 0, offsetof(CHARTEMPLATETXT, item10loc), NULL },
		{ "item10count", EXCEL_TYPE_BYTE, 0, offsetof(CHARTEMPLATETXT, item10count), NULL },
		{ "item11", EXCEL_TYPE_CODE, 0, offsetof(CHARTEMPLATETXT, item11), NULL },
		{ "item11loc", EXCEL_TYPE_BYTE, 0, offsetof(CHARTEMPLATETXT, item11loc), NULL },
		{ "item11count", EXCEL_TYPE_BYTE, 0, offsetof(CHARTEMPLATETXT, item11count), NULL },
		{ "item12", EXCEL_TYPE_CODE, 0, offsetof(CHARTEMPLATETXT, item12), NULL },
		{ "item12loc", EXCEL_TYPE_BYTE, 0, offsetof(CHARTEMPLATETXT, item12loc), NULL },
		{ "item12count", EXCEL_TYPE_BYTE, 0, offsetof(CHARTEMPLATETXT, item12count), NULL },
		{ "item13", EXCEL_TYPE_CODE, 0, offsetof(CHARTEMPLATETXT, item13), NULL },
		{ "item13loc", EXCEL_TYPE_BYTE, 0, offsetof(CHARTEMPLATETXT, item13loc), NULL },
		{ "item13count", EXCEL_TYPE_BYTE, 0, offsetof(CHARTEMPLATETXT, item13count), NULL },
		{ "item14", EXCEL_TYPE_CODE, 0, offsetof(CHARTEMPLATETXT, item14), NULL },
		{ "item14loc", EXCEL_TYPE_BYTE, 0, offsetof(CHARTEMPLATETXT, item14loc), NULL },
		{ "item14count", EXCEL_TYPE_BYTE, 0, offsetof(CHARTEMPLATETXT, item14count), NULL },
		{ "item15", EXCEL_TYPE_CODE, 0, offsetof(CHARTEMPLATETXT, item15), NULL },
		{ "item15loc", EXCEL_TYPE_BYTE, 0, offsetof(CHARTEMPLATETXT, item15loc), NULL },
		{ "item15count", EXCEL_TYPE_BYTE, 0, offsetof(CHARTEMPLATETXT, item15count), NULL },
		{ "end", EXCEL_TYPE_END, 0, 0, NULL },
	};

	int nLevel;
	int nMaxLevel;
	int i;

	sgptCharTemplates = (PTCHARTEMPLATETXT)DataTblsAllocAndTokenize(hArchive, "chartemplate", tDesc, &sgnCharTemplates, sizeof(CHARTEMPLATETXT));
	memset(sgnCharTemplateLevel, 0, sizeof(sgnCharTemplateLevel));
	nMaxLevel = 0;
	for (i = 0; i < sgnCharTemplates; i++)
	{
		nLevel = sgptCharTemplates[i].level;
#line 90
		D2ASSERT(nLevel >= nMaxLevel);
		if (nLevel > nMaxLevel)
		{
			sgnCharTemplateLevel[nLevel] = i;
			nMaxLevel = nLevel;
		}
	}
}

void __fastcall ArenaFreeCharTemplate(void)
{
	DataTblsFreeBlock(sgptCharTemplates);
	sgptCharTemplates = NULL;
}

int __fastcall ArenaGetCharTemplateCount(void)
{
	return sgnCharTemplates;
}

PTCHARTEMPLATETXT __fastcall ArenaGetCharTemplate(int nTemplate, int nLevel)
{
	int nIndex;

#line 243
	D2ASSERT(nTemplate > 0);
	nIndex = sgnCharTemplateLevel[nLevel] + nTemplate - 1;
#line 246
	D2ASSERT(nIndex < sgnCharTemplates);
	return &sgptCharTemplates[nIndex];
}

int __fastcall ArenaGetCharTemplateClass(int nTemplate, int nLevel)
{
	return ArenaGetCharTemplate(nTemplate, nLevel)->nClassId;
}
