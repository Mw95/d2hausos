#ifndef MATCH_OUTPLACELOCAL_H
#define MATCH_OUTPLACELOCAL_H
#define LEVEL_ACT_1_COURTYARD_1 27
#define LEVEL_ACT_3_TOWN 75
#define LEVEL_ACT_4_MESA_1 104

struct DRLGCHAINROW;
struct DRLGCHAINSTATE
{
 	D2SEED		tSeed;
 	DRLGCOORDS	atCoords[15];
 	const struct DRLGCHAINROW	*ptTable;
 	int			anSides[15];
 	int			anFirstSides[15];
 	int			anAligns[15];
 	int			anFirstAligns[15];
 	int			nRow;
 	int			nLevelId;
};
typedef struct DRLGCHAINSTATE DRLGCHAINSTATE, *PTDRLGCHAINSTATE;

typedef BOOL (__fastcall *PFNCHAINPLACE)(DRLGCHAINSTATE *ptState);
typedef BOOL (__fastcall *PFNCHAINCHECK)(DRLGCHAINSTATE *ptState, int nIndex);
typedef void (__fastcall *PFNCHAINDONE)(DRLGLEVEL *ptLevel, int nIndex, int *pnSides);

struct DRLGCHAINROW
{
 	PFNCHAINPLACE	pfnPlace;
 	int			nLevelId;
 	int			nParentRow;
 	int			nLinkRow;
};
typedef struct DRLGCHAINROW DRLGCHAINROW;

BOOL __fastcall OutSiegePlaceBarricadeA(DRLGCHAINSTATE *ptState);
BOOL __fastcall OutSiegePlaceBarricadeB(DRLGCHAINSTATE *ptState);
BOOL __fastcall OutSiegePlaceTundra(DRLGCHAINSTATE *ptState);
int __fastcall OutSiegeGetBorderColumn(DRLGLEVEL *ptLevel);
#endif
