#define D2_THIS_FILE "C:\\Projects\\Diablo2\\Source\\D2Common\\DATATBLS\\MissileTbls.cpp"
#include "../D2Common.h"
#include "../D2CommonFog.h"
#include "../D2CommonExt.h"
#include "D2Macros.h"
#include "DataTbls.h"
#include <stddef.h>

PTMISSILESTXT gptMissilesTxt;

PTMISSILESTXT __fastcall MissileTblsLoad(HD2ARCHIVE hArchive)
{
	EXCELCOLDESC tDesc[] =
		{
			{"Vel", EXCEL_TYPE_BYTE, 0, offsetof(MISSILESTXT, Vel), NULL},
			{"MaxVel", EXCEL_TYPE_BYTE, 0, offsetof(MISSILESTXT, MaxVel), NULL},
			{"Accel", EXCEL_TYPE_DWORD, 0, offsetof(MISSILESTXT, Accel), NULL},
			{"Range", EXCEL_TYPE_DWORD, 0, offsetof(MISSILESTXT, Range), NULL},
			{"LevRange", EXCEL_TYPE_DWORD, 0, offsetof(MISSILESTXT, LevRange), NULL},
			{"Light", EXCEL_TYPE_BYTE, 0, offsetof(MISSILESTXT, Light), NULL},
			{"Flicker", EXCEL_TYPE_BYTE, 0, offsetof(MISSILESTXT, Flicker), NULL},
			{"Red", EXCEL_TYPE_BYTE, 0, offsetof(MISSILESTXT, Red), NULL},
			{"Green", EXCEL_TYPE_BYTE, 0, offsetof(MISSILESTXT, Green), NULL},
			{"Blue", EXCEL_TYPE_BYTE, 0, offsetof(MISSILESTXT, Blue), NULL},
			{"InitSteps", EXCEL_TYPE_BYTE, 0, offsetof(MISSILESTXT, InitSteps), NULL},
			{"Activate", EXCEL_TYPE_BYTE, 0, offsetof(MISSILESTXT, Activate), NULL},
			{"LoopAnim", EXCEL_TYPE_BYTE, 0, offsetof(MISSILESTXT, LoopAnim), NULL},
			{"CelFile", EXCEL_TYPE_STRING, 64, offsetof(MISSILESTXT, CelFile), NULL},
			{"AnimLen", EXCEL_TYPE_BYTE, 0, offsetof(MISSILESTXT, AnimLen), NULL},
			{"RandStart", EXCEL_TYPE_DWORD, 0, offsetof(MISSILESTXT, RandStart), NULL},
			{"SubLoop", EXCEL_TYPE_BYTE, 0, offsetof(MISSILESTXT, SubLoop), NULL},
			{"SubStart", EXCEL_TYPE_BYTE, 0, offsetof(MISSILESTXT, SubStart), NULL},
			{"SubStop", EXCEL_TYPE_BYTE, 0, offsetof(MISSILESTXT, SubStop), NULL},
			{"CollideType", EXCEL_TYPE_BYTE, 0, offsetof(MISSILESTXT, CollideType), NULL},
			{"CollideKill", EXCEL_TYPE_BYTE, 0, offsetof(MISSILESTXT, CollideKill), NULL},
			{"CollideFriend", EXCEL_TYPE_BYTE, 0, offsetof(MISSILESTXT, CollideFriend), NULL},
			{"LastCollide", EXCEL_TYPE_BYTE, 0, offsetof(MISSILESTXT, LastCollide), NULL},
			{"Collision", EXCEL_TYPE_BYTE, 0, offsetof(MISSILESTXT, Collision), NULL},
			{"ClientCol", EXCEL_TYPE_BYTE, 0, offsetof(MISSILESTXT, ClientCol), NULL},
			{"ClientSend", EXCEL_TYPE_BYTE, 0, offsetof(MISSILESTXT, ClientSend), NULL},
			{"NextHit", EXCEL_TYPE_BYTE, 0, offsetof(MISSILESTXT, NextHit), NULL},
			{"NextDelay", EXCEL_TYPE_BYTE, 0, offsetof(MISSILESTXT, NextDelay), NULL},
			{"Size", EXCEL_TYPE_BYTE, 0, offsetof(MISSILESTXT, Size), NULL},
			{"CanDestroy", EXCEL_TYPE_BYTE, 0, offsetof(MISSILESTXT, CanDestroy), NULL},
			{"ToHit", EXCEL_TYPE_BYTE, 0, offsetof(MISSILESTXT, ToHit), NULL},
			{"AlwaysExplode", EXCEL_TYPE_BYTE, 0, offsetof(MISSILESTXT, AlwaysExplode), NULL},
			{"Explosion", EXCEL_TYPE_BYTE, 0, offsetof(MISSILESTXT, Explosion), NULL},
			{"CanSlow", EXCEL_TYPE_BYTE, 0, offsetof(MISSILESTXT, CanSlow), NULL},
			{"ReturnFire", EXCEL_TYPE_BYTE, 0, offsetof(MISSILESTXT, ReturnFire), NULL},
			{"GetHit", EXCEL_TYPE_BYTE, 0, offsetof(MISSILESTXT, GetHit), NULL},
			{"KnockBack", EXCEL_TYPE_BYTE, 0, offsetof(MISSILESTXT, KnockBack), NULL},
			{"Trans", EXCEL_TYPE_BYTE, 0, offsetof(MISSILESTXT, Trans), NULL},
			{"Qty", EXCEL_TYPE_BYTE, 0, offsetof(MISSILESTXT, Qty), NULL},
			{"Pierce", EXCEL_TYPE_BYTE, 0, offsetof(MISSILESTXT, Pierce), NULL},
			{"Param1", EXCEL_TYPE_DWORD, 0, offsetof(MISSILESTXT, Param1), NULL},
			{"Param2", EXCEL_TYPE_DWORD, 0, offsetof(MISSILESTXT, Param2), NULL},
			{"Open", EXCEL_TYPE_BYTE, 0, offsetof(MISSILESTXT, Open), NULL},
			{"Beta", EXCEL_TYPE_BYTE, 0, offsetof(MISSILESTXT, Beta), NULL},
			{"SpecialSetup", EXCEL_TYPE_DWORD, 0, offsetof(MISSILESTXT, SpecialSetup), NULL},
			{"Skill", EXCEL_TYPE_DWORD, 0, offsetof(MISSILESTXT, Skill), NULL},
			{"HitShift", EXCEL_TYPE_BYTE, 0, offsetof(MISSILESTXT, HitShift), NULL},
			{"SrcDamage", EXCEL_TYPE_DWORD, 0, offsetof(MISSILESTXT, SrcDamage), NULL},
			{"MinDamage", EXCEL_TYPE_DWORD, 0, offsetof(MISSILESTXT, nMinDamage), NULL},
			{"MaxDamage", EXCEL_TYPE_DWORD, 0, offsetof(MISSILESTXT, nMaxDamage), NULL},
			{"LevDam1", EXCEL_TYPE_DWORD, 0, offsetof(MISSILESTXT, LevDam[0]), NULL},
			{"LevDam2", EXCEL_TYPE_DWORD, 0, offsetof(MISSILESTXT, LevDam[1]), NULL},
			{"LevDam3", EXCEL_TYPE_DWORD, 0, offsetof(MISSILESTXT, LevDam[2]), NULL},
			{"EType", EXCEL_TYPE_CODETODWORD, 0, offsetof(MISSILESTXT, EType), &sgtDataTables.ptElemTypesIndex},
			{"EMin", EXCEL_TYPE_DWORD, 0, offsetof(MISSILESTXT, EMin), NULL},
			{"EMax", EXCEL_TYPE_DWORD, 0, offsetof(MISSILESTXT, EMax), NULL},
			{"ELev1", EXCEL_TYPE_DWORD, 0, offsetof(MISSILESTXT, ELev[0]), NULL},
			{"ELev2", EXCEL_TYPE_DWORD, 0, offsetof(MISSILESTXT, ELev[1]), NULL},
			{"ELev3", EXCEL_TYPE_DWORD, 0, offsetof(MISSILESTXT, ELev[2]), NULL},
			{"ELen", EXCEL_TYPE_DWORD, 0, offsetof(MISSILESTXT, ELen), NULL},
			{"ELevLen1", EXCEL_TYPE_DWORD, 0, offsetof(MISSILESTXT, ELevLen[0]), NULL},
			{"ELevLen2", EXCEL_TYPE_DWORD, 0, offsetof(MISSILESTXT, ELevLen[1]), NULL},
			{"ELevLen3", EXCEL_TYPE_DWORD, 0, offsetof(MISSILESTXT, ELevLen[2]), NULL},
			{"HitClass", EXCEL_TYPE_DWORD, 0, offsetof(MISSILESTXT, HitClass), NULL},
			{"NumDirections", EXCEL_TYPE_BYTE, 0, offsetof(MISSILESTXT, NumDirections), NULL},
			{"AnimSpeed", EXCEL_TYPE_BYTE, 0, offsetof(MISSILESTXT, AnimSpeed), NULL},
			{"LocalBlood", EXCEL_TYPE_BYTE, 0, offsetof(MISSILESTXT, LocalBlood), NULL},
			{"DamageRate", EXCEL_TYPE_DWORD, 0, offsetof(MISSILESTXT, DamageRate), NULL},
			{"end", EXCEL_TYPE_END, 0, 0, NULL},
	};

	gptMissilesTxt = (PTMISSILESTXT)DataTblsAllocAndTokenize(hArchive, "missiles", tDesc, NULL, sizeof(MISSILESTXT));
	return gptMissilesTxt;
}

void __fastcall MissileTblsFree(void)
{
	DataTblsFreeBlock(gptMissilesTxt);
}

PTMISSILESTXT __stdcall MissileTblsGetMissile(int eMissile)
{
#line 117
	D2ASSERT(eMissile < NUM_MISSILE_CLASSES);
	return &gptMissilesTxt[eMissile];
}

int __stdcall MissileTblsGetVel(int eMissile)
{
	PTMISSILESTXT ptMissile;

	ptMissile = &gptMissilesTxt[eMissile];
#line 128
	D2ASSERT(eMissile < NUM_MISSILE_CLASSES);
	return ptMissile->Vel;
}
