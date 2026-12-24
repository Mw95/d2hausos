#ifndef D2RE_FOG_STORMTPL_H
#define D2RE_FOG_STORMTPL_H

#include <windows.h>
#include <stddef.h>
#include "Storm.h"

#define STORMLINE_TYPE		(-2)
#define LINKOFFSET(T, m)	((int)((INT_PTR)&((T *)16)->m - 16))
#define LINK_AFTER			1
#define LINK_BEFORE			2
#define SMEM_ZERO			8
#define SMEM_INPLACE		16

class type_info
{
public:
	virtual ~type_info();
	const char *raw_name() const;
private:
	void		*_m_data;
	char		_m_d_name[1];
};

#define STORM_TYPENAME(T)	(((const char *)&typeid(T)) + 8)
#define STORM_ALLOC(nSize, pszType, dwFlags)	SMemAlloc(nSize, pszType, STORMLINE_TYPE, dwFlags)
#define STORM_REALLOC(p, nSize, pszType, dwFlags)	SMemReAlloc(p, nSize, pszType, STORMLINE_TYPE, dwFlags)
#define STORM_FREE(p, pszType)	SMemFree(p, pszType, STORMLINE_TYPE, 0)

inline void *__cdecl operator new(size_t nBytes, void *pMemory)
{
	return pMemory;
}

template <class T> class TSGetLink;
template <class T, class TGetLink> struct TSList;

template <class T> class TSLink
{
	friend struct TSList<T, TSGetLink<T> >;

public:
	TSLink<T>	*m_prevlink;
	T			*m_next;

	TSLink()
	{
		m_prevlink = NULL;
		m_next = NULL;
	}
	~TSLink()
	{
		Unlink();
	}
	T *Next() const
	{
		return ((INT_PTR)m_next > 0) ? m_next : NULL;
	}
private:
	TSLink<T> *NextLink(int nLinkOffset) const
	{
		if ((INT_PTR)m_next < 0)
			return (TSLink<T> *)~(INT_PTR)m_next;
		if (nLinkOffset < 0)
			nLinkOffset = (int)((BYTE *)this - (BYTE *)m_prevlink->m_next);
		return (TSLink<T> *)((BYTE *)m_next + nLinkOffset);
	}
public:
	void Unlink()
	{
		if (m_prevlink)
		{
			NextLink(-1)->m_prevlink = m_prevlink;
			m_prevlink->m_next = m_next;
			m_prevlink = NULL;
			m_next = NULL;
		}
	}
};

template <class T> class TSGetLink
{
public:
	static TSLink<T> *Link(const void *ptElement, const int nLinkOffset)
	{
		return (TSLink<T> *)ptElement;
	}
};

template <class T, class TGetLink = TSGetLink<T> > struct TSList
{
	int			m_linkoffset;
	mutable TSLink<T>	m_terminator;

	TSList()
	{
		m_linkoffset = 0;
		InitializeTerminator();
	}
	~TSList()
	{
		UnlinkAll();
	}
	T *Head()
	{
		return m_terminator.Next();
	}
private:
	TSLink<T> *Link(const T *ptElement) const
	{
		return (ptElement != NULL) ? TGetLink::Link(ptElement, m_linkoffset) : &m_terminator;
	}
public:
	void LinkNode(T *ptElement, int nWhere, T *ptRelative)
	{
		TSLink<T> *ptLink = Link(ptElement);

		if (ptLink->m_prevlink != NULL)
			ptLink->Unlink();
		TSLink<T> *ptRelativeLink;
		if (ptRelative != NULL)
			ptRelativeLink = Link(ptRelative);
		else
			ptRelativeLink = &m_terminator;
		switch (nWhere)
		{
		case LINK_AFTER:
			{
				ptLink->m_prevlink = ptRelativeLink;
				ptLink->m_next = ptRelativeLink->m_next;
				TSLink<T> *ptNextLink = ptRelativeLink->NextLink(m_linkoffset);
				ptNextLink->m_prevlink = ptLink;
				ptRelativeLink->m_next = ptElement;
			}
			break;
		default:
			{
				TSLink<T> *ptPrevLink = ptRelativeLink->m_prevlink;
				ptLink->m_prevlink = ptPrevLink;
				ptLink->m_next = ptPrevLink->m_next;
				ptPrevLink->m_next = ptElement;
				ptRelativeLink->m_prevlink = ptLink;
			}
			break;
		}
	}
	T *NewNode(int nWhere, DWORD dwExtraBytes, DWORD dwFlags)
	{
		T *ptElement;

		ptElement = new (dwExtraBytes, dwFlags) T;
		if (nWhere)
			LinkNode(ptElement, nWhere, NULL);
		return ptElement;
	}
	static void FreeData(T *ptData, const char *pszType) { STORM_FREE(ptData, pszType); }
	void DeleteAll()
	{
		T *ptElement;

		for (;;)
		{
			ptElement = Head();
			if (!ptElement)
				break;
			ptElement->~T();
			FreeData(ptElement, STORM_TYPENAME(T));
		}
	}
	void UnlinkAll()
	{
		T *ptElement;

		while ((ptElement = Head()))
			UnlinkNode(ptElement);
	}
	void UnlinkNode(T *ptElement) { Link(ptElement)->Unlink(); }
private:
	void InitializeTerminator()
	{
		m_terminator.m_prevlink = &m_terminator;
		m_terminator.m_next = (T *)~(INT_PTR)&m_terminator;
	}
};

template <class T> class TSNodeMemory
{
public:
	void *__cdecl operator new(size_t nBytes, size_t nExtraBytes, DWORD dwFlags)
	{
		return STORM_ALLOC(nBytes + nExtraBytes, STORM_TYPENAME(T), dwFlags | SMEM_ZERO);
	}
	void __cdecl operator delete(void *pMemory)
	{
		SMemFree(pMemory, "delete", -1, 0);
	}
	void __cdecl operator delete(void *pMemory, size_t nExtraBytes, DWORD dwFlags)
	{
		STORM_FREE(pMemory, STORM_TYPENAME(T));
	}
};

template <class T> class TSLinkedNode : public TSNodeMemory<T>
{
public:
	TSLink<T>	m_link;

	~TSLinkedNode()
	{
		Unlink();
	}
	T *Next()
	{
		return m_link.Next();
	}
	void Unlink()
	{
		m_link.Unlink();
	}
};

class CCritSect
{
public:
	CRITICAL_SECTION	m_critsect;

	CCritSect() { InitializeCriticalSection(&m_critsect); }
	~CCritSect() { DeleteCriticalSection(&m_critsect); }
	void Enter(BOOL fForWriting) { EnterCriticalSection(&m_critsect); }
	void Leave(BOOL fForWriting) { LeaveCriticalSection(&m_critsect); }
};

template <class T> class TSCD
{
public:
	static void Construct(T *ptObject)
	{
		::new (ptObject) T;
	}
	static void CopyConstruct(T *ptObject, const T *ptSource)
	{
		::new (ptObject) T(*ptSource);
	}
	static void Destruct(T *ptObject) { ptObject->~T(); }
};

template <class T> class TSArrayBase
{
public:
	DWORD		m_alloc;
	DWORD		m_count;
	T			*m_data;

	void Constructor() { m_alloc = 0; m_count = 0; m_data = NULL; }
	DWORD Count() const { return m_count; }
	T *Ptr() { return m_data; }
	const T *Ptr() const { return m_data; }
	const T &operator[](DWORD i) const { return m_data[i]; }
	T &operator[](DWORD i) { return m_data[i]; }
	T *Top() { return m_count ? &m_data[m_count - 1] : NULL; }
	static void FreeData(T *ptData, const char *pszType) { STORM_FREE(ptData, pszType); }
};

template <class T, class TCD> class TSFixedArray : public TSArrayBase<T>
{
public:
	TSFixedArray()
	{
	}
	TSFixedArray(const TSFixedArray<T, TCD> &tSource)
	{
		Constructor();
		Set(tSource.m_count, tSource.m_data);
	}
	~TSFixedArray()
	{
		DWORD i;

		for (i = 0; i < m_count; i++)
			TCD::Destruct(&(*this)[i]);
		if (m_data)
			STORM_FREE(Ptr(), STORM_TYPENAME(T));
	}
	TSFixedArray<T, TCD> &operator=(const TSFixedArray<T, TCD> &tSource)
	{
		if (this != &tSource)
			Set(tSource.Count(), tSource.Ptr());
		return *this;
	}
	void Set(DWORD dwCount, const T *ptSource)
	{
		DWORD i;

		SetAllocNoCopy(dwCount);
		for (i = 0; i < dwCount; i++)
			TCD::CopyConstruct(&m_data[i], ptSource++);
		m_count = dwCount;
	}
	void SetAllocNoCopy(DWORD dwAlloc)
	{
		T *ptData = m_data;

		m_alloc = dwAlloc;
		if (ptData || dwAlloc)
			m_data = (T *)STORM_REALLOC(ptData, dwAlloc * sizeof(T), STORM_TYPENAME(T), 0);
	}
	void SetAlloc(DWORD dwAlloc)
	{
		T *ptOldData;
		DWORD dwMove;
		DWORD i;

		ptOldData = m_data;
		for (i = dwAlloc; i < Count(); i++)
			ptOldData[i].~T();
		m_alloc = dwAlloc;
		m_data = (T *)STORM_REALLOC(ptOldData, dwAlloc * sizeof(T), STORM_TYPENAME(T), SMEM_INPLACE);
		if (m_data)
			return;
		m_data = (T *)STORM_ALLOC(dwAlloc * sizeof(T), STORM_TYPENAME(T), 0);
		if (!ptOldData)
			return;
		if (dwAlloc < Count())
			dwMove = dwAlloc;
		else
			dwMove = Count();
		for (i = 0; i < dwMove; i++)
		{
			TCD::CopyConstruct(&m_data[i], &ptOldData[i]);
			ptOldData[i].~T();
		}
		FreeData(ptOldData, STORM_TYPENAME(T));
	}
	void Clear()
	{
		if (m_data)
			STORM_FREE(m_data, STORM_TYPENAME(T));
		Constructor();
	}
};

template <class T, class TCD = TSCD<T> > class TSGrowableArray : public TSFixedArray<T, TCD>
{
public:
	DWORD		m_chunk;

	TSGrowableArray()
	{
		m_alloc = 0;
		m_count = 0;
		m_data = NULL;
		m_chunk = 0;
	}
	void GrowTo(DWORD dwIndex, BOOL bZero)
	{
		DWORD i;

		if (dwIndex < m_count)
			return;
		GrowBy(dwIndex - m_count + 1, TRUE);
		if (bZero)
			memset(&m_data[m_count], 0, (dwIndex - m_count + 1) * sizeof(T));
		for (i = m_count; i <= dwIndex; i++)
			TCD::Construct(&m_data[i]);
		m_count = dwIndex + 1;
	}
	void SetCount(UINT dwCount)
	{
		DWORD i;

		if (dwCount > m_count)
		{
			GrowBy(dwCount - m_count, TRUE);
			for (i = m_count; i < dwCount; i++)
				TCD::Construct(&m_data[i]);
		}
		else if (dwCount < m_count)
		{
			for (i = dwCount; i < m_count; i++)
				TCD::Destruct(&m_data[i]);
		}
		m_count = dwCount;
	}
	void RemoveAll()
	{
		SetCount(0);
	}
	T *AddEmpty()
	{
		GrowBy(1, TRUE);
		TCD::Construct(&m_data[m_count]);
		return &m_data[m_count++];
	}
	DWORD Add(DWORD dwCount, const T *ptSource)
	{
		DWORD i;

		GrowBy(dwCount, TRUE);
		for (i = 0; i < dwCount; i++)
			TCD::CopyConstruct(&m_data[m_count + i], ptSource++);
		m_count += dwCount;
		return m_count - dwCount;
	}
	DWORD ChunkFor(DWORD dwCount)
	{
		if (dwCount < max(8, 256 / sizeof(T)))
		{
			while (dwCount & (dwCount - 1))
				dwCount &= dwCount - 1;
			if (dwCount < 1)
				return 1;
		}
		else
		{
			m_chunk = max(8, 256 / sizeof(T));
			dwCount = max(8, 256 / sizeof(T));
		}
		return dwCount;
	}
	DWORD RoundUpTo(DWORD dwValue, DWORD dwChunk)
	{
		DWORD dwRest;

		dwRest = dwValue % dwChunk;
		if (dwRest)
			dwValue += dwChunk - dwRest;
		return dwValue;
	}
	/* 1.09d: its copy stays out of line here, so it is over the size limit of a function not declared inline: SetAlloc's
	   body is written out in it. STAND-IN: Storm's own text calls SetAlloc; with it Insert expands GrowBy, six COMDATs more, another image */
	void GrowBy(DWORD dwCount, BOOL bRound);
};

template <class T, class TCD> void TSGrowableArray<T, TCD>::GrowBy(DWORD dwCount, BOOL bRound)
{
	T *ptOldData;
	DWORD dwMove;
	DWORD i;
	DWORD dwChunk;

	dwCount += m_count;
	if (dwCount <= m_alloc)
		return;
	if (bRound)
	{
		dwChunk = m_chunk;
		if (!dwChunk)
			dwChunk = ChunkFor(dwCount);
		dwCount = RoundUpTo(dwCount, dwChunk);
	}
	ptOldData = m_data;
	for (i = dwCount; i < Count(); i++)
		ptOldData[i].~T();
	m_alloc = dwCount;
	m_data = (T *)STORM_REALLOC(ptOldData, dwCount * sizeof(T), STORM_TYPENAME(T), SMEM_INPLACE);
	if (m_data)
		return;
	m_data = (T *)STORM_ALLOC(dwCount * sizeof(T), STORM_TYPENAME(T), 0);
	if (!ptOldData)
		return;
	if (dwCount < Count())
		dwMove = dwCount;
	else
		dwMove = Count();
	for (i = 0; i < dwMove; i++)
	{
		TCD::CopyConstruct(&m_data[i], &ptOldData[i]);
		ptOldData[i].~T();
	}
	FreeData(ptOldData, STORM_TYPENAME(T));
}

template <class T> class TSPriorityQueueBase;

template <class T> class TSPriorityBase
{
public:
	TSPriorityQueueBase<T>	*m_queue;
	DWORD		m_index;

	TSPriorityBase()
	{
		m_queue = NULL;
		m_index = 0;
	}
	~TSPriorityBase();
	virtual BOOL Compare(const TSPriorityBase<T> *ptOther) const = 0;
	void Relink();
};

template <class T> class TSPriorityQueueBase : public TSGrowableArray<void *>
{
public:
	int			m_linkoffset;

	TSPriorityBase<T> *Link(DWORD dwIndex);
	void SetLink(DWORD dwIndex);
	~TSPriorityQueueBase();
	void Insert(void *ptElement);
	void Remove(DWORD dwIndex);
	void ClearLink(DWORD dwIndex)
	{
		TSPriorityBase<T> *ptLink = Link(dwIndex);

		ptLink->m_queue = NULL;
		ptLink->m_index = 0;
	}
	TSPriorityBase<T> *Link(void *ptElement) { return (TSPriorityBase<T> *)((BYTE *)ptElement + m_linkoffset); }
	static BOOL Before(const TSPriorityBase<T> *ptFirst, const TSPriorityBase<T> *ptSecond) { return ptFirst->Compare(ptSecond); }
};

template <class T> inline TSPriorityBase<T> *TSPriorityQueueBase<T>::Link(DWORD dwIndex)
{
	return (TSPriorityBase<T> *)((BYTE *)(*this)[dwIndex] + m_linkoffset);
}

template <class T> inline void TSPriorityQueueBase<T>::SetLink(DWORD dwIndex)
{
	TSPriorityBase<T> *ptLink = Link(dwIndex);

	ptLink->m_queue = this;
	ptLink->m_index = dwIndex;
}

template <class T> inline TSPriorityQueueBase<T>::~TSPriorityQueueBase()
{
}

template <class T> inline void TSPriorityQueueBase<T>::Insert(void *ptElement)
{
	DWORD dwIndex;
	DWORD dwParent;

	dwIndex = Count();
	GrowTo(dwIndex, FALSE);
	while (1)
	{
		dwParent = (dwIndex - 1) / 2;
		if (dwIndex <= 0 || Before(Link(dwParent), Link(ptElement)))
			break;
		m_data[dwIndex] = m_data[dwParent];
		SetLink(dwIndex);
		dwIndex = dwParent;
	}
	m_data[dwIndex] = ptElement;
	SetLink(dwIndex);
}

template <class T> inline void TSPriorityQueueBase<T>::Remove(DWORD dwIndex)
{
	void *ptLast;
	DWORD dwLast;
	DWORD dwLastParent;
	DWORD dwChild;

	ClearLink(dwIndex);
	ptLast = *Top();
	SetCount(Count() - 1);
	if (Count() == dwIndex)
		return;
	dwLast = Count() - 1;
	dwLastParent = (dwLast - 1) / 2;
	if (dwIndex < dwLast)
	{
		while (dwIndex <= dwLastParent)
		{
			dwChild = 2 * dwIndex + 1;
			if (dwChild < dwLast && Before(Link((*this)[dwChild + 1]), Link((*this)[dwChild])))
				dwChild++;
			if (Before(Link(ptLast), Link((*this)[dwChild])))
				break;
			m_data[dwIndex] = m_data[dwChild];
			SetLink(dwIndex);
			dwIndex = dwChild;
		}
	}
	m_data[dwIndex] = ptLast;
	SetLink(dwIndex);
}

template <class T> class TSPriorityQueue : public TSPriorityQueueBase<T>
{
public:
	TSPriorityQueue()
	{
		int nLinkOffset;

		nLinkOffset = LINKOFFSET(T, m_tTimer);
		ChangeLinkOffset(nLinkOffset);
	}
	void ChangeLinkOffset(int nLinkOffset)
	{
		m_linkoffset = nLinkOffset;
		SetCount(0);
		for (DWORD i = 0; i < Count(); i++)
			SetLink(i);
	}
	~TSPriorityQueue()
	{
		UnlinkAll();
	}
	void UnlinkAll()
	{
		DWORD i;

		for (i = 0; i < Count(); i++)
		{
			ClearLink(i);
		}
	}
	T *Head() { return Count() ? (T *)m_data[0] : NULL; }
	void Enqueue(T *ptElement) { Insert(ptElement); }
	T *Dequeue()
	{
		T *ptElement;

		if (!Count())
			return NULL;
		ptElement = (T *)m_data[0];
		Remove(0);
		return ptElement;
	}
};

template <class T> inline TSPriorityBase<T>::~TSPriorityBase()
{
	if (m_queue)
		m_queue->Remove(m_index);
}

template <class T> inline void TSPriorityBase<T>::Relink()
{
	if (m_queue)
	{
		TSPriorityQueueBase<T> *ptQueue = m_queue;
		DWORD dwIndex = m_index;
		void *ptElement = ptQueue->m_data[dwIndex];

		ptQueue->Remove(dwIndex);
		ptQueue->Insert(ptElement);
	}
}

template <class T> class TSTimerPriority : public TSPriorityBase<T>
{
public:
	DWORD		m_val;

	TSTimerPriority() { m_val = 0; }
	BOOL Compare(const TSPriorityBase<T> *ptOther) const
	{
		return (int)(m_val - ((const TSTimerPriority<T> *)ptOther)->m_val) <= 0;
	}
	void Set(DWORD dwValue)
	{
		if (dwValue != m_val)
		{
			m_val = dwValue;
			Relink();
		}
	}
};

#endif
