#ifndef D2RE_LINKLIST_H
#define D2RE_LINKLIST_H

#include <windows.h>

#pragma push_macro("D2_THIS_FILE")
#undef D2_THIS_FILE
#define D2_THIS_FILE "..\\D2Headers/Linklist.h"
#include "D2Macros.h"

struct LINK
{
	struct LINK *ptPrev;
	struct LINK *ptNext;
};
typedef struct LINK LINK;

#ifdef LINKLIST_BODIES_AT_END
extern void LinkListInit(LINK *ptList);
extern BOOL LinkListIsEmpty(LINK *ptList);
extern LINK *LinkListGetEnd(LINK *ptList);
extern LINK *LinkListGetHead(LINK *ptList);
extern LINK *LinkListGetTail(LINK *ptList);
#endif

#ifdef LINKLIST_BODIES_AT_END
extern void LinkListInsertAfter(LINK *ptPrev, LINK *ptLink);
extern void LinkListInsertHead(LINK *ptList, LINK *ptLink);
extern void LinkListInsertTail(LINK *ptList, LINK *ptLink);
extern LINK *LinkListUnlink(LINK *ptLink);
#else
#include "Linklist.inl"
#endif

#pragma pop_macro("D2_THIS_FILE")

#endif
