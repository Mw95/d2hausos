#define D2_THIS_FILE "C:\\projects\\D2\\head\\Diablo2\\Source\\D2Common\\DATATBLS\\AnimTbls.cpp"
#include "../D2Common.h"
#include "Macros.h"
#include "../hell/Archive.h"
#include "DataTbls.h"

PTANIMDATATBL __fastcall AnimTblsLoad(HD2ARCHIVE hArchive)
{
	char szPath[MAX_PATH];
	PTANIMDATATBL ptTbl;
	PTANIMDATABUCKET ptBucket;
	int i;

#line 128
	ptTbl = (PTANIMDATATBL)D2ALLOCPOOL(NULL, sizeof(ANIMDATATBL));
	memset(ptTbl, 0, sizeof(ANIMDATATBL));
	wsprintfA(szPath, "%s\\AnimData.d2", "DATA\\GLOBAL");
#line 135
	ptTbl->pBuffer = ArchiveAllocBufferAndRead(hArchive, szPath, NULL, D2_THIS_FILE, __LINE__);
	ptBucket = (PTANIMDATABUCKET)ptTbl->pBuffer;
	for (i = 0; i < 256; i++)
	{
		ptTbl->aptBuckets[i] = ptBucket;
		ptBucket = (PTANIMDATABUCKET)&ptBucket->atRecords[ptBucket->dwNumRecords];
	}
	ptTbl->tDefaultRecord.dwFrames = 2048;
	ptTbl->tDefaultRecord.dwSpeed = 256;
	return ptTbl;
}

void __fastcall AnimTblsFree(PTANIMDATATBL ptTbl)
{
	if (ptTbl)
	{
#line 187
		D2FREE2(ptTbl->pBuffer);
#line 188
		D2FREEPOOL(NULL, ptTbl);
	}
}

static __inline BOOL AnimTblsCompareNames(DWORD *pdwName1, DWORD *pdwName2)
{
#line 214
	D2ASSERT(StringLength((LPCTSTR)pdwName1) <= 8);
#line 215
	D2ASSERT(StringLength((LPCTSTR)pdwName2) <= 8);
	return pdwName1[0] == pdwName2[0] && pdwName1[1] == pdwName2[1];
}

static PTANIMDATAREC AnimTblsFindInBucket(PTANIMDATABUCKET ptBucket, DWORD *pdwName)
{
	PTANIMDATAREC ptRec;
	int nCount;

	ptRec = ptBucket->atRecords;
	for (nCount = ptBucket->dwNumRecords; nCount > 0; nCount--)
	{
		if (AnimTblsCompareNames(pdwName, (DWORD *)ptRec->szCofName))
			return ptRec;
		ptRec++;
	}
	return NULL;
}

PTANIMDATAREC __fastcall AnimTblsFindSequence(HUNIT hUnit, DWORD dwClass, DWORD dwMode, DWORD dwUnitType, PTINVENTORY ptInventory)
{
	DWORD dwUnused;
	char szName[8];
	char *psz;
	PTANIMDATATBL ptTbl;
	DWORD bHash;
	PTANIMDATABUCKET ptBucket;
	PTANIMDATAREC ptFound;

	dwUnused = 0;
	memset(szName, 0, sizeof(szName));

	COMPOSITGetCofName(hUnit, dwClass, dwMode, dwUnitType, ptInventory, szName, &dwUnused, 0, 1);
	for (psz = szName; *psz; psz++)
	{
		if (*psz >= 'a' && *psz <= 'z')
			*psz -= 32;
	}
	ptTbl = DataTblsGetAnimData();
	bHash = 0;
	for (psz = szName; *psz; psz++)
		bHash += (BYTE)*psz;
	ptBucket = ptTbl->aptBuckets[(BYTE)bHash];
	ptFound = AnimTblsFindInBucket(ptBucket, (DWORD *)szName);
	if (!ptFound)
		ptFound = &DataTblsGetAnimData()->tDefaultRecord;
	return ptFound;
}

void __stdcall AnimTblsSetUnitAnimSpeed(PTUNIT hUnit, DWORD dwSpeed)
{
	DWORD dwWeaponClass;
	char szName[8];
	char *psz;
	PTANIMDATATBL ptTbl;
	DWORD bHash;
	PTANIMDATABUCKET ptBucket;
	PTANIMDATAREC ptRec;
	PTANIMDATAREC ptFound;
	int nCount;

	dwWeaponClass = 0;
	memset(szName, 0, sizeof(szName));

	COMPOSITGetCofNameForUnit(hUnit, szName, &dwWeaponClass, 0, 1, hUnit->ptInventory, -1);
	for (psz = szName; *psz; psz++)
	{
		if (*psz >= 'a' && *psz <= 'z')
			*psz -= 32;
	}
	ptTbl = DataTblsGetAnimData();
	bHash = 0;
	for (psz = szName; *psz; psz++)
		bHash += (BYTE)*psz;
	ptBucket = ptTbl->aptBuckets[(BYTE)bHash];
	ptRec = ptBucket->atRecords;
	ptFound = NULL;
	for (nCount = ptBucket->dwNumRecords; nCount > 0; nCount--)
	{
		if (AnimTblsCompareNames((DWORD *)szName, (DWORD *)ptRec->szCofName))
		{
			ptFound = ptRec;
			break;
		}
		ptRec++;
	}
	if (ptFound)
	{
		ptFound->dwSpeed = dwSpeed;
		return;
	}
#line 303
	D2FATAL("DataTablesUnitAnimInfoDebugSet");
}

static PTANIMDATAREC __fastcall AnimTblsFindRecord(char *pszName)
{
	char *psz;
	PTANIMDATATBL ptTbl;
	DWORD bHash;
	PTANIMDATABUCKET ptBucket;
	PTANIMDATAREC ptRec;
	int nCount;

	ptTbl = DataTblsGetAnimData();
	bHash = 0;
	for (psz = pszName; *psz; psz++)
		bHash += (BYTE)*psz;
	ptBucket = ptTbl->aptBuckets[(BYTE)bHash];
	ptRec = ptBucket->atRecords;
	for (nCount = ptBucket->dwNumRecords; nCount > 0; nCount--)
	{
		if (AnimTblsCompareNames((DWORD *)pszName, (DWORD *)ptRec->szCofName))
			return ptRec;
		ptRec++;
	}
	return NULL;
}

BOOL __stdcall AnimTblsGetAnimInfo(char *pszName, int *pnFrames, int *pnSpeed, int *pnFirstFrame)
{
	char *psz;
	PTANIMDATATBL ptTbl;
	PTANIMDATAREC ptInfo;
	DWORD i;

	for (psz = pszName; *psz; psz++)
	{
		if (*psz >= 'a' && *psz <= 'z')
			*psz -= 32;
	}
	ptInfo = AnimTblsFindRecord(pszName);
	if (ptInfo)
	{
		*pnFrames = ptInfo->dwFrames;
		*pnSpeed = ptInfo->dwSpeed;
		for (i = 0; i < ptInfo->dwFrames && i < MAX_FRAMES; i++)
		{
			if (ptInfo->abFrameEvents[i])
				break;
		}
		*pnFirstFrame = i;
		return TRUE;
	}
	ptTbl = DataTblsGetAnimData();
	*pnFrames = ptTbl->tDefaultRecord.dwFrames;
	*pnSpeed = ptTbl->tDefaultRecord.dwSpeed;
	*pnFirstFrame = *pnFrames;
	return FALSE;
}
