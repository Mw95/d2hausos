#ifndef CLIENT_UNITREAD_H
#define CLIENT_UNITREAD_H

static __inline DWORD UnitCanBeSelected(UNIT *ptUnit)
{
	if (!ptUnit)
		return 0;
	return (ptUnit->dwFlags0 >> 1) & 1;
}

static __inline DWORD UnitCanBeAttacked(UNIT *ptUnit)
{
	if (!ptUnit)
		return 0;
	return (ptUnit->dwFlags0 >> 2) & 1;
}

static __inline DWORD UnitIsClientMade(UNIT *ptUnit)
{
	if (!ptUnit)
		return 0;
	return (ptUnit->dwFlags0 >> 21) & 1;
}

static __inline DWORD UnitIsLinked(UNIT *ptUnit)
{
	if (!ptUnit)
		return 0;
	return (ptUnit->dwFlags >> 10) & 1;
}

static __inline DWORD UnitIsReady(UNIT *ptUnit)
{
	if (!ptUnit)
		return 0;
	return (ptUnit->dwFlags >> 7) & 1;
}

static __inline DWORD UnitHasLifeBarOnly(UNIT *ptUnit)
{
	if (!ptUnit)
		return 0;
	return (ptUnit->dwFlags0 >> 9) & 1;
}

#define MonStatsGetMonStats2(nClass) MonStatsGetMonStats2T((int)(nClass))
template <class T> __inline PTMONSTATS2TXT __fastcall MonStatsGetMonStats2T(T nClass)
{
	if (nClass < 0 || nClass >= sgptDataTables->nMonsterStats)
		return NULL;
	return DataTblsGetMonStats2(sgptDataTables->ptMonsterStats[nClass].MonStatsEx);
}

static __inline BOOL MonStats2TestFlag(int nClass, int nFlag)
{
	PTMONSTATS2TXT ptMonStats2 = MonStatsGetMonStats2(nClass);

	if (!ptMonStats2)
		return FALSE;
	return ptMonStats2->abFlags[nFlag >> 3] & gdwBitMasks[nFlag & 7];
}

#define RoomFindAt DLightMapFindRoom

#endif
