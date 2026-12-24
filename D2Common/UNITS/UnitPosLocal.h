/* The statement logic of UnitReadX and UnitReadY follows redivivus (https://github.com/jaenster/redivivus), MIT License, Copyright (c) 2026 the Redivivus contributors; licence text: LICENSE-redivivus. */
#ifndef UNITPOSLOCAL_H
#define UNITPOSLOCAL_H

template <class T> __inline DWORD __fastcall UnitReadX(T *hUnit)
{
	int nResult;
	int eType;

	eType = (int)hUnit->eType;
	if (eType == UNIT_OBJECT || (eType > UNIT_MISSILE && eType <= UNIT_ROOMTILE))
	{
		nResult = hUnit->ptStaticPath->tRoomTileCoord.dwX;
		return nResult;
	}
	else if (hUnit->ptPath != NULL)
	{
		nResult = PathGetGameX(hUnit->ptPath);
		return nResult;
	}
	else
		return 0;
}

template <class T> __inline DWORD __fastcall UnitReadY(T *hUnit)
{
	int nResult;
	int eType;

	eType = (int)hUnit->eType;
	if (eType == UNIT_OBJECT || (eType > UNIT_MISSILE && eType <= UNIT_ROOMTILE))
	{
		nResult = hUnit->ptStaticPath->tRoomTileCoord.dwY;
		return nResult;
	}
	else if (hUnit->ptPath != NULL)
	{
		nResult = PathGetGameY(hUnit->ptPath);
		return nResult;
	}
	else
		return 0;
}

#endif
