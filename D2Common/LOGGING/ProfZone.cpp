#include "../D2Common.h"

class PROFTIMER
{
	LARGE_INTEGER tStart;
	DWORD dwZoneIndex;

public:
	PROFTIMER(DWORD dwZone);
	~PROFTIMER();
};

PROFTIMER::PROFTIMER(DWORD dwZone)
{
	QueryPerformanceCounter(&tStart);
	dwZoneIndex = dwZone;
}

PROFTIMER::~PROFTIMER()
{
	ProfZoneAccumulate(dwZoneIndex, tStart.QuadPart);
}
