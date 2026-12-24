/* The statement logic of the assert of LinkListInsertTail and the functions without a caller follows redivivus (https://github.com/jaenster/redivivus), MIT License, Copyright (c) 2026 the Redivivus contributors; licence text: LICENSE-redivivus. */
#pragma push_macro("D2_THIS_FILE")
#undef D2_THIS_FILE
#define D2_THIS_FILE "..\\D2Headers/Linklist.h"

/* LinkListInit, -IsEmpty, -GetEnd, -GetHead, -GetTail: STAND-IN: dead functions: 1.14d has all nine list functions in this order in front of Task.cpp's own (005641c0 - 005642e0), six of them without a caller;
   1.10 keeps the three it calls, in the same order, and drops the others in the link */
inline void LinkListInit(LINK *ptList)
{
	ptList->ptPrev = ptList;
	ptList->ptNext = ptList;
}

inline BOOL LinkListIsEmpty(LINK *ptList)
{
	return ptList->ptNext == ptList;
}

inline LINK *LinkListGetEnd(LINK *ptList)
{
	return ptList;
}

inline LINK *LinkListGetHead(LINK *ptList)
{
	if (ptList->ptNext != ptList)
		return ptList->ptNext;
	else
		return NULL;
}

inline LINK *LinkListGetTail(LINK *ptList)
{
	if (ptList->ptNext != ptList)
		return ptList->ptPrev;
	else
		return NULL;
}

inline void LinkListInsertAfter(LINK *ptPrev, LINK *ptLink)
{
#line 108
	D2ASSERT(ptPrev);
#line 109
	D2ASSERT(ptLink);
	ptLink->ptPrev = ptPrev;
	ptLink->ptNext = ptPrev->ptNext;
	ptLink->ptNext->ptPrev = ptLink;
	ptPrev->ptNext = ptLink;
}

inline void LinkListInsertHead(LINK *ptList, LINK *ptLink)
{
#line 119
	D2ASSERT(ptList);
#line 120
	D2ASSERT(ptLink);
	ptLink->ptPrev = ptList;
	ptLink->ptNext = ptList->ptNext;
	ptLink->ptNext->ptPrev = ptLink;
	ptList->ptNext = ptLink;
}

inline void LinkListInsertTail(LINK *ptList, LINK *ptLink)
{
#line 127
	D2ASSERT(ptList);
#line 128
	D2ASSERT(ptLink);
	LinkListInsertAfter(ptList->ptPrev, ptLink);
}

inline LINK *LinkListUnlink(LINK *ptLink)
{
#line 135
	D2ASSERT(ptLink);
	ptLink->ptPrev->ptNext = ptLink->ptNext;
	ptLink->ptNext->ptPrev = ptLink->ptPrev;
	return ptLink;
}

#pragma pop_macro("D2_THIS_FILE")
