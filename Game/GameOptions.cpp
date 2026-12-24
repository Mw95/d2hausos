#include "Game.h"
#include <stddef.h>
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include "Storm.h"

static OPTIONROW sgtOptionTable[] =
	{
		{"VIDEO", "WINDOW", "w", OPTION_FLAG, offsetof(INIT_PARAMS, bWindow), 0},
		{"VIDEO", "3DFX", "3dfx", OPTION_FLAG, offsetof(INIT_PARAMS, b3dfx), 0},
		{"VIDEO", "OPENGL", "opengl", OPTION_FLAG, offsetof(INIT_PARAMS, bOpenGL), 0},
		{"VIDEO", "D3D", "d3d", OPTION_FLAG, offsetof(INIT_PARAMS, bD3D), 0},
		{"VIDEO", "RAVE", "rave", OPTION_FLAG, offsetof(INIT_PARAMS, bRave), 0},
		{"VIDEO", "PERSPECTIVE", "per", OPTION_FLAG, offsetof(INIT_PARAMS, bPerspective), 0},
		{"VIDEO", "QUALITY", "lq", OPTION_FLAG, offsetof(INIT_PARAMS, bQuality), 0},
		{"VIDEO", "GAMMA", "gamma", OPTION_INT, offsetof(INIT_PARAMS, dwGamma), 0},
		{"VIDEO", "VSYNC", "vsync", OPTION_FLAG, offsetof(INIT_PARAMS, bVSync), 0},
		{"VIDEO", "FRAMERATE", "fr", OPTION_INT, offsetof(INIT_PARAMS, dwFrameRate), 0},
		{"NETWORK", "SERVERIP", "s", OPTION_STRING, offsetof(INIT_PARAMS, szServerIp), 0},
		{"NETWORK", "GAMETYPE", "gametype", OPTION_INT, offsetof(INIT_PARAMS, dwGameType), 0},
		{"NETWORK", "ARENA", "arena", OPTION_INT, offsetof(INIT_PARAMS, wArena), 0},
		{"NETWORK", "JOINID", "joinid", OPTION_INT, offsetof(INIT_PARAMS, wJoinId), 0},
		{"NETWORK", "GAMENAME", "gamename", OPTION_STRING, offsetof(INIT_PARAMS, szGameName), 0},
		{"NETWORK", "BATTLENETIP", "bn", OPTION_STRING, offsetof(INIT_PARAMS, szBattleNetIp), 0},
		{"NETWORK", "MCPIP", "mcpip", OPTION_STRING, offsetof(INIT_PARAMS, szMcpIp), 0},
		{"CHARACTER", "AMAZON", "ama", OPTION_FLAG, offsetof(INIT_PARAMS, bAmazon), 1},
		{"CHARACTER", "PALADIN", "pal", OPTION_FLAG, offsetof(INIT_PARAMS, bPaladin), 0},
		{"CHARACTER", "SORCERESS", "sor", OPTION_FLAG, offsetof(INIT_PARAMS, bSorceress), 0},
		{"CHARACTER", "NECROMANCER", "nec", OPTION_FLAG, offsetof(INIT_PARAMS, bNecromancer), 0},
		{"CHARACTER", "BARBARIAN", "bar", OPTION_FLAG, offsetof(INIT_PARAMS, bBarbarian), 0},
		{"CHARACTER", "INVINCIBLE", "i", OPTION_FLAG, offsetof(INIT_PARAMS, bInvincible), 0},
		{"CHARACTER", "NAME", "name", OPTION_STRING, offsetof(INIT_PARAMS, szName), 0},
		{"CHARACTER", "REALM", "realm", OPTION_STRING, offsetof(INIT_PARAMS, szDefaultRealm), 0},
		{"CHARACTER", "CTEMP", "ctemp", OPTION_INT, offsetof(INIT_PARAMS, bCTemp), 0},
		{"MONSTER", "NOMONSTERS", "nm", OPTION_FLAG, offsetof(INIT_PARAMS, bNoMonsters), 0},
		{"MONSTER", "MONSTERCLASS", "m", OPTION_INT, offsetof(INIT_PARAMS, dwMonsterClass), 0},
		{"MONSTER", "MONSTERINFO", "minfo", OPTION_FLAG, offsetof(INIT_PARAMS, bMonsterInfo), 0},
		{"MONSTER", "MONSTERDEBUG", "md", OPTION_INT, offsetof(INIT_PARAMS, dwMonsterDebug), 0},
		{"ITEM", "RARE", "rare", OPTION_FLAG, offsetof(INIT_PARAMS, bRare), 0},
		{"ITEM", "UNIQUE", "unique", OPTION_FLAG, offsetof(INIT_PARAMS, bUnique), 0},
		{"INTERFACE", "ACT", "act", OPTION_INT, offsetof(INIT_PARAMS, nAct), 1},
		{"DEBUG", "LOG", "log", OPTION_FLAG, offsetof(INIT_PARAMS, bLog), 0},
		{"DEBUG", "MSGLOG", "msglog", OPTION_FLAG, offsetof(INIT_PARAMS, bMsgLog), 0},
		{"DEBUG", "SAFEMODE", "safe", OPTION_FLAG, offsetof(INIT_PARAMS, bSafeMode), 0},
		{"DEBUG", "NOSAVE", "nosave", OPTION_FLAG, offsetof(INIT_PARAMS, bNoSave), 0},
		{"DEBUG", "SEED", "seed", OPTION_INT, offsetof(INIT_PARAMS, dwSeed), 0},
		{"NETWORK", "NOPK", "nopk", OPTION_FLAG, offsetof(INIT_PARAMS, bNoPk), 0},
		{"DEBUG", "CHEATS", "cheats", OPTION_FLAG, offsetof(INIT_PARAMS, bCheats), 0},
		{"DEBUG", "TEEN", "teen", OPTION_FLAG, offsetof(INIT_PARAMS, bTeen), 0},
		{"DEBUG", "NOSOUND", "ns", OPTION_FLAG, offsetof(INIT_PARAMS, bNoSound), 0},
		{"FILEIO", "NOPREDLOAD", "npl", OPTION_FLAG, offsetof(INIT_PARAMS, bNoPreload), 0},
		{"FILEIO", "DIRECT", "direct", OPTION_FLAG, offsetof(INIT_PARAMS, bDirect), 0},
		{"FILEIO", "LOWEND", "lem", OPTION_FLAG, offsetof(INIT_PARAMS, bLowEnd), 0},
		{"DEBUG", "QuEsTs", "questall", OPTION_FLAG, offsetof(INIT_PARAMS, bQuests), 0},
		{"NETWORK", "COMINT", "comint", OPTION_INT, offsetof(INIT_PARAMS, dwComInt), 0},
		{"NETWORK", "SKIPTOBNET", "skiptobnet", OPTION_FLAG, offsetof(INIT_PARAMS, bSkipToBnet), 0},
		{"NETWORK", "OPENC", "openc", OPTION_FLAG, offsetof(INIT_PARAMS, bOpenC), 0},
		{"FILEIO", "NOCOMPRESS", "nocompress", OPTION_FLAG, offsetof(INIT_PARAMS, bNoCompress), 0},
		{"TXT", "TXT", "txt", OPTION_FLAG, offsetof(INIT_PARAMS, bTxt), 0},
		{"BUILD", "BUILD", "build", OPTION_FLAG, offsetof(INIT_PARAMS, bBuild), 0},
};

#define NUM_OPTIONROWS (sizeof(sgtOptionTable) / sizeof(sgtOptionTable[0]))

void __cdecl operator delete(void *pMemory)
{
	if (pMemory)
		SMemFree(pMemory, "delete", -1, 0);
}

void * __cdecl operator new(unsigned int nSize)
{
	return SMemAlloc(nSize, "new", -1, 0);
}

void __fastcall GameOptionsParse(INIT_PARAMS *pOptions, const char *pszCmdLine)
{
	char szLower[24];
	char szValue[24];
	char szToken[48];
	char szPath[256];
	BYTE *pbField;
	int nLen, nSlashes, nPos, nRest, nLowerLen, nRow, i, j;
	BOOL fSearch;
	const char *pszArg;

	memset(pOptions, 0, sizeof(INIT_PARAMS));
	nSlashes = 0;
	if (GetCurrentDirectoryA(sizeof(szPath), szPath))
	{
		nLen = strlen(szPath);
		for (i = 0; i < nLen && i < 256; i++)
		{
			if (szPath[i] == '\\')
				nSlashes++;
		}
		if (nSlashes > 2)
			nSlashes = 2;
		for (i = 0; i < nLen && nSlashes; i++)
		{
			if (szPath[i] == '\\')
				nSlashes--;
		}
		szPath[i] = '\0';
		strcat(szPath, "D2.ini");
		for (i = 0; i < NUM_OPTIONROWS; i++)
		{
			pbField = (BYTE *)pOptions + sgtOptionTable[i].dwOffset;
			switch (sgtOptionTable[i].nType)
			{
			case OPTION_FLAG:
				*pbField = GetPrivateProfileIntA(sgtOptionTable[i].szSection, sgtOptionTable[i].szKey, sgtOptionTable[i].dwDefault, szPath) != 0;
				break;

			case OPTION_INT:
				*(DWORD *)pbField = GetPrivateProfileIntA(sgtOptionTable[i].szSection, sgtOptionTable[i].szKey, sgtOptionTable[i].dwDefault, szPath);
				break;

			case OPTION_STRING:
				GetPrivateProfileStringA(sgtOptionTable[i].szSection, sgtOptionTable[i].szKey, "", (char *)pbField, 16, szPath);
				break;
			}
		}
	}
	nLen = strlen(pszCmdLine);
	for (nPos = 0; nPos < nLen; nPos++)
	{
		if (pszCmdLine[nPos] != '-' || ++nPos >= nLen)
			continue;
		nRow = -1;
		pszArg = &pszCmdLine[nPos];
		nRest = strlen(pszArg);
		for (i = 0; i < nRest; i++)
		{
			if (pszArg[i] == '-' || !pszArg[i])
				break;
			szToken[i] = pszArg[i];
		}
		szToken[i] = '\0';
		szToken[i + 1] = '\0';
		strcpy(szLower, szToken);
		nLowerLen = strlen(szLower);
		fSearch = TRUE;
		GameOptionLowercase(szLower);
		for (; nLowerLen && fSearch; nLowerLen--)
		{
			szLower[nLowerLen] = '\0';
			nRow = GameOptionFindAlias(szLower);
			if (nRow != -1)
				fSearch = FALSE;
		}
		nLowerLen = strlen(szLower);
		for (j = 0; szToken[j]; j++)
			szValue[j] = szToken[j + nLowerLen];
		szValue[j] = '\0';
		GameOptionTrimValue(szValue);
		if (nRow == -1)
			continue;
		pbField = (BYTE *)pOptions + sgtOptionTable[nRow].dwOffset;
		switch (sgtOptionTable[nRow].nType)
		{
		case OPTION_FLAG:
			*pbField = 1;
			break;

		case OPTION_INT:
			*(DWORD *)pbField = atoi(szValue);
			break;

		case OPTION_STRING:
			strcpy((char *)pbField, szValue);
			break;
		}
	}
}

void __fastcall GameOptionLowercase(char *pszText)
{
	int i;

	for (i = 0; pszText[i]; i++)
	{
		if (pszText[i] >= 'A' && pszText[i] <= 'Z')
			pszText[i] += 'a' - 'A';
	}
}

int __fastcall GameOptionFindAlias(const char *pszAlias)
{
	int nRow;

	for (nRow = 0; nRow < NUM_OPTIONROWS; nRow++)
	{
		if (!strcmp(sgtOptionTable[nRow].szAlias, pszAlias))
			return nRow;
	}
	return -1;
}

static __inline BOOL GameOptionIsDelimiter(char c)
{
	char szDelims[4];
	int k;

	szDelims[0] = ' ';
	szDelims[1] = '\t';
	szDelims[2] = '\n';
	szDelims[3] = ':';
	for (k = 0; k < 4; k++)
	{
		if (szDelims[k] == c)
			return TRUE;
	}
	return FALSE;
}

void __fastcall GameOptionTrimValue(char *pszValue)
{
	char szCopy[24];
	int nLen, i, j;

	strcpy(szCopy, pszValue);
	nLen = strlen(pszValue);
	for (i = 0; i < nLen; i++)
	{
		if (!GameOptionIsDelimiter(pszValue[i]))
			break;
	}
	for (j = 0; i < nLen; i++, j++)
	{
		if (GameOptionIsDelimiter(szCopy[i]))
			break;
		pszValue[j] = szCopy[i];
	}
	pszValue[j] = '\0';
}
