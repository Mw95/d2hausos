#define D2_THIS_FILE "C:\\projects\\D2\\head\\Diablo2\\Source\\D2Common\\Chat\\Chat.cpp"
#include "../D2Common.h"
#include "Macros.h"
#include "D2Lang.h"

PTCHATNODE __stdcall ChatNodeNew(struct D2POOLSYSTEM *pPool, const char *pszInput, DWORD dwFrame)
{
	int InputLen;
	int nClampedLen;
	PTCHATNODE hNode;

	InputLen = strlen(pszInput);
	if (InputLen == 0)
		return NULL;
	nClampedLen = (InputLen >= 255) ? 254 : InputLen;
#line 50
	hNode = (PTCHATNODE)D2ALLOCPOOL(pPool, sizeof(CHATNODE));
	hNode->dwDuration = nClampedLen * 8 + 125;
	hNode->dwEndFrame = hNode->dwDuration + dwFrame;
	hNode->dwTextBox = 0;
	strncpy(hNode->szBuf, pszInput, nClampedLen + 1);
	hNode->szBuf[nClampedLen + 1] = 0;
	hNode->field_08 = (BYTE)StrGetUseLanguage();
	return hNode;
}

void __stdcall ChatNodeFree(struct D2POOLSYSTEM *pPool, PTCHATNODE hNode)
{
	if (hNode == NULL)
		return;
#line 68
	D2FREEPOOL(pPool, hNode);
}

DWORD __stdcall ChatNodeGetDuration(PTCHATNODE hNode)
{
	return hNode->dwDuration;
}

DWORD __stdcall ChatNodeGetEndFrame(PTCHATNODE hNode)
{
	return hNode->dwEndFrame;
}

void __stdcall ChatNodeCopyString(PTCHATNODE hNode, char *pszDst)
{
	strcpy(pszDst, hNode->szBuf);
}

DWORD __stdcall ChatNodeGetTextBox(PTCHATNODE hNode)
{
	return hNode->dwTextBox;
}

void __stdcall ChatNodeSetTextBox(PTCHATNODE hNode, DWORD dwValue)
{
	hNode->dwTextBox = dwValue;
}

BYTE __stdcall ChatNodeGetMessageByte(PTCHATNODE hNode)
{
	return hNode->field_08;
}
