#ifndef UNITSTAT_H
#define UNITSTAT_H

inline void __fastcall UnitStatSet(UNIT *hUnit, int nStat, int nValue)
{
	if (!hUnit)
		return;
	if (nValue < 0)
	{
		StatsUnitSetValue(hUnit, nStat, 0, 0);
		return;
	}
	if (UnitGetType(hUnit) == UNIT_PLAYER)
	{
		switch (nStat)
		{
		case 14:
			if (nValue > UnitCalcGoldLimit(hUnit))
			{
				StatsUnitSetValue(hUnit, 14, 0, 0);
				return;
			}
			break;
		case 15:
			if (nValue > UnitCalcGoldBankLimit(hUnit))
			{
				StatsUnitSetValue(hUnit, 15, 0, 0);
				return;
			}
			break;
		}
	}
	StatsUnitSetValue(hUnit, nStat, nValue, 0);
}

inline void __fastcall UnitStatAdd(UNIT *hUnit, int nStat, int nValue)
{
	int nNew;

	if (!hUnit)
		return;
	nNew = StatsUnitGetValue(hUnit, nStat, 0) + nValue;
	if (nNew < 0)
	{
		StatsUnitSetValue(hUnit, nStat, 0, 0);
		return;
	}
	if (hUnit->eType == UNIT_PLAYER)
	{
		switch (nStat)
		{
		case 14:
			if (nNew > UnitCalcGoldLimit(hUnit))
			{
				StatsUnitSetValue(hUnit, 14, 0, 0);
				return;
			}
			break;
		case 15:
			if (nNew > UnitCalcGoldBankLimit(hUnit))
			{
				StatsUnitSetValue(hUnit, 15, 0, 0);
				return;
			}
			break;
		}
	}
	StatsUnitAddValue(hUnit, nStat, nValue, 0);
}

#endif
