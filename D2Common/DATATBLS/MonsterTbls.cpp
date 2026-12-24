/* The statement logic of the loaders of monsters, super uniques, hirelings, monster types, presets, sequences and equipment, the treasure class reader, the level statistics, the unique names and the free function and MonsterTblsAddTreasureClass follows redivivus (https://github.com/jaenster/redivivus), MIT License, Copyright (c) 2026 the Redivivus contributors; licence text: LICENSE-redivivus. */
#define D2_THIS_FILE "C:\\projects\\D2\\head\\Diablo2\\Source\\D2Common\\DATATBLS\\MonsterTbls.cpp"
#include "../D2Common.h"
#include "Macros.h"
#include "Storm.h"
#include "D2Lang.h"
#include "../MinMax.h"
#include "DataTbls.h"
#include "NameToCode.h"
#define ITEMTYPES_GETTER_IN_FILE
#include "../UNITS/UnitsLocal.h"
#include <limits.h>
#include <stddef.h>

#define NO_ITEM_CODE 0x20202020
#define MAX_HIRELING_ID 256
#define SUPERUNIQUE_NONE -1
#define MAX_SUPERUNIQUES 512
#define MAX_MONUMODS 256
#define MAX_CHAIN 255
#define NUM_SKILL_MODES 8
#define MODE_SEQUENCE 14
#define NUM_COMPONENTS 16
#define NUM_COMPONENT_VARIANTS 12
#define MAX_PIECES 254
#define NUM_UNIQUE_NAME_TABLES 4
#define OBJECT_TREASURE_LEVEL_MAX 3
#define TC_LEVEL_STEP 3
#define NUM_BODYLOCS 11
#define FIRST_RUN_ANIM_CLASS 410

struct UNIQUENAMETABLES
{
	WORD *apwNames[NUM_UNIQUE_NAME_TABLES];
	int anNames[NUM_UNIQUE_NAME_TABLES];
};

static MONITEMPERCENTDATATBLDESC sgtMonItemPercentDataTblDesc;
static struct UNIQUENAMETABLES sgtUniqueNames = {0};
MONITEMPERCENTDATATBLDESC gtTreasureClassDataTblDesc = {0};
static WORD sgwItemTypeClasses = 0;

static __inline int MonsterTblsClamp(int nValue, int nMin, int nMax)
{
	return D2CommonMin(D2CommonMax(nValue, nMin), nMax);
}

static __inline struct MONSTATS *MonsterTblsGetRecord(int nClass)
{
	if (nClass >= 0 && nClass < sgptDataTables->nMonsterStats)
		return &sgptDataTables->ptMonsterStats[nClass];
	return NULL;
}

static __inline PTMONLVLTXT MonsterTblsGetLevelRecord(int nLevel)
{
	if (nLevel >= 0 && nLevel < sgptDataTables->nNumMonLvls)
		return &sgptDataTables->ptMonLvlTxt[nLevel];
	return NULL;
}

static __inline int __fastcall MonsterTblsScale(int nValue, int nFactor, int nDivisor);

BOOL __stdcall MonsterTblsGetRun(int nClass, int *pnRunCount, int *pnRunIndex)
{
	if (nClass >= 0 && nClass < sgtDataTables.nMonsterStats)
	{
		if (pnRunCount)
			*pnRunCount = sgtDataTables.ptMonsterStats[nClass].bChainLength;
		if (pnRunIndex)
			*pnRunIndex = sgtDataTables.ptMonsterStats[nClass].bChainIndex;
		return sgtDataTables.ptMonsterStats[nClass].bChainIndex;
	}
	if (pnRunCount)
		*pnRunCount = 0;
	if (pnRunIndex)
		*pnRunIndex = 0;
	return 0;
}

void __fastcall MonsterTblsReadSkillMode(char *pszText, void *pRecord, int nSkill, int nLength, int nRow, int nColumn)
{
	struct MONSTATS *ptStats;
	char szMode[4];
	DWORD dwCode;

	ptStats = (struct MONSTATS *)pRecord;
	if (ptStats && nSkill >= 0 && nSkill < NUM_SKILL_MODES)
	{
		ptStats->Skmode[nSkill] = 0;
		ptStats->anSkSequence[nSkill] = -1;
		if (ptStats->Skill[nSkill] >= 0 && pszText)
		{
			if (strlen(pszText) <= 3)
			{
				strcpy(szMode, pszText);
				DataTblsNameToCode(szMode, &dwCode);
				ptStats->Skmode[nSkill] = (char)ExcelIndexGetIndexFromCode(sgtDataTables.ptMonModeIndex, dwCode, 1);
				if (ptStats->Skmode[nSkill] >= 0 && ptStats->Skmode[nSkill] != MODE_SEQUENCE)
					return;
			}
			ptStats->Skmode[nSkill] = MODE_SEQUENCE;
			ptStats->anSkSequence[nSkill] = (short)ExcelIndexGetIndexFromStr(sgtDataTables.ptMonSeqIndex, pszText, 1);
		}
	}
}

static __inline void MonsterTblsLinkChains(void)
{
	short nClass;
	short nBaseId;
	short nLink;
	int nIndex;
	BOOL bFound;

	for (nClass = 0; nClass < sgtDataTables.nMonsterStats; nClass++)
	{
		nBaseId = sgtDataTables.ptMonsterStats[nClass].nBaseId;
		bFound = FALSE;
		nIndex = 0;
		nLink = nBaseId;
		do
		{
			if (sgtDataTables.ptMonsterStats[nLink].nBaseId != nBaseId && sgtDataTables.bCompileTables)
				ErrorManagerLog("BaseId/NextInClass chain -- unexpected baseid for monster '%s' (%d)", ExcelIndexGetStrFromIndex(sgtDataTables.ptMonStatsIndex, sgtDataTables.ptMonsterStats[nLink].Id, 0), sgtDataTables.ptMonsterStats[nLink].Id);
			if (nLink == nClass)
			{
				bFound = TRUE;
				sgtDataTables.ptMonsterStats[nClass].bChainIndex = (BYTE)nIndex;
			}
			nIndex++;
			if (nLink == sgtDataTables.ptMonsterStats[nLink].NextInClass)
			{
				if (sgtDataTables.bCompileTables)
					ErrorManagerLog("BaseId/NextInClass chain -- monster '%s' (%d) pointing to itself", ExcelIndexGetStrFromIndex(sgtDataTables.ptMonStatsIndex, sgtDataTables.ptMonsterStats[nLink].Id, 0), sgtDataTables.ptMonsterStats[nLink].Id);
				break;
			}
			nLink = sgtDataTables.ptMonsterStats[nLink].NextInClass;
			if (nIndex > MAX_CHAIN)
			{
				if (sgtDataTables.bCompileTables)
					ErrorManagerLog("BaseId/NextInClass chain exceeded 255 entries at monster '%s' (%d)", ExcelIndexGetStrFromIndex(sgtDataTables.ptMonStatsIndex, sgtDataTables.ptMonsterStats[nLink].Id, 0), sgtDataTables.ptMonsterStats[nLink].Id);
				break;
			}
		} while (nLink >= 0);
		if (!bFound && sgtDataTables.bCompileTables)
			ErrorManagerLog("BaseId/NextInClass monster '%s' (%d) not found in chain", ExcelIndexGetStrFromIndex(sgtDataTables.ptMonStatsIndex, sgtDataTables.ptMonsterStats[nClass].Id, 0), sgtDataTables.ptMonsterStats[nClass].Id);
		sgtDataTables.ptMonsterStats[nClass].bChainLength = (BYTE)nIndex;
	}
}

static __inline void MonsterTblsInitSpeeds(int nSize)
{
	int nBaseId;
	DWORD dwSpeed;
	int i;

	for (i = 0; i < nSize; i++)
	{
		nBaseId = sgtDataTables.ptMonsterStats[i].nBaseId;
		if (nBaseId < 0 || nBaseId >= nSize)
		{
			sgtDataTables.ptMonsterStats[i].nBaseId = (short)i;
			nBaseId = i;
		}
		dwSpeed = AnimTblsFindSequence(NULL, nBaseId, 2, 1, NULL)->dwSpeed;
		if (nBaseId != i && sgtDataTables.ptMonsterStats[nBaseId].nVelocity > 0)
			dwSpeed = sgtDataTables.ptMonsterStats[i].nVelocity * dwSpeed / sgtDataTables.ptMonsterStats[nBaseId].nVelocity;
		sgtDataTables.ptMonsterStats[i].nWalkAnimSpeed = (short)MonsterTblsClamp(dwSpeed, 0, SHRT_MAX);
		if (i >= FIRST_RUN_ANIM_CLASS)
			dwSpeed = AnimTblsFindSequence(NULL, nBaseId, 15, 1, NULL)->dwSpeed;
		else
			dwSpeed = sgtDataTables.ptMonsterStats[nBaseId].nWalkAnimSpeed / 2;
		if (nBaseId != i && sgtDataTables.ptMonsterStats[nBaseId].Run > 0)
			dwSpeed = sgtDataTables.ptMonsterStats[i].Run * dwSpeed / sgtDataTables.ptMonsterStats[nBaseId].Run;
		sgtDataTables.ptMonsterStats[i].nRunAnimSpeed = (short)MonsterTblsClamp(dwSpeed, 0, SHRT_MAX);
	}
}

void __fastcall MonsterTblsLoadMonStats(HD2ARCHIVE hArchive)
{
	EXCELFIELD tDesc[] =
	{
		{ "Id", EXCEL_TYPE_ADDNAMEWORD, 0, offsetof(MONSTATS, Id), &sgtDataTables.ptMonStatsIndex },
		{ "BaseId", EXCEL_TYPE_NAMETOWORD, 0, offsetof(MONSTATS, nBaseId), &sgtDataTables.ptMonStatsIndex },
		{ "NextInClass", EXCEL_TYPE_NAMETOWORD, 0, offsetof(MONSTATS, NextInClass), &sgtDataTables.ptMonStatsIndex },
		{ "NameStr", EXCEL_TYPE_CALLWORD, 0, offsetof(MONSTATS, NameStr), (void *)DataTblsFindStringId },
		{ "DescStr", EXCEL_TYPE_CALLWORD, 0, offsetof(MONSTATS, DescStr), (void *)DataTblsFindStringId },
		{ "Code", EXCEL_TYPE_CODE, 0, offsetof(MONSTATS, Code), NULL },
		{ "TransLvl", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, TransLvl), NULL },
		{ "MonSound", EXCEL_TYPE_NAMETOWORD, 0, offsetof(MONSTATS, MonSound), &sgtDataTables.ptMonSoundsIndex },
		{ "UMonSound", EXCEL_TYPE_NAMETOWORD, 0, offsetof(MONSTATS, UMonSound), &sgtDataTables.ptMonSoundsIndex },
		{ "MonStatsEx", EXCEL_TYPE_NAMETOWORD, 0, offsetof(MONSTATS, MonStatsEx), &sgtDataTables.ptMonStats2Index },
		{ "MonType", EXCEL_TYPE_NAMETOWORD, 0, offsetof(MONSTATS, MonType), &sgtDataTables.ptMonTypeIndex },
		{ "MonProp", EXCEL_TYPE_NAMETOWORD, 0, offsetof(MONSTATS, MonProp), &sgtDataTables.ptMonPropIndex },
		{ "AI", EXCEL_TYPE_NAMETOWORD, 0, offsetof(MONSTATS, AI), &sgtDataTables.ptMonAiIndex },
		{ "spawn", EXCEL_TYPE_NAMETOWORD, 0, offsetof(MONSTATS, spawn), &sgtDataTables.ptMonStatsIndex },
		{ "spawnx", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, spawnx), NULL },
		{ "spawny", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, spawny), NULL },
		{ "spawnmode", EXCEL_TYPE_CODETOBYTE, 0, offsetof(MONSTATS, spawnmode), &sgtDataTables.ptMonModeIndex },
		{ "minion1", EXCEL_TYPE_NAMETOWORD, 0, offsetof(MONSTATS, minion[0]), &sgtDataTables.ptMonStatsIndex },
		{ "minion2", EXCEL_TYPE_NAMETOWORD, 0, offsetof(MONSTATS, minion[1]), &sgtDataTables.ptMonStatsIndex },
		{ "PartyMin", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, PartyMin), NULL },
		{ "PartyMax", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, PartyMax), NULL },
		{ "Rarity", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, Rarity), NULL },
		{ "MinGrp", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, bMinGrp), NULL },
		{ "MaxGrp", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, bMaxGrp), NULL },
		{ "sparsePopulate", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, SparsePopulate), NULL },
		{ "Velocity", EXCEL_TYPE_WORD, 0, offsetof(MONSTATS, nVelocity), NULL },
		{ "Run", EXCEL_TYPE_WORD, 0, offsetof(MONSTATS, Run), NULL },
		{ "Align", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, bAlign), NULL },
		{ "enabled", EXCEL_TYPE_BIT, 25, offsetof(MONSTATS, abFlags), NULL },
		{ "rangedtype", EXCEL_TYPE_BIT, 28, offsetof(MONSTATS, abFlags), NULL },
		{ "placespawn", EXCEL_TYPE_BIT, 23, offsetof(MONSTATS, abFlags), NULL },
		{ "isSpawn", EXCEL_TYPE_BIT, 0, offsetof(MONSTATS, abFlags), NULL },
		{ "isMelee", EXCEL_TYPE_BIT, 1, offsetof(MONSTATS, abFlags), NULL },
		{ "noRatio", EXCEL_TYPE_BIT, 2, offsetof(MONSTATS, abFlags), NULL },
		{ "SetBoss", EXCEL_TYPE_BIT, 4, offsetof(MONSTATS, abFlags), NULL },
		{ "BossXfer", EXCEL_TYPE_BIT, 5, offsetof(MONSTATS, abFlags), NULL },
		{ "boss", EXCEL_TYPE_BIT, 6, offsetof(MONSTATS, abFlags), NULL },
		{ "primeevil", EXCEL_TYPE_BIT, 7, offsetof(MONSTATS, abFlags), NULL },
		{ "opendoors", EXCEL_TYPE_BIT, 3, offsetof(MONSTATS, abFlags), NULL },
		{ "npc", EXCEL_TYPE_BIT, 8, offsetof(MONSTATS, abFlags), NULL },
		{ "interact", EXCEL_TYPE_BIT, 9, offsetof(MONSTATS, abFlags), NULL },
		{ "inventory", EXCEL_TYPE_BIT, 24, offsetof(MONSTATS, abFlags), NULL },
		{ "inTown", EXCEL_TYPE_BIT, 10, offsetof(MONSTATS, abFlags), NULL },
		{ "lUndead", EXCEL_TYPE_BIT, 11, offsetof(MONSTATS, abFlags), NULL },
		{ "hUndead", EXCEL_TYPE_BIT, 12, offsetof(MONSTATS, abFlags), NULL },
		{ "demon", EXCEL_TYPE_BIT, 13, offsetof(MONSTATS, abFlags), NULL },
		{ "flying", EXCEL_TYPE_BIT, 14, offsetof(MONSTATS, abFlags), NULL },
		{ "killable", EXCEL_TYPE_BIT, 15, offsetof(MONSTATS, abFlags), NULL },
		{ "switchai", EXCEL_TYPE_BIT, 16, offsetof(MONSTATS, abFlags), NULL },
		{ "noaura", EXCEL_TYPE_BIT, 27, offsetof(MONSTATS, abFlags), NULL },
		{ "nomultishot", EXCEL_TYPE_BIT, 17, offsetof(MONSTATS, abFlags), NULL },
		{ "neverCount", EXCEL_TYPE_BIT, 18, offsetof(MONSTATS, abFlags), NULL },
		{ "petIgnore", EXCEL_TYPE_BIT, 19, offsetof(MONSTATS, abFlags), NULL },
		{ "deathDmg", EXCEL_TYPE_BIT, 20, offsetof(MONSTATS, abFlags), NULL },
		{ "genericSpawn", EXCEL_TYPE_BIT, 21, offsetof(MONSTATS, abFlags), NULL },
		{ "zoo", EXCEL_TYPE_BIT, 22, offsetof(MONSTATS, abFlags), NULL },
		{ "MissA1", EXCEL_TYPE_NAMETOWORD, 0, offsetof(MONSTATS, MissA1), &sgtDataTables.ptMissilesIndex },
		{ "MissA2", EXCEL_TYPE_NAMETOWORD, 0, offsetof(MONSTATS, MissA2), &sgtDataTables.ptMissilesIndex },
		{ "MissS1", EXCEL_TYPE_NAMETOWORD, 0, offsetof(MONSTATS, MissS[0]), &sgtDataTables.ptMissilesIndex },
		{ "MissS2", EXCEL_TYPE_NAMETOWORD, 0, offsetof(MONSTATS, MissS[1]), &sgtDataTables.ptMissilesIndex },
		{ "MissS3", EXCEL_TYPE_NAMETOWORD, 0, offsetof(MONSTATS, MissS[2]), &sgtDataTables.ptMissilesIndex },
		{ "MissS4", EXCEL_TYPE_NAMETOWORD, 0, offsetof(MONSTATS, MissS[3]), &sgtDataTables.ptMissilesIndex },
		{ "MissC", EXCEL_TYPE_NAMETOWORD, 0, offsetof(MONSTATS, MissC), &sgtDataTables.ptMissilesIndex },
		{ "MissSQ", EXCEL_TYPE_NAMETOWORD, 0, offsetof(MONSTATS, MissSQ), &sgtDataTables.ptMissilesIndex },
		{ "TreasureClass1", EXCEL_TYPE_NAMETOWORD, 0, offsetof(MONSTATS, TreasureClass[0][0]), &sgtDataTables.ptTreasureClassIndex },
		{ "TreasureClass2", EXCEL_TYPE_NAMETOWORD, 0, offsetof(MONSTATS, TreasureClass[0][1]), &sgtDataTables.ptTreasureClassIndex },
		{ "TreasureClass3", EXCEL_TYPE_NAMETOWORD, 0, offsetof(MONSTATS, TreasureClass[0][2]), &sgtDataTables.ptTreasureClassIndex },
		{ "TreasureClass4", EXCEL_TYPE_NAMETOWORD, 0, offsetof(MONSTATS, TreasureClass[0][3]), &sgtDataTables.ptTreasureClassIndex },
		{ "TreasureClass1(N)", EXCEL_TYPE_NAMETOWORD, 0, offsetof(MONSTATS, TreasureClass[1][0]), &sgtDataTables.ptTreasureClassIndex },
		{ "TreasureClass2(N)", EXCEL_TYPE_NAMETOWORD, 0, offsetof(MONSTATS, TreasureClass[1][1]), &sgtDataTables.ptTreasureClassIndex },
		{ "TreasureClass3(N)", EXCEL_TYPE_NAMETOWORD, 0, offsetof(MONSTATS, TreasureClass[1][2]), &sgtDataTables.ptTreasureClassIndex },
		{ "TreasureClass4(N)", EXCEL_TYPE_NAMETOWORD, 0, offsetof(MONSTATS, TreasureClass[1][3]), &sgtDataTables.ptTreasureClassIndex },
		{ "TreasureClass1(H)", EXCEL_TYPE_NAMETOWORD, 0, offsetof(MONSTATS, TreasureClass[2][0]), &sgtDataTables.ptTreasureClassIndex },
		{ "TreasureClass2(H)", EXCEL_TYPE_NAMETOWORD, 0, offsetof(MONSTATS, TreasureClass[2][1]), &sgtDataTables.ptTreasureClassIndex },
		{ "TreasureClass3(H)", EXCEL_TYPE_NAMETOWORD, 0, offsetof(MONSTATS, TreasureClass[2][2]), &sgtDataTables.ptTreasureClassIndex },
		{ "TreasureClass4(H)", EXCEL_TYPE_NAMETOWORD, 0, offsetof(MONSTATS, TreasureClass[2][3]), &sgtDataTables.ptTreasureClassIndex },
		{ "TCQuestId", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, TCQuestId), NULL },
		{ "TCQuestCP", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, TCQuestCP), NULL },
		{ "threat", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, threat), NULL },
		{ "aidel", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, aidel[0]), NULL },
		{ "aidel(N)", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, aidel[1]), NULL },
		{ "aidel(H)", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, aidel[2]), NULL },
		{ "aidist", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, aidist[0]), NULL },
		{ "aidist(N)", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, aidist[1]), NULL },
		{ "aidist(H)", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, aidist[2]), NULL },
		{ "aip1", EXCEL_TYPE_WORD, 0, offsetof(MONSTATS, aip1[0]), NULL },
		{ "aip1(N)", EXCEL_TYPE_WORD, 0, offsetof(MONSTATS, aip1[1]), NULL },
		{ "aip1(H)", EXCEL_TYPE_WORD, 0, offsetof(MONSTATS, aip1[2]), NULL },
		{ "aip2", EXCEL_TYPE_WORD, 0, offsetof(MONSTATS, aip2[0]), NULL },
		{ "aip2(N)", EXCEL_TYPE_WORD, 0, offsetof(MONSTATS, aip2[1]), NULL },
		{ "aip2(H)", EXCEL_TYPE_WORD, 0, offsetof(MONSTATS, aip2[2]), NULL },
		{ "aip3", EXCEL_TYPE_WORD, 0, offsetof(MONSTATS, aip3[0]), NULL },
		{ "aip3(N)", EXCEL_TYPE_WORD, 0, offsetof(MONSTATS, aip3[1]), NULL },
		{ "aip3(H)", EXCEL_TYPE_WORD, 0, offsetof(MONSTATS, aip3[2]), NULL },
		{ "aip4", EXCEL_TYPE_WORD, 0, offsetof(MONSTATS, aip4[0]), NULL },
		{ "aip4(N)", EXCEL_TYPE_WORD, 0, offsetof(MONSTATS, aip4[1]), NULL },
		{ "aip4(H)", EXCEL_TYPE_WORD, 0, offsetof(MONSTATS, aip4[2]), NULL },
		{ "aip5", EXCEL_TYPE_WORD, 0, offsetof(MONSTATS, aip5[0]), NULL },
		{ "aip5(N)", EXCEL_TYPE_WORD, 0, offsetof(MONSTATS, aip5[1]), NULL },
		{ "aip5(H)", EXCEL_TYPE_WORD, 0, offsetof(MONSTATS, aip5[2]), NULL },
		{ "aip6", EXCEL_TYPE_WORD, 0, offsetof(MONSTATS, aip6[0]), NULL },
		{ "aip6(N)", EXCEL_TYPE_WORD, 0, offsetof(MONSTATS, aip6[1]), NULL },
		{ "aip6(H)", EXCEL_TYPE_WORD, 0, offsetof(MONSTATS, aip6[2]), NULL },
		{ "aip7", EXCEL_TYPE_WORD, 0, offsetof(MONSTATS, aip7[0]), NULL },
		{ "aip7(N)", EXCEL_TYPE_WORD, 0, offsetof(MONSTATS, aip7[1]), NULL },
		{ "aip7(H)", EXCEL_TYPE_WORD, 0, offsetof(MONSTATS, aip7[2]), NULL },
		{ "aip8", EXCEL_TYPE_WORD, 0, offsetof(MONSTATS, aip8[0]), NULL },
		{ "aip8(N)", EXCEL_TYPE_WORD, 0, offsetof(MONSTATS, aip8[1]), NULL },
		{ "aip8(H)", EXCEL_TYPE_WORD, 0, offsetof(MONSTATS, aip8[2]), NULL },
		{ "Level", EXCEL_TYPE_WORD, 0, offsetof(MONSTATS, Level[0]), NULL },
		{ "Level(N)", EXCEL_TYPE_WORD, 0, offsetof(MONSTATS, Level[1]), NULL },
		{ "Level(H)", EXCEL_TYPE_WORD, 0, offsetof(MONSTATS, Level[2]), NULL },
		{ "SkillDamage", EXCEL_TYPE_NAMETOWORD, 0, offsetof(MONSTATS, SkillDamage), &sgtDataTables.ptSkillsIndex },
		{ "NoShldBlock", EXCEL_TYPE_BIT, 26, offsetof(MONSTATS, abFlags), NULL },
		{ "Drain", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, Drain[0]), NULL },
		{ "Drain(N)", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, Drain[1]), NULL },
		{ "Drain(H)", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, Drain[2]), NULL },
		{ "ToBlock", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, ToBlock[0]), NULL },
		{ "ToBlock(N)", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, ToBlock[1]), NULL },
		{ "ToBlock(H)", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, ToBlock[2]), NULL },
		{ "Crit", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, Crit), NULL },
		{ "MinHP", EXCEL_TYPE_WORD, 0, offsetof(MONSTATS, MinHP[0]), NULL },
		{ "MinHP(N)", EXCEL_TYPE_WORD, 0, offsetof(MONSTATS, MinHP[1]), NULL },
		{ "MinHP(H)", EXCEL_TYPE_WORD, 0, offsetof(MONSTATS, MinHP[2]), NULL },
		{ "MaxHP", EXCEL_TYPE_WORD, 0, offsetof(MONSTATS, MaxHP[0]), NULL },
		{ "MaxHP(N)", EXCEL_TYPE_WORD, 0, offsetof(MONSTATS, MaxHP[1]), NULL },
		{ "MaxHP(H)", EXCEL_TYPE_WORD, 0, offsetof(MONSTATS, MaxHP[2]), NULL },
		{ "AC", EXCEL_TYPE_WORD, 0, offsetof(MONSTATS, AC[0]), NULL },
		{ "AC(N)", EXCEL_TYPE_WORD, 0, offsetof(MONSTATS, AC[1]), NULL },
		{ "AC(H)", EXCEL_TYPE_WORD, 0, offsetof(MONSTATS, AC[2]), NULL },
		{ "Exp", EXCEL_TYPE_WORD, 0, offsetof(MONSTATS, Exp[0]), NULL },
		{ "Exp(N)", EXCEL_TYPE_WORD, 0, offsetof(MONSTATS, Exp[1]), NULL },
		{ "Exp(H)", EXCEL_TYPE_WORD, 0, offsetof(MONSTATS, Exp[2]), NULL },
		{ "A1TH", EXCEL_TYPE_WORD, 0, offsetof(MONSTATS, A1TH[0]), NULL },
		{ "A1TH(N)", EXCEL_TYPE_WORD, 0, offsetof(MONSTATS, A1TH[1]), NULL },
		{ "A1TH(H)", EXCEL_TYPE_WORD, 0, offsetof(MONSTATS, A1TH[2]), NULL },
		{ "A1MinD", EXCEL_TYPE_WORD, 0, offsetof(MONSTATS, A1MinD[0]), NULL },
		{ "A1MinD(N)", EXCEL_TYPE_WORD, 0, offsetof(MONSTATS, A1MinD[1]), NULL },
		{ "A1MinD(H)", EXCEL_TYPE_WORD, 0, offsetof(MONSTATS, A1MinD[2]), NULL },
		{ "A1MaxD", EXCEL_TYPE_WORD, 0, offsetof(MONSTATS, A1MaxD[0]), NULL },
		{ "A1MaxD(N)", EXCEL_TYPE_WORD, 0, offsetof(MONSTATS, A1MaxD[1]), NULL },
		{ "A1MaxD(H)", EXCEL_TYPE_WORD, 0, offsetof(MONSTATS, A1MaxD[2]), NULL },
		{ "A2TH", EXCEL_TYPE_WORD, 0, offsetof(MONSTATS, A2TH[0]), NULL },
		{ "A2TH(N)", EXCEL_TYPE_WORD, 0, offsetof(MONSTATS, A2TH[1]), NULL },
		{ "A2TH(H)", EXCEL_TYPE_WORD, 0, offsetof(MONSTATS, A2TH[2]), NULL },
		{ "A2MinD", EXCEL_TYPE_WORD, 0, offsetof(MONSTATS, A2MinD[0]), NULL },
		{ "A2MinD(N)", EXCEL_TYPE_WORD, 0, offsetof(MONSTATS, A2MinD[1]), NULL },
		{ "A2MinD(H)", EXCEL_TYPE_WORD, 0, offsetof(MONSTATS, A2MinD[2]), NULL },
		{ "A2MaxD", EXCEL_TYPE_WORD, 0, offsetof(MONSTATS, A2MaxD[0]), NULL },
		{ "A2MaxD(N)", EXCEL_TYPE_WORD, 0, offsetof(MONSTATS, A2MaxD[1]), NULL },
		{ "A2MaxD(H)", EXCEL_TYPE_WORD, 0, offsetof(MONSTATS, A2MaxD[2]), NULL },
		{ "S1TH", EXCEL_TYPE_WORD, 0, offsetof(MONSTATS, S1TH[0]), NULL },
		{ "S1TH(N)", EXCEL_TYPE_WORD, 0, offsetof(MONSTATS, S1TH[1]), NULL },
		{ "S1TH(H)", EXCEL_TYPE_WORD, 0, offsetof(MONSTATS, S1TH[2]), NULL },
		{ "S1MinD", EXCEL_TYPE_WORD, 0, offsetof(MONSTATS, S1MinD[0]), NULL },
		{ "S1MinD(N)", EXCEL_TYPE_WORD, 0, offsetof(MONSTATS, S1MinD[1]), NULL },
		{ "S1MinD(H)", EXCEL_TYPE_WORD, 0, offsetof(MONSTATS, S1MinD[2]), NULL },
		{ "S1MaxD", EXCEL_TYPE_WORD, 0, offsetof(MONSTATS, S1MaxD[0]), NULL },
		{ "S1MaxD(N)", EXCEL_TYPE_WORD, 0, offsetof(MONSTATS, S1MaxD[1]), NULL },
		{ "S1MaxD(H)", EXCEL_TYPE_WORD, 0, offsetof(MONSTATS, S1MaxD[2]), NULL },
		{ "El1Mode", EXCEL_TYPE_CODETOBYTE, 0, offsetof(MONSTATS, El1Mode), &sgtDataTables.ptMonModeIndex },
		{ "El1Type", EXCEL_TYPE_CODETOBYTE, 0, offsetof(MONSTATS, El1Type), &sgtDataTables.ptElemTypesIndex },
		{ "El1Pct", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, El1Pct[0]), NULL },
		{ "El1Pct(N)", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, El1Pct[1]), NULL },
		{ "El1Pct(H)", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, El1Pct[2]), NULL },
		{ "El1MinD", EXCEL_TYPE_WORD, 0, offsetof(MONSTATS, El1MinD[0]), NULL },
		{ "El1MinD(N)", EXCEL_TYPE_WORD, 0, offsetof(MONSTATS, El1MinD[1]), NULL },
		{ "El1MinD(H)", EXCEL_TYPE_WORD, 0, offsetof(MONSTATS, El1MinD[2]), NULL },
		{ "El1MaxD", EXCEL_TYPE_WORD, 0, offsetof(MONSTATS, El1MaxD[0]), NULL },
		{ "El1MaxD(N)", EXCEL_TYPE_WORD, 0, offsetof(MONSTATS, El1MaxD[1]), NULL },
		{ "El1MaxD(H)", EXCEL_TYPE_WORD, 0, offsetof(MONSTATS, El1MaxD[2]), NULL },
		{ "El1Dur", EXCEL_TYPE_WORD, 0, offsetof(MONSTATS, El1Dur[0]), NULL },
		{ "El1Dur(N)", EXCEL_TYPE_WORD, 0, offsetof(MONSTATS, El1Dur[1]), NULL },
		{ "El1Dur(H)", EXCEL_TYPE_WORD, 0, offsetof(MONSTATS, El1Dur[2]), NULL },
		{ "El2Mode", EXCEL_TYPE_CODETOBYTE, 0, offsetof(MONSTATS, El2Mode), &sgtDataTables.ptMonModeIndex },
		{ "El2Type", EXCEL_TYPE_CODETOBYTE, 0, offsetof(MONSTATS, El2Type), &sgtDataTables.ptElemTypesIndex },
		{ "El2Pct", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, El2Pct[0]), NULL },
		{ "El2Pct(N)", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, El2Pct[1]), NULL },
		{ "El2Pct(H)", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, El2Pct[2]), NULL },
		{ "El2MinD", EXCEL_TYPE_WORD, 0, offsetof(MONSTATS, El2MinD[0]), NULL },
		{ "El2MinD(N)", EXCEL_TYPE_WORD, 0, offsetof(MONSTATS, El2MinD[1]), NULL },
		{ "El2MinD(H)", EXCEL_TYPE_WORD, 0, offsetof(MONSTATS, El2MinD[2]), NULL },
		{ "El2MaxD", EXCEL_TYPE_WORD, 0, offsetof(MONSTATS, El2MaxD[0]), NULL },
		{ "El2MaxD(N)", EXCEL_TYPE_WORD, 0, offsetof(MONSTATS, El2MaxD[1]), NULL },
		{ "El2MaxD(H)", EXCEL_TYPE_WORD, 0, offsetof(MONSTATS, El2MaxD[2]), NULL },
		{ "El2Dur", EXCEL_TYPE_WORD, 0, offsetof(MONSTATS, El2Dur[0]), NULL },
		{ "El2Dur(N)", EXCEL_TYPE_WORD, 0, offsetof(MONSTATS, El2Dur[1]), NULL },
		{ "El2Dur(H)", EXCEL_TYPE_WORD, 0, offsetof(MONSTATS, El2Dur[2]), NULL },
		{ "El3Mode", EXCEL_TYPE_CODETOBYTE, 0, offsetof(MONSTATS, El3Mode), &sgtDataTables.ptMonModeIndex },
		{ "El3Type", EXCEL_TYPE_CODETOBYTE, 0, offsetof(MONSTATS, El3Type), &sgtDataTables.ptElemTypesIndex },
		{ "El3Pct", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, El3Pct[0]), NULL },
		{ "El3Pct(N)", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, El3Pct[1]), NULL },
		{ "El3Pct(H)", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, El3Pct[2]), NULL },
		{ "El3MinD", EXCEL_TYPE_WORD, 0, offsetof(MONSTATS, El3MinD[0]), NULL },
		{ "El3MinD(N)", EXCEL_TYPE_WORD, 0, offsetof(MONSTATS, El3MinD[1]), NULL },
		{ "El3MinD(H)", EXCEL_TYPE_WORD, 0, offsetof(MONSTATS, El3MinD[2]), NULL },
		{ "El3MaxD", EXCEL_TYPE_WORD, 0, offsetof(MONSTATS, El3MaxD[0]), NULL },
		{ "El3MaxD(N)", EXCEL_TYPE_WORD, 0, offsetof(MONSTATS, El3MaxD[1]), NULL },
		{ "El3MaxD(H)", EXCEL_TYPE_WORD, 0, offsetof(MONSTATS, El3MaxD[2]), NULL },
		{ "El3Dur", EXCEL_TYPE_WORD, 0, offsetof(MONSTATS, El3Dur[0]), NULL },
		{ "El3Dur(N)", EXCEL_TYPE_WORD, 0, offsetof(MONSTATS, El3Dur[1]), NULL },
		{ "El3Dur(H)", EXCEL_TYPE_WORD, 0, offsetof(MONSTATS, El3Dur[2]), NULL },
		{ "ColdEffect", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, ColdEffect[0]), NULL },
		{ "ColdEffect(N)", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, ColdEffect[1]), NULL },
		{ "ColdEffect(H)", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, ColdEffect[2]), NULL },
		{ "ResDm", EXCEL_TYPE_WORD, 0, offsetof(MONSTATS, ResDm[0]), NULL },
		{ "ResDm(N)", EXCEL_TYPE_WORD, 0, offsetof(MONSTATS, ResDm[1]), NULL },
		{ "ResDm(H)", EXCEL_TYPE_WORD, 0, offsetof(MONSTATS, ResDm[2]), NULL },
		{ "ResMa", EXCEL_TYPE_WORD, 0, offsetof(MONSTATS, ResMa[0]), NULL },
		{ "ResMa(N)", EXCEL_TYPE_WORD, 0, offsetof(MONSTATS, ResMa[1]), NULL },
		{ "ResMa(H)", EXCEL_TYPE_WORD, 0, offsetof(MONSTATS, ResMa[2]), NULL },
		{ "ResFi", EXCEL_TYPE_WORD, 0, offsetof(MONSTATS, ResFi[0]), NULL },
		{ "ResFi(N)", EXCEL_TYPE_WORD, 0, offsetof(MONSTATS, ResFi[1]), NULL },
		{ "ResFi(H)", EXCEL_TYPE_WORD, 0, offsetof(MONSTATS, ResFi[2]), NULL },
		{ "ResLi", EXCEL_TYPE_WORD, 0, offsetof(MONSTATS, ResLi[0]), NULL },
		{ "ResLi(N)", EXCEL_TYPE_WORD, 0, offsetof(MONSTATS, ResLi[1]), NULL },
		{ "ResLi(H)", EXCEL_TYPE_WORD, 0, offsetof(MONSTATS, ResLi[2]), NULL },
		{ "ResCo", EXCEL_TYPE_WORD, 0, offsetof(MONSTATS, ResCo[0]), NULL },
		{ "ResCo(N)", EXCEL_TYPE_WORD, 0, offsetof(MONSTATS, ResCo[1]), NULL },
		{ "ResCo(H)", EXCEL_TYPE_WORD, 0, offsetof(MONSTATS, ResCo[2]), NULL },
		{ "ResPo", EXCEL_TYPE_WORD, 0, offsetof(MONSTATS, ResPo[0]), NULL },
		{ "ResPo(N)", EXCEL_TYPE_WORD, 0, offsetof(MONSTATS, ResPo[1]), NULL },
		{ "ResPo(H)", EXCEL_TYPE_WORD, 0, offsetof(MONSTATS, ResPo[2]), NULL },
		{ "SendSkills", EXCEL_TYPE_INT, 0, offsetof(MONSTATS, SendSkills), NULL },
		{ "Skill1", EXCEL_TYPE_NAMETOWORD, 0, offsetof(MONSTATS, Skill[0]), &sgtDataTables.ptSkillsIndex },
		{ "Sk1mode", EXCEL_TYPE_CALLBACK, 0, 0, (void *)MonsterTblsReadSkillMode },
		{ "Sk1lvl", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, Sklvl[0]), NULL },
		{ "Skill2", EXCEL_TYPE_NAMETOWORD, 0, offsetof(MONSTATS, Skill[1]), &sgtDataTables.ptSkillsIndex },
		{ "Sk2mode", EXCEL_TYPE_CALLBACK, 0, 1, (void *)MonsterTblsReadSkillMode },
		{ "Sk2lvl", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, Sklvl[1]), NULL },
		{ "Skill3", EXCEL_TYPE_NAMETOWORD, 0, offsetof(MONSTATS, Skill[2]), &sgtDataTables.ptSkillsIndex },
		{ "Sk3mode", EXCEL_TYPE_CALLBACK, 0, 2, (void *)MonsterTblsReadSkillMode },
		{ "Sk3lvl", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, Sklvl[2]), NULL },
		{ "Skill4", EXCEL_TYPE_NAMETOWORD, 0, offsetof(MONSTATS, Skill[3]), &sgtDataTables.ptSkillsIndex },
		{ "Sk4mode", EXCEL_TYPE_CALLBACK, 0, 3, (void *)MonsterTblsReadSkillMode },
		{ "Sk4lvl", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, Sklvl[3]), NULL },
		{ "Skill5", EXCEL_TYPE_NAMETOWORD, 0, offsetof(MONSTATS, Skill[4]), &sgtDataTables.ptSkillsIndex },
		{ "Sk5mode", EXCEL_TYPE_CALLBACK, 0, 4, (void *)MonsterTblsReadSkillMode },
		{ "Sk5lvl", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, Sklvl[4]), NULL },
		{ "Skill6", EXCEL_TYPE_NAMETOWORD, 0, offsetof(MONSTATS, Skill[5]), &sgtDataTables.ptSkillsIndex },
		{ "Sk6mode", EXCEL_TYPE_CALLBACK, 0, 5, (void *)MonsterTblsReadSkillMode },
		{ "Sk6lvl", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, Sklvl[5]), NULL },
		{ "Skill7", EXCEL_TYPE_NAMETOWORD, 0, offsetof(MONSTATS, Skill[6]), &sgtDataTables.ptSkillsIndex },
		{ "Sk7mode", EXCEL_TYPE_CALLBACK, 0, 6, (void *)MonsterTblsReadSkillMode },
		{ "Sk7lvl", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, Sklvl[6]), NULL },
		{ "Skill8", EXCEL_TYPE_NAMETOWORD, 0, offsetof(MONSTATS, Skill[7]), &sgtDataTables.ptSkillsIndex },
		{ "Sk8mode", EXCEL_TYPE_CALLBACK, 0, 7, (void *)MonsterTblsReadSkillMode },
		{ "Sk8lvl", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, Sklvl[7]), NULL },
		{ "DamageRegen", EXCEL_TYPE_DWORD, 0, offsetof(MONSTATS, nDamageRegen), NULL },
		{ "SplEndDeath", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, SplEndDeath), NULL },
		{ "SplGetModeChart", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, SplGetModeChart), NULL },
		{ "SplEndGeneric", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, SplEndGeneric), NULL },
		{ "SplClientEnd", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, SplClientEnd), NULL },
		{ "end", EXCEL_TYPE_END, 0, 0, NULL },
	};

#line 513
	sgtDataTables.ptMonStatsIndex = ExcelIndexCreate(D2_THIS_FILE, __LINE__);
	sgtDataTables.ptMonsterStats = (struct MONSTATS *)DataTblsAllocAndTokenize(hArchive, "monstats", tDesc, &sgtDataTables.nMonsterStats, sizeof(MONSTATS));
#line 532
	D2ASSERT(sgtDataTables.nMonsterStats < SHRT_MAX);
	MonsterTblsLinkChains();
	MonsterTblsInitSpeeds(sgtDataTables.nMonsterStats);
}

BOOL __stdcall MonsterTblsCalcLevelStats(int nClass, BOOL bLadder, int nDifficulty, int nLevel, DWORD dwFlags, struct MONSTERLEVELSTATS *ptStats)
{
	struct MONSTATS *ptMonStats;
	PTMONLVLTXT ptMonLvl;
	int nColumn;

	ptMonStats = MonsterTblsGetRecord(nClass);
	if (!ptMonStats)
		return FALSE;
	ptMonLvl = MonsterTblsGetLevelRecord(min(nLevel, sgptDataTables->nNumMonLvls - 1));
	if (!ptMonLvl)
		return FALSE;
	nDifficulty = MonsterTblsClamp(nDifficulty, 0, NUM_DIFFICULTY_LEVELS - 1);
	nColumn = bLadder != 0;
	if (dwFlags & 1)
	{
		if (ptMonStats->abFlags[0] & gdwBitMasks[2])
		{
			ptStats->nMinHP = ptMonStats->MinHP[nDifficulty];
			ptStats->nMaxHP = ptMonStats->MaxHP[nDifficulty];
		}
		else
		{
			ptStats->nMinHP = MonsterTblsScale((&ptMonLvl->HP)[nColumn][nDifficulty], ptMonStats->MinHP[nDifficulty], 100);
			ptStats->nMaxHP = MonsterTblsScale((&ptMonLvl->HP)[nColumn][nDifficulty], ptMonStats->MaxHP[nDifficulty], 100);
		}
	}
	if (dwFlags & 2)
	{
		if (ptMonStats->abFlags[0] & gdwBitMasks[2])
			ptStats->nAC = ptMonStats->AC[nDifficulty];
		else
			ptStats->nAC = MonsterTblsScale((&ptMonLvl->AC)[nColumn][nDifficulty], ptMonStats->AC[nDifficulty], 100);
	}
	if (dwFlags & 4)
	{
		if (ptMonStats->abFlags[0] & gdwBitMasks[2])
			ptStats->nExp = ptMonStats->Exp[nDifficulty];
		else
			ptStats->nExp = MonsterTblsScale((&ptMonLvl->XP)[nColumn][nDifficulty], ptMonStats->Exp[nDifficulty], 100);
	}
	if (dwFlags & 8)
	{
		if (ptMonStats->abFlags[0] & gdwBitMasks[2])
		{
			ptStats->nTH = ptMonStats->A1TH[nDifficulty];
			ptStats->nA1MinD = ptMonStats->A1MinD[nDifficulty];
			ptStats->nA1MaxD = ptMonStats->A1MaxD[nDifficulty];
		}
		else
		{
			ptStats->nTH = MonsterTblsScale((&ptMonLvl->TH)[nColumn][nDifficulty], ptMonStats->A1TH[nDifficulty], 100);
			ptStats->nA1MinD = MonsterTblsScale((&ptMonLvl->DM)[nColumn][nDifficulty], ptMonStats->A1MinD[nDifficulty], 100);
			ptStats->nA1MaxD = MonsterTblsScale((&ptMonLvl->DM)[nColumn][nDifficulty], ptMonStats->A1MaxD[nDifficulty], 100);
		}
	}
	if (dwFlags & 0x10)
	{
		if (ptMonStats->abFlags[0] & gdwBitMasks[2])
		{
			ptStats->nTH = ptMonStats->A2TH[nDifficulty];
			ptStats->nA2MinD = ptMonStats->A2MinD[nDifficulty];
			ptStats->nA2MaxD = ptMonStats->A2MaxD[nDifficulty];
		}
		else
		{
			ptStats->nTH = MonsterTblsScale((&ptMonLvl->TH)[nColumn][nDifficulty], ptMonStats->A2TH[nDifficulty], 100);
			ptStats->nA2MinD = MonsterTblsScale((&ptMonLvl->DM)[nColumn][nDifficulty], ptMonStats->A2MinD[nDifficulty], 100);
			ptStats->nA2MaxD = MonsterTblsScale((&ptMonLvl->DM)[nColumn][nDifficulty], ptMonStats->A2MaxD[nDifficulty], 100);
		}
	}
	if (dwFlags & 0x20)
	{
		if (ptMonStats->abFlags[0] & gdwBitMasks[2])
		{
			ptStats->nTH = ptMonStats->S1TH[nDifficulty];
			ptStats->nS1MinD = ptMonStats->S1MinD[nDifficulty];
			ptStats->nS1MaxD = ptMonStats->S1MaxD[nDifficulty];
		}
		else
		{
			ptStats->nTH = MonsterTblsScale((&ptMonLvl->TH)[nColumn][nDifficulty], ptMonStats->S1TH[nDifficulty], 100);
			ptStats->nS1MinD = MonsterTblsScale((&ptMonLvl->DM)[nColumn][nDifficulty], ptMonStats->S1MinD[nDifficulty], 100);
			ptStats->nS1MaxD = MonsterTblsScale((&ptMonLvl->DM)[nColumn][nDifficulty], ptMonStats->S1MaxD[nDifficulty], 100);
		}
	}
	if (dwFlags & 0x40)
	{
		if (ptMonStats->abFlags[0] & gdwBitMasks[2])
		{
			ptStats->nS1MinD = ptMonStats->El1MinD[nDifficulty];
			ptStats->nS1MaxD = ptMonStats->El1MaxD[nDifficulty];
		}
		else
		{
			ptStats->nElMinD = MonsterTblsScale((&ptMonLvl->DM)[nColumn][nDifficulty], ptMonStats->El1MinD[nDifficulty], 100);
			ptStats->nElMaxD = MonsterTblsScale((&ptMonLvl->DM)[nColumn][nDifficulty], ptMonStats->El1MaxD[nDifficulty], 100);
		}
		ptStats->nElDur = ptMonStats->El1Dur[nDifficulty];
	}
	if (dwFlags & 0x80)
	{
		if (ptMonStats->abFlags[0] & gdwBitMasks[2])
		{
			ptStats->nS1MinD = ptMonStats->El2MinD[nDifficulty];
			ptStats->nS1MaxD = ptMonStats->El2MaxD[nDifficulty];
		}
		else
		{
			ptStats->nElMinD = MonsterTblsScale((&ptMonLvl->DM)[nColumn][nDifficulty], ptMonStats->El2MinD[nDifficulty], 100);
			ptStats->nElMaxD = MonsterTblsScale((&ptMonLvl->DM)[nColumn][nDifficulty], ptMonStats->El2MaxD[nDifficulty], 100);
		}
		ptStats->nElDur = ptMonStats->El2Dur[nDifficulty];
	}
	if (dwFlags & 0x100)
	{
		if (ptMonStats->abFlags[0] & gdwBitMasks[2])
		{
			ptStats->nS1MinD = ptMonStats->El3MinD[nDifficulty];
			ptStats->nS1MaxD = ptMonStats->El3MaxD[nDifficulty];
		}
		else
		{
			ptStats->nElMinD = MonsterTblsScale((&ptMonLvl->DM)[nColumn][nDifficulty], ptMonStats->El3MinD[nDifficulty], 100);
			ptStats->nElMaxD = MonsterTblsScale((&ptMonLvl->DM)[nColumn][nDifficulty], ptMonStats->El3MaxD[nDifficulty], 100);
		}
		ptStats->nElDur = ptMonStats->El3Dur[nDifficulty];
	}
	return TRUE;
}

void __fastcall MonsterTblsFreeMonsterStats(void)
{
	if (sgtDataTables.ptMonsterStats)
	{
		DataTblsFreeBlock(sgtDataTables.ptMonsterStats);
		ExcelIndexFree(sgtDataTables.ptMonStatsIndex);
	}
	sgtDataTables.ptMonsterStats = NULL;
}

void __stdcall MonsterTblsSetVelocity(int nClass, int nVelocity)
{
#line 743
	D2ASSERT(sgtDataTables.ptMonsterStats);
	if (nClass >= 0 && nClass < sgtDataTables.nMonsterStats)
		sgtDataTables.ptMonsterStats[nClass].nVelocity = (short)nVelocity;
}

void __fastcall MonsterTblsLoadUniqueNameTable(HD2ARCHIVE hArchive, char *pszName, int nTable)
{
	EXCELFIELD tDesc[] =
	{
		{ "Name", EXCEL_TYPE_CALLWORD, 0, 0, (void *)DataTblsFindStringId },
		{ "end", EXCEL_TYPE_END, 0, 0, NULL },
	};

	if (nTable < 0 || nTable >= NUM_UNIQUE_NAME_TABLES)
		return;
	sgtUniqueNames.apwNames[nTable] = (WORD *)DataTblsAllocAndTokenize(hArchive, pszName, tDesc, &sgtUniqueNames.anNames[nTable], sizeof(WORD));
}

void __fastcall MonsterTblsFreeUniqueNames(void)
{
	int i;

	for (i = 0; i < NUM_UNIQUE_NAME_TABLES; i++)
	{
		if (sgtUniqueNames.apwNames[i])
		{
			DataTblsFreeBlock(sgtUniqueNames.apwNames[i]);
			sgtUniqueNames.apwNames[i] = NULL;
			sgtUniqueNames.anNames[i] = 0;
		}
	}
}

static Unicode sgwszNoName;

Unicode *MonsterTblsRollUniqueName(PTUNIT hUnit, int nTable)
{
	DWORD dwIndex;
	Unicode *pwszName;

	if (hUnit && sgtUniqueNames.anNames[nTable] > 0)
	{
		dwIndex = SeedRollRange(&hUnit->tSeed, sgtUniqueNames.anNames[nTable]);
		if (sgtUniqueNames.apwNames[nTable][dwIndex])
		{
			pwszName = StrGetStringByIndex(sgtUniqueNames.apwNames[nTable][dwIndex]);
			if (pwszName)
				return pwszName;
		}
	}
	return &sgwszNoName;
}

Unicode *__fastcall MonsterTblsGetRandomUniqueTitle(PTUNIT hUnit)
{
	return MonsterTblsRollUniqueName(hUnit, 0);
}

Unicode *__fastcall MonsterTblsGetRandomUniquePrefix(PTUNIT hUnit)
{
	return MonsterTblsRollUniqueName(hUnit, 1);
}

Unicode *__fastcall MonsterTblsRollUniqueSuffix(PTUNIT hUnit)
{
	return MonsterTblsRollUniqueName(hUnit, 2);
}

Unicode *__fastcall MonsterTblsRollUniqueAppellation(PTUNIT hUnit)
{
	return MonsterTblsRollUniqueName(hUnit, 3);
}

PTTREASURECLASSREC __fastcall MonsterTblsAddTreasureClass(const char *pszName)
{
	ExcelIndexAddStr(sgtDataTables.ptTreasureClassIndex, pszName);
	if (sgtDataTables.nTreasureClassExTbl % 16 == 0)
	{
#line 922
		sgtDataTables.ptTreasureClasses = (PTTREASURECLASSREC)ErrorManagerPoolRealloc(NULL, sgtDataTables.ptTreasureClasses, (sgtDataTables.nTreasureClassExTbl + 16) * sizeof(TREASURECLASSREC), D2_THIS_FILE, __LINE__, 0);
	}
	memset(&sgtDataTables.ptTreasureClasses[sgtDataTables.nTreasureClassExTbl], 0, sizeof(TREASURECLASSREC));
	return &sgtDataTables.ptTreasureClasses[sgtDataTables.nTreasureClassExTbl++];
}

void __fastcall MonsterTblsGrowTreasureClass(PTTREASURECLASSREC ptTC, int nNodes)
{
	PTTREASURECLASSNODE ptEntries;

#line 946
	ptEntries = (PTTREASURECLASSNODE)ErrorManagerPoolRealloc(NULL, ptTC->ptEntries, nNodes * sizeof(TREASURECLASSNODE), D2_THIS_FILE, __LINE__, 0);
	ptTC->ptEntries = ptEntries;
	memset(&ptEntries[ptTC->nNumEntries], 0, (nNodes - ptTC->nNumEntries) * sizeof(TREASURECLASSNODE));
	ptTC->nNumEntries = nNodes;
}

PTTREASURECLASSNODE __fastcall MonsterTblsAddTreasureClassNode(PTTREASURECLASSREC ptTC)
{
	int nNode;

	nNode = ptTC->nNumEntries;
	MonsterTblsGrowTreasureClass(ptTC, ptTC->nNumEntries + 1);
	ptTC->ptEntries[nNode].nClassicProb = ptTC->nClassicTotal;
	ptTC->ptEntries[nNode].nProb = ptTC->nTotal;
	return &ptTC->ptEntries[nNode];
}

void __fastcall MonsterTblsSetTreasureClassProb(PTTREASURECLASSREC ptTC, PTTREASURECLASSNODE ptNode, int nProb, BOOL bExpansion)
{
	int nNodeIdx;
	int nOldProb;
	int nDelta;
	int i;

	nNodeIdx = ptNode - ptTC->ptEntries;
	if (nNodeIdx == ptTC->nNumEntries - 1)
		nOldProb = ptTC->nTotal - ptNode->nProb;
	else
		nOldProb = ptTC->ptEntries[nNodeIdx + 1].nProb - ptNode->nProb;
	if (nOldProb != nProb)
	{
		nDelta = nProb - nOldProb;
		ptTC->nTotal += nDelta;
		for (i = nNodeIdx + 1; i < ptTC->nNumEntries; i++)
			ptTC->ptEntries[i].nProb += nDelta;
	}
	if (!bExpansion)
	{
		if (nNodeIdx == ptTC->nNumEntries - 1)
			nOldProb = ptTC->nClassicTotal - ptNode->nClassicProb;
		else
			nOldProb = ptTC->ptEntries[nNodeIdx + 1].nClassicProb - ptNode->nClassicProb;
		if (nOldProb != nProb)
		{
			nDelta = nProb - nOldProb;
			ptTC->nClassicTotal += nDelta;
			for (i = nNodeIdx + 1; i < ptTC->nNumEntries; i++)
				ptTC->ptEntries[i].nClassicProb += nDelta;
		}
	}
}

static __inline int __fastcall MonsterTblsScale(int nValue, int nFactor, int nDivisor)
{
	int nResult;

	if (nDivisor == 0)
		return 0;
	if (nValue > 0x100000)
	{
		if (nDivisor > nValue >> 4)
		{
			__int64 nResult64 = nValue;

			nResult64 *= nFactor;
			nResult64 /= nDivisor;
			return (int)nResult64;
		}
		nResult = nValue / nDivisor;
		nResult *= nFactor;
		return nResult;
	}
	if (nFactor > 0x10000)
	{
		if (nDivisor > nFactor >> 4)
		{
			__int64 nResult64 = nValue;

			nResult64 *= nFactor;
			nResult64 /= nDivisor;
			return (int)nResult64;
		}
		nResult = nFactor / nDivisor;
		nResult *= nValue;
		return nResult;
	}
	nResult = nValue * nFactor;
	nResult /= nDivisor;
	return nResult;
}

static __inline void MonsterTblsAddItemTreasureClasses(void)
{
	char szCode[8];
	char szName[32];
	int *pnItems;
	PTITEMTYPESTXT ptType;
	PTITEMTYPESTXT ptItemType;
	PTTREASURECLASSREC ptTC;
	PTITEMSTXT ptItem;
	PTTREASURECLASSNODE ptNode;
	int nRarity;
	int nProb;
	int nType;
	int nLevel;
	int i;

	MonsterTblsAddTreasureClass("");
	pnItems = (int *)ItemTblsGetItemStatsDesc();
	for (nType = 0; nType < sgptDataTables->nNumItemTypes; nType++)
	{
		ptType = ItemTypesGetRec(nType);
		if (!ptType)
			break;
		if (!ptType->treasureclass)
			continue;
		sgwItemTypeClasses++;
		for (nLevel = TC_LEVEL_STEP; nLevel <= 96; nLevel += TC_LEVEL_STEP)
		{
			if (!ExcelIndexGetCodeFromIndex(sgtDataTables.ptItemTypesIndex, nType, szCode))
				continue;
			SStrPrintf(szName, sizeof(szName), "%s%d", szCode, nLevel);
			ptTC = MonsterTblsAddTreasureClass(szName);
			if (!ptTC)
				continue;
			ptTC->nPicks = 1;
			ptTC->wGroup = 0;
			ptTC->wLevel = (WORD)(nLevel - TC_LEVEL_STEP);
			for (i = 0; i < *pnItems; i++)
			{
				ptItem = ItemTblsGetItemStats(i);
				if (!ptItem)
					continue;
				if (ptItem->quest)
					continue;
				if (!ptItem->spawnable)
					continue;
				if (!ITEMSIsAByIndex(i, nType))
					continue;
				if (nType != 38 && ITEMSIsAByIndex(i, 38))
					continue;
				if (ptItem->level <= nLevel - TC_LEVEL_STEP)
					continue;
				if (ptItem->level > nLevel)
					continue;
				ptItemType = ItemTypesGetRec(ptItem->type);
				if (!ptItemType)
					continue;
				nRarity = ptItemType->rarity;
				nProb = max(nRarity, 1);
				ptNode = MonsterTblsAddTreasureClassNode(ptTC);
				ptNode->wIndex = (WORD)i;
				if (ptItem->version >= 100)
					ptNode->bFlags |= TCNODE_EXPANSION;
				MonsterTblsSetTreasureClassProb(ptTC, ptNode, nProb, ptItem->version >= 100);
			}
		}
	}
}

static __inline char *MonsterTblsStripQuotes(char *pszText)
{
	char *psz;

	if (*pszText == '"')
		pszText++;
	for (psz = pszText; *psz; psz++)
	{
		if (*psz == '"')
			*psz = 0;
	}
	return pszText;
}

static __inline char *MonsterTblsCutText(char **ppszText, char chCut)
{
	char *pszToken;

	pszToken = *ppszText;
	*ppszText = strchr(pszToken, chCut);
	if (*ppszText)
		*(*ppszText)++ = 0;
	return pszToken;
}

static __inline int MonsterTblsCutNumber(char **ppszText, char chCut)
{
	char *pszNumber;
	int nNumber;

	pszNumber = MonsterTblsCutText(ppszText, chCut);
	nNumber = atoi(pszNumber);
	return nNumber;
}

static __inline BOOL MonsterTblsLoadTreasureClassItem(PTTREASURECLASSREC ptTC, char *pszItem, int nProb, int nRow, int nItemColumn)
{
	DWORD dwCode;
	PTTREASURECLASSNODE ptNode;
	PTITEMSTXT ptItem;
	char *pszArgs;
	char *pszArg;
	int nIndex;
	int nItem;
	int nUniqueItem;
	int nSetItem;

	if (nProb <= 0)
	{
		ErrorManagerLog("Found a treasure class item with 0 chance!  (Line:%d  Item:%d)\n", nRow, nItemColumn);
		return FALSE;
	}
	pszItem = MonsterTblsStripQuotes(pszItem);
	pszArgs = pszItem;
	MonsterTblsCutText(&pszArgs, ',');
	ptItem = NULL;
	if (strlen(pszItem) <= 4)
	{
		DataTblsNameToCode(pszItem, &dwCode);
		ptItem = ItemTblsFindItemByCode(dwCode, &nItem);
	}
	if (ptItem)
	{
		ptNode = MonsterTblsAddTreasureClassNode(ptTC);
		ptNode->wIndex = (WORD)nItem;
		if (ptItem->version >= 100)
			ptNode->bFlags |= TCNODE_EXPANSION;
		MonsterTblsSetTreasureClassProb(ptTC, ptNode, nProb, ptItem->version >= 100);
	}
	else if ((nIndex = ExcelIndexGetIndexFromStr(sgtDataTables.ptTreasureClassIndex, pszItem, 0)) > 0)
	{
		ptNode = MonsterTblsAddTreasureClassNode(ptTC);
		ptNode->wIndex = (WORD)nIndex;
		ptNode->bFlags |= TCNODE_TREASURECLASS;
		if (sgtDataTables.ptTreasureClasses[nIndex].nClassicTotal == 0)
			ptNode->bFlags |= TCNODE_EXPANSION;
		MonsterTblsSetTreasureClassProb(ptTC, ptNode, nProb, sgtDataTables.ptTreasureClasses[nIndex].nClassicTotal == 0);
	}
	else if (sgtDataTables.ptUniqueItemsIndex && (nIndex = ExcelIndexGetIndexFromStr(sgtDataTables.ptUniqueItemsIndex, pszItem, 0)) > 0)
	{
		ptNode = MonsterTblsAddTreasureClassNode(ptTC);
		ItemTblsFindItemByCode(sgtDataTables.ptUniqueItemsTxt[nIndex].code, &nUniqueItem);
		ptNode->wIndex = (WORD)nUniqueItem;
		ptNode->bFlags |= TCNODE_UNIQUE;
		ptNode->bFlags |= TCNODE_EXPANSION;
		ptNode->wSpecial = (WORD)nIndex;
		MonsterTblsSetTreasureClassProb(ptTC, ptNode, nProb, TRUE);
	}
	else if (sgtDataTables.ptSetItemsIndex && (nIndex = ExcelIndexGetIndexFromStr(sgtDataTables.ptSetItemsIndex, pszItem, 0)) >= 0)
	{
		ptNode = MonsterTblsAddTreasureClassNode(ptTC);
		ItemTblsFindItemByCode(sgtDataTables.ptSetItemsTxt[nIndex].item, &nSetItem);
		ptNode->wIndex = (WORD)nSetItem;
		ptNode->bFlags |= TCNODE_SET;
		ptNode->bFlags |= TCNODE_EXPANSION;
		ptNode->wSpecial = (WORD)nIndex;
		MonsterTblsSetTreasureClassProb(ptTC, ptNode, nProb, TRUE);
	}
	else
	{
		ErrorManagerLog("Couldn't parse treasure class item!  (Line:%d  Item:%d)\n", nRow, nItemColumn);
		return FALSE;
	}
	if (pszArgs)
	{
		while (pszArgs)
		{
			pszArg = MonsterTblsCutText(&pszArgs, '=');
			if (!pszArgs)
			{
				ErrorManagerLog("Couldn't parse treasure class modifier!  (Line:%d  Item:%d)\n", nRow, nItemColumn);
				break;
			}
			if (!strcmp(pszArg, "mul"))
				ptNode->wSpecial = (WORD)MonsterTblsCutNumber(&pszArgs, ',');
			else if (!strcmp(pszArg, "cu"))
				ptNode->awQuality[3] = (WORD)MonsterTblsCutNumber(&pszArgs, ',');
			else if (!strcmp(pszArg, "cs"))
				ptNode->awQuality[2] = (WORD)MonsterTblsCutNumber(&pszArgs, ',');
			else if (!strcmp(pszArg, "cr"))
				ptNode->awQuality[1] = (WORD)MonsterTblsCutNumber(&pszArgs, ',');
			else if (!strcmp(pszArg, "cm"))
				ptNode->awQuality[0] = (WORD)MonsterTblsCutNumber(&pszArgs, ',');
			else if (!strcmp(pszArg, "ce"))
				ptNode->awQuality[4] = (WORD)MonsterTblsCutNumber(&pszArgs, ',');
			else if (!strcmp(pszArg, "cg"))
				ptNode->awQuality[5] = (WORD)MonsterTblsCutNumber(&pszArgs, ',');
			else if (!strcmp(pszArg, "ma"))
				ptNode->wSpecial = (WORD)MonsterTblsCutNumber(&pszArgs, ',');
			else if (!strcmp(pszArg, "mg"))
				ptNode->wSpecial = (WORD)MonsterTblsCutNumber(&pszArgs, ',');
			else
			{
				ErrorManagerLog("Couldn't parse treasure class modifier!  (Line:%d  Item:%d)\n", nRow, nItemColumn);
				break;
			}
		}
	}
	return TRUE;
}

PTTREASURECLASSREC __stdcall MonsterTblsFindTreasureClass(const char *pszName)
{
	int nIndex;

	nIndex = ExcelIndexGetIndexFromStr(sgtDataTables.ptTreasureClassIndex, pszName, 0);
	return nIndex >= 0 ? &sgtDataTables.ptTreasureClasses[nIndex] : NULL;
}

PTTREASURECLASSREC __stdcall MonsterTblsGetTreasureClassRec(WORD wIndex, int nLevel)
{
	PTTREASURECLASSREC ptTC;
	PTTREASURECLASSREC ptNext;

	if (wIndex <= 0 || wIndex >= sgtDataTables.nTreasureClassExTbl)
		return NULL;
	ptTC = &sgtDataTables.ptTreasureClasses[wIndex];
	if (nLevel <= 0 || !ptTC->wGroup)
		return ptTC;
	for (ptNext = ptTC + 1; ptNext->wGroup == ptTC->wGroup && (short)ptNext->wLevel <= nLevel; ptNext++)
		ptTC = ptNext;
	return ptTC;
}

int __stdcall MonsterTblsGetTreasureClassName(int nIndex, char *pszName)
{
	return 0;
}

PTTREASURECLASSREC __stdcall MonsterTblsGetChestTreasureClass(int nDifficulty, int nAct, int nIndex)
{
	return sgtDataTables.aptChestTreasureClass[MonsterTblsClamp(nDifficulty, 0, NUM_DIFFICULTY_LEVELS - 1)][MonsterTblsClamp(nAct, 0, NUM_ACTS - 1)][MonsterTblsClamp(nIndex, 0, OBJECT_TREASURE_LEVEL_MAX - 1)];
}

static const char *sgcszChestDifficulty[NUM_DIFFICULTY_LEVELS] = { "", " (N)", " (H)" };
static const char *sgcszChestLevel[OBJECT_TREASURE_LEVEL_MAX] = { "A", "B", "C" };

static void MonsterTblsLoadTreasureClassEx(HD2ARCHIVE hArchive);

void __fastcall MonsterTblsFindChestTreasureClasses(void);

static void sLoadTreasureClasses(HD2ARCHIVE hArchive)
{
#line 1534
	sgtDataTables.ptTreasureClassIndex = ExcelIndexCreate(D2_THIS_FILE, __LINE__);
	MonsterTblsAddItemTreasureClasses();
	MonsterTblsLoadTreasureClassEx(hArchive);
	MonsterTblsFindChestTreasureClasses();
#line 1542
	D2ASSERT(sgtDataTables.nTreasureClassExTbl < USHRT_MAX);
}

void __fastcall MonsterTblsLoadTreasureClasses(HD2ARCHIVE hArchive)
{
	sLoadTreasureClasses(hArchive);
}

static void MonsterTblsLoadTreasureClassEx(HD2ARCHIVE hArchive)
{
	EXCELFIELD tDesc[] =
	{
		{ "treasure class", EXCEL_TYPE_STRING, 32, offsetof(TREASURECLASSTXT, treasure_class), NULL },
		{ "group", EXCEL_TYPE_WORD, 0, offsetof(TREASURECLASSTXT, group), NULL },
		{ "level", EXCEL_TYPE_WORD, 0, offsetof(TREASURECLASSTXT, level), NULL },
		{ "picks", EXCEL_TYPE_DWORD, 0, offsetof(TREASURECLASSTXT, picks), NULL },
		{ "unique", EXCEL_TYPE_WORD, 0, offsetof(TREASURECLASSTXT, unique), NULL },
		{ "set", EXCEL_TYPE_WORD, 0, offsetof(TREASURECLASSTXT, set), NULL },
		{ "rare", EXCEL_TYPE_WORD, 0, offsetof(TREASURECLASSTXT, rare), NULL },
		{ "magic", EXCEL_TYPE_WORD, 0, offsetof(TREASURECLASSTXT, magic), NULL },
		{ "nodrop", EXCEL_TYPE_DWORD, 0, offsetof(TREASURECLASSTXT, nodrop), NULL },
		{ "item1", EXCEL_TYPE_STRING, 64, offsetof(TREASURECLASSTXT, item[0]), NULL },
		{ "prob1", EXCEL_TYPE_DWORD, 0, offsetof(TREASURECLASSTXT, prob[0]), NULL },
		{ "item2", EXCEL_TYPE_STRING, 64, offsetof(TREASURECLASSTXT, item[1]), NULL },
		{ "prob2", EXCEL_TYPE_DWORD, 0, offsetof(TREASURECLASSTXT, prob[1]), NULL },
		{ "item3", EXCEL_TYPE_STRING, 64, offsetof(TREASURECLASSTXT, item[2]), NULL },
		{ "prob3", EXCEL_TYPE_DWORD, 0, offsetof(TREASURECLASSTXT, prob[2]), NULL },
		{ "item4", EXCEL_TYPE_STRING, 64, offsetof(TREASURECLASSTXT, item[3]), NULL },
		{ "prob4", EXCEL_TYPE_DWORD, 0, offsetof(TREASURECLASSTXT, prob[3]), NULL },
		{ "item5", EXCEL_TYPE_STRING, 64, offsetof(TREASURECLASSTXT, item[4]), NULL },
		{ "prob5", EXCEL_TYPE_DWORD, 0, offsetof(TREASURECLASSTXT, prob[4]), NULL },
		{ "item6", EXCEL_TYPE_STRING, 64, offsetof(TREASURECLASSTXT, item[5]), NULL },
		{ "prob6", EXCEL_TYPE_DWORD, 0, offsetof(TREASURECLASSTXT, prob[5]), NULL },
		{ "item7", EXCEL_TYPE_STRING, 64, offsetof(TREASURECLASSTXT, item[6]), NULL },
		{ "prob7", EXCEL_TYPE_DWORD, 0, offsetof(TREASURECLASSTXT, prob[6]), NULL },
		{ "item8", EXCEL_TYPE_STRING, 64, offsetof(TREASURECLASSTXT, item[7]), NULL },
		{ "prob8", EXCEL_TYPE_DWORD, 0, offsetof(TREASURECLASSTXT, prob[7]), NULL },
		{ "item9", EXCEL_TYPE_STRING, 64, offsetof(TREASURECLASSTXT, item[8]), NULL },
		{ "prob9", EXCEL_TYPE_DWORD, 0, offsetof(TREASURECLASSTXT, prob[8]), NULL },
		{ "item10", EXCEL_TYPE_STRING, 64, offsetof(TREASURECLASSTXT, item[9]), NULL },
		{ "prob10", EXCEL_TYPE_DWORD, 0, offsetof(TREASURECLASSTXT, prob[9]), NULL },
		{ "end", EXCEL_TYPE_END, 0, 0, NULL },
	};
	PTTREASURECLASSTXT ptTxt;
	int nRows;
	int i;
	PTTREASURECLASSREC ptTC;
	int j;

	ptTxt = (PTTREASURECLASSTXT)DataTblsAllocAndTokenize(hArchive, "treasureclassex", tDesc, &nRows, sizeof(TREASURECLASSTXT));
	for (i = 0; i < nRows; i++)
	{
		if (!ptTxt[i].treasure_class[0])
			break;
		ptTC = MonsterTblsAddTreasureClass(ptTxt[i].treasure_class);
		if (!ptTC)
			continue;
		if (ptTxt[i].group)
			ptTC->wGroup = ptTxt[i].group + sgwItemTypeClasses;
		ptTC->wLevel = ptTxt[i].level;
		ptTC->nPicks = ptTxt[i].picks;
		if (!ptTC->nPicks)
			ptTC->nPicks = 1;
		ptTC->nNoDrop = ptTxt[i].nodrop;
		for (j = 0; j < 6; j++)
			ptTC->awQuality[j] = (&ptTxt[i].magic)[j];
		for (j = 0; j < 10; j++)
		{
			if (!ptTxt[i].item[j][0])
				break;
			MonsterTblsLoadTreasureClassItem(ptTC, ptTxt[i].item[j], ptTxt[i].prob[j], i, j);
		}
	}
	DataTblsFreeBlock(ptTxt);
}

static void sFreeTreasureClasses(void)
{
	int i;

	ExcelIndexFree(sgtDataTables.ptTreasureClassIndex);
	for (i = 0; i < sgtDataTables.nTreasureClassExTbl; i++)
	{
		if (sgtDataTables.ptTreasureClasses[i].ptEntries)
		{
#line 1587
			D2FREEPOOL(NULL, sgtDataTables.ptTreasureClasses[i].ptEntries);
		}
	}
#line 1591
	D2FREEPOOL(NULL, sgtDataTables.ptTreasureClasses);
	sgtDataTables.ptTreasureClasses = NULL;
	sgtDataTables.nTreasureClassExTbl = 0;
}

void __fastcall MonsterTblsFreeTreasureClasses(void)
{
	sFreeTreasureClasses();
}

void *__fastcall MonsterTblsGetTreasureClassDesc(void)
{
#line 1694
	ErrorManagerWarn("should never call this function in expansion", D2_THIS_FILE, __LINE__);
	return NULL;
}

PTMONITEMPERCENTTXT __fastcall MonsterTblsLoadMonItemPercent(HD2ARCHIVE hArchive)
{
	EXCELFIELD tDesc[] =
		{
			{"HeartPercent", EXCEL_TYPE_BYTE, 0, offsetof(MONITEMPERCENTTXT, HeartPercent), NULL},
			{"BodyPartPercent", EXCEL_TYPE_BYTE, 0, offsetof(MONITEMPERCENTTXT, BodyPartPercent), NULL},
			{"TreasureClassPercent", EXCEL_TYPE_BYTE, 0, offsetof(MONITEMPERCENTTXT, TreasureClassPercent), NULL},
			{"ComponentPercent", EXCEL_TYPE_BYTE, 0, offsetof(MONITEMPERCENTTXT, ComponentPercent), NULL},
			{"end", EXCEL_TYPE_END, 0, 0, NULL},
	};

	sgtMonItemPercentDataTblDesc.ptPercent = (PTMONITEMPERCENTTXT)DataTblsAllocAndTokenize(hArchive, "monitempercent", tDesc, &sgtMonItemPercentDataTblDesc.nSize, sizeof(MONITEMPERCENTTXT));
	return sgtMonItemPercentDataTblDesc.ptPercent;
}

void __fastcall MonsterTblsFreeMonItemPercent(void)
{
	DataTblsFreeBlock(sgtMonItemPercentDataTblDesc.ptPercent);
}

MONITEMPERCENTDATATBLDESC *__fastcall MonsterTblsGetMonItemPercentDesc(void)
{
	return &sgtMonItemPercentDataTblDesc;
}

PTMONITEMPERCENTTXT __stdcall MonsterTblsGetMonItemPercent(int nIndex)
{
	if (nIndex < sgtMonItemPercentDataTblDesc.nSize && nIndex != -1)
	{
#line 1740
		D2ASSERT(sgtMonItemPercentDataTblDesc.ptPercent);
#line 1741
		D2ASSERT((sgtMonItemPercentDataTblDesc.ptPercent + nIndex));
		return sgtMonItemPercentDataTblDesc.ptPercent + nIndex;
	}
	return NULL;
}

void __fastcall MonsterTblsLoadMonUMods(HD2ARCHIVE hArchive)
{
	EXCELFIELD tDesc[] =
	{
		{ "uniquemod", EXCEL_TYPE_ADDNAMEWORD, 0, offsetof(MONUMODTXT, uniquemod), &sgtDataTables.ptMonUModIndex },
		{ "version", EXCEL_TYPE_WORD, 0, offsetof(MONUMODTXT, version), NULL },
		{ "enabled", EXCEL_TYPE_BYTE, 0, offsetof(MONUMODTXT, enabled), NULL },
		{ "xfer", EXCEL_TYPE_BYTE, 0, offsetof(MONUMODTXT, xfer), NULL },
		{ "champion", EXCEL_TYPE_BYTE, 0, offsetof(MONUMODTXT, champion), NULL },
		{ "fpick", EXCEL_TYPE_BYTE, 0, offsetof(MONUMODTXT, fpick), NULL },
		{ "exclude1", EXCEL_TYPE_NAMETOWORD, 0, offsetof(MONUMODTXT, exclude[0]), &sgtDataTables.ptMonTypeIndex },
		{ "exclude2", EXCEL_TYPE_NAMETOWORD, 0, offsetof(MONUMODTXT, exclude[1]), &sgtDataTables.ptMonTypeIndex },
		{ "cpick", EXCEL_TYPE_WORD, 0, offsetof(MONUMODTXT, cpick[0]), NULL },
		{ "cpick (N)", EXCEL_TYPE_WORD, 0, offsetof(MONUMODTXT, cpick[1]), NULL },
		{ "cpick (H)", EXCEL_TYPE_WORD, 0, offsetof(MONUMODTXT, cpick[2]), NULL },
		{ "upick", EXCEL_TYPE_WORD, 0, offsetof(MONUMODTXT, upick[0]), NULL },
		{ "upick (N)", EXCEL_TYPE_WORD, 0, offsetof(MONUMODTXT, upick[1]), NULL },
		{ "upick (H)", EXCEL_TYPE_WORD, 0, offsetof(MONUMODTXT, upick[2]), NULL },
		{ "constants", EXCEL_TYPE_DWORD, 0, offsetof(MONUMODTXT, constants), NULL },
		{ "end", EXCEL_TYPE_END, 0, 0, NULL },
	};

#line 1775
	sgtDataTables.ptMonUModIndex = ExcelIndexCreate(D2_THIS_FILE, __LINE__);
	sgtDataTables.ptMonUModTxt = (PTMONUMODTXT)DataTblsAllocAndTokenize(hArchive, "monumod", tDesc, &sgtDataTables.nNumMonUMods, sizeof(MONUMODTXT));
	if (sgtDataTables.nNumMonUMods > MAX_MONUMODS)
	{
		ErrorManagerLog("monumod.txt exceeded %d entries", MAX_MONUMODS);
		sgtDataTables.nNumMonUMods = MAX_MONUMODS;
	}
}

void __fastcall MonsterTblsFreeMonUMods(void)
{
	if (sgtDataTables.ptMonUModIndex)
	{
		ExcelIndexFree(sgtDataTables.ptMonUModIndex);
		sgtDataTables.ptMonUModIndex = NULL;
	}
	if (sgtDataTables.ptMonUModTxt)
	{
		DataTblsFreeBlock(sgtDataTables.ptMonUModTxt);
		sgtDataTables.ptMonUModTxt = NULL;
	}
	sgtDataTables.nNumMonUMods = 0;
}

void __fastcall MonsterTblsLoadSuperUniques(HD2ARCHIVE hArchive)
{
	EXCELFIELD tDesc[] =
	{
		{ "Superunique", EXCEL_TYPE_ADDNAMEWORD, 0, offsetof(SUPERUNIQUESTXT, Superunique), &sgtDataTables.ptSuperUniquesIndex },
		{ "Name", EXCEL_TYPE_CALLWORD, 0, offsetof(SUPERUNIQUESTXT, Name), (void *)DataTblsFindStringId },
		{ "Class", EXCEL_TYPE_NAMETODWORD, 0, offsetof(SUPERUNIQUESTXT, Class), &sgtDataTables.ptMonStatsIndex },
		{ "hcIdx", EXCEL_TYPE_DWORD, 0, offsetof(SUPERUNIQUESTXT, hcIdx), NULL },
		{ "MonSound", EXCEL_TYPE_NAMETODWORD, 0, offsetof(SUPERUNIQUESTXT, MonSound), &sgtDataTables.ptMonSoundsIndex },
		{ "Mod1", EXCEL_TYPE_DWORD, 0, offsetof(SUPERUNIQUESTXT, Mod1), NULL },
		{ "Mod2", EXCEL_TYPE_DWORD, 0, offsetof(SUPERUNIQUESTXT, Mod2), NULL },
		{ "Mod3", EXCEL_TYPE_DWORD, 0, offsetof(SUPERUNIQUESTXT, Mod3), NULL },
		{ "MinGrp", EXCEL_TYPE_DWORD, 0, offsetof(SUPERUNIQUESTXT, MinGrp), NULL },
		{ "MaxGrp", EXCEL_TYPE_DWORD, 0, offsetof(SUPERUNIQUESTXT, MaxGrp), NULL },
		{ "AutoPos", EXCEL_TYPE_BYTE, 0, offsetof(SUPERUNIQUESTXT, AutoPos), NULL },
		{ "EClass", EXCEL_TYPE_BYTE, 0, offsetof(SUPERUNIQUESTXT, EClass), NULL },
		{ "Stacks", EXCEL_TYPE_BYTE, 0, offsetof(SUPERUNIQUESTXT, Stacks), NULL },
		{ "Replaceable", EXCEL_TYPE_BYTE, 0, offsetof(SUPERUNIQUESTXT, Replaceable), NULL },
		{ "Utrans", EXCEL_TYPE_BYTE, 0, offsetof(SUPERUNIQUESTXT, Utrans[0]), NULL },
		{ "Utrans(N)", EXCEL_TYPE_BYTE, 0, offsetof(SUPERUNIQUESTXT, Utrans[1]), NULL },
		{ "Utrans(H)", EXCEL_TYPE_BYTE, 0, offsetof(SUPERUNIQUESTXT, Utrans[2]), NULL },
		{ "TC", EXCEL_TYPE_NAMETOWORD, 0, offsetof(SUPERUNIQUESTXT, TC[0]), &sgtDataTables.ptTreasureClassIndex },
		{ "TC(N)", EXCEL_TYPE_NAMETOWORD, 0, offsetof(SUPERUNIQUESTXT, TC[1]), &sgtDataTables.ptTreasureClassIndex },
		{ "TC(H)", EXCEL_TYPE_NAMETOWORD, 0, offsetof(SUPERUNIQUESTXT, TC[2]), &sgtDataTables.ptTreasureClassIndex },
		{ "end", EXCEL_TYPE_END, 0, 0, NULL },
	};
	int ii;

#line 1842
	sgtDataTables.ptSuperUniquesIndex = ExcelIndexCreate(D2_THIS_FILE, __LINE__);
	sgtDataTables.ptSuperUniquesTxt = (PTSUPERUNIQUESTXT)DataTblsAllocAndTokenize(hArchive, "superuniques", tDesc, &sgtDataTables.nNumSuperUniques, sizeof(SUPERUNIQUESTXT));
	if (sgtDataTables.nNumSuperUniques >= MAX_SUPERUNIQUES)
	{
		if (sgtDataTables.bCompileTables)
			ErrorManagerLog("Cut off superuniques at %d entries", MAX_SUPERUNIQUES);
		sgtDataTables.nNumSuperUniques = MAX_SUPERUNIQUES;
	}
	for (ii = 0; ii < NUM_SUPERUNIQUE_LOOKUPS; ii++)
		sgtDataTables.pwSuperUniqueLookup[ii] = (WORD)SUPERUNIQUE_NONE;
	for (ii = 0; ii < sgtDataTables.nNumSuperUniques; ii++)
	{
		if (sgtDataTables.ptSuperUniquesTxt[ii].hcIdx >= 0 && sgtDataTables.ptSuperUniquesTxt[ii].hcIdx < NUM_SUPERUNIQUE_LOOKUPS)
		{
			if (sgtDataTables.pwSuperUniqueLookup[sgtDataTables.ptSuperUniquesTxt[ii].hcIdx] != (WORD)SUPERUNIQUE_NONE)
			{
				if (sgtDataTables.bCompileTables)
					ErrorManagerLog("Duplicate hcIdx (%d) -- index must be unique.", sgtDataTables.ptSuperUniquesTxt[ii].hcIdx);
			}
			else
				sgtDataTables.pwSuperUniqueLookup[sgtDataTables.ptSuperUniquesTxt[ii].hcIdx] = (WORD)ii;
		}
		else if (sgtDataTables.bCompileTables)
			ErrorManagerLog("Invalid hcIdx (%d) -- value must be between 0 and %d.", sgtDataTables.ptSuperUniquesTxt[ii].hcIdx, NUM_SUPERUNIQUE_LOOKUPS - 1);
	}
	for (ii = 0; ii < NUM_SUPERUNIQUE_LOOKUPS; ii++)
	{
		if (sgtDataTables.pwSuperUniqueLookup[ii] == SUPERUNIQUE_NONE && sgtDataTables.bCompileTables)
			ErrorManagerLog("Missing hcIdx (%d) -- index incomplete", ii);
#line 1896
		D2ASSERT(sgtDataTables.pwSuperUniqueLookup[ii] != SUPERUNIQUE_NONE);
	}
}

void __fastcall MonsterTblsFreeSuperUniques(void)
{
	if (sgtDataTables.ptSuperUniquesIndex)
		ExcelIndexFree(sgtDataTables.ptSuperUniquesIndex);
	if (sgtDataTables.ptSuperUniquesTxt)
	{
		DataTblsFreeBlock(sgtDataTables.ptSuperUniquesTxt);
		sgtDataTables.ptSuperUniquesTxt = NULL;
	}
	sgtDataTables.nNumSuperUniques = 0;
}

PTSUPERUNIQUESTXT __stdcall MonsterTblsGetSuperUnique(int nIndex)
{
	if (nIndex >= sgtDataTables.nNumSuperUniques)
		return NULL;
	return &sgtDataTables.ptSuperUniquesTxt[nIndex];
}

int __stdcall MonsterTblsGetNumSuperUniques(void)
{
	return sgtDataTables.nNumSuperUniques;
}

void __fastcall MonsterTblsLoadHirelings(HD2ARCHIVE hArchive)
{
	EXCELFIELD tDesc[] =
	{
		{ "version", EXCEL_TYPE_WORD, 0, offsetof(HIRELINGTXT, version), NULL },
		{ "id", EXCEL_TYPE_DWORD, 0, offsetof(HIRELINGTXT, nId), NULL },
		{ "class", EXCEL_TYPE_DWORD, 0, offsetof(HIRELINGTXT, Class), NULL },
		{ "act", EXCEL_TYPE_DWORD, 0, offsetof(HIRELINGTXT, act), NULL },
		{ "difficulty", EXCEL_TYPE_DWORD, 0, offsetof(HIRELINGTXT, difficulty), NULL },
		{ "seller", EXCEL_TYPE_DWORD, 0, offsetof(HIRELINGTXT, seller), NULL },
		{ "gold", EXCEL_TYPE_DWORD, 0, offsetof(HIRELINGTXT, gold), NULL },
		{ "level", EXCEL_TYPE_DWORD, 0, offsetof(HIRELINGTXT, level), NULL },
		{ "namefirst", EXCEL_TYPE_STRING, 32, offsetof(HIRELINGTXT, namefirst), NULL },
		{ "namelast", EXCEL_TYPE_STRING, 32, offsetof(HIRELINGTXT, namelast), NULL },
		{ "exp/lvl", EXCEL_TYPE_DWORD, 0, offsetof(HIRELINGTXT, exp_lvl), NULL },
		{ "hp", EXCEL_TYPE_DWORD, 0, offsetof(HIRELINGTXT, hp), NULL },
		{ "hp/lvl", EXCEL_TYPE_DWORD, 0, offsetof(HIRELINGTXT, hp_lvl), NULL },
		{ "defense", EXCEL_TYPE_DWORD, 0, offsetof(HIRELINGTXT, defense), NULL },
		{ "def/lvl", EXCEL_TYPE_DWORD, 0, offsetof(HIRELINGTXT, def_lvl), NULL },
		{ "str", EXCEL_TYPE_DWORD, 0, offsetof(HIRELINGTXT, str), NULL },
		{ "str/lvl", EXCEL_TYPE_DWORD, 0, offsetof(HIRELINGTXT, str_lvl), NULL },
		{ "dex", EXCEL_TYPE_DWORD, 0, offsetof(HIRELINGTXT, dex), NULL },
		{ "dex/lvl", EXCEL_TYPE_DWORD, 0, offsetof(HIRELINGTXT, dex_lvl), NULL },
		{ "ar", EXCEL_TYPE_DWORD, 0, offsetof(HIRELINGTXT, ar), NULL },
		{ "ar/lvl", EXCEL_TYPE_DWORD, 0, offsetof(HIRELINGTXT, ar_lvl), NULL },
		{ "share", EXCEL_TYPE_DWORD, 0, offsetof(HIRELINGTXT, share), NULL },
		{ "dmg-min", EXCEL_TYPE_DWORD, 0, offsetof(HIRELINGTXT, dmg_min), NULL },
		{ "dmg-max", EXCEL_TYPE_DWORD, 0, offsetof(HIRELINGTXT, dmg_max), NULL },
		{ "dmg/lvl", EXCEL_TYPE_DWORD, 0, offsetof(HIRELINGTXT, dmg_lvl), NULL },
		{ "resist", EXCEL_TYPE_DWORD, 0, offsetof(HIRELINGTXT, resist), NULL },
		{ "resist/lvl", EXCEL_TYPE_DWORD, 0, offsetof(HIRELINGTXT, resist_lvl), NULL },
		{ "hiredesc", EXCEL_TYPE_CODETOBYTE, 0, offsetof(HIRELINGTXT, hiredesc), &sgtDataTables.ptHireDescIndex },
		{ "defaultchance", EXCEL_TYPE_DWORD, 0, offsetof(HIRELINGTXT, defaultchance), NULL },
		{ "skill1", EXCEL_TYPE_NAMETODWORD, 0, offsetof(HIRELINGTXT, skill[0]), &sgtDataTables.ptSkillsIndex },
		{ "mode1", EXCEL_TYPE_BYTE, 0, offsetof(HIRELINGTXT, mode[0]), NULL },
		{ "chance1", EXCEL_TYPE_DWORD, 0, offsetof(HIRELINGTXT, chance[0]), NULL },
		{ "chanceperlvl1", EXCEL_TYPE_DWORD, 0, offsetof(HIRELINGTXT, chanceperlvl[0]), NULL },
		{ "level1", EXCEL_TYPE_BYTE, 0, offsetof(HIRELINGTXT, skilllevel[0]), NULL },
		{ "lvlperlvl1", EXCEL_TYPE_BYTE, 0, offsetof(HIRELINGTXT, lvlperlvl[0]), NULL },
		{ "skill2", EXCEL_TYPE_NAMETODWORD, 0, offsetof(HIRELINGTXT, skill[1]), &sgtDataTables.ptSkillsIndex },
		{ "mode2", EXCEL_TYPE_BYTE, 0, offsetof(HIRELINGTXT, mode[1]), NULL },
		{ "chance2", EXCEL_TYPE_DWORD, 0, offsetof(HIRELINGTXT, chance[1]), NULL },
		{ "chanceperlvl2", EXCEL_TYPE_DWORD, 0, offsetof(HIRELINGTXT, chanceperlvl[1]), NULL },
		{ "level2", EXCEL_TYPE_BYTE, 0, offsetof(HIRELINGTXT, skilllevel[1]), NULL },
		{ "lvlperlvl2", EXCEL_TYPE_BYTE, 0, offsetof(HIRELINGTXT, lvlperlvl[1]), NULL },
		{ "skill3", EXCEL_TYPE_NAMETODWORD, 0, offsetof(HIRELINGTXT, skill[2]), &sgtDataTables.ptSkillsIndex },
		{ "mode3", EXCEL_TYPE_BYTE, 0, offsetof(HIRELINGTXT, mode[2]), NULL },
		{ "chance3", EXCEL_TYPE_DWORD, 0, offsetof(HIRELINGTXT, chance[2]), NULL },
		{ "chanceperlvl3", EXCEL_TYPE_DWORD, 0, offsetof(HIRELINGTXT, chanceperlvl[2]), NULL },
		{ "level3", EXCEL_TYPE_BYTE, 0, offsetof(HIRELINGTXT, skilllevel[2]), NULL },
		{ "lvlperlvl3", EXCEL_TYPE_BYTE, 0, offsetof(HIRELINGTXT, lvlperlvl[2]), NULL },
		{ "skill4", EXCEL_TYPE_NAMETODWORD, 0, offsetof(HIRELINGTXT, skill[3]), &sgtDataTables.ptSkillsIndex },
		{ "mode4", EXCEL_TYPE_BYTE, 0, offsetof(HIRELINGTXT, mode[3]), NULL },
		{ "chance4", EXCEL_TYPE_DWORD, 0, offsetof(HIRELINGTXT, chance[3]), NULL },
		{ "chanceperlvl4", EXCEL_TYPE_DWORD, 0, offsetof(HIRELINGTXT, chanceperlvl[3]), NULL },
		{ "level4", EXCEL_TYPE_BYTE, 0, offsetof(HIRELINGTXT, skilllevel[3]), NULL },
		{ "lvlperlvl4", EXCEL_TYPE_BYTE, 0, offsetof(HIRELINGTXT, lvlperlvl[3]), NULL },
		{ "skill5", EXCEL_TYPE_NAMETODWORD, 0, offsetof(HIRELINGTXT, skill[4]), &sgtDataTables.ptSkillsIndex },
		{ "mode5", EXCEL_TYPE_BYTE, 0, offsetof(HIRELINGTXT, mode[4]), NULL },
		{ "chance5", EXCEL_TYPE_DWORD, 0, offsetof(HIRELINGTXT, chance[4]), NULL },
		{ "chanceperlvl5", EXCEL_TYPE_DWORD, 0, offsetof(HIRELINGTXT, chanceperlvl[4]), NULL },
		{ "level5", EXCEL_TYPE_BYTE, 0, offsetof(HIRELINGTXT, skilllevel[4]), NULL },
		{ "lvlperlvl5", EXCEL_TYPE_BYTE, 0, offsetof(HIRELINGTXT, lvlperlvl[4]), NULL },
		{ "skill6", EXCEL_TYPE_NAMETODWORD, 0, offsetof(HIRELINGTXT, skill[5]), &sgtDataTables.ptSkillsIndex },
		{ "mode6", EXCEL_TYPE_BYTE, 0, offsetof(HIRELINGTXT, mode[5]), NULL },
		{ "chance6", EXCEL_TYPE_DWORD, 0, offsetof(HIRELINGTXT, chance[5]), NULL },
		{ "chanceperlvl6", EXCEL_TYPE_DWORD, 0, offsetof(HIRELINGTXT, chanceperlvl[5]), NULL },
		{ "level6", EXCEL_TYPE_BYTE, 0, offsetof(HIRELINGTXT, skilllevel[5]), NULL },
		{ "lvlperlvl6", EXCEL_TYPE_BYTE, 0, offsetof(HIRELINGTXT, lvlperlvl[5]), NULL },
		{ "head", EXCEL_TYPE_DWORD, 0, offsetof(HIRELINGTXT, head), NULL },
		{ "torso", EXCEL_TYPE_DWORD, 0, offsetof(HIRELINGTXT, torso), NULL },
		{ "weapon", EXCEL_TYPE_DWORD, 0, offsetof(HIRELINGTXT, weapon), NULL },
		{ "shield", EXCEL_TYPE_DWORD, 0, offsetof(HIRELINGTXT, shield), NULL },
		{ "end", EXCEL_TYPE_END, 0, 0, NULL },
	};
	Unicode *pString;
	int nVersion;
	int ii;
	BOOL fExpansion;

	sgtDataTables.ptHirelingStats = (PTHIRELINGTXT)DataTblsAllocAndTokenize(hArchive, "hireling", tDesc, &sgtDataTables.nNumHirelings, sizeof(HIRELINGTXT));
	for (ii = 0; ii < MAX_HIRELING_ID; ii++)
	{
		sgtDataTables.anHirelingLookup[0][ii] = -1;
		sgtDataTables.anHirelingLookup[1][ii] = -1;
	}
	fExpansion = FogIsExpansion();
	for (ii = 0; ii < sgtDataTables.nNumHirelings; ii++)
	{
		pString = NULL;
		sgtDataTables.ptHirelingStats[ii].wNameFirst = StrGetStringIdByKey(sgtDataTables.ptHirelingStats[ii].namefirst, &pString);
		sgtDataTables.ptHirelingStats[ii].wNameLast = StrGetStringIdByKey(sgtDataTables.ptHirelingStats[ii].namelast, &pString);
		if (fExpansion)
		{
#line 2044
			D2ASSERT(sgtDataTables.ptHirelingStats[ii].wNameFirst > 0);
#line 2045
			D2ASSERT(sgtDataTables.ptHirelingStats[ii].wNameLast > sgtDataTables.ptHirelingStats[ii].wNameFirst);
#line 2046
			D2ASSERT(sgtDataTables.ptHirelingStats[ii].nId < MAX_HIRELING_ID);
		}
		if (sgtDataTables.ptHirelingStats[ii].nId < MAX_HIRELING_ID)
		{
			nVersion = sgtDataTables.ptHirelingStats[ii].version >= 100;
			if (sgtDataTables.anHirelingLookup[nVersion][sgtDataTables.ptHirelingStats[ii].nId] < 0)
				sgtDataTables.anHirelingLookup[nVersion][sgtDataTables.ptHirelingStats[ii].nId] = ii;
		}
	}
}

__inline PTITEMTYPESTXT __fastcall ItemTypesGetRec(DWORD eType)
{
	PTITEMTYPESTXT ptItemType;
	int nType;

	nType = eType;
	if (nType < 0 || nType >= sgptDataTables->nNumItemTypes)
		ptItemType = NULL;
	else
		ptItemType = sgptDataTables->ptItemTypesTxt + nType;
	return ptItemType;
}

void __fastcall MonsterTblsFreeHirelings(void)
{
	int i;

	DataTblsFreeBlock(sgtDataTables.ptHirelingStats);
	sgtDataTables.nNumHirelings = 0;
	for (i = 0; i < MAX_HIRELING_ID; i++)
	{
		sgtDataTables.anHirelingLookup[0][i] = -1;
		sgtDataTables.anHirelingLookup[1][i] = -1;
	}
}

PTHIRELINGTXT __stdcall MonsterTblsGetHireling(BOOL bExpansion, int nId, int nLevel)
{
	PTHIRELINGTXT ptFound;
	PTHIRELINGTXT ptHireling;
	WORD wVersion;
	int nStart;
	int i;

	ptFound = NULL;
	if (nId >= MAX_HIRELING_ID)
		return NULL;
	wVersion = bExpansion ? 100 : 0;
	nStart = sgtDataTables.anHirelingLookup[bExpansion != 0][nId];
	if (nStart < 0)
		return NULL;
	for (i = nStart; i < sgtDataTables.nNumHirelings; i++)
	{
		ptHireling = &sgtDataTables.ptHirelingStats[i];
		if (ptHireling->nId == nId && ptHireling->version == wVersion)
		{
			if (ptFound == NULL)
				ptFound = ptHireling;
			else
			{
				if (ptHireling->level > nLevel)
					break;
				ptFound = ptHireling;
			}
		}
		else if (ptHireling->nId > nId)
			break;
	}
	return ptFound;
}

PTHIRELINGTXT __stdcall MonsterTblsFindHirelingByName(BOOL bExpansion, WORD wName, PTHIRELINGTXT ptPrev)
{
	PTHIRELINGTXT ptFound;
	WORD wVersion;
	int nStart;
	int i;

	ptFound = NULL;
	wVersion = bExpansion ? 100 : 0;
	nStart = 0;
	if (ptPrev)
		nStart = ptPrev - sgtDataTables.ptHirelingStats + 1;
	for (i = nStart; i < sgtDataTables.nNumHirelings; i++)
	{
		if (sgtDataTables.ptHirelingStats[i].wNameFirst <= wName && sgtDataTables.ptHirelingStats[i].wNameLast >= wName && sgtDataTables.ptHirelingStats[i].version == wVersion)
		{
			ptFound = &sgtDataTables.ptHirelingStats[i];
			break;
		}
	}
	return ptFound;
}

PTHIRELINGTXT __stdcall MonsterTblsFindHirelingByClass(BOOL bExpansion, int nClass, PTHIRELINGTXT ptPrev)
{
	PTHIRELINGTXT ptFound;
	WORD wVersion;
	int nStart;
	int i;

	ptFound = NULL;
	wVersion = bExpansion ? 100 : 0;
	nStart = 0;
	if (ptPrev)
		nStart = ptPrev - sgtDataTables.ptHirelingStats + 1;
	for (i = nStart; i < sgtDataTables.nNumHirelings; i++)
	{
		if (sgtDataTables.ptHirelingStats[i].Class == nClass && sgtDataTables.ptHirelingStats[i].version == wVersion)
		{
			ptFound = &sgtDataTables.ptHirelingStats[i];
			break;
		}
	}
	return ptFound;
}

PTHIRELINGTXT __stdcall MonsterTblsFindHirelingBySeller(BOOL bExpansion, int nSeller, int nDifficulty, PTHIRELINGTXT ptPrev)
{
	PTHIRELINGTXT ptFound;
	WORD wVersion;
	int nStart;
	int i;

	ptFound = NULL;
	wVersion = bExpansion ? 100 : 0;
	nStart = 0;
	if (ptPrev)
		nStart = ptPrev - sgtDataTables.ptHirelingStats + 1;
	nDifficulty++;
	for (i = nStart; i < sgtDataTables.nNumHirelings; i++)
	{
		if (sgtDataTables.ptHirelingStats[i].seller == nSeller && sgtDataTables.ptHirelingStats[i].difficulty == nDifficulty && sgtDataTables.ptHirelingStats[i].version == wVersion)
		{
			ptFound = &sgtDataTables.ptHirelingStats[i];
			break;
		}
	}
	return ptFound;
}

PTHIRELINGTXT __stdcall MonsterTblsFindNextHireling(BOOL bExpansion, int nAct, int nDifficulty, PTHIRELINGTXT ptPrev)
{
	PTHIRELINGTXT ptHireling;
	WORD wVersion;
	int nLevel;
	int nStart;
	int i;

	nAct++;
	nDifficulty++;
	wVersion = bExpansion ? 100 : 0;
	nStart = 0;
	nLevel = 0;
	if (ptPrev)
	{
		nStart = ptPrev - sgtDataTables.ptHirelingStats + 1;
		nLevel = ptPrev->level;
	}
	for (i = nStart; i < sgtDataTables.nNumHirelings; i++)
	{
		ptHireling = &sgtDataTables.ptHirelingStats[i];
		if (ptHireling->act == nAct && ptHireling->difficulty == nDifficulty && ptHireling->version == wVersion && (nLevel == 0 || ptHireling->level == nLevel))
			return ptHireling;
	}
	return NULL;
}

void __fastcall MonsterTblsLoadNpcs(HD2ARCHIVE hArchive)
{
	EXCELFIELD tDesc[] =
	{
		{ "npc", EXCEL_TYPE_NAMETODWORD, 0, offsetof(NPCTXT, npc), &sgtDataTables.ptMonStatsIndex },
		{ "sell mult", EXCEL_TYPE_DWORD, 0, offsetof(NPCTXT, sell_mult), NULL },
		{ "buy mult", EXCEL_TYPE_DWORD, 0, offsetof(NPCTXT, buy_mult), NULL },
		{ "rep mult", EXCEL_TYPE_DWORD, 0, offsetof(NPCTXT, rep_mult), NULL },
		{ "questflag A", EXCEL_TYPE_DWORD, 0, offsetof(NPCTXT, questflag[0]), NULL },
		{ "questflag B", EXCEL_TYPE_DWORD, 0, offsetof(NPCTXT, questflag[1]), NULL },
		{ "questflag C", EXCEL_TYPE_DWORD, 0, offsetof(NPCTXT, questflag[2]), NULL },
		{ "questsellmult A", EXCEL_TYPE_DWORD, 0, offsetof(NPCTXT, questsellmult[0]), NULL },
		{ "questsellmult B", EXCEL_TYPE_DWORD, 0, offsetof(NPCTXT, questsellmult[1]), NULL },
		{ "questsellmult C", EXCEL_TYPE_DWORD, 0, offsetof(NPCTXT, questsellmult[2]), NULL },
		{ "questbuymult A", EXCEL_TYPE_DWORD, 0, offsetof(NPCTXT, questbuymult[0]), NULL },
		{ "questbuymult B", EXCEL_TYPE_DWORD, 0, offsetof(NPCTXT, questbuymult[1]), NULL },
		{ "questbuymult C", EXCEL_TYPE_DWORD, 0, offsetof(NPCTXT, questbuymult[2]), NULL },
		{ "questrepmult A", EXCEL_TYPE_DWORD, 0, offsetof(NPCTXT, questrepmult[0]), NULL },
		{ "questrepmult B", EXCEL_TYPE_DWORD, 0, offsetof(NPCTXT, questrepmult[1]), NULL },
		{ "questrepmult C", EXCEL_TYPE_DWORD, 0, offsetof(NPCTXT, questrepmult[2]), NULL },
		{ "max buy", EXCEL_TYPE_DWORD, 0, offsetof(NPCTXT, max_buy[0]), NULL },
		{ "max buy (N)", EXCEL_TYPE_DWORD, 0, offsetof(NPCTXT, max_buy[1]), NULL },
		{ "max buy (H)", EXCEL_TYPE_DWORD, 0, offsetof(NPCTXT, max_buy[2]), NULL },
		{ "end", EXCEL_TYPE_END, 0, 0, NULL },
	};

	sgtDataTables.ptNpcTxt = (PTNPCTXT)DataTblsAllocAndTokenize(hArchive, "npc", tDesc, &sgtDataTables.nNumNpcs, sizeof(NPCTXT));
}

void __fastcall MonsterTblsFreeNpcs(void)
{
	DataTblsFreeBlock(sgtDataTables.ptNpcTxt);
}

PTNPCTXT __stdcall MonsterTblsGetNpc(int nClass)
{
	PTNPCTXT ptNpc;
	int i;

	for (i = 0; i < sgtDataTables.nNumNpcs; i++)
	{
		ptNpc = &sgtDataTables.ptNpcTxt[i];
		if (ptNpc->npc == nClass)
			return ptNpc;
	}
	return NULL;
}

void __fastcall MonsterTblsLoadMonSounds(HD2ARCHIVE hArchive)
{
	EXCELFIELD tDesc[] =
	{
		{ "Id", EXCEL_TYPE_ADDNAMEWORD, 0, offsetof(MONSOUNDSTXT, Id), &sgtDataTables.ptMonSoundsIndex },
		{ "Attack1", EXCEL_TYPE_NAMETODWORD, 0, offsetof(MONSOUNDSTXT, Attack1), &sgtDataTables.ptSoundsIndex },
		{ "Att1Del", EXCEL_TYPE_DWORD, 0, offsetof(MONSOUNDSTXT, Att1Del), NULL },
		{ "Att1Prb", EXCEL_TYPE_DWORD, 0, offsetof(MONSOUNDSTXT, Att1Prb), NULL },
		{ "Attack2", EXCEL_TYPE_NAMETODWORD, 0, offsetof(MONSOUNDSTXT, Attack2), &sgtDataTables.ptSoundsIndex },
		{ "Att2Del", EXCEL_TYPE_DWORD, 0, offsetof(MONSOUNDSTXT, Att2Del), NULL },
		{ "Att2Prb", EXCEL_TYPE_DWORD, 0, offsetof(MONSOUNDSTXT, Att2Prb), NULL },
		{ "Weapon1", EXCEL_TYPE_NAMETODWORD, 0, offsetof(MONSOUNDSTXT, Weapon1), &sgtDataTables.ptSoundsIndex },
		{ "Wea1Del", EXCEL_TYPE_DWORD, 0, offsetof(MONSOUNDSTXT, Wea1Del), NULL },
		{ "Wea1Vol", EXCEL_TYPE_DWORD, 0, offsetof(MONSOUNDSTXT, Wea1Vol), NULL },
		{ "Weapon2", EXCEL_TYPE_NAMETODWORD, 0, offsetof(MONSOUNDSTXT, Weapon2), &sgtDataTables.ptSoundsIndex },
		{ "Wea2Del", EXCEL_TYPE_DWORD, 0, offsetof(MONSOUNDSTXT, Wea2Del), NULL },
		{ "Wea2Vol", EXCEL_TYPE_DWORD, 0, offsetof(MONSOUNDSTXT, Wea2Vol), NULL },
		{ "HitSound", EXCEL_TYPE_NAMETODWORD, 0, offsetof(MONSOUNDSTXT, HitSound), &sgtDataTables.ptSoundsIndex },
		{ "HitDelay", EXCEL_TYPE_DWORD, 0, offsetof(MONSOUNDSTXT, HitDelay), NULL },
		{ "DeathSound", EXCEL_TYPE_NAMETODWORD, 0, offsetof(MONSOUNDSTXT, DeathSound), &sgtDataTables.ptSoundsIndex },
		{ "DeaDelay", EXCEL_TYPE_DWORD, 0, offsetof(MONSOUNDSTXT, DeaDelay), NULL },
		{ "Skill1", EXCEL_TYPE_NAMETODWORD, 0, offsetof(MONSOUNDSTXT, Skill[0]), &sgtDataTables.ptSoundsIndex },
		{ "Skill2", EXCEL_TYPE_NAMETODWORD, 0, offsetof(MONSOUNDSTXT, Skill[1]), &sgtDataTables.ptSoundsIndex },
		{ "Skill3", EXCEL_TYPE_NAMETODWORD, 0, offsetof(MONSOUNDSTXT, Skill[2]), &sgtDataTables.ptSoundsIndex },
		{ "Skill4", EXCEL_TYPE_NAMETODWORD, 0, offsetof(MONSOUNDSTXT, Skill[3]), &sgtDataTables.ptSoundsIndex },
		{ "Footstep", EXCEL_TYPE_NAMETODWORD, 0, offsetof(MONSOUNDSTXT, Footstep), &sgtDataTables.ptSoundsIndex },
		{ "FootstepLayer", EXCEL_TYPE_NAMETODWORD, 0, offsetof(MONSOUNDSTXT, FootstepLayer), &sgtDataTables.ptSoundsIndex },
		{ "FsCnt", EXCEL_TYPE_DWORD, 0, offsetof(MONSOUNDSTXT, FsCnt), NULL },
		{ "FsOff", EXCEL_TYPE_DWORD, 0, offsetof(MONSOUNDSTXT, FsOff), NULL },
		{ "FsPrb", EXCEL_TYPE_DWORD, 0, offsetof(MONSOUNDSTXT, FsPrb), NULL },
		{ "Neutral", EXCEL_TYPE_NAMETODWORD, 0, offsetof(MONSOUNDSTXT, Neutral), &sgtDataTables.ptSoundsIndex },
		{ "NeuTime", EXCEL_TYPE_DWORD, 0, offsetof(MONSOUNDSTXT, NeuTime), NULL },
		{ "Init", EXCEL_TYPE_NAMETODWORD, 0, offsetof(MONSOUNDSTXT, Init), &sgtDataTables.ptSoundsIndex },
		{ "Taunt", EXCEL_TYPE_NAMETODWORD, 0, offsetof(MONSOUNDSTXT, Taunt), &sgtDataTables.ptSoundsIndex },
		{ "Flee", EXCEL_TYPE_NAMETODWORD, 0, offsetof(MONSOUNDSTXT, Flee), &sgtDataTables.ptSoundsIndex },
		{ "CvtMo1", EXCEL_TYPE_CODETOBYTE, 0, offsetof(MONSOUNDSTXT, CvtMo1), &sgtDataTables.ptMonModeIndex },
		{ "CvtMo2", EXCEL_TYPE_CODETOBYTE, 0, offsetof(MONSOUNDSTXT, CvtMo2), &sgtDataTables.ptMonModeIndex },
		{ "CvtMo3", EXCEL_TYPE_CODETOBYTE, 0, offsetof(MONSOUNDSTXT, CvtMo3), &sgtDataTables.ptMonModeIndex },
		{ "CvtSk1", EXCEL_TYPE_NAMETODWORD, 0, offsetof(MONSOUNDSTXT, CvtSk1), &sgtDataTables.ptSkillsIndex },
		{ "CvtSk2", EXCEL_TYPE_NAMETODWORD, 0, offsetof(MONSOUNDSTXT, CvtSk2), &sgtDataTables.ptSkillsIndex },
		{ "CvtSk3", EXCEL_TYPE_NAMETODWORD, 0, offsetof(MONSOUNDSTXT, CvtSk3), &sgtDataTables.ptSkillsIndex },
		{ "CvtTgt1", EXCEL_TYPE_CODETOBYTE, 0, offsetof(MONSOUNDSTXT, CvtTgt1), &sgtDataTables.ptMonModeIndex },
		{ "CvtTgt2", EXCEL_TYPE_CODETOBYTE, 0, offsetof(MONSOUNDSTXT, CvtTgt2), &sgtDataTables.ptMonModeIndex },
		{ "CvtTgt3", EXCEL_TYPE_CODETOBYTE, 0, offsetof(MONSOUNDSTXT, CvtTgt3), &sgtDataTables.ptMonModeIndex },
		{ "end", EXCEL_TYPE_END, 0, 0, NULL },
	};

#line 2389
	sgtDataTables.ptMonSoundsIndex = ExcelIndexCreate(D2_THIS_FILE, __LINE__);
	sgtDataTables.ptMonSoundsTxt = (PTMONSOUNDSTXT)DataTblsAllocAndTokenize(hArchive, "monsounds", tDesc, &sgtDataTables.nNumMonSounds, sizeof(MONSOUNDSTXT));
}

void __fastcall MonsterTblsFreeMonSounds(void)
{
	if (sgtDataTables.ptMonSoundsTxt)
	{
		DataTblsFreeBlock(sgtDataTables.ptMonSoundsTxt);
		ExcelIndexFree(sgtDataTables.ptMonSoundsIndex);
		sgtDataTables.nNumMonSounds = 0;
	}
}

PTMONSOUNDSTXT __stdcall MonsterTblsGetMonSounds(int nIndex)
{
	if (sgtDataTables.ptMonSoundsTxt && nIndex >= 0 && nIndex < sgtDataTables.nNumMonSounds)
		return &sgtDataTables.ptMonSoundsTxt[nIndex];
	return NULL;
}

PTMONSOUNDSTXT __stdcall MonsterTblsGetClassSounds(int nClass)
{
	int nSounds;

	if (sgtDataTables.ptMonSoundsTxt && sgtDataTables.ptMonsterStats && nClass < sgtDataTables.nMonsterStats)
	{
		nSounds = sgtDataTables.ptMonsterStats[nClass].MonSound;
		if (nSounds >= 0 && nSounds < sgtDataTables.nNumMonSounds)
			return &sgtDataTables.ptMonSoundsTxt[nSounds];
	}
	return NULL;
}

void __fastcall MonsterTblsReadComponentVariants(char *pszText, void *pRecord, int nComponent, int nLength, int nRow, int nColumn)
{
	PTMONSTATS2TXT ptStats;
	DWORD dwCode;
	char *pszNext;
	char *pszName;
	int nCount;
	int nPieces;
	int i;

	ptStats = (PTMONSTATS2TXT)pRecord;
	if (!ptStats || nComponent < 0 || nComponent >= NUM_COMPONENTS)
		return;
	ptStats->abNumVariants[nComponent] = 0;
	memset(ptStats->abVariants[nComponent], -1, NUM_COMPONENT_VARIANTS);
	if (!pszText)
		return;
	pszNext = MonsterTblsStripQuotes(pszText);
	nCount = 0;
	do
	{
		pszName = pszNext;
		pszNext = strchr(pszName, ',');
		if (pszNext)
			*pszNext++ = 0;
		if (!pszName || !*pszName || strlen(pszName) > 4)
			break;
		DataTblsNameToCode(pszName, &dwCode);
		ptStats->abVariants[nComponent][nCount] = (BYTE)ExcelIndexGetIndexFromCode(sgtDataTables.ptCompCodeIndex, dwCode, 1);
		nCount++;
	} while (pszNext && nCount < NUM_COMPONENT_VARIANTS);
	ptStats->abNumVariants[nComponent] = (BYTE)nCount;
	if (nComponent == NUM_COMPONENTS - 1)
	{
		nPieces = 0;
		for (i = 0; i < NUM_COMPONENTS; i++)
		{
			if (ptStats->abNumVariants[i] > 1)
				nPieces += ptStats->abNumVariants[i] - 1;
		}
		if (nPieces > MAX_PIECES)
			nPieces = MAX_PIECES;
		ptStats->bNumPieces = (BYTE)nPieces;
	}
}

void __fastcall MonsterTblsLoadMonStats2(HD2ARCHIVE hArchive)
{
	EXCELFIELD tDesc[] =
	{
		{ "Id", EXCEL_TYPE_ADDNAMEWORD, 0, offsetof(MONSTATS2TXT, Id), &sgtDataTables.ptMonStats2Index },
		{ "Height", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS2TXT, Height), NULL },
		{ "overlayHeight", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS2TXT, overlayHeight), NULL },
		{ "pixHeight", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS2TXT, pixHeight), NULL },
		{ "SizeX", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS2TXT, SizeX), NULL },
		{ "SizeY", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS2TXT, SizeY), NULL },
		{ "spawnCol", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS2TXT, spawnCol), NULL },
		{ "MeleeRng", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS2TXT, MeleeRng), NULL },
		{ "BaseW", EXCEL_TYPE_CODE, 0, offsetof(MONSTATS2TXT, BaseW), NULL },
		{ "HitClass", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS2TXT, HitClass), NULL },
		{ "HDv", EXCEL_TYPE_CALLBACK, 0, 0, (void *)MonsterTblsReadComponentVariants },
		{ "TRv", EXCEL_TYPE_CALLBACK, 0, 1, MonsterTblsReadComponentVariants },
		{ "LGv", EXCEL_TYPE_CALLBACK, 0, 2, MonsterTblsReadComponentVariants },
		{ "Rav", EXCEL_TYPE_CALLBACK, 0, 3, MonsterTblsReadComponentVariants },
		{ "Lav", EXCEL_TYPE_CALLBACK, 0, 4, MonsterTblsReadComponentVariants },
		{ "RHv", EXCEL_TYPE_CALLBACK, 0, 5, MonsterTblsReadComponentVariants },
		{ "LHv", EXCEL_TYPE_CALLBACK, 0, 6, MonsterTblsReadComponentVariants },
		{ "SHv", EXCEL_TYPE_CALLBACK, 0, 7, MonsterTblsReadComponentVariants },
		{ "S1v", EXCEL_TYPE_CALLBACK, 0, 8, MonsterTblsReadComponentVariants },
		{ "S2v", EXCEL_TYPE_CALLBACK, 0, 9, MonsterTblsReadComponentVariants },
		{ "S3v", EXCEL_TYPE_CALLBACK, 0, 10, MonsterTblsReadComponentVariants },
		{ "S4v", EXCEL_TYPE_CALLBACK, 0, 11, MonsterTblsReadComponentVariants },
		{ "S5v", EXCEL_TYPE_CALLBACK, 0, 12, MonsterTblsReadComponentVariants },
		{ "S6v", EXCEL_TYPE_CALLBACK, 0, 13, MonsterTblsReadComponentVariants },
		{ "S7v", EXCEL_TYPE_CALLBACK, 0, 14, MonsterTblsReadComponentVariants },
		{ "S8v", EXCEL_TYPE_CALLBACK, 0, 15, MonsterTblsReadComponentVariants },
		{ "HD", EXCEL_TYPE_BIT, 0, offsetof(MONSTATS2TXT, abPieces), NULL },
		{ "TR", EXCEL_TYPE_BIT, 1, offsetof(MONSTATS2TXT, abPieces), NULL },
		{ "LG", EXCEL_TYPE_BIT, 2, offsetof(MONSTATS2TXT, abPieces), NULL },
		{ "RA", EXCEL_TYPE_BIT, 3, offsetof(MONSTATS2TXT, abPieces), NULL },
		{ "LA", EXCEL_TYPE_BIT, 4, offsetof(MONSTATS2TXT, abPieces), NULL },
		{ "RH", EXCEL_TYPE_BIT, 5, offsetof(MONSTATS2TXT, abPieces), NULL },
		{ "LH", EXCEL_TYPE_BIT, 6, offsetof(MONSTATS2TXT, abPieces), NULL },
		{ "SH", EXCEL_TYPE_BIT, 7, offsetof(MONSTATS2TXT, abPieces), NULL },
		{ "S1", EXCEL_TYPE_BIT, 8, offsetof(MONSTATS2TXT, abPieces), NULL },
		{ "S2", EXCEL_TYPE_BIT, 9, offsetof(MONSTATS2TXT, abPieces), NULL },
		{ "S3", EXCEL_TYPE_BIT, 10, offsetof(MONSTATS2TXT, abPieces), NULL },
		{ "S4", EXCEL_TYPE_BIT, 11, offsetof(MONSTATS2TXT, abPieces), NULL },
		{ "S5", EXCEL_TYPE_BIT, 12, offsetof(MONSTATS2TXT, abPieces), NULL },
		{ "S6", EXCEL_TYPE_BIT, 13, offsetof(MONSTATS2TXT, abPieces), NULL },
		{ "S7", EXCEL_TYPE_BIT, 14, offsetof(MONSTATS2TXT, abPieces), NULL },
		{ "S8", EXCEL_TYPE_BIT, 15, offsetof(MONSTATS2TXT, abPieces), NULL },
		{ "TotalPieces", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS2TXT, TotalPieces), NULL },
		{ "mDT", EXCEL_TYPE_BIT, 0, offsetof(MONSTATS2TXT, abModes), NULL },
		{ "mNU", EXCEL_TYPE_BIT, 1, offsetof(MONSTATS2TXT, abModes), NULL },
		{ "mWL", EXCEL_TYPE_BIT, 2, offsetof(MONSTATS2TXT, abModes), NULL },
		{ "mGH", EXCEL_TYPE_BIT, 3, offsetof(MONSTATS2TXT, abModes), NULL },
		{ "mA1", EXCEL_TYPE_BIT, 4, offsetof(MONSTATS2TXT, abModes), NULL },
		{ "mA2", EXCEL_TYPE_BIT, 5, offsetof(MONSTATS2TXT, abModes), NULL },
		{ "mBL", EXCEL_TYPE_BIT, 6, offsetof(MONSTATS2TXT, abModes), NULL },
		{ "mSC", EXCEL_TYPE_BIT, 7, offsetof(MONSTATS2TXT, abModes), NULL },
		{ "mS1", EXCEL_TYPE_BIT, 8, offsetof(MONSTATS2TXT, abModes), NULL },
		{ "mS2", EXCEL_TYPE_BIT, 9, offsetof(MONSTATS2TXT, abModes), NULL },
		{ "mS3", EXCEL_TYPE_BIT, 10, offsetof(MONSTATS2TXT, abModes), NULL },
		{ "mS4", EXCEL_TYPE_BIT, 11, offsetof(MONSTATS2TXT, abModes), NULL },
		{ "mDD", EXCEL_TYPE_BIT, 12, offsetof(MONSTATS2TXT, abModes), NULL },
		{ "mKB", EXCEL_TYPE_BIT, 13, offsetof(MONSTATS2TXT, abModes), NULL },
		{ "mSQ", EXCEL_TYPE_BIT, 14, offsetof(MONSTATS2TXT, abModes), NULL },
		{ "mRN", EXCEL_TYPE_BIT, 15, offsetof(MONSTATS2TXT, abModes), NULL },
		{ "dDT", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS2TXT, dDT), NULL },
		{ "dNU", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS2TXT, dNU), NULL },
		{ "dWL", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS2TXT, dWL), NULL },
		{ "dGH", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS2TXT, dGH), NULL },
		{ "dA1", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS2TXT, dA[0]), NULL },
		{ "dA2", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS2TXT, dA[1]), NULL },
		{ "dBL", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS2TXT, dBL), NULL },
		{ "dSC", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS2TXT, dSC), NULL },
		{ "dS1", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS2TXT, dS[0]), NULL },
		{ "dS2", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS2TXT, dS[1]), NULL },
		{ "dS3", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS2TXT, dS[2]), NULL },
		{ "dS4", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS2TXT, dS[3]), NULL },
		{ "dDD", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS2TXT, dDD), NULL },
		{ "dKB", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS2TXT, dKB), NULL },
		{ "dSQ", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS2TXT, dSQ), NULL },
		{ "dRN", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS2TXT, dRN), NULL },
		{ "A1mv", EXCEL_TYPE_BIT, 4, offsetof(MONSTATS2TXT, abModesMoving), NULL },
		{ "A2mv", EXCEL_TYPE_BIT, 5, offsetof(MONSTATS2TXT, abModesMoving), NULL },
		{ "SCmv", EXCEL_TYPE_BIT, 7, offsetof(MONSTATS2TXT, abModesMoving), NULL },
		{ "S1mv", EXCEL_TYPE_BIT, 8, offsetof(MONSTATS2TXT, abModesMoving), NULL },
		{ "S2mv", EXCEL_TYPE_BIT, 9, offsetof(MONSTATS2TXT, abModesMoving), NULL },
		{ "S3mv", EXCEL_TYPE_BIT, 10, offsetof(MONSTATS2TXT, abModesMoving), NULL },
		{ "S4mv", EXCEL_TYPE_BIT, 11, offsetof(MONSTATS2TXT, abModesMoving), NULL },
		{ "noGfxHitTest", EXCEL_TYPE_BIT, 0, offsetof(MONSTATS2TXT, abFlags), NULL },
		{ "htTop", EXCEL_TYPE_WORD, 0, offsetof(MONSTATS2TXT, htTop), NULL },
		{ "htLeft", EXCEL_TYPE_WORD, 0, offsetof(MONSTATS2TXT, htLeft), NULL },
		{ "htWidth", EXCEL_TYPE_WORD, 0, offsetof(MONSTATS2TXT, htWidth), NULL },
		{ "htHeight", EXCEL_TYPE_WORD, 0, offsetof(MONSTATS2TXT, htHeight), NULL },
		{ "restore", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS2TXT, restore), NULL },
		{ "automapCel", EXCEL_TYPE_DWORD, 0, offsetof(MONSTATS2TXT, automapCel), NULL },
		{ "noMap", EXCEL_TYPE_BIT, 1, offsetof(MONSTATS2TXT, abFlags), NULL },
		{ "noOvly", EXCEL_TYPE_BIT, 2, offsetof(MONSTATS2TXT, abFlags), NULL },
		{ "isSel", EXCEL_TYPE_BIT, 3, offsetof(MONSTATS2TXT, abFlags), NULL },
		{ "alSel", EXCEL_TYPE_BIT, 4, offsetof(MONSTATS2TXT, abFlags), NULL },
		{ "noSel", EXCEL_TYPE_BIT, 5, offsetof(MONSTATS2TXT, abFlags), NULL },
		{ "shiftSel", EXCEL_TYPE_BIT, 6, offsetof(MONSTATS2TXT, abFlags), NULL },
		{ "corpseSel", EXCEL_TYPE_BIT, 7, offsetof(MONSTATS2TXT, abFlags), NULL },
		{ "revive", EXCEL_TYPE_BIT, 8, offsetof(MONSTATS2TXT, abFlags), NULL },
		{ "isAtt", EXCEL_TYPE_BIT, 9, offsetof(MONSTATS2TXT, abFlags), NULL },
		{ "large", EXCEL_TYPE_BIT, 11, offsetof(MONSTATS2TXT, abFlags), NULL },
		{ "small", EXCEL_TYPE_BIT, 10, offsetof(MONSTATS2TXT, abFlags), NULL },
		{ "soft", EXCEL_TYPE_BIT, 12, offsetof(MONSTATS2TXT, abFlags), NULL },
		{ "critter", EXCEL_TYPE_BIT, 13, offsetof(MONSTATS2TXT, abFlags), NULL },
		{ "inert", EXCEL_TYPE_BIT, 17, offsetof(MONSTATS2TXT, abFlags), NULL },
		{ "objCol", EXCEL_TYPE_BIT, 18, offsetof(MONSTATS2TXT, abFlags), NULL },
		{ "deadCol", EXCEL_TYPE_BIT, 19, offsetof(MONSTATS2TXT, abFlags), NULL },
		{ "unflatDead", EXCEL_TYPE_BIT, 20, offsetof(MONSTATS2TXT, abFlags), NULL },
		{ "shadow", EXCEL_TYPE_BIT, 14, offsetof(MONSTATS2TXT, abFlags), NULL },
		{ "noUniqueShift", EXCEL_TYPE_BIT, 15, offsetof(MONSTATS2TXT, abFlags), NULL },
		{ "compositeDeath", EXCEL_TYPE_BIT, 16, offsetof(MONSTATS2TXT, abFlags), NULL },
		{ "localBlood", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS2TXT, localBlood), NULL },
		{ "bleed", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS2TXT, bleed), NULL },
		{ "light", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS2TXT, light), NULL },
		{ "light-r", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS2TXT, light_r), NULL },
		{ "light-g", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS2TXT, light_g), NULL },
		{ "light-b", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS2TXT, light_b), NULL },
		{ "Utrans", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS2TXT, Utrans[0]), NULL },
		{ "Utrans(N)", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS2TXT, Utrans[1]), NULL },
		{ "Utrans(H)", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS2TXT, Utrans[2]), NULL },
		{ "Heart", EXCEL_TYPE_CODE, 0, offsetof(MONSTATS2TXT, Heart), NULL },
		{ "BodyPart", EXCEL_TYPE_CODE, 0, offsetof(MONSTATS2TXT, BodyPart), NULL },
		{ "InfernoLen", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS2TXT, InfernoLen), NULL },
		{ "InfernoAnim", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS2TXT, InfernoAnim), NULL },
		{ "InfernoRollback", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS2TXT, InfernoRollback), NULL },
		{ "ResurrectMode", EXCEL_TYPE_CODETOBYTE, 0, offsetof(MONSTATS2TXT, ResurrectMode), &sgtDataTables.ptMonModeIndex },
		{ "ResurrectSkill", EXCEL_TYPE_NAMETOWORD, 0, offsetof(MONSTATS2TXT, ResurrectSkill), &sgtDataTables.ptSkillsIndex },
		{ "end", EXCEL_TYPE_END, 0, 0, NULL },
	};

#line 2679
	sgtDataTables.ptMonStats2Index = ExcelIndexCreate(D2_THIS_FILE, __LINE__);
	sgtDataTables.ptMonStats2Txt = (PTMONSTATS2TXT)DataTblsAllocAndTokenize(hArchive, "monstats2", tDesc, &sgtDataTables.nNumMonStats2, sizeof(MONSTATS2TXT));
}

void __fastcall MonsterTblsFreeMonStats2(void)
{
	if (sgtDataTables.ptMonStats2Txt)
	{
		DataTblsFreeBlock(sgtDataTables.ptMonStats2Txt);
		ExcelIndexFree(sgtDataTables.ptMonStats2Index);
	}
}

BOOL __fastcall MonsterTblsMonTypeIsA(int nType, int nParent)
{
	int anStack[128];
	PTMONTYPETXT ptType;
	int nStack;
	int nCurrent;

	if (nParent <= 0)
		return FALSE;
	if (nType <= 0 || nType >= sgtDataTables.nNumMonTypes)
		return FALSE;
	anStack[0] = nType;
	nStack = 1;
	do
	{
		nCurrent = anStack[--nStack];
		if (nParent == nCurrent)
			return TRUE;
		if (nCurrent >= sgtDataTables.nNumMonTypes)
		{
#line 2728
			ErrorManagerLog("Invalid monster type at line %d of file %s", __LINE__, D2_THIS_FILE);
			return FALSE;
		}
		if (nStack > (int)arrsize(anStack) - 4)
			return FALSE;
		ptType = &sgtDataTables.ptMonTypeTxt[nCurrent];
		if (ptType->equiv[0] > 0)
		{
			anStack[nStack++] = ptType->equiv[0];
			if (ptType->equiv[1])
			{
				anStack[nStack++] = ptType->equiv[1];
				if (ptType->equiv[2])
					anStack[nStack++] = ptType->equiv[2];
			}
		}
	} while (nStack);
	return FALSE;
}

void __fastcall MonsterTblsLoadMonTypes(HD2ARCHIVE hArchive)
{
	EXCELFIELD tDesc[] =
	{
		{ "type", EXCEL_TYPE_ADDNAMEWORD, 0, offsetof(MONTYPETXT, type), &sgtDataTables.ptMonTypeIndex },
		{ "equiv1", EXCEL_TYPE_NAMETOWORD, 0, offsetof(MONTYPETXT, equiv[0]), &sgtDataTables.ptMonTypeIndex },
		{ "equiv2", EXCEL_TYPE_NAMETOWORD, 0, offsetof(MONTYPETXT, equiv[1]), &sgtDataTables.ptMonTypeIndex },
		{ "equiv3", EXCEL_TYPE_NAMETOWORD, 0, offsetof(MONTYPETXT, equiv[2]), &sgtDataTables.ptMonTypeIndex },
		{ "strsing", EXCEL_TYPE_CALLWORD, 0, offsetof(MONTYPETXT, strsing), DataTblsFindStringId },
		{ "strplur", EXCEL_TYPE_CALLWORD, 0, offsetof(MONTYPETXT, strplur), DataTblsFindStringId },
		{ "end", EXCEL_TYPE_END, 0, 0, NULL },
	};
	DWORD *pdwRow;
	int nSize;
	int i;
	int j;

#line 2778
	sgtDataTables.ptMonTypeIndex = ExcelIndexCreate(D2_THIS_FILE, __LINE__);
	sgtDataTables.ptMonTypeTxt = (PTMONTYPETXT)DataTblsAllocAndTokenize(hArchive, "montype", tDesc, &sgtDataTables.nNumMonTypes, sizeof(MONTYPETXT));
	sgtDataTables.nMonTypeEquivWords = (sgtDataTables.nNumMonTypes + 31) / 32;
	nSize = sgtDataTables.nMonTypeEquivWords * sgtDataTables.nNumMonTypes;
#line 2784
	sgtDataTables.pdwMonTypeEquivBits = (DWORD *)D2ALLOCPOOL(NULL, nSize * sizeof(DWORD));
	memset(sgtDataTables.pdwMonTypeEquivBits, 0, nSize * sizeof(DWORD));
	for (i = 0; i < sgtDataTables.nNumMonTypes; i++)
	{
		pdwRow = &sgtDataTables.pdwMonTypeEquivBits[i * sgtDataTables.nMonTypeEquivWords];
		for (j = 0; j < sgtDataTables.nNumMonTypes; j++)
		{
			if (MonsterTblsMonTypeIsA(i, j))
				pdwRow[j >> 5] |= gdwBitMasks[j & 31];
		}
	}
}

void __fastcall MonsterTblsFreeMonTypes(void)
{
	if (sgtDataTables.ptMonTypeTxt)
	{
		DataTblsFreeBlock(sgtDataTables.ptMonTypeTxt);
		ExcelIndexFree(sgtDataTables.ptMonTypeIndex);
#line 2810
		D2FREEPOOL(NULL, sgtDataTables.pdwMonTypeEquivBits);
		sgtDataTables.ptMonTypeTxt = NULL;
		sgtDataTables.ptMonTypeIndex = NULL;
	}
}

void __fastcall MonsterTblsLoadMonProps(HD2ARCHIVE hArchive)
{
	EXCELFIELD tDesc[] =
	{
		{ "Id", EXCEL_TYPE_ADDNAMEDWORD, 0, offsetof(MONPROPTXT, Id), &sgtDataTables.ptMonPropIndex },
		{ "prop1", EXCEL_TYPE_NAMETODWORD, 0, offsetof(MONPROPTXT, prop[0][0].nModOffset), &sgtDataTables.ptPropertiesIndex },
		{ "par1", EXCEL_TYPE_DWORD, 0, offsetof(MONPROPTXT, prop[0][0].param), NULL },
		{ "chance1", EXCEL_TYPE_BYTE, 0, offsetof(MONPROPTXT, chance[0][0]), NULL },
		{ "min1", EXCEL_TYPE_DWORD, 0, offsetof(MONPROPTXT, prop[0][0].nModMin), NULL },
		{ "max1", EXCEL_TYPE_DWORD, 0, offsetof(MONPROPTXT, prop[0][0].nModMax), NULL },
		{ "prop2", EXCEL_TYPE_NAMETODWORD, 0, offsetof(MONPROPTXT, prop[0][1].nModOffset), &sgtDataTables.ptPropertiesIndex },
		{ "chance2", EXCEL_TYPE_BYTE, 0, offsetof(MONPROPTXT, chance[0][1]), NULL },
		{ "par2", EXCEL_TYPE_DWORD, 0, offsetof(MONPROPTXT, prop[0][1].param), NULL },
		{ "min2", EXCEL_TYPE_DWORD, 0, offsetof(MONPROPTXT, prop[0][1].nModMin), NULL },
		{ "max2", EXCEL_TYPE_DWORD, 0, offsetof(MONPROPTXT, prop[0][1].nModMax), NULL },
		{ "prop3", EXCEL_TYPE_NAMETODWORD, 0, offsetof(MONPROPTXT, prop[0][2].nModOffset), &sgtDataTables.ptPropertiesIndex },
		{ "chance3", EXCEL_TYPE_BYTE, 0, offsetof(MONPROPTXT, chance[0][2]), NULL },
		{ "par3", EXCEL_TYPE_DWORD, 0, offsetof(MONPROPTXT, prop[0][2].param), NULL },
		{ "min3", EXCEL_TYPE_DWORD, 0, offsetof(MONPROPTXT, prop[0][2].nModMin), NULL },
		{ "max3", EXCEL_TYPE_DWORD, 0, offsetof(MONPROPTXT, prop[0][2].nModMax), NULL },
		{ "prop4", EXCEL_TYPE_NAMETODWORD, 0, offsetof(MONPROPTXT, prop[0][3].nModOffset), &sgtDataTables.ptPropertiesIndex },
		{ "chance4", EXCEL_TYPE_BYTE, 0, offsetof(MONPROPTXT, chance[0][3]), NULL },
		{ "par4", EXCEL_TYPE_DWORD, 0, offsetof(MONPROPTXT, prop[0][3].param), NULL },
		{ "min4", EXCEL_TYPE_DWORD, 0, offsetof(MONPROPTXT, prop[0][3].nModMin), NULL },
		{ "max4", EXCEL_TYPE_DWORD, 0, offsetof(MONPROPTXT, prop[0][3].nModMax), NULL },
		{ "prop5", EXCEL_TYPE_NAMETODWORD, 0, offsetof(MONPROPTXT, prop[0][4].nModOffset), &sgtDataTables.ptPropertiesIndex },
		{ "chance5", EXCEL_TYPE_BYTE, 0, offsetof(MONPROPTXT, chance[0][4]), NULL },
		{ "par5", EXCEL_TYPE_DWORD, 0, offsetof(MONPROPTXT, prop[0][4].param), NULL },
		{ "min5", EXCEL_TYPE_DWORD, 0, offsetof(MONPROPTXT, prop[0][4].nModMin), NULL },
		{ "max5", EXCEL_TYPE_DWORD, 0, offsetof(MONPROPTXT, prop[0][4].nModMax), NULL },
		{ "prop6", EXCEL_TYPE_NAMETODWORD, 0, offsetof(MONPROPTXT, prop[0][5].nModOffset), &sgtDataTables.ptPropertiesIndex },
		{ "chance6", EXCEL_TYPE_BYTE, 0, offsetof(MONPROPTXT, chance[0][5]), NULL },
		{ "par6", EXCEL_TYPE_DWORD, 0, offsetof(MONPROPTXT, prop[0][5].param), NULL },
		{ "min6", EXCEL_TYPE_DWORD, 0, offsetof(MONPROPTXT, prop[0][5].nModMin), NULL },
		{ "max6", EXCEL_TYPE_DWORD, 0, offsetof(MONPROPTXT, prop[0][5].nModMax), NULL },
		{ "prop1 (N)", EXCEL_TYPE_NAMETODWORD, 0, offsetof(MONPROPTXT, prop[1][0].nModOffset), &sgtDataTables.ptPropertiesIndex },
		{ "chance1 (N)", EXCEL_TYPE_BYTE, 0, offsetof(MONPROPTXT, chance[1][0]), NULL },
		{ "par1 (N)", EXCEL_TYPE_DWORD, 0, offsetof(MONPROPTXT, prop[1][0].param), NULL },
		{ "min1 (N)", EXCEL_TYPE_DWORD, 0, offsetof(MONPROPTXT, prop[1][0].nModMin), NULL },
		{ "max1 (N)", EXCEL_TYPE_DWORD, 0, offsetof(MONPROPTXT, prop[1][0].nModMax), NULL },
		{ "prop2 (N)", EXCEL_TYPE_NAMETODWORD, 0, offsetof(MONPROPTXT, prop[1][1].nModOffset), &sgtDataTables.ptPropertiesIndex },
		{ "chance2 (N)", EXCEL_TYPE_BYTE, 0, offsetof(MONPROPTXT, chance[1][1]), NULL },
		{ "par2 (N)", EXCEL_TYPE_DWORD, 0, offsetof(MONPROPTXT, prop[1][1].param), NULL },
		{ "min2 (N)", EXCEL_TYPE_DWORD, 0, offsetof(MONPROPTXT, prop[1][1].nModMin), NULL },
		{ "max2 (N)", EXCEL_TYPE_DWORD, 0, offsetof(MONPROPTXT, prop[1][1].nModMax), NULL },
		{ "prop3 (N)", EXCEL_TYPE_NAMETODWORD, 0, offsetof(MONPROPTXT, prop[1][2].nModOffset), &sgtDataTables.ptPropertiesIndex },
		{ "chance3 (N)", EXCEL_TYPE_BYTE, 0, offsetof(MONPROPTXT, chance[1][2]), NULL },
		{ "par3 (N)", EXCEL_TYPE_DWORD, 0, offsetof(MONPROPTXT, prop[1][2].param), NULL },
		{ "min3 (N)", EXCEL_TYPE_DWORD, 0, offsetof(MONPROPTXT, prop[1][2].nModMin), NULL },
		{ "max3 (N)", EXCEL_TYPE_DWORD, 0, offsetof(MONPROPTXT, prop[1][2].nModMax), NULL },
		{ "prop4 (N)", EXCEL_TYPE_NAMETODWORD, 0, offsetof(MONPROPTXT, prop[1][3].nModOffset), &sgtDataTables.ptPropertiesIndex },
		{ "chance4 (N)", EXCEL_TYPE_BYTE, 0, offsetof(MONPROPTXT, chance[1][3]), NULL },
		{ "par4 (N)", EXCEL_TYPE_DWORD, 0, offsetof(MONPROPTXT, prop[1][3].param), NULL },
		{ "min4 (N)", EXCEL_TYPE_DWORD, 0, offsetof(MONPROPTXT, prop[1][3].nModMin), NULL },
		{ "max4 (N)", EXCEL_TYPE_DWORD, 0, offsetof(MONPROPTXT, prop[1][3].nModMax), NULL },
		{ "prop5 (N)", EXCEL_TYPE_NAMETODWORD, 0, offsetof(MONPROPTXT, prop[1][4].nModOffset), &sgtDataTables.ptPropertiesIndex },
		{ "chance5 (N)", EXCEL_TYPE_BYTE, 0, offsetof(MONPROPTXT, chance[1][4]), NULL },
		{ "par5 (N)", EXCEL_TYPE_DWORD, 0, offsetof(MONPROPTXT, prop[1][4].param), NULL },
		{ "min5 (N)", EXCEL_TYPE_DWORD, 0, offsetof(MONPROPTXT, prop[1][4].nModMin), NULL },
		{ "max5 (N)", EXCEL_TYPE_DWORD, 0, offsetof(MONPROPTXT, prop[1][4].nModMax), NULL },
		{ "prop6 (N)", EXCEL_TYPE_NAMETODWORD, 0, offsetof(MONPROPTXT, prop[1][5].nModOffset), &sgtDataTables.ptPropertiesIndex },
		{ "chance6 (N)", EXCEL_TYPE_BYTE, 0, offsetof(MONPROPTXT, chance[1][5]), NULL },
		{ "par6 (N)", EXCEL_TYPE_DWORD, 0, offsetof(MONPROPTXT, prop[1][5].param), NULL },
		{ "min6 (N)", EXCEL_TYPE_DWORD, 0, offsetof(MONPROPTXT, prop[1][5].nModMin), NULL },
		{ "max6 (N)", EXCEL_TYPE_DWORD, 0, offsetof(MONPROPTXT, prop[1][5].nModMax), NULL },
		{ "prop1 (H)", EXCEL_TYPE_NAMETODWORD, 0, offsetof(MONPROPTXT, prop[2][0].nModOffset), &sgtDataTables.ptPropertiesIndex },
		{ "chance1 (H)", EXCEL_TYPE_BYTE, 0, offsetof(MONPROPTXT, chance[2][0]), NULL },
		{ "par1 (H)", EXCEL_TYPE_DWORD, 0, offsetof(MONPROPTXT, prop[2][0].param), NULL },
		{ "min1 (H)", EXCEL_TYPE_DWORD, 0, offsetof(MONPROPTXT, prop[2][0].nModMin), NULL },
		{ "max1 (H)", EXCEL_TYPE_DWORD, 0, offsetof(MONPROPTXT, prop[2][0].nModMax), NULL },
		{ "prop2 (H)", EXCEL_TYPE_NAMETODWORD, 0, offsetof(MONPROPTXT, prop[2][1].nModOffset), &sgtDataTables.ptPropertiesIndex },
		{ "chance2 (H)", EXCEL_TYPE_BYTE, 0, offsetof(MONPROPTXT, chance[2][1]), NULL },
		{ "par2 (H)", EXCEL_TYPE_DWORD, 0, offsetof(MONPROPTXT, prop[2][1].param), NULL },
		{ "min2 (H)", EXCEL_TYPE_DWORD, 0, offsetof(MONPROPTXT, prop[2][1].nModMin), NULL },
		{ "max2 (H)", EXCEL_TYPE_DWORD, 0, offsetof(MONPROPTXT, prop[2][1].nModMax), NULL },
		{ "prop3 (H)", EXCEL_TYPE_NAMETODWORD, 0, offsetof(MONPROPTXT, prop[2][2].nModOffset), &sgtDataTables.ptPropertiesIndex },
		{ "chance3 (H)", EXCEL_TYPE_BYTE, 0, offsetof(MONPROPTXT, chance[2][2]), NULL },
		{ "par3 (H)", EXCEL_TYPE_DWORD, 0, offsetof(MONPROPTXT, prop[2][2].param), NULL },
		{ "min3 (H)", EXCEL_TYPE_DWORD, 0, offsetof(MONPROPTXT, prop[2][2].nModMin), NULL },
		{ "max3 (H)", EXCEL_TYPE_DWORD, 0, offsetof(MONPROPTXT, prop[2][2].nModMax), NULL },
		{ "prop4 (H)", EXCEL_TYPE_NAMETODWORD, 0, offsetof(MONPROPTXT, prop[2][3].nModOffset), &sgtDataTables.ptPropertiesIndex },
		{ "chance4 (H)", EXCEL_TYPE_BYTE, 0, offsetof(MONPROPTXT, chance[2][3]), NULL },
		{ "par4 (H)", EXCEL_TYPE_DWORD, 0, offsetof(MONPROPTXT, prop[2][3].param), NULL },
		{ "min4 (H)", EXCEL_TYPE_DWORD, 0, offsetof(MONPROPTXT, prop[2][3].nModMin), NULL },
		{ "max4 (H)", EXCEL_TYPE_DWORD, 0, offsetof(MONPROPTXT, prop[2][3].nModMax), NULL },
		{ "prop5 (H)", EXCEL_TYPE_NAMETODWORD, 0, offsetof(MONPROPTXT, prop[2][4].nModOffset), &sgtDataTables.ptPropertiesIndex },
		{ "chance5 (H)", EXCEL_TYPE_BYTE, 0, offsetof(MONPROPTXT, chance[2][4]), NULL },
		{ "par5 (H)", EXCEL_TYPE_DWORD, 0, offsetof(MONPROPTXT, prop[2][4].param), NULL },
		{ "min5 (H)", EXCEL_TYPE_DWORD, 0, offsetof(MONPROPTXT, prop[2][4].nModMin), NULL },
		{ "max5 (H)", EXCEL_TYPE_DWORD, 0, offsetof(MONPROPTXT, prop[2][4].nModMax), NULL },
		{ "prop6 (H)", EXCEL_TYPE_NAMETODWORD, 0, offsetof(MONPROPTXT, prop[2][5].nModOffset), &sgtDataTables.ptPropertiesIndex },
		{ "chance6 (H)", EXCEL_TYPE_BYTE, 0, offsetof(MONPROPTXT, chance[2][5]), NULL },
		{ "par6 (H)", EXCEL_TYPE_DWORD, 0, offsetof(MONPROPTXT, prop[2][5].param), NULL },
		{ "min6 (H)", EXCEL_TYPE_DWORD, 0, offsetof(MONPROPTXT, prop[2][5].nModMin), NULL },
		{ "max6 (H)", EXCEL_TYPE_DWORD, 0, offsetof(MONPROPTXT, prop[2][5].nModMax), NULL },
		{ "end", EXCEL_TYPE_END, 0, 0, NULL },
	};

#line 2925
	sgtDataTables.ptMonPropIndex = ExcelIndexCreate(D2_THIS_FILE, __LINE__);
	sgtDataTables.ptMonPropTxt = (PTMONPROPTXT)DataTblsAllocAndTokenize(hArchive, "monprop", tDesc, &sgtDataTables.nNumMonProps, sizeof(MONPROPTXT));
}

void __fastcall MonsterTblsFreeMonProps(void)
{
	if (sgtDataTables.ptMonPropTxt)
	{
		DataTblsFreeBlock(sgtDataTables.ptMonPropTxt);
		ExcelIndexFree(sgtDataTables.ptMonPropIndex);
	}
	sgtDataTables.nNumMonProps = 0;
}

void __fastcall MonsterTblsLoadMonLvls(HD2ARCHIVE hArchive)
{
	EXCELFIELD tDesc[] =
	{
		{ "AC", EXCEL_TYPE_DWORD, 0, offsetof(MONLVLTXT, AC[0]), NULL },
		{ "AC(N)", EXCEL_TYPE_DWORD, 0, offsetof(MONLVLTXT, AC[1]), NULL },
		{ "AC(H)", EXCEL_TYPE_DWORD, 0, offsetof(MONLVLTXT, AC[2]), NULL },
		{ "TH", EXCEL_TYPE_DWORD, 0, offsetof(MONLVLTXT, TH[0]), NULL },
		{ "TH(N)", EXCEL_TYPE_DWORD, 0, offsetof(MONLVLTXT, TH[1]), NULL },
		{ "TH(H)", EXCEL_TYPE_DWORD, 0, offsetof(MONLVLTXT, TH[2]), NULL },
		{ "HP", EXCEL_TYPE_DWORD, 0, offsetof(MONLVLTXT, HP[0]), NULL },
		{ "HP(N)", EXCEL_TYPE_DWORD, 0, offsetof(MONLVLTXT, HP[1]), NULL },
		{ "HP(H)", EXCEL_TYPE_DWORD, 0, offsetof(MONLVLTXT, HP[2]), NULL },
		{ "DM", EXCEL_TYPE_DWORD, 0, offsetof(MONLVLTXT, DM[0]), NULL },
		{ "DM(N)", EXCEL_TYPE_DWORD, 0, offsetof(MONLVLTXT, DM[1]), NULL },
		{ "DM(H)", EXCEL_TYPE_DWORD, 0, offsetof(MONLVLTXT, DM[2]), NULL },
		{ "XP", EXCEL_TYPE_DWORD, 0, offsetof(MONLVLTXT, XP[0]), NULL },
		{ "XP(N)", EXCEL_TYPE_DWORD, 0, offsetof(MONLVLTXT, XP[1]), NULL },
		{ "XP(H)", EXCEL_TYPE_DWORD, 0, offsetof(MONLVLTXT, XP[2]), NULL },
		{ "L-AC", EXCEL_TYPE_DWORD, 0, offsetof(MONLVLTXT, L_AC[0]), NULL },
		{ "L-AC(N)", EXCEL_TYPE_DWORD, 0, offsetof(MONLVLTXT, L_AC[1]), NULL },
		{ "L-AC(H)", EXCEL_TYPE_DWORD, 0, offsetof(MONLVLTXT, L_AC[2]), NULL },
		{ "L-TH", EXCEL_TYPE_DWORD, 0, offsetof(MONLVLTXT, L_TH[0]), NULL },
		{ "L-TH(N)", EXCEL_TYPE_DWORD, 0, offsetof(MONLVLTXT, L_TH[1]), NULL },
		{ "L-TH(H)", EXCEL_TYPE_DWORD, 0, offsetof(MONLVLTXT, L_TH[2]), NULL },
		{ "L-HP", EXCEL_TYPE_DWORD, 0, offsetof(MONLVLTXT, L_HP[0]), NULL },
		{ "L-HP(N)", EXCEL_TYPE_DWORD, 0, offsetof(MONLVLTXT, L_HP[1]), NULL },
		{ "L-HP(H)", EXCEL_TYPE_DWORD, 0, offsetof(MONLVLTXT, L_HP[2]), NULL },
		{ "L-DM", EXCEL_TYPE_DWORD, 0, offsetof(MONLVLTXT, L_DM[0]), NULL },
		{ "L-DM(N)", EXCEL_TYPE_DWORD, 0, offsetof(MONLVLTXT, L_DM[1]), NULL },
		{ "L-DM(H)", EXCEL_TYPE_DWORD, 0, offsetof(MONLVLTXT, L_DM[2]), NULL },
		{ "L-XP", EXCEL_TYPE_DWORD, 0, offsetof(MONLVLTXT, L_XP[0]), NULL },
		{ "L-XP(N)", EXCEL_TYPE_DWORD, 0, offsetof(MONLVLTXT, L_XP[1]), NULL },
		{ "L-XP(H)", EXCEL_TYPE_DWORD, 0, offsetof(MONLVLTXT, L_XP[2]), NULL },
		{ "end", EXCEL_TYPE_END, 0, 0, NULL },
	};

	sgtDataTables.ptMonLvlTxt = (PTMONLVLTXT)DataTblsAllocAndTokenize(hArchive, "monlvl", tDesc, &sgtDataTables.nNumMonLvls, sizeof(MONLVLTXT));
}

void __fastcall MonsterTblsFreeMonLvls(void)
{
	if (sgtDataTables.ptMonLvlTxt)
	{
		DataTblsFreeBlock(sgtDataTables.ptMonLvlTxt);
		sgtDataTables.nNumMonLvls = 0;
	}
}

void __fastcall MonsterTblsReadPresetPlace(char *pszText, void *pRecord, int nOffset, int nLength, int nRow, int nColumn)
{
	PTMONPRESETTXT ptPreset;
	int nIndex;

	ptPreset = (PTMONPRESETTXT)pRecord;
	if (!ptPreset)
		return;
	ptPreset->bType = 0;
	ptPreset->wClass = 0;
	if (!pszText || !*pszText)
		return;
	nIndex = ExcelIndexGetIndexFromStr(sgtDataTables.ptSuperUniquesIndex, pszText, 0);
	if (nIndex >= 0)
	{
		ptPreset->bType = 2;
		ptPreset->wClass = (WORD)nIndex;
		return;
	}
	nIndex = ExcelIndexGetIndexFromStr(sgtDataTables.ptMonStatsIndex, pszText, 0);
	if (nIndex >= 0)
	{
		ptPreset->bType = 1;
		ptPreset->wClass = (WORD)nIndex;
		return;
	}
	nIndex = ExcelIndexGetIndexFromStr(sgtDataTables.ptMonPlaceIndex, pszText, 1);
	if (nIndex >= 0)
	{
		ptPreset->bType = 0;
		ptPreset->wClass = (WORD)nIndex;
	}
}

void __fastcall MonsterTblsLoadMonPresets(HD2ARCHIVE hArchive)
{
	EXCELFIELD tDesc[] =
	{
		{ "Act", EXCEL_TYPE_BYTE, 0, offsetof(MONPRESETTXT, Act), NULL },
		{ "Place", EXCEL_TYPE_CALLBACK, 0, 0, MonsterTblsReadPresetPlace },
		{ "end", EXCEL_TYPE_END, 0, 0, NULL },
	};
	PTMONPRESETTXT ptPreset;
	int nRows;
	int nAct;
	int nInAct;
	int i;

	nRows = 0;
	ptPreset = (PTMONPRESETTXT)DataTblsAllocAndTokenize(hArchive, "monpreset", tDesc, &nRows, sizeof(MONPRESETTXT));
	sgtDataTables.ptMonPresetTxt = ptPreset;
	sgtDataTables.aptMonPreset[0] = ptPreset;
	nAct = 0;
	nInAct = 0;
	for (i = 0; i < nRows; i++)
	{
		while (ptPreset->Act > nAct + 1)
		{
			sgtDataTables.anMonPresets[nAct] = nInAct;
			nAct++;
			sgtDataTables.aptMonPreset[nAct] = ptPreset;
			nInAct = 0;
		}
		nInAct++;
		ptPreset++;
	}
	sgtDataTables.anMonPresets[nAct] = nInAct;
}

void __fastcall MonsterTblsFreeMonPresets(void)
{
	int i;

	if (sgtDataTables.ptMonPresetTxt)
		DataTblsFreeBlock(sgtDataTables.ptMonPresetTxt);
	for (i = 0; i < NUM_ACTS; i++)
	{
		sgtDataTables.aptMonPreset[i] = NULL;
		sgtDataTables.anMonPresets[i] = 0;
	}
}

PTMONPRESETTXT __stdcall MonsterTblsGetMonPresets(int nAct, int *pnCount)
{
	if (!pnCount)
		return NULL;
	if (nAct >= 0 && nAct < NUM_ACTS && sgtDataTables.ptMonPresetTxt)
	{
		*pnCount = sgtDataTables.anMonPresets[nAct];
		return sgtDataTables.aptMonPreset[nAct];
	}
	*pnCount = 0;
	return NULL;
}

int __stdcall MonsterTblsGetPresetId(int nType, int nIndex)
{
	switch (nType)
	{
	case 0:
		nIndex += sgtDataTables.nNumSuperUniques;
	case 2:
		nIndex += sgptDataTables->nMonsterStats;
	}
	return nIndex;
}

void __fastcall MonsterTblsLoadSounds(HD2ARCHIVE hArchive)
{
	if (sgtDataTables.bCompileTables)
	{
	EXCELFIELD tDesc[] =
	{
		{ "Sound", EXCEL_TYPE_ADDNAMEWORD, 0, 0, &sgtDataTables.ptSoundsIndex },
		{ "end", EXCEL_TYPE_END, 0, 0, NULL },
	};

#line 3197
		sgtDataTables.ptSoundsIndex = ExcelIndexCreate(D2_THIS_FILE, __LINE__);
		sgtDataTables.pnSoundsTxt = (short *)DataTblsAllocAndTokenize(hArchive, "sounds", tDesc, &sgtDataTables.nNumSounds, sizeof(short));
	}
}

void __fastcall MonsterTblsFreeSounds(void)
{
	if (sgtDataTables.pnSoundsTxt)
	{
		DataTblsFreeBlock(sgtDataTables.pnSoundsTxt);
		ExcelIndexFree(sgtDataTables.ptSoundsIndex);
		sgtDataTables.nNumSounds = 0;
	}
}

void __fastcall MonsterTblsLoadMonSeqs(HD2ARCHIVE hArchive)
{
	EXCELFIELD tDesc[] =
	{
		{ "sequence", EXCEL_TYPE_ADDNAMEWORD, 0, offsetof(MONSEQTXT, sequence), &sgtDataTables.ptMonSeqIndex },
		{ "mode", EXCEL_TYPE_CODETOBYTE, 0, offsetof(MONSEQTXT, mode), &sgtDataTables.ptMonModeIndex },
		{ "frame", EXCEL_TYPE_BYTE, 0, offsetof(MONSEQTXT, frame), NULL },
		{ "dir", EXCEL_TYPE_BYTE, 0, offsetof(MONSEQTXT, dir), NULL },
		{ "event", EXCEL_TYPE_BYTE, 0, offsetof(MONSEQTXT, event), NULL },
		{ "end", EXCEL_TYPE_END, 0, 0, NULL },
	};
	PTMONSEQTXT ptSeq;
	int nSequence;
	int i;

#line 3239
	sgtDataTables.ptMonSeqIndex = ExcelIndexCreate(D2_THIS_FILE, __LINE__);
	sgtDataTables.ptMonSeqTxt = (PTMONSEQTXT)DataTblsAllocAndTokenize(hArchive, "monseq", tDesc, &sgtDataTables.nNumMonSeqRows, sizeof(MONSEQTXT));
	if (sgtDataTables.nNumMonSeqRows > 0)
	{
		sgtDataTables.nNumMonSequences = sgtDataTables.ptMonSeqTxt[sgtDataTables.nNumMonSeqRows - 1].sequence + 1;
#line 3248
		sgtDataTables.ptMonSequences = (PTMONSEQRANGE)D2ALLOCPOOL(NULL, sgtDataTables.nNumMonSequences * sizeof(MONSEQRANGE));
		memset(sgtDataTables.ptMonSequences, 0, sgtDataTables.nNumMonSequences * sizeof(MONSEQRANGE));
		for (i = 0; i < sgtDataTables.nNumMonSeqRows; i++)
		{
			ptSeq = &sgtDataTables.ptMonSeqTxt[i];
			nSequence = ptSeq->sequence;
			if (!sgtDataTables.ptMonSequences[nSequence].ptFirst)
				sgtDataTables.ptMonSequences[nSequence].ptFirst = ptSeq;
			sgtDataTables.ptMonSequences[nSequence].nCount++;
			sgtDataTables.ptMonSequences[nSequence].nFrames++;
		}
	}
}

void __fastcall MonsterTblsFreeMonSeqs(void)
{
	if (sgtDataTables.ptMonSeqTxt)
	{
		DataTblsFreeBlock(sgtDataTables.ptMonSeqTxt);
		ExcelIndexFree(sgtDataTables.ptMonSeqIndex);
		sgtDataTables.nNumMonSeqRows = 0;
	}
	if (sgtDataTables.ptMonSequences)
	{
#line 3278
		D2FREEPOOL(NULL, sgtDataTables.ptMonSequences);
		sgtDataTables.nNumMonSequences = 0;
	}
}

PTMONSEQRANGE __stdcall MonsterTblsGetMonSequence(int nSequence)
{
	return nSequence >= 0 && nSequence < sgtDataTables.nNumMonSequences ? &sgtDataTables.ptMonSequences[nSequence] : NULL;
}

void __fastcall MonsterTblsLoadMonEquip(HD2ARCHIVE hArchive)
{
	EXCELFIELD tDesc[] =
	{
		{ "monster", EXCEL_TYPE_NAMETOWORD, 0, offsetof(MONEQUIPTXT, monster), &sgtDataTables.ptMonStatsIndex },
		{ "level", EXCEL_TYPE_WORD, 0, offsetof(MONEQUIPTXT, level), NULL },
		{ "oninit", EXCEL_TYPE_BYTE, 0, offsetof(MONEQUIPTXT, oninit), NULL },
		{ "item1", EXCEL_TYPE_CODE, 0, offsetof(MONEQUIPTXT, item[0]), &sgtDataTables.ptItemsIndex },
		{ "loc1", EXCEL_TYPE_CODETOBYTE, 0, offsetof(MONEQUIPTXT, loc[0]), &sgtDataTables.ptBodyLocsIndex },
		{ "mod1", EXCEL_TYPE_BYTE, 0, offsetof(MONEQUIPTXT, mod[0]), NULL },
		{ "item2", EXCEL_TYPE_CODE, 0, offsetof(MONEQUIPTXT, item[1]), &sgtDataTables.ptItemsIndex },
		{ "loc2", EXCEL_TYPE_CODETOBYTE, 0, offsetof(MONEQUIPTXT, loc[1]), &sgtDataTables.ptBodyLocsIndex },
		{ "mod2", EXCEL_TYPE_BYTE, 0, offsetof(MONEQUIPTXT, mod[1]), NULL },
		{ "item3", EXCEL_TYPE_CODE, 0, offsetof(MONEQUIPTXT, item[2]), &sgtDataTables.ptItemsIndex },
		{ "loc3", EXCEL_TYPE_CODETOBYTE, 0, offsetof(MONEQUIPTXT, loc[2]), &sgtDataTables.ptBodyLocsIndex },
		{ "mod3", EXCEL_TYPE_BYTE, 0, offsetof(MONEQUIPTXT, mod[2]), NULL },
		{ "end", EXCEL_TYPE_END, 0, 0, NULL },
	};
	PTMONEQUIPTXT ptEquip;
	int i;
	int j;

	sgtDataTables.ptMonEquipTxt = (PTMONEQUIPTXT)DataTblsAllocAndTokenize(hArchive, "monequip", tDesc, &sgtDataTables.nNumMonEquip, sizeof(MONEQUIPTXT));
	if (sgtDataTables.nNumMonEquip >= SHRT_MAX)
#line 3328
		ErrorManagerWarn("Monequip.txt exceeded maximum number of allowable rows", D2_THIS_FILE, __LINE__);
	for (i = 0; i < sgptDataTables->nMonsterStats; i++)
		sgtDataTables.ptMonsterStats[i].wMonEquipRow = -1;
	for (i = 0; i < sgtDataTables.nNumMonEquip; i++)
	{
		ptEquip = &sgtDataTables.ptMonEquipTxt[i];
		if (ptEquip->monster >= 0 && ptEquip->monster < sgptDataTables->nMonsterStats)
		{
			if (sgtDataTables.ptMonsterStats[ptEquip->monster].wMonEquipRow < 0)
				sgtDataTables.ptMonsterStats[ptEquip->monster].wMonEquipRow = (short)i;
			for (j = 0; j < 3; j++)
			{
				if (ptEquip->loc[j] <= 0 || ptEquip->loc[j] >= NUM_BODYLOCS)
					ptEquip->loc[j] = 0;
				else if (ptEquip->item[j] != NO_ITEM_CODE && ExcelIndexGetIndexFromCode(sgptDataTables->ptItemsIndex, ptEquip->item[j], 1) < 0)
					ptEquip->loc[j] = 0;
			}
		}
	}
}

void __fastcall MonsterTblsFreeMonEquip(void)
{
	if (sgtDataTables.ptMonEquipTxt)
	{
		DataTblsFreeBlock(sgtDataTables.ptMonEquipTxt);
		sgtDataTables.nNumMonEquip = 0;
	}
}

void __fastcall MonsterTblsFindChestTreasureClasses(void) /* FIT: external or static: no witness */
{
	char szChest[256];
	int i;
	int j;
	int k;

	for (i = 0; i < NUM_DIFFICULTY_LEVELS; i++)
	{
		for (j = 0; j < NUM_ACTS; j++)
		{
			for (k = 0; k < OBJECT_TREASURE_LEVEL_MAX; k++)
			{
				SStrPrintf(szChest, sizeof(szChest), "Act %d%s Chest %s", j + 1, sgcszChestDifficulty[i], sgcszChestLevel[k]);
				sgtDataTables.aptChestTreasureClass[i][j][k] = MonsterTblsFindTreasureClass(szChest);
			}
		}
	}
}

void __fastcall MonsterTblsLoadAll(HD2ARCHIVE hArchive)
{
	MonsterTblsLoadUniqueNameTable(hArchive, "uniquetitle", 0);
	MonsterTblsLoadUniqueNameTable(hArchive, "uniqueprefix", 1);
	MonsterTblsLoadUniqueNameTable(hArchive, "uniquesuffix", 2);
	MonsterTblsLoadUniqueNameTable(hArchive, "uniqueappellation", 3);
	MonsterTblsLoadMonLvls(hArchive);
	sLoadTreasureClasses(hArchive);
	MonsterTblsLoadMonStats2(hArchive);
	MonsterTblsLoadMonProps(hArchive);
	MonsterTblsLoadMonSounds(hArchive);
	MonsterTblsLoadMonSeqs(hArchive);
	MonsterTblsLoadMonStats(hArchive);
	MonsterTblsLoadMonUMods(hArchive);
	MonsterTblsLoadSuperUniques(hArchive);
	MonsterTblsLoadMonPresets(hArchive);
	MonsterTblsLoadHirelings(hArchive);
	MonsterTblsLoadNpcs(hArchive);
	MonsterTblsLoadMonEquip(hArchive);
}

void __fastcall MonsterTblsFreeAll(void)
{
	MonsterTblsFreeMonEquip();
	MonsterTblsFreeNpcs();
	MonsterTblsFreeHirelings();
	MonsterTblsFreeMonPresets();
	MonsterTblsFreeSuperUniques();
	MonsterTblsFreeMonUMods();
	MonsterTblsFreeMonsterStats();
	MonsterTblsFreeMonStats2();
	MonsterTblsFreeMonProps();
	MonsterTblsFreeMonSounds();
	MonsterTblsFreeMonSeqs();
	sFreeTreasureClasses();
	MonsterTblsFreeMonLvls();
	MonsterTblsFreeUniqueNames();
}
