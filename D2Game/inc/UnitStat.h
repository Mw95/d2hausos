#ifndef UNITSTAT_H
#define UNITSTAT_H

inline void __fastcall UnitStatSet(UNIT *hUnit, int nStat, int nValue)
{
	if (!hUnit)
		return;
	if (nValue < 0)
	{
		D2CommonStatsUnitSetValue(hUnit, nStat, 0);
		return;
	}
	if (hUnit->eType == UNIT_PLAYER)
	{
		switch (nStat)
		{
		case 14:
			if (nValue > (int)D2CommonUnitCalcGoldLimit(hUnit))
			{
				D2CommonStatsUnitSetValue(hUnit, 14, 0);
				return;
			}
			break;
		case 15:
			if (nValue > (int)D2CommonUnitCalcGoldBankLimit(hUnit))
			{
				D2CommonStatsUnitSetValue(hUnit, 15, 0);
				return;
			}
			break;
		}
	}
	D2CommonStatsUnitSetValue(hUnit, nStat, nValue);
}

inline void __fastcall UnitStatAdd(UNIT *hUnit, int nStat, int nValue)
{
	int nNew;

	if (!hUnit)
		return;
	nNew = D2CommonStatsUnitGetValue(hUnit, nStat) + nValue;
	if (nNew < 0)
	{
		D2CommonStatsUnitSetValue(hUnit, nStat, 0);
		return;
	}
	if (hUnit->eType == UNIT_PLAYER)
	{
		switch (nStat)
		{
		case 14:
			if (nNew > (int)D2CommonUnitCalcGoldLimit(hUnit))
			{
				D2CommonStatsUnitSetValue(hUnit, 14, 0);
				return;
			}
			break;
		case 15:
			if (nNew > (int)D2CommonUnitCalcGoldBankLimit(hUnit))
			{
				D2CommonStatsUnitSetValue(hUnit, 15, 0);
				return;
			}
			break;
		}
	}
	D2CommonStatsUnitAddValue(hUnit, nStat, nValue);
}

#endif
