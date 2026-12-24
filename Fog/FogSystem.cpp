#include "FogLocal.h"
#include "FogLocalAsync.h"
#include <string.h>

typedef BOOL (WINAPI *GETDISKFREESPACEEXA)(LPCSTR pszDirectory, PULARGE_INTEGER ptAvailable, PULARGE_INTEGER ptTotal, PULARGE_INTEGER ptFree);

unsigned __int64 __fastcall AsyncDataGetFreeDiskSpace(void)
{
	char szPath[1024];
	DWORD dwSectorsPerCluster;
	DWORD dwFreeClusters;
	DWORD dwBytesPerSector;
	DWORD dwTotalClusters;
	ULARGE_INTEGER tFree;
	ULARGE_INTEGER tAvailable;
	ULARGE_INTEGER tTotal;
	ULARGE_INTEGER tTotalFree;
	HMODULE hKernel;
	GETDISKFREESPACEEXA pfnGetDiskFreeSpaceEx;
	DWORD i;

	SafesockGetSavePath(szPath, sizeof(szPath));
	hKernel = LoadLibraryA("kernel32.dll");
	if (hKernel && (pfnGetDiskFreeSpaceEx = (GETDISKFREESPACEEXA)GetProcAddress(hKernel, "GetDiskFreeSpaceExA")) != NULL)
	{
		tTotalFree.QuadPart = 0;
		tTotal.QuadPart = 0;
		tAvailable.QuadPart = 0;
		pfnGetDiskFreeSpaceEx(szPath, &tAvailable, &tTotal, &tTotalFree);
		FreeLibrary(hKernel);
		return tAvailable.QuadPart;
	}
	for (i = 0; i < sizeof(szPath); i++)
	{
		if (szPath[i] == '\\')
		{
			szPath[i + 1] = 0;
			break;
		}
	}
	dwSectorsPerCluster = 0;
	dwBytesPerSector = 0;
	dwFreeClusters = 0;
	dwTotalClusters = 0;
	GetDiskFreeSpaceA(szPath, &dwSectorsPerCluster, &dwBytesPerSector, &dwFreeClusters, &dwTotalClusters);
	tFree.LowPart = dwFreeClusters * dwBytesPerSector * dwSectorsPerCluster;
	tFree.HighPart = 0;
	return tFree.QuadPart;
}

void __cdecl AsyncDataGetMemoryStatus(MEMORYSTATUS *ptStatus)
{
	memset(ptStatus, 0, sizeof(*ptStatus));
	ptStatus->dwLength = sizeof(*ptStatus);
	GlobalMemoryStatus(ptStatus);
}

BOOL __fastcall FogStringIsWindowsNT(void)
{
	OSVERSIONINFOA tVersion;
	int i;

	for (i = 0; i < (int)(sizeof(tVersion) / sizeof(DWORD)); i++)
		((DWORD *)&tVersion)[i] = 0;
	tVersion.dwOSVersionInfoSize = sizeof(tVersion);
	if (!GetVersionExA(&tVersion))
		return FALSE;
	return tVersion.dwPlatformId == VER_PLATFORM_WIN32_NT;
}
