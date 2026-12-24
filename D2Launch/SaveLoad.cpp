#define D2_THIS_FILE "C:\\Projects\\Diablo2\\Source\\D2Launch\\Src\\SaveLoad.cpp"
#include "D2Launch.h"
#include "SaveHeader.h"
#include "Macros.h"
#include <time.h>

static SAVEHEADER92 sgtSaveHeader = { 0 };

#define SAVELOAD_DWORD59(tHeader) \
	((tHeader).dwGuild59)

static BYTE sgabNewGfx[16] =
{
	1, 1, 1, 1, 1, 255, 255, 255, 1, 1, 255, 255, 255, 255, 255, 255
};

void __fastcall SaveLoadNew(const char *pszName, BYTE bClass, BYTE *pbSummary, WORD wFlags)
{
	BYTE *pb;
	DWORD dwFlags;
	int i;

	memset(&sgtSaveHeader, 0, sizeof(sgtSaveHeader));
	sgtSaveHeader.dwMagic = 0xAA55AA55;
	sgtSaveHeader.dwVersion = 92;
	SStrCopy(sgtSaveHeader.szName, pszName, 2147483647);
	sgtSaveHeader.bClass = bClass;
	sgtSaveHeader.bLevel = 1;
	sgtSaveHeader.dwFlags = wFlags | 1;
	sgtSaveHeader.dwLastPlayed = sgtSaveHeader.dwCreated = time(NULL);
	sgtSaveHeader.dwSize = sizeof(sgtSaveHeader);
	sgtSaveHeader.bField29 = 16;
	sgtSaveHeader.bField2a = 30;
	if (bClass == 6 || bClass == 5)
		sgtSaveHeader.dwFlags |= 32;
	pb = pbSummary;
	D2QSSocketWriteSevenBitPair(pb, 9);
	pb += 2;
	memcpy(sgtSaveHeader.abComponentGfx, sgabNewGfx, sizeof(sgtSaveHeader.abComponentGfx));
	for (i = 0; i < 11; i++)
		*pb++ = sgabNewGfx[i];
	bClass++;
	*pb++ = bClass;
	memset(sgtSaveHeader.abComponentColors, 255, sizeof(sgtSaveHeader.abComponentColors));
	for (i = 0; i < 11; i++)	/* FIT: a loop as in 1.10; memset gives the same bytes here */
		*pb++ = 255;
	dwFlags = sgtSaveHeader.dwFlags;
	*pb++ = 1;
	D2QSSocketWriteSevenBitPair(pb, dwFlags);
	pb += 2;
	D2QSSocketWriteSevenBitPair(pb, 0);
	pb += 2;
	*pb++ = 255;
	*pb++ = 255;
	*pb++ = 255;
	strcpy((char *)pb, "");
}

void __fastcall SaveLoadSetExtraFlag(BOOL fSet)
{
	if (fSet)
		sgtSaveHeader.dwFlags |= 2;
}

BOOL __fastcall SaveLoadWrite(const char *pszName)
{
	char szSave[1024];
	char szPath[500];
	DWORD dwWritten;
	HANDLE hFile;

	SafesockGetSavePath(szSave, 1024);
	sprintf(szPath, "%s%s.d2s", szSave, pszName);
	hFile = SafesockCreateFile(szPath, GENERIC_WRITE, 0, 0, CREATE_ALWAYS, FILE_FLAG_SEQUENTIAL_SCAN, 0);
	if (!hFile)
		return FALSE;
	sgtSaveHeader.dwChecksum = BitManipChecksum((const BYTE *)&sgtSaveHeader, sizeof(sgtSaveHeader));
	SafesockWriteFile(hFile, &sgtSaveHeader, sizeof(sgtSaveHeader), &dwWritten, 0);
	SafesockCloseHandle(hFile);
	return TRUE;
}

void __fastcall SaveLoadDelete(const char *pszFileName, const char *pszRealm)
{
	char szFile[500];
	char szPattern[500];
	WIN32_FIND_DATAA tFind;
	char szRealmSave[MAX_PATH];
	char szSave[MAX_PATH];
	HANDLE hFind;

#line 197
	D2ASSERT(*pszFileName != '\0');
	SafesockGetSavePath(szSave, MAX_PATH);
	if (pszRealm && *pszRealm)
	{
		SStrPrintf(szRealmSave, MAX_PATH, "%s%s\\", szSave, pszRealm);
		SafesockCreateDirectories(szRealmSave);
		SStrCopy(szSave, szRealmSave, MAX_PATH);
	}
	sprintf(szPattern, "%s%s.*", szSave, pszFileName);
	hFind = FindFirstFileA(szPattern, &tFind);
	while (hFind != INVALID_HANDLE_VALUE)
	{
		sprintf(szFile, "%s%s", szSave, tFind.cFileName);
		if (GetFileAttributesA(szFile) & FILE_ATTRIBUTE_DIRECTORY)
		{
			if (!FindNextFileA(hFind, &tFind))
				break;
			continue;
		}
		if (!DeleteFileA(szFile))
			break;
		hFind = FindFirstFileA(szPattern, &tFind);
	}
}

static DWORD sgdwHeaderHash = SStrHash("Header", 0, 0), sgdwGameTimeHash = { SStrHash("Game Time", 0, 0) };

BOOL __fastcall SaveLoadSummary(const char *pszFileName, BYTE *pbSummary)
{
	char szSave[1024];
	char szPath[500];
	BYTE abFile[8192];
	FILE *ptFile;
	BOOL fRead;
	DWORD nRead;
	DWORD dwFlags;
	BYTE *pb;
	BYTE *pbGfx;
	BYTE *pbColors;
	BYTE bClass;
	BYTE bLevel;
	TPLAYERtSaveHeader *ptOld;
	SAVEHEADER92 *ptHeader;
	int i;

	fRead = FALSE;
	pb = pbSummary;
#line 255
	D2ASSERT(*pszFileName != '\0');
	SafesockGetSavePath(szSave, 1024);
	sprintf(szPath, "%s%s.d2s", szSave, pszFileName);
	ptFile = fopen(szPath, "rb");
	if (!ptFile)
		return FALSE;
	ptOld = (TPLAYERtSaveHeader *)abFile;
	ptHeader = (SAVEHEADER92 *)abFile;
	nRead = fread(abFile, 1, sizeof(abFile), ptFile);
	if (nRead >= 8 && ptOld->dwMagic == 0xAA55AA55)
	{
		if (ptOld->dwVersion <= 91)
		{
			if (nRead < sizeof(TPLAYERtSaveHeader) || ptOld->dwVersion < 71)
				goto Done;
			bClass = (BYTE)ptOld->wClass;
			pbGfx = ptOld->abComponentGfx;
			pbColors = ptOld->abComponentColors;
			bLevel = (BYTE)ptOld->wLevel;
			dwFlags = ptOld->dwFlags;
		}
		else
		{
			if (nRead < sizeof(SAVEHEADER92) || ptHeader->dwVersion > 92)
				goto Done;
			bClass = ptHeader->bClass;
			pbGfx = ptHeader->abComponentGfx;
			pbColors = ptHeader->abComponentColors;
			bLevel = ptHeader->bLevel;
			dwFlags = ptHeader->dwFlags;
		}
		D2QSSocketWriteSevenBitPair(pb, 9);
		pb += 2;
		if (pbGfx[0] == 0)
		{
			for (i = 0; i < 11; i++)
				*pb++ = sgabNewGfx[i];
		}
		else
		{
			memcpy(pb, pbGfx, 11);
			pb += 11;
		}
		*pb++ = (BYTE)(bClass + 1);
		memcpy(pb, pbColors, 11);
		pb += 11;
		*pb++ = bLevel;
		D2QSSocketWriteSevenBitPair(pb, dwFlags);
		pb += 2;
		D2QSSocketWriteSevenBitPair(pb, 0);
		pb += 2;
		fRead = TRUE;
		*pb++ = 255;
		*pb++ = 255;
		*pb = 255;
		pb[1] = 0;
	}
Done:
	fclose(ptFile);
	return fRead;
}

BOOL __fastcall SaveLoadConvert(const char *pszName)
{
	char szSave[1024];
	char szPath[500];
	BYTE abFile[8192];
	DWORD dwRead;
	DWORD dwWritten;
	DWORD dwFlags;
	HANDLE hFile;
	BOOL fWritten;
	TPLAYERtSaveHeader *ptOld;
	SAVEHEADER92 *ptHeader;

	SafesockGetSavePath(szSave, 1024);
	sprintf(szPath, "%s%s.d2s", szSave, pszName);
	hFile = SafesockCreateFile(szPath, GENERIC_READ | GENERIC_WRITE, 0, 0, OPEN_EXISTING, FILE_FLAG_SEQUENTIAL_SCAN, 0);
	if (!hFile)
		return FALSE;
	SafesockReadFile(hFile, abFile, sizeof(abFile), &dwRead, 0);
	if (dwRead < 8)
		return FALSE;
	ptOld = (TPLAYERtSaveHeader *)abFile;
	ptHeader = (SAVEHEADER92 *)abFile;
	if (ptOld->dwMagic != 0xAA55AA55)
		return FALSE;
	if (ptOld->dwVersion <= 91)
	{
		if (dwRead < sizeof(TPLAYERtSaveHeader))
			return FALSE;
		dwFlags = ptOld->dwFlags | 32;
		SafesockSetFilePointer(hFile, 24, 0, FILE_BEGIN);
		fWritten = SafesockWriteFile(hFile, &dwFlags, sizeof(dwFlags), &dwWritten, 0);
	}
	else
	{
		if (dwRead < sizeof(SAVEHEADER92))
			return FALSE;
		ptHeader->dwFlags |= 32;
		ptHeader->dwChecksum = 0;
		ptHeader->dwChecksum = BitManipChecksum(abFile, dwRead);
		SafesockSetFilePointer(hFile, 0, 0, FILE_BEGIN);
		fWritten = SafesockWriteFile(hFile, abFile, dwRead, &dwWritten, 0);
	}
	SafesockCloseHandle(hFile);
	return fWritten;
}
