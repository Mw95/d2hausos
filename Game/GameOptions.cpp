#include "Game.h"
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include "GameImports.h"

#define NUM_OPTIONROWS	48

static OPTIONROW sgtOptionTable[NUM_OPTIONROWS] =
{
	{ "VIDEO", "WINDOW", "w", OPTION_FLAG, 0, 0 },
	{ "VIDEO", "3DFX", "3dfx", OPTION_FLAG, 1, 0 },
	{ "VIDEO", "OPENGL", "opengl", OPTION_FLAG, 2, 0 },
	{ "VIDEO", "D3D", "d3d", OPTION_FLAG, 4, 0 },
	{ "VIDEO", "RAVE", "rave", OPTION_FLAG, 3, 0 },
	{ "VIDEO", "PERSPECTIVE", "per", OPTION_FLAG, 5, 0 },
	{ "VIDEO", "QUALITY", "lq", OPTION_FLAG, 6, 0 },
	{ "VIDEO", "GAMMA", "gamma", OPTION_INT, 7, 0 },
	{ "VIDEO", "VSYNC", "vsync", OPTION_FLAG, 11, 0 },
	{ "VIDEO", "FRAMERATE", "fr", OPTION_INT, 12, 0 },
	{ "NETWORK", "SERVERIP", "s", OPTION_STRING, 46, 0 },
	{ "NETWORK", "GAMETYPE", "gametype", OPTION_INT, 16, 0 },
	{ "NETWORK", "ARENA", "arena", OPTION_INT, 484, 0 },
	{ "NETWORK", "JOINID", "joinid", OPTION_INT, 20, 0 },
	{ "NETWORK", "GAMENAME", "gamename", OPTION_STRING, 22, 0 },
	{ "NETWORK", "BATTLENETIP", "bn", OPTION_STRING, 70, 0 },
	{ "NETWORK", "MCPIP", "mcpip", OPTION_STRING, 94, 0 },
	{ "CHARACTER", "AMAZON", "ama", OPTION_FLAG, 124, 1 },
	{ "CHARACTER", "PALADIN", "pal", OPTION_FLAG, 125, 0 },
	{ "CHARACTER", "SORCERESS", "sor", OPTION_FLAG, 126, 0 },
	{ "CHARACTER", "NECROMANCER", "nec", OPTION_FLAG, 127, 0 },
	{ "CHARACTER", "BARBARIAN", "bar", OPTION_FLAG, 128, 0 },
	{ "CHARACTER", "INVINCIBLE", "i", OPTION_FLAG, 129, 0 },
	{ "CHARACTER", "NAME", "name", OPTION_STRING, 178, 0 },
	{ "CHARACTER", "CTEMP", "ctemp", OPTION_INT, 458, 0 },
	{ "MONSTER", "NOMONSTERS", "nm", OPTION_FLAG, 462, 0 },
	{ "MONSTER", "MONSTERCLASS", "m", OPTION_INT, 463, 0 },
	{ "MONSTER", "MONSTERINFO", "minfo", OPTION_FLAG, 467, 0 },
	{ "MONSTER", "MONSTERDEBUG", "md", OPTION_INT, 468, 0 },
	{ "ITEM", "RARE", "rare", OPTION_FLAG, 472, 0 },
	{ "ITEM", "UNIQUE", "unique", OPTION_FLAG, 473, 0 },
	{ "INTERFACE", "ACT", "act", OPTION_INT, 476, 1 },
	{ "DEBUG", "LOG", "log", OPTION_FLAG, 494, 0 },
	{ "DEBUG", "MSGLOG", "msglog", OPTION_FLAG, 495, 0 },
	{ "DEBUG", "SAFEMODE", "safe", OPTION_FLAG, 496, 0 },
	{ "DEBUG", "NOSAVE", "nosave", OPTION_FLAG, 497, 0 },
	{ "DEBUG", "SEED", "seed", OPTION_INT, 498, 0 },
	{ "NETWORK", "NOPK", "nopk", OPTION_FLAG, 122, 0 },
	{ "DEBUG", "CHEATS", "cheats", OPTION_FLAG, 502, 0 },
	{ "DEBUG", "NOSOUND", "ns", OPTION_FLAG, 503, 0 },
	{ "FILEIO", "NOPREDLOAD", "npl", OPTION_FLAG, 480, 0 },
	{ "FILEIO", "DIRECT", "direct", OPTION_FLAG, 481, 0 },
	{ "FILEIO", "LOWEND", "lem", OPTION_FLAG, 482, 0 },
	{ "DEBUG", "QuEsTs", "questall", OPTION_FLAG, 504, 0 },
	{ "NETWORK", "COMINT", "comint", OPTION_INT, 506, 0 },
	{ "NETWORK", "SKIPTOBNET", "skiptobnet", OPTION_FLAG, 818, 0 },
	{ "NETWORK", "OPENC", "openc", OPTION_FLAG, 123, 0 },
	{ "FILEIO", "NOCOMPRESS", "nocompress", OPTION_FLAG, 483, 0 },
};

struct OPTIONPARSEFRAME
{
	char szLower[24];
	char szValue[24];
	char szToken[48];
	char szPath[256];
};

void __fastcall GameOptionsParse(INIT_PARAMS *pOptions, const char *pszCmdLine)
{
	OPTIONPARSEFRAME tFrame;
	const OPTIONROW *ptRow;
	BYTE *pbField;
	int nLen, nSlashes, nPos, nRest, nLowerLen, nRow, i, j;
	BOOL fSearch;
	const char *pszArg;

	memset(pOptions, 0, sizeof(INIT_PARAMS));
	nSlashes = 0;
	if (GetCurrentDirectoryA(sizeof(tFrame.szPath), tFrame.szPath))
	{
		nLen = strlen(tFrame.szPath);
		for (i = 0; i < nLen && i < 256; i++)
		{
			if (tFrame.szPath[i] == '\\')
				nSlashes++;
		}
		if (nSlashes > 2)
			nSlashes = 2;
		for (i = 0; i < nLen && nSlashes; i++)
		{
			if (tFrame.szPath[i] == '\\')
				nSlashes--;
		}
		tFrame.szPath[i] = '\0';
		strcat(tFrame.szPath, "D2.ini");
		for (i = 0; i < NUM_OPTIONROWS; i++)
		{
			ptRow = &sgtOptionTable[i];
			pbField = (BYTE *)pOptions + ptRow->dwOffset;
			switch (ptRow->nType)
			{
			case OPTION_FLAG:
				*pbField = GetPrivateProfileIntA(ptRow->szSection, ptRow->szKey, ptRow->dwDefault,
					tFrame.szPath) != 0;
				break;

			case OPTION_INT:
				*(DWORD *)pbField = GetPrivateProfileIntA(ptRow->szSection, ptRow->szKey, ptRow->dwDefault,
					tFrame.szPath);
				break;

			case OPTION_STRING:
				GetPrivateProfileStringA(ptRow->szSection, ptRow->szKey, "", (char *)pbField, 16,
					tFrame.szPath);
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
			tFrame.szToken[i] = pszArg[i];
		}
		tFrame.szToken[i] = '\0';
		tFrame.szToken[i + 1] = '\0';
		strcpy(tFrame.szLower, tFrame.szToken);
		nLowerLen = strlen(tFrame.szLower);
		fSearch = TRUE;
		GameOptionLowercase(tFrame.szLower);
		for (; nLowerLen && fSearch; nLowerLen--)
		{
			tFrame.szLower[nLowerLen] = '\0';
			nRow = GameOptionFindAlias(tFrame.szLower);
			if (nRow != -1)
				fSearch = FALSE;
		}
		nLowerLen = strlen(tFrame.szLower);
		for (j = 0; tFrame.szToken[j]; j++)
			tFrame.szValue[j] = tFrame.szToken[j + nLowerLen];
		tFrame.szValue[j] = '\0';
		GameOptionTrimValue(tFrame.szValue);
		if (nRow == -1)
			continue;
		pbField = (BYTE *)pOptions + sgtOptionTable[nRow].dwOffset;
		switch (sgtOptionTable[nRow].nType)
		{
		case OPTION_FLAG:
			*pbField = 1;
			break;

		case OPTION_INT:
			*(DWORD *)pbField = atoi(tFrame.szValue);
			break;

		case OPTION_STRING:
			strcpy((char *)pbField, tFrame.szValue);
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

BOOL __fastcall GameOptionCopyRegData(const char *pszKey, const char *pszValue, void *pData, DWORD dwSize)
{
	DWORD dwRead;

	if (!StormSRegLoadData(pszKey, pszValue, 0, pData, dwSize, &dwRead))
		return FALSE;
	return StormSRegSaveData(pszKey, pszValue, 0, pData, dwRead);
}
