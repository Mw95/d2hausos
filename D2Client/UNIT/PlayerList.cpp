#define D2_THIS_FILE "C:\\Projects\\Diablo2\\Source\\D2Client\\UNIT\\PlayerList.cpp"
#include "D2Client.h"
#include "D2Macros.h"

PLAYERLISTINFO *__fastcall PlayerListCreate(void);
void __fastcall PlayerListDestroy(PLAYERLISTINFO *ptInfo);
void __fastcall PlayerListRemovePlayer(DWORD dwId, DWORD dwId2);
WORD __fastcall PlayerListGetFlagsWord(DWORD dwId, DWORD dwId2);
void __fastcall PlayerListSetFlagsWord(DWORD dwId, DWORD dwId2, DWORD dwValue);

PLAYERLISTINFO *__fastcall PlayerListCreate(void)
{
	PLAYERLISTINFO *ptInfo;

#line 36
	ptInfo = (PLAYERLISTINFO *)D2ALLOC2(sizeof(PLAYERLISTINFO));
#line 38
	D2ASSERT(ptInfo);
	ptInfo->ptFirst = NULL;
	return ptInfo;
}

void __fastcall PlayerListDestroy(PLAYERLISTINFO *ptInfo)
{
	PLAYERLISTNODE *ptNode;
	PLAYERLISTNODE *ptNext;

	if (!ptInfo)
		return;
	ptNode = ptInfo->ptFirst;
	while (ptNode)
	{
		ptNext = ptNode->ptNext;
#line 59
		D2FREE2(ptNode);
		ptNode = ptNext;
	}
#line 63
	D2FREE2(ptInfo);
}

static PLAYERLISTNODE *PlayerListFind(DWORD dwId, DWORD dwId2)
{
	PLAYERLISTINFO *ptInfo = RosterGetPlayerList(dwId);
	PLAYERLISTNODE *ptNode;

	if (!ptInfo)
		return NULL;
	if (dwId == dwId2)
		return NULL;
	for (ptNode = ptInfo->ptFirst; ptNode; ptNode = ptNode->ptNext)
		if (ptNode->dwId == dwId2)
			return ptNode;
	return NULL;
}

void __fastcall PlayerListAddPlayer(DWORD dwId, DWORD dwId2)
{
	PLAYERLISTINFO *ptInfo = RosterGetPlayerList(dwId);
	PLAYERLISTINFO *ptOwner;
	PLAYERLISTNODE *ptNode;

	if (!ptInfo)
		return;
	if (dwId == dwId2)
		return;
	ptOwner = RosterGetPlayerList(dwId);
	if (ptOwner)
	{
		for (ptNode = ptOwner->ptFirst; ptNode; ptNode = ptNode->ptNext)
		{
			if (ptNode->dwId == dwId2)
				break;
		}
		if (ptNode)
			return;
	}
#line 115
	ptNode = (PLAYERLISTNODE *)D2ALLOC2(sizeof(PLAYERLISTNODE));
	memset(ptNode, 0, sizeof(PLAYERLISTNODE));
	ptNode->dwId = dwId2;
	ptNode->ptNext = ptInfo->ptFirst;
	ptInfo->ptFirst = ptNode;
}

void __fastcall PlayerListRemovePlayer(DWORD dwId, DWORD dwId2)
{
	PLAYERLISTINFO *ptInfo = RosterGetPlayerList(dwId);
	PLAYERLISTNODE *ptNode;
	PLAYERLISTNODE *ptPrev = NULL;

	if (!ptInfo)
		return;
	for (ptNode = ptInfo->ptFirst; ptNode; ptNode = ptNode->ptNext)
	{
		if (ptNode->dwId == dwId2)
		{
			if (ptPrev)
				ptPrev->ptNext = ptNode->ptNext;
			else
				ptInfo->ptFirst = ptNode->ptNext;
#line 150
			D2FREE2(ptNode);
			return;
		}
		ptPrev = ptNode;
	}
}

void __fastcall PlayerListSetFlags(DWORD dwId, DWORD dwId2, DWORD dwMask, DWORD dwSet)
{
	PLAYERLISTNODE *ptNode = PlayerListFind(dwId, dwId2);

	if (!ptNode)
		return;
	if (dwSet)
		ptNode->dwFlags |= dwMask;
	else
		ptNode->dwFlags &= ~dwMask;
}

DWORD __fastcall PlayerListGetFlagsMasked(DWORD dwId, DWORD dwId2, DWORD dwMask)
{
	PLAYERLISTINFO *ptInfo = RosterGetPlayerList(dwId);
	PLAYERLISTNODE *ptNode;

	if (!ptInfo || dwId == dwId2)
		return 0;
	for (ptNode = ptInfo->ptFirst; ptNode; ptNode = ptNode->ptNext)
	{
		if (ptNode->dwId == dwId2)
			break;
	}
	if (!ptNode)
		return 0;
	return ptNode->dwFlags & dwMask;
}

WORD __fastcall PlayerListGetFlagsWord(DWORD dwId, DWORD dwId2)
{
	PLAYERLISTINFO *ptInfo = RosterGetPlayerList(dwId);
	PLAYERLISTNODE *ptNode;

	if (!ptInfo || dwId == dwId2)
		return 0;
	for (ptNode = ptInfo->ptFirst; ptNode; ptNode = ptNode->ptNext)
	{
		if (ptNode->dwId == dwId2)
			break;
	}
	if (!ptNode)
		return 0;
	return (WORD)ptNode->dwFlags;
}

void __fastcall PlayerListSetFlagsWord(DWORD dwId, DWORD dwId2, DWORD dwValue)
{
	PLAYERLISTNODE *ptNode = PlayerListFind(dwId, dwId2);

	if (!ptNode)
		return;
	ptNode->dwFlags = (ptNode->dwFlags & 0xFFFF0000) | dwValue;
}
