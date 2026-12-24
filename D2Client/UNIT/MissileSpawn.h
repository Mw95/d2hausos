#ifndef MISSILESPAWN_H
#define MISSILESPAWN_H

UNIT *__fastcall MissileSpawnAtPosition(UNIT *ptUnit, int nMissile, int nX, int nY, int nSkill, int nLevel);
UNIT *__fastcall MissileSpawnTowardsPosition(UNIT *ptUnit, int nMissile, int nX, int nY, int nSkill, int nLevel);
UNIT *__fastcall MissileSpawnWithParticles(UNIT *ptUnit, int nMissile, int nDX, int nDY, int nX, int nY, int nSkill, int nLevel, int nHeight);
UNIT *__fastcall MissileSpawnFromOwnerAtTarget(UNIT *ptUnit, int nMissile, int nSkill, int nLevel);
UNIT *__fastcall ClientKillMissile(UNIT *ptMissile, UNIT *ptTarget, BOOL fExplode);
#endif
