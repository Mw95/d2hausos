/* The statement logic of the asserts and the loop follows redivivus (https://github.com/jaenster/redivivus), MIT License, Copyright (c) 2026 the Redivivus contributors; licence text: LICENSE-redivivus. */
#define D2_THIS_FILE "C:\\projects\\D2\\head\\Diablo2\\Source\\D2Common\\QuestRecord\\QuestRecord.cpp"
#include "../D2Common.h"
#include "Macros.h"

BOOL __stdcall StepTestGridBit(BITBUFFER *hQuestRecord, DWORD nRow, DWORD nCol)
{
#line 31
	D2ASSERT(hQuestRecord != NULL);
	return BitManipTestBit(hQuestRecord->pbData, nRow * 16 + nCol) != 0;
}

void __stdcall QuestRecordSetBit(BITBUFFER *hQuestRecord, DWORD nWord, DWORD nBit)
{
#line 41
	D2ASSERT(hQuestRecord != NULL);
	BitManipSetBit(hQuestRecord->pbData, nWord * 16 + nBit);
}

void __stdcall QuestRecordClearBit(BITBUFFER *hQuestRecord, DWORD nWord, DWORD nBit)
{
#line 52
	D2ASSERT(hQuestRecord != NULL);
	BitManipClearBit(hQuestRecord->pbData, nWord * 16 + nBit);
}

void __stdcall QuestRecordClearMidBits(BITBUFFER *hQuestRecord, DWORD nWord)
{
	int i;

#line 62
	D2ASSERT(hQuestRecord != NULL);
	for (i = 2; i <= 11; i++)
		BitManipClearBit(hQuestRecord->pbData, nWord * 16 + i);
}

BITBUFFER *__stdcall QuestRecordNew(struct D2POOLSYSTEM *pPool)
{
	BITBUFFER *hQuestRecord;
	BYTE *pBits;

#line 80
	hQuestRecord = (BITBUFFER *)D2ALLOCPOOL(pPool, sizeof(BITBUFFER));
#line 81
	pBits = (BYTE *)D2ALLOCPOOL(pPool, 96);
	memset(pBits, 0, 96);
	BitManipInitBuffer(hQuestRecord, pBits, 96);
	return hQuestRecord;
}

void __stdcall QuestRecordFree(struct D2POOLSYSTEM *pPool, BITBUFFER *hQuestRecord)
{
	if (hQuestRecord == NULL)
		return;
#line 96
	D2FREEPOOL(pPool, hQuestRecord->pbData);
#line 97
	D2FREEPOOL(pPool, hQuestRecord);
}

void __stdcall QuestRecordCopyAndSweep(BITBUFFER *hQuestRecord, void *pSrc, WORD wBufSize, DWORD fSweep)
{
	int i;

#line 110
	D2ASSERT(wBufSize == NUM_QUEST_WORDS*sizeof(WORD));
	memcpy(hQuestRecord->pbData, pSrc, NUM_QUEST_WORDS * sizeof(WORD));
	if (!fSweep)
		return;
	for (i = 0; i < 41; i++)
	{
		BitManipClearBit(hQuestRecord->pbData, i * 16 + 13);
		BitManipClearBit(hQuestRecord->pbData, i * 16 + 14);
		if (BitManipTestBit(hQuestRecord->pbData, i * 16 + 1))
			BitManipSetBit(hQuestRecord->pbData, i * 16 + 15);
	}
}

void __stdcall QuestRecordCopyOut(BITBUFFER *hQuestRecord, void *pDst, WORD wBufSize, DWORD dwUnused)
{
#line 132
	D2ASSERT(wBufSize == NUM_QUEST_WORDS*sizeof(WORD));
	memcpy(pDst, hQuestRecord->pbData, NUM_QUEST_WORDS * sizeof(WORD));
}
