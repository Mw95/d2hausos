/* The statement logic of this file follows redivivus (https://github.com/jaenster/redivivus), MIT License, Copyright (c) 2026 the Redivivus contributors; licence text: LICENSE-redivivus. */
#define D2_THIS_FILE "C:\\projects\\D2\\head\\Diablo2\\Source\\D2BNClient\\BNNews.cpp"
#include "Bnclient.h"
#include "Macros.h"
#include "Fog.h"
#include "Storm.h"
#include "StormArray.h"

#define BATTLENETCHAT_NEWSTABLE_MAXITEMS	256
#define BNNEWS_MAXTEXT			1024

class NewsTable
{
public:
	struct Item
	{
		BOOL AddBytes(int *pnBytes)
		{
			int nLength;

			*pnBytes += sizeof(dwTime);
			nLength = strlen(szText);
			if (nLength >= BNNEWS_MAXTEXT)
				return FALSE;
			*pnBytes += nLength + 1;
			return TRUE;
		}

		DWORD	dwFlags;
		DWORD	dwTime;
		char	szText[BNNEWS_MAXTEXT];
	};

	TSGrowableArray<Item>	m_items;
};

static const char s_newsClassic[] = "BNNews-D2DV";
static const char s_newsExpansion[] = "BNNews-D2XP";
static const char *s_newsFile = s_newsClassic;
static NewsTable s_news;
static DWORD s_newsFirst = 0;
static DWORD s_newsTime = 0;
static BOOL s_gettingNews = 0;
static PFNBNNEWSITEM s_newsItem = 0;
static PFNBNNEWSRESET s_newsReset = 0;

void __fastcall BnNewsSetProduct(BOOL fClassic)
{
#line 47
	D2ASSERT(!s_gettingNews);
	s_newsFile = s_newsClassic;
	if (!fClassic)
		s_newsFile = s_newsExpansion;
}

static BOOL BnNewsLoad(void)
{
	BOOL fLoaded;
	BYTE *pbData;
	char *pszData;
	DWORD dwBytes;
	FILETIME tTime;
	DWORD dwItems;
	DWORD dwLast;
	DWORD i;
	int nLength;

	fLoaded = FALSE;
	pbData = NULL;
	if (!CacheFind(s_newsFile, &tTime, &pbData, &dwBytes))
	{
		ErrorManagerLog("news load: no news cached");
		goto FAIL;
	}
	s_newsTime = *(DWORD *)pbData;
	pszData = (char *)pbData + sizeof(DWORD);
	dwItems = *(DWORD *)pszData;
	pszData += sizeof(DWORD);
	if (dwItems > BATTLENETCHAT_NEWSTABLE_MAXITEMS)
	{
		ErrorManagerLog("news load: bad item count %u", dwItems);
		goto FAIL;
	}
	s_news.m_items.SetCount(0);
	s_news.m_items.GrowBy(dwItems, FALSE);
	s_newsFirst = 0;
	dwLast = 0;
	for (i = 0; i < dwItems; i++)
	{
		NewsTable::Item *ptItem = s_news.m_items.New();

		ptItem->dwFlags = 0;
		ptItem->dwTime = *(DWORD *)pszData;
		pszData += sizeof(DWORD);
		nLength = strlen(pszData);
		if (nLength >= BNNEWS_MAXTEXT)
			goto FAIL;
		strcpy(ptItem->szText, pszData);
		pszData += nLength + 1;
		if (dwLast > ptItem->dwTime)
		{
			ErrorManagerLog("news load: bad item ordering");
			break;
		}
		dwLast = ptItem->dwTime;
	}
	fLoaded = i == dwItems;
	if (!fLoaded)
	{
	FAIL:
		s_news.m_items.Clear();
		s_newsFirst = 0;
		s_newsTime = 0;
	}
	if (pbData)
#line 293
		SMemFree(pbData, D2_THIS_FILE, __LINE__, 0);
	return fLoaded;
}

static BOOL BnNewsSave(void)
{
	DWORD itemUsedCount;
	DWORD dwCount;
	DWORD i;
	int nBytes;
	int nLength;
	char *pszData;
	char *pszText;
	SYSTEMTIME tSystem;
	FILETIME tTime;
	BOOL fSaved;

	dwCount = s_news.m_items.Count();
	itemUsedCount = dwCount - s_newsFirst;
#line 309
	D2ASSERT(itemUsedCount < BATTLENETCHAT_NEWSTABLE_MAXITEMS);
	nBytes = 2 * sizeof(DWORD);
	for (i = s_newsFirst; i < dwCount; i++)
	{
		if (!s_news.m_items[i].AddBytes(&nBytes))
			return FALSE;
	}
#line 334
	pszData = (char *)D2ALLOC2(nBytes);
	if (!pszData)
		return FALSE;
	pszText = pszData;
	*(DWORD *)pszText = s_newsTime;
	pszText += sizeof(DWORD);
	*(DWORD *)pszText = itemUsedCount;
	pszText += sizeof(DWORD);
	for (i = s_newsFirst; i < dwCount; i++)
	{
		NewsTable::Item *ptItem = &s_news.m_items[i];

		*(DWORD *)pszText = ptItem->dwTime;
		pszText += sizeof(DWORD);
		nLength = strlen(ptItem->szText);
		strcpy(pszText, ptItem->szText);
		pszText += nLength + 1;
	}
	GetSystemTime(&tSystem);
	SystemTimeToFileTime(&tSystem, &tTime);
	fSaved = CacheStore(s_newsFile, (const BYTE *)pszData, nBytes, &tTime, -1, -1);
#line 373
	D2FREE2(pszData);
	return fSaved;
}

static void BnNewsShow(void)
{
	int nItems;
	int i;

	if (s_newsReset)
		s_newsReset();
	if (s_newsItem)
	{
		DWORD dwCount = s_news.m_items.Count();

		nItems = dwCount - s_newsFirst;
		for (i = 0; i < nItems; i++)
		{
			NewsTable::Item *ptItem = &s_news.m_items[dwCount - i - 1];

			s_newsItem(ptItem->dwTime, ptItem->szText);
		}
	}
}

BOOL __fastcall BnNewsStart(PFNBNNEWSITEM pfnItem, PFNBNNEWSRESET pfnReset)
{
	DWORD dwTime;

	s_gettingNews = TRUE;
	s_newsItem = pfnItem;
	s_newsReset = pfnReset;
	s_news.m_items.Clear();
	s_newsTime = 0;
	s_newsFirst = 0;
	if (BnNewsLoad())
		BnNewsShow();
	dwTime = s_newsTime;
	BnConnectSend(70, &dwTime, sizeof(dwTime));
	return TRUE;
}

BOOL __fastcall BnNewsStop(void)
{
	s_newsItem = NULL;
	s_newsReset = NULL;
	s_news.m_items.Clear();
	s_gettingNews = FALSE;
	return TRUE;
}

BOOL __fastcall BnNewsReceive(const char *pbData, DWORD dwLength)
{
	DWORD numItems;
	DWORD dwFirst;
	DWORD dwNewest;
	DWORD dwTime;
	const char *pszData;
	const char *pszText;
	DWORD n, i, j;

	numItems = *pbData;
	pszData = pbData + 1 + sizeof(DWORD);
	dwFirst = *(DWORD *)pszData;
	pszData += sizeof(DWORD);
	dwNewest = *(DWORD *)pszData;
	pszData += sizeof(DWORD);
#line 119
	D2ASSERT(numItems <= BATTLENETCHAT_NEWSTABLE_MAXITEMS);
	for (n = 0; n < numItems; n++)
	{
		dwTime = *(DWORD *)pszData;
		pszData += sizeof(DWORD);
		pszText = pszData;
		while (*pszData++)
			;
		if (dwTime)
		{
			i = s_news.m_items.Count();
			while (i--)
			{
				NewsTable::Item *ptItem = &s_news.m_items[i];

				if (dwTime > ptItem->dwTime)
					break;
				if (dwTime == ptItem->dwTime)
				{
					ptItem->dwFlags = 0;
					strncpy(ptItem->szText, pszText, BNNEWS_MAXTEXT);
					goto NEXT;
				}
			}
			i++;
			s_news.m_items.SetCount(s_news.m_items.Count() + 1);
			for (j = s_news.m_items.Count() - 1; j > i; j--)
				s_news.m_items[j] = s_news.m_items[j - 1];
			s_news.m_items[i].dwFlags = 0;
			s_news.m_items[i].dwTime = dwTime;
			strncpy(s_news.m_items[i].szText, pszText, BNNEWS_MAXTEXT);
		}
		else if (s_newsItem)
			s_newsItem(0, pszText);
	NEXT:
		;
	}
	s_newsTime = dwNewest;
	for (i = 0; i < s_news.m_items.Count(); i++)
	{
		if (s_news.m_items[i].dwTime >= dwFirst)
			break;
	}
	s_newsFirst = i;
	BnNewsSave();
	BnNewsShow();
	return TRUE;
}
