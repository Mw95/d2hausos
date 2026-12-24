#ifndef CLIENTINLINES_H
#define CLIENTINLINES_H
#define ClientUnitGetX(ptUnit) ClientUnitGetXT((UNIT *)(ptUnit))
template <class T> __inline DWORD __fastcall ClientUnitGetXT(T ptUnit)
{
	int eType = ptUnit->eType;
	int nX;

	nX = 0;
	if (eType == UNIT_OBJECT || (eType > UNIT_MISSILE && eType <= UNIT_ROOMTILE))
	{
		nX = ptUnit->ptStaticPath->tRoomTileCoord.dwX;
		return nX;
	}
	if (ptUnit->ptPath != NULL)
	{
		nX = PathGetGameX(ptUnit->ptPath);
		return nX;
	}
	return 0;
}

#define ClientUnitGetY(ptUnit) ClientUnitGetYT((UNIT *)(ptUnit))
template <class T> __inline DWORD __fastcall ClientUnitGetYT(T ptUnit)
{
	int eType = ptUnit->eType;
	int nY;

	nY = 0;
	if (eType == UNIT_OBJECT || (eType > UNIT_MISSILE && eType <= UNIT_ROOMTILE))
	{
		nY = ptUnit->ptStaticPath->tRoomTileCoord.dwY;
		return nY;
	}
	if (ptUnit->ptPath != NULL)
	{
		nY = PathGetGameY(ptUnit->ptPath);
		return nY;
	}
	return 0;
}

static __inline DWORD UnitGetType(UNIT *ptUnit)
{
	if (ptUnit == NULL)
		return 6;
	return ptUnit->eType;
}

static __inline DWORD UnitGetId(UNIT *ptUnit)
{
	if (ptUnit == NULL)
		return -1;
	return ptUnit->dwId;
}

static __inline int UnitGetClass(UNIT *ptUnit)
{
	if (ptUnit == NULL)
		return -1;
	return ptUnit->dwClassId;
}

static __inline int ClientMin(int nFirst, int nSecond)
{
	return nFirst < nSecond ? nFirst : nSecond;
}

static __inline int ClientMax(int nFirst, int nSecond)
{
	return nFirst > nSecond ? nFirst : nSecond;
}

static __inline int ClientAbs(int n)
{
	return n < 0 ? -n : n;
}

#ifdef UIInvCalcPercent_IN_FILE
__inline int __fastcall UIInvCalcPercent(int nValue, int nPercent, int nDivisor);
#else
__inline int __fastcall UIInvCalcPercent(int nValue, int nPercent, int nDivisor)
{
	int nResult;

	if (nDivisor == 0)
		return 0;
	if (nValue > 0x100000)
	{
		if (nDivisor > nValue >> 4)
		{
			__int64 nValue64 = nValue;
			__int64 nPercent64 = nPercent;
			__int64 nDivisor64 = nDivisor;

			nValue64 *= nPercent64;
			nValue64 /= nDivisor64;
			return (int)nValue64;
		}
		nResult = nValue / nDivisor;
		nResult *= nPercent;
		return nResult;
	}
	if (nPercent > 0x10000)
	{
		if (nDivisor > nPercent >> 4)
		{
			__int64 nValue64 = nValue;
			__int64 nPercent64 = nPercent;
			__int64 nDivisor64 = nDivisor;

			nValue64 *= nPercent64;
			nValue64 /= nDivisor64;
			return (int)nValue64;
		}
		nResult = nPercent / nDivisor;
		nResult *= nValue;
		return nResult;
	}
	nResult = nValue * nPercent;
	nResult /= nDivisor;
	return nResult;
}
#endif

#define DLightMapFindRoom(hRoom, nX, nY) DLightMapFindRoomT((GAMEROOM *)(hRoom), (nX), (nY))
template <class T> __inline GAMEROOM *__fastcall DLightMapFindRoomT(T hRoom, int nX, int nY)
{
	GAMEROOM **pptNear;
	int nNumNear;
	DWORD i;

	if (!hRoom)
		return NULL;
	if (nX >= hRoom->tRect.nX && nX < hRoom->tRect.nX + hRoom->tRect.nWidth && nY >= hRoom->tRect.nY && nY < hRoom->tRect.nY + hRoom->tRect.nHeight)
		return hRoom;
	pptNear = NULL;
	nNumNear = 0;
	DungeonRoomGetNear(hRoom, &pptNear, &nNumNear);
	for (i = 0; i < (DWORD)nNumNear; i++)
	{
		if (!pptNear[i])
			continue;
		if (nX >= pptNear[i]->tRect.nX && nX < pptNear[i]->tRect.nX + pptNear[i]->tRect.nWidth && nY >= pptNear[i]->tRect.nY && nY < pptNear[i]->tRect.nY + pptNear[i]->tRect.nHeight)
			return pptNear[i];
	}
	return NULL;
}

#endif
