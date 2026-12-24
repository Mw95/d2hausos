#ifndef NAMETOCODE_H
#define NAMETOCODE_H

static __inline void DataTblsNameToCode(const char *pszName, DWORD *pdwCode)
{
	char *szCode;

	szCode = (char *)pdwCode;
	if (pszName[0] == 0)
	{
		szCode[0] = ' ';
		szCode[1] = ' ';
		szCode[2] = ' ';
		szCode[3] = ' ';
		return;
	}
	szCode[0] = pszName[0];
	if (pszName[1] == 0)
	{
		szCode[1] = ' ';
		szCode[2] = ' ';
		szCode[3] = ' ';
		return;
	}
	szCode[1] = pszName[1];
	if (pszName[2] == 0)
	{
		szCode[2] = ' ';
		szCode[3] = ' ';
		return;
	}
	szCode[2] = pszName[2];
	if (pszName[3] == 0)
	{
		szCode[3] = ' ';
		return;
	}
	szCode[3] = pszName[3];
}

#endif
