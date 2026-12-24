#ifndef PARTICLE_H
#define PARTICLE_H

struct UNIT;

void __stdcall ParticleCreateOnUnit(UNIT *ptUnit);
void __stdcall ParticleDestroyOnUnit(UNIT *ptUnit);
int __stdcall ParticleGetScreenX(UNIT *ptUnit);
int __stdcall ParticleGetScreenY(UNIT *ptUnit);
int __stdcall ParticleGetScreenHeight(UNIT *ptUnit);
int __stdcall ParticleGetAcrossWhole(UNIT *ptUnit);
int __stdcall ParticleGetDownWhole(UNIT *ptUnit);
int __stdcall ParticleGetBounces(UNIT *ptUnit);
void __stdcall ParticleSetBounce(UNIT *ptUnit, int nBounces, int nKeeps);
int __stdcall ParticleGetUpWhole(UNIT *ptUnit);
int __stdcall ParticleGetUp(UNIT *ptUnit);
void __stdcall ParticleSetPlace(UNIT *ptUnit, int nX, int nY, int nZ);
void __stdcall ParticleSetSpeed(UNIT *ptUnit, DWORD dwSpeedX, DWORD dwSpeedY, DWORD dwSpeedZ, DWORD dwWhole);
void __stdcall ParticleSetAcceleration(UNIT *ptUnit, DWORD dwAccelX, DWORD dwAccelY, DWORD dwAccelZ, DWORD dwWhole);
void __stdcall ParticleSetEnd(UNIT *ptUnit, DWORD dwEndX, DWORD dwEndY, DWORD dwEndZ, DWORD dwWhole);
DWORD __fastcall ParticleSetNoStepLimit(UNIT *ptUnit);
void __stdcall ParticleUpdate(UNIT *ptUnit);
void __fastcall ParticleSetFall(UNIT *ptUnit, DWORD dwHeight, DWORD dwSteps);
DWORD __stdcall ParticleSetEnded(UNIT *ptUnit);
void __stdcall ParticleSetResumed(UNIT *ptUnit);
BOOL __stdcall ParticleTestActive(UNIT *ptUnit);
void __fastcall ParticleSetEndFromBelow(UNIT *ptUnit, DWORD dwFromBelow);

#endif
