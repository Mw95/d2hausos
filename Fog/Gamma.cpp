#define D2_THIS_FILE "C:\\D2\\Source\\Fog\\Src\\Gamma.cpp"
#include "FogLocal.h"
#include <math.h>
#include "D2Macros.h"

void __fastcall FogGammaBuildRamp(int nGammaValue, void *pGammaTable, double flPercentLinear, int nGammaTableEntrySize, int nEntries, int nMaxValue)
{
	BYTE *pbTable;
	WORD *pwTable;
	DWORD *pdwTable;
	double flPercentNonLinear;
	double flGamma;
	double flExponent;
	double flLast;
	double flMax;
	double flEntry;
	double flLinear;
	int nValue;

#line 14
	D2ASSERT((nGammaTableEntrySize == 1) || (nGammaTableEntrySize == 2) || (nGammaTableEntrySize == 4));
	D2ASSERT(nGammaValue >= 0);
	D2ASSERT((flPercentLinear >= 0.0) && (flPercentLinear <= 100.0));
	flPercentNonLinear = 100.0 - flPercentLinear;
	pbTable = (BYTE *)pGammaTable;
	pwTable = (WORD *)pGammaTable;
	pdwTable = (DWORD *)pGammaTable;
	flGamma = nGammaValue * 0.01;
	flExponent = 100.0 / nGammaValue;
	flLast = nEntries - 1.0;
	flMax = nMaxValue;
	for (flEntry = 0.0; flEntry <= flLast; flEntry += 1.0)
	{
		flLinear = min(flEntry * flMax * flGamma / flLast, flMax);
		nValue = (int)((pow(flEntry / flLast, flExponent) * flMax * flPercentNonLinear + flLinear * flPercentLinear) * 0.01);
		switch (nGammaTableEntrySize)
		{
		case 1:
			*pbTable++ = (BYTE)nValue;
			break;
		case 2:
			*pwTable++ = (WORD)nValue;
			break;
		case 4:
			*pdwTable++ = nValue;
			break;
		}
	}
}

void __fastcall FogGammaNothing1(void)
{
}

void __fastcall FogGammaNothing2(void)
{
}
