#include "Storm.h"

#define SREG_FLAG_USERONLY		1
#define SREG_FLAG_BATTLENET		2
#define SREG_FLAG_MACHINE		4
#define SREG_FLAG_FLUSH			8
#define SREG_FLAG_ABSOLUTE		16
#define SREG_FLAG_MULTISZ		128

static DWORD sgdwRegNoData = 0;
static BOOL __fastcall SRegDeleteCore(const char *pszKey, const char *pszValue, DWORD dwFlags);
static BOOL __fastcall SRegQueryCore(const char *pszKey, const char *pszValue, DWORD dwFlags, DWORD *pdwType,
	void *pData, DWORD dwBufferSize, DWORD *pdwDataSize);
static BOOL __fastcall SRegSetCore(const char *pszKey, const char *pszValue, DWORD dwFlags, DWORD dwType,
	const void *pData, DWORD dwDataSize);

BOOL __stdcall SRegDeleteValue(const char *pszKey, const char *pszValue, DWORD dwFlags)
{
	VALIDATEBEGIN;
	VALIDATE(pszKey);
	VALIDATE(*pszKey);
	VALIDATE(pszValue);
	VALIDATE(*pszValue);
	VALIDATEEND;
	return SRegDeleteCore(pszKey, pszValue, dwFlags);
}

static BOOL __fastcall SRegDeleteCore(const char *pszKey, const char *pszValue, DWORD dwFlags)
{
	const char *pszName = pszValue;
	BOOL fResult = FALSE;
	char szPath[MAX_PATH];
	HKEY hKey;
	LONG lUserError;
	LONG lMachineError;
	LONG lError;

	szPath[0] = 0;
	if (!(dwFlags & SREG_FLAG_ABSOLUTE))
		SRegGetBaseKey(dwFlags, szPath, MAX_PATH);
	SStrAppend(szPath, pszKey, MAX_PATH);
	lUserError = ERROR_SUCCESS;
	if ((dwFlags & (SREG_FLAG_USERONLY | SREG_FLAG_MACHINE)) != SREG_FLAG_MACHINE)
	{
		lError = RegOpenKeyExA(HKEY_CURRENT_USER, szPath, 0, KEY_READ, &hKey);
		if (lError == ERROR_SUCCESS)
		{
			lError = RegDeleteValueA(hKey, pszName);
			if (lError != ERROR_SUCCESS)
				lUserError = lError;
			lError = RegCloseKey(hKey);
		}
		if (lError != ERROR_SUCCESS)
			lUserError = lError;
		if (lUserError == ERROR_SUCCESS)
			fResult = TRUE;
	}
	lMachineError = ERROR_SUCCESS;
	if ((dwFlags & (SREG_FLAG_USERONLY | SREG_FLAG_MACHINE)) != SREG_FLAG_USERONLY)
	{
		lError = RegOpenKeyExA(HKEY_LOCAL_MACHINE, szPath, 0, KEY_READ, &hKey);
		if (lError == ERROR_SUCCESS)
		{
			lError = RegDeleteValueA(hKey, pszName);
			if (lError != ERROR_SUCCESS)
				lMachineError = lError;
			lError = RegCloseKey(hKey);
		}
		if (lError != ERROR_SUCCESS)
			lMachineError = lError;
		if (lMachineError == ERROR_SUCCESS)
			return TRUE;
	}
	if (!fResult)
	{
		if (lUserError)
			SetLastError(lUserError);
		else
			SetLastError(lMachineError);
	}
	return fResult;
}

BOOL __stdcall SRegGetBaseKey(DWORD dwFlags, char *pszBuffer, DWORD dwBufferChars)
{
	VALIDATEBEGIN;
	VALIDATE(pszBuffer);
	VALIDATE(dwBufferChars);
	VALIDATEEND;
	if (dwFlags & SREG_FLAG_BATTLENET)
	{
		SStrCopy(pszBuffer, "Software\\Battle.net\\", dwBufferChars);
		return TRUE;
	}
	SStrCopy(pszBuffer, "Software\\Blizzard Entertainment\\", dwBufferChars);
	return TRUE;
}

BOOL __stdcall SRegLoadData(const char *pszKey, const char *pszValue, DWORD dwFlags, void *pData,
	DWORD dwBufferSize, DWORD *pdwDataSize)
{
	DWORD dwType;
	DWORD dwDataSize;

	VALIDATEBEGIN;
	VALIDATE(pszKey);
	VALIDATE(*pszKey);
	VALIDATE(pszValue);
	VALIDATE(*pszValue);
	VALIDATEEND;
	if (!pdwDataSize)
		pdwDataSize = &dwDataSize;
	return SRegQueryCore(pszKey, pszValue, dwFlags, &dwType, pData, dwBufferSize, pdwDataSize);
}

static BOOL __fastcall SRegQueryCore(const char *pszKey, const char *pszValue, DWORD dwFlags, DWORD *pdwType,
	void *pData, DWORD dwBufferSize, DWORD *pdwDataSize)
{
	char szPath[MAX_PATH];
	HKEY hKey;
	LONG lError;

	*pdwDataSize = 0;
	hKey = NULL;
	lError = ERROR_CANTOPEN;
	szPath[0] = 0;
	if (!(dwFlags & SREG_FLAG_ABSOLUTE))
		SRegGetBaseKey(dwFlags, szPath, MAX_PATH);
	SStrAppend(szPath, pszKey, MAX_PATH);
	if (!(dwFlags & SREG_FLAG_MACHINE))
	{
		lError = RegOpenKeyExA(HKEY_CURRENT_USER, szPath, 0, KEY_READ, &hKey);
		if (lError == ERROR_SUCCESS)
		{
			*pdwDataSize = dwBufferSize;
			lError = RegQueryValueExA(hKey, pszValue, NULL, pdwType, (BYTE *)pData, pdwDataSize);
			RegCloseKey(hKey);
		}
	}
	if (lError != ERROR_SUCCESS && !(dwFlags & SREG_FLAG_USERONLY))
	{
		lError = RegOpenKeyExA(HKEY_LOCAL_MACHINE, szPath, 0, KEY_READ, &hKey);
		if (lError == ERROR_SUCCESS)
		{
			*pdwDataSize = dwBufferSize;
			lError = RegQueryValueExA(hKey, pszValue, NULL, pdwType, (BYTE *)pData, pdwDataSize);
			RegCloseKey(hKey);
		}
	}
	if (lError == ERROR_SUCCESS)
		return TRUE;
	SetLastError(lError);
	return FALSE;
}

BOOL __stdcall SRegLoadString(const char *pszKey, const char *pszValue, DWORD dwFlags, char *pszBuffer,
	DWORD dwBufferChars)
{
	DWORD dwType;
	DWORD dwDataSize;

	VALIDATEBEGIN;
	VALIDATE(pszKey);
	VALIDATE(*pszKey);
	VALIDATE(pszValue);
	VALIDATE(*pszValue);
	VALIDATE(pszBuffer);
	VALIDATE(dwBufferChars);
	VALIDATEEND;
	if (!SRegQueryCore(pszKey, pszValue, dwFlags, &dwType, pszBuffer, dwBufferChars, &dwDataSize))
		return FALSE;
	switch (dwType)
	{
	case REG_SZ:
		pszBuffer[dwBufferChars - 1 < dwDataSize ? dwBufferChars - 1 : dwDataSize] = 0;
		break;
	case REG_DWORD:
		wsprintfA(pszBuffer, "%u", *(DWORD *)pszBuffer);
		return TRUE;
	}
	return TRUE;
}

BOOL __stdcall SRegLoadValue(const char *pszKey, const char *pszValue, DWORD dwFlags, DWORD *pdwValue)
{
	DWORD dwType;
	DWORD dwDataSize;
	char szBuffer[256];

	VALIDATEBEGIN;
	VALIDATE(pszKey);
	VALIDATE(*pszKey);
	VALIDATE(pszValue);
	VALIDATE(*pszValue);
	VALIDATE(pdwValue);
	VALIDATEEND;
	szBuffer[0] = 0;
	if (!SRegQueryCore(pszKey, pszValue, dwFlags, &dwType, szBuffer, sizeof(szBuffer), &dwDataSize))
		return FALSE;
	switch (dwType)
	{
	case REG_SZ:
		*pdwValue = strtoul(szBuffer, NULL, 0);
		break;
	case REG_DWORD:
		*pdwValue = *(DWORD *)szBuffer;
		return TRUE;
	}
	return TRUE;
}

BOOL __stdcall SRegSaveData(const char *pszKey, const char *pszValue, DWORD dwFlags, const void *pData,
	DWORD dwDataSize)
{
	VALIDATEBEGIN;
	VALIDATE(pszKey);
	VALIDATE(*pszKey);
	VALIDATE(pszValue);
	VALIDATE(*pszValue);
	VALIDATEEND;
	if (!pData)
		pData = &sgdwRegNoData;
	return SRegSetCore(pszKey, pszValue, dwFlags, ((dwFlags & SREG_FLAG_MULTISZ) | 96) >> 5, pData,
		dwDataSize);
}

static BOOL __fastcall SRegSetCore(const char *pszKey, const char *pszValue, DWORD dwFlags, DWORD dwType,
	const void *pData, DWORD dwDataSize)
{
	char szPath[MAX_PATH];
	HKEY hKey;
	DWORD dwDisposition;
	LONG lError;
	BOOL fResult;

	fResult = FALSE;
	szPath[0] = 0;
	if (!(dwFlags & SREG_FLAG_ABSOLUTE))
		SRegGetBaseKey(dwFlags, szPath, MAX_PATH);
	SStrAppend(szPath, pszKey, MAX_PATH);
	lError = RegCreateKeyExA((dwFlags & SREG_FLAG_MACHINE) ? HKEY_LOCAL_MACHINE : HKEY_CURRENT_USER, szPath,
		0, NULL, REG_OPTION_NON_VOLATILE, KEY_WRITE, NULL, &hKey, &dwDisposition);
	if (lError == ERROR_SUCCESS)
	{
		lError = RegSetValueExA(hKey, pszValue, 0, dwType, (const BYTE *)pData, dwDataSize);
		if (lError == ERROR_SUCCESS)
		{
			if (dwFlags & SREG_FLAG_FLUSH)
				lError = RegFlushKey(hKey);
			if (lError == ERROR_SUCCESS)
			{
				lError = RegCloseKey(hKey);
				if (lError == ERROR_SUCCESS)
				{
					fResult = TRUE;
					goto done;
				}
			}
		}
		RegCloseKey(hKey);
	}
	SetLastError(lError);
done:
	return fResult;
}

BOOL __stdcall SRegSaveString(const char *pszKey, const char *pszValue, DWORD dwFlags, const char *pszString)
{
	VALIDATEBEGIN;
	VALIDATE(pszKey);
	VALIDATE(*pszKey);
	VALIDATE(pszValue);
	VALIDATE(*pszValue);
	VALIDATE(pszString);
	VALIDATEEND;
	return SRegSetCore(pszKey, pszValue, dwFlags, REG_SZ, pszString, SStrLen(pszString) + 1);
}

BOOL __stdcall SRegSaveValue(const char *pszKey, const char *pszValue, DWORD dwFlags, DWORD dwValue)
{
	VALIDATEBEGIN;
	VALIDATE(pszKey);
	VALIDATE(*pszKey);
	VALIDATE(pszValue);
	VALIDATE(*pszValue);
	VALIDATEEND;
	return SRegSetCore(pszKey, pszValue, dwFlags, REG_DWORD, &dwValue, sizeof(dwValue));
}
