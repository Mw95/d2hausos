#ifndef D2RE_BNCLIENT_STORMARRAY_H
#define D2RE_BNCLIENT_STORMARRAY_H

#include <windows.h>
#include <stddef.h>
#include "Storm.h"

#define STORMLINE_TYPE		(-2)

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

#define STORM_ALLOC(nSize, pszType, dwFlags) \
	(SMemAlloc(nSize, pszType, STORMLINE_TYPE, \
	dwFlags))
#define STORM_REALLOC(p, nSize, pszType, dwFlags) \
	(SMemReAlloc(p, nSize, pszType, \
	STORMLINE_TYPE, dwFlags))
#define STORM_FREE(p, pszType) \
	(DWORD)SMemFree(p, pszType, STORMLINE_TYPE, 0)

#ifndef D2RE_PLACEMENT_NEW
#define D2RE_PLACEMENT_NEW
inline void * __cdecl operator new(unsigned int nSize, void *pMemory) { return pMemory; }
#endif

inline void __cdecl operator delete(void *pMemory)
{
	SMemFree(pMemory, "delete", -1, 0);
}

template <class T> class TSCD
{
public:
	static void Construct(T *ptObject)
	{
		new (ptObject) T;
	}
	static void CopyConstruct(T *ptObject, const T *ptSource)
	{
		new (ptObject) T(*ptSource);
	}
};

template <class T> class TSArrayBase
{
public:
	DWORD		m_alloc;
	DWORD		m_count;
	T			*m_data;

	void Constructor() { m_alloc = 0; m_count = 0; m_data = NULL; }
	DWORD Count() { return m_count; }
	T *Ptr() { return m_data; }
	T &operator[](DWORD i) { return m_data[i]; }
	static void Destruct(T *ptObject) { ptObject->~T(); }
};

template <class T, class TCD> class TSFixedArray : public TSArrayBase<T>
{
public:
	~TSFixedArray()
	{
		DWORD i;

		for (i = 0; i < Count(); i++)
			Destruct(&(*this)[i]);
		if (m_data)
			STORM_FREE(Ptr(), STORM_TYPENAME(T));
	}
	void Clear()
	{
		this->~TSFixedArray<T, TCD>();
		Constructor();
	}
};

#define CHUNK_MAX(T)		(256 / sizeof(T) > 8 ? 256 / sizeof(T) : 8)

inline DWORD SRoundUpTo(DWORD dwValue, DWORD dwChunk)
{
	DWORD dwRest;

	dwRest = dwValue % dwChunk;
	if (dwRest)
		dwValue += dwChunk - dwRest;
	return dwValue;
}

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
	void ReallocData(DWORD dwAlloc)
	{
		T *ptOldData;
		DWORD dwMove;
		DWORD i;

		ptOldData = m_data;
		m_alloc = dwAlloc;
		m_data = (T *)STORM_REALLOC(ptOldData, dwAlloc * sizeof(T), STORM_TYPENAME(T), 16);
		if (!m_data)
		{
			m_data = (T *)STORM_ALLOC(dwAlloc * sizeof(T), STORM_TYPENAME(T), 0);
			if (ptOldData)
			{
				if (dwAlloc < m_count)
					dwMove = dwAlloc;
				else
					dwMove = m_count;
				for (i = 0; i < dwMove; i++)
					TCD::CopyConstruct(&m_data[i], &ptOldData[i]);
				STORM_FREE(ptOldData, STORM_TYPENAME(T));
			}
		}
	}
	DWORD CalcChunkSize(DWORD dwCount)
	{
		if (dwCount < CHUNK_MAX(T))
		{
			while (dwCount & (dwCount - 1))
				dwCount &= dwCount - 1;
			if (dwCount < 1)
				return 1;
		}
		else
		{
			m_chunk = CHUNK_MAX(T);
			dwCount = CHUNK_MAX(T);
		}
		return dwCount;
	}
	void GrowBy(DWORD dwCount, BOOL fRound);
	T *New()
	{
		GrowBy(1, TRUE);
		return new (&m_data[m_count++]) T;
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
				m_data[i].~T();
		}
		m_count = dwCount;
	}
};

template <class T, class TCD> void TSGrowableArray<T, TCD>::GrowBy(DWORD dwCount, BOOL fRound)
{
	dwCount += m_count;
	if (dwCount > m_alloc)
	{
		if (fRound)
			dwCount = SRoundUpTo(dwCount, m_chunk ? m_chunk : CalcChunkSize(dwCount));
		ReallocData(dwCount);
	}
}

#endif
