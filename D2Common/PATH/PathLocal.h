#ifndef MATCH_PATHLOCAL_H
#define MATCH_PATHLOCAL_H
void __fastcall PathUtilGetSquareDirections(struct TARGETCOORD tFrom, struct TARGETCOORD tTo, int *pnOut);
void __fastcall PathUtilGetDirections(struct TARGETCOORD tFrom, struct TARGETCOORD tTo, int *pnOut);

int __fastcall PathMiscStraight(PTPATHINFO ptPathInfo);
int __fastcall PathMiscFindStraightFromStart(PTPATHINFO ptPathInfo);
int __fastcall PathMiscFindStraightOrSearch(PTPATHINFO ptPathInfo);
int __fastcall PathMiscOnKnockbackServer(PTPATHINFO ptPathInfo);
int __fastcall PathMiscFindCutBackStep(PTPATHINFO ptPathInfo);
int __fastcall PathMiscOnKnockbackClient(PTPATHINFO ptPathInfo);
int __fastcall PathMiscFindWalkTurningRetry(PTPATHINFO ptPathInfo);
void __fastcall PathMiscMissileA(PTPATH ptPath, D2SEED *ptSeed);
void __fastcall PathMiscMissileE(PTPATH ptPath, D2SEED *ptSeed);

int __stdcall PathUtilGetDistance(struct TARGETCOORD tFrom, struct TARGETCOORD tTo);

void __fastcall StepCalcSquareVector(struct TARGETCOORD tFrom, struct TARGETCOORD tTo, int *pnVector, int *pnDir);

#endif
