#define D2_THIS_FILE "C:\\Projects\\Diablo2\\Source\\D2Common\\DATATBLS\\TokTbls.cpp"
#include "../D2Common.h"
#include "../D2CommonFog.h"
#include "../D2CommonExt.h"
#include "D2Macros.h"
#include "DataTbls.h"
#include <stddef.h>
typedef int TokTblsPad01; typedef int TokTblsPad02; typedef int TokTblsPad03; typedef int TokTblsPad04; typedef int TokTblsPad05; typedef int TokTblsPad06; typedef int TokTblsPad07; typedef int TokTblsPad08; typedef int TokTblsPad09; typedef int TokTblsPad10; typedef int TokTblsPad11; typedef int TokTblsPad12; typedef int TokTblsPad13; typedef int TokTblsPad14; typedef int TokTblsPad15; typedef int TokTblsPad16; typedef int TokTblsPad17; typedef int TokTblsPad18; typedef int TokTblsPad19; typedef int TokTblsPad20; typedef int TokTblsPad21; typedef int TokTblsPad22; typedef int TokTblsPad23; typedef int TokTblsPad24; typedef int TokTblsPad25; typedef int TokTblsPad26; typedef int TokTblsPad27; typedef int TokTblsPad28; typedef int TokTblsPad29; typedef int TokTblsPad30; typedef int TokTblsPad31; typedef int TokTblsPad32; typedef int TokTblsPad33;
struct TOKENDATATBLDESC
{
	int nSize;
	PTTOKENTXT ptTokenStats;
	PTTOKENTXT ptTypeStats;
	PTTOKENTXT ptModeStats;
};
typedef struct TOKENDATATBLDESC TOKENDATATBLDESC;

static PTTOKENTXT sgptArmorTokenStats;
static TOKENDATATBLDESC sgtMonsterTokenDataTblDesc;
static PTTOKENTXT sgptComponentTokenStats;
static TOKENDATATBLDESC sgtObjectTokenDataTblDesc;
static TOKENDATATBLDESC sgtPlayerTokenDataTblDesc;

void __stdcall TokTblsGetFrameData(BYTE *pBase, int nFrame, int nOldFrame, void **ppDataPtr, DWORD *pdwRate, DWORD *pdwField08, DWORD *pdwClass)
{
	PTANIMFRAMEREC ptRec;
	int nLast;
	int i;

	nLast = nFrame >> 8;
	ptRec = (PTANIMFRAMEREC)pBase + nLast;
	*ppDataPtr = ptRec->pDataPtr;
	*pdwRate = ptRec->dwRate;
	*pdwField08 = ptRec->field_08;
	if (nFrame == nOldFrame)
	{
		*pdwClass = ptRec->dwClass;
		return;
	}
	*pdwClass = 0;
	i = (nOldFrame >> 8) + 1;
	for (ptRec = (PTANIMFRAMEREC)pBase + i; i <= nLast; i++, ptRec++)
	{
		if (ptRec->dwClass)
			*pdwClass = ptRec->dwClass;
	}
}

void __stdcall TokTblsGetFrameClass(BYTE *pBase, int nFrame, DWORD *pdwClass)
{
	PTANIMFRAMEREC ptRec;

	ptRec = (PTANIMFRAMEREC)(pBase + (nFrame >> 8) * sizeof(ANIMFRAMEREC));
	*pdwClass = ptRec->dwClass;
}

void __fastcall TokTblsLoadPlrTypeModes(HD2ARCHIVE hArchive)
{
	EXCELCOLDESC tDesc[] =
		{
			{"name", EXCEL_TYPE_STRING, 31, offsetof(TOKENTXT, name), NULL},
			{"token", EXCEL_TYPE_CODE, 0, offsetof(TOKENTXT, token), NULL},
			{"end", EXCEL_TYPE_END, 0, 0, NULL},
	};
	int nTypes;
	int nModes;
	int nTokens;
	PTTOKENTXT ptTypes;
	PTTOKENTXT ptModes;
	PTTOKENTXT ptTokenStats;
	PTTOKENTXT ptModeStats;

	ptTypes = (PTTOKENTXT)DataTblsAllocAndTokenize(hArchive, "plrtype", tDesc, &nTypes, sizeof(TOKENTXT));
	ptModes = (PTTOKENTXT)DataTblsAllocAndTokenize(hArchive, "plrmode", tDesc, &nModes, sizeof(TOKENTXT));
	nTokens = nTypes + nModes;
#line 54
	ptTokenStats = (PTTOKENTXT)D2ALLOCPOOL(NULL, nTokens * sizeof(TOKENTXT));
#line 55
	D2ASSERT(ptTokenStats);
	memcpy(ptTokenStats, ptTypes, nTypes * sizeof(TOKENTXT));
	ptModeStats = ptTokenStats + nTypes;
	memcpy(ptModeStats, ptModes, nModes * sizeof(TOKENTXT));
	DataTblsFreeBlock(ptTypes);
	DataTblsFreeBlock(ptModes);
	sgtPlayerTokenDataTblDesc.nSize = nTokens;
	sgtPlayerTokenDataTblDesc.ptTokenStats = ptTokenStats;
	sgtPlayerTokenDataTblDesc.ptTypeStats = ptTokenStats;
	sgtPlayerTokenDataTblDesc.ptModeStats = ptModeStats;
}

void __fastcall TokTblsLoadMonTypeModes(HD2ARCHIVE hArchive)
{
	EXCELCOLDESC tDesc[] =
		{
			{"name", EXCEL_TYPE_STRING, 31, offsetof(TOKENTXT, name), NULL},
			{"token", EXCEL_TYPE_CODE, 0, offsetof(TOKENTXT, token), NULL},
			{"DT_Dir", EXCEL_TYPE_OPTBYTE, 0, offsetof(TOKENTXT, DT_Dir), NULL},
			{"NU_Dir", EXCEL_TYPE_OPTBYTE, 0, offsetof(TOKENTXT, NU_Dir), NULL},
			{"WL_Dir", EXCEL_TYPE_OPTBYTE, 0, offsetof(TOKENTXT, WL_Dir), NULL},
			{"GH_Dir", EXCEL_TYPE_OPTBYTE, 0, offsetof(TOKENTXT, GH_Dir), NULL},
			{"A1_Dir", EXCEL_TYPE_OPTBYTE, 0, offsetof(TOKENTXT, A1_Dir), NULL},
			{"A2_Dir", EXCEL_TYPE_OPTBYTE, 0, offsetof(TOKENTXT, A2_Dir), NULL},
			{"BL_Dir", EXCEL_TYPE_OPTBYTE, 0, offsetof(TOKENTXT, BL_Dir), NULL},
			{"SC_Dir", EXCEL_TYPE_OPTBYTE, 0, offsetof(TOKENTXT, SC_Dir), NULL},
			{"S1_Dir", EXCEL_TYPE_OPTBYTE, 0, offsetof(TOKENTXT, S1_Dir), NULL},
			{"S2_Dir", EXCEL_TYPE_OPTBYTE, 0, offsetof(TOKENTXT, S2_Dir), NULL},
			{"S3_Dir", EXCEL_TYPE_OPTBYTE, 0, offsetof(TOKENTXT, S3_Dir), NULL},
			{"S4_Dir", EXCEL_TYPE_OPTBYTE, 0, offsetof(TOKENTXT, S4_Dir), NULL},
			{"DD_Dir", EXCEL_TYPE_OPTBYTE, 0, offsetof(TOKENTXT, DD_Dir), NULL},
			{"KB_Dir", EXCEL_TYPE_OPTBYTE, 0, offsetof(TOKENTXT, KB_Dir), NULL},
			{"SQ_Dir", EXCEL_TYPE_OPTBYTE, 0, offsetof(TOKENTXT, SQ_Dir), NULL},
			{"RN_Dir", EXCEL_TYPE_OPTBYTE, 0, offsetof(TOKENTXT, RN_Dir), NULL},
			{"end", EXCEL_TYPE_END, 0, 0, NULL},
	};
	int nTypes;
	int nModes;
	int nTokens;
	PTTOKENTXT ptTypes;
	PTTOKENTXT ptModes;
	PTTOKENTXT ptTokenStats;
	PTTOKENTXT ptModeStats;

	ptTypes = (PTTOKENTXT)DataTblsAllocAndTokenize(hArchive, "montype", tDesc, &nTypes, sizeof(TOKENTXT));
	ptModes = (PTTOKENTXT)DataTblsAllocAndTokenize(hArchive, "monmode", tDesc, &nModes, sizeof(TOKENTXT));
	nTokens = nTypes + nModes;
#line 119
	ptTokenStats = (PTTOKENTXT)D2ALLOCPOOL(NULL, nTokens * sizeof(TOKENTXT));
#line 120
	D2ASSERT(ptTokenStats);
	memcpy(ptTokenStats, ptTypes, nTypes * sizeof(TOKENTXT));
	ptModeStats = ptTokenStats + nTypes;
	memcpy(ptModeStats, ptModes, nModes * sizeof(TOKENTXT));
	DataTblsFreeBlock(ptTypes);
	DataTblsFreeBlock(ptModes);
	sgtMonsterTokenDataTblDesc.nSize = nTokens;
	sgtMonsterTokenDataTblDesc.ptTokenStats = ptTokenStats;
	sgtMonsterTokenDataTblDesc.ptTypeStats = ptTokenStats;
	sgtMonsterTokenDataTblDesc.ptModeStats = ptModeStats;
}

void __fastcall TokTblsLoadObjTypeModes(HD2ARCHIVE hArchive)
{
	EXCELCOLDESC tDesc[] =
		{
			{"name", EXCEL_TYPE_STRING, 31, offsetof(TOKENTXT, name), NULL},
			{"token", EXCEL_TYPE_CODE, 0, offsetof(TOKENTXT, token), NULL},
			{"end", EXCEL_TYPE_END, 0, 0, NULL},
	};
	int nTypes;
	int nModes;
	int nTokens;
	PTTOKENTXT ptTypes;
	PTTOKENTXT ptModes;
	PTTOKENTXT ptTokenStats;
	PTTOKENTXT ptModeStats;

	ptTypes = (PTTOKENTXT)DataTblsAllocAndTokenize(hArchive, "objtype", tDesc, &nTypes, sizeof(TOKENTXT));
	ptModes = (PTTOKENTXT)DataTblsAllocAndTokenize(hArchive, "objmode", tDesc, &nModes, sizeof(TOKENTXT));
	nTokens = nTypes + nModes;
#line 168
	ptTokenStats = (PTTOKENTXT)D2ALLOCPOOL(NULL, nTokens * sizeof(TOKENTXT));
#line 169
	D2ASSERT(ptTokenStats);
	memcpy(ptTokenStats, ptTypes, nTypes * sizeof(TOKENTXT));
	ptModeStats = ptTokenStats + nTypes;
	memcpy(ptModeStats, ptModes, nModes * sizeof(TOKENTXT));
	DataTblsFreeBlock(ptTypes);
	DataTblsFreeBlock(ptModes);
	sgtObjectTokenDataTblDesc.nSize = nTokens;
	sgtObjectTokenDataTblDesc.ptTokenStats = ptTokenStats;
	sgtObjectTokenDataTblDesc.ptTypeStats = ptTokenStats;
	sgtObjectTokenDataTblDesc.ptModeStats = ptModeStats;
}

PTTOKENTXT __fastcall TokTblsLoadComposit(HD2ARCHIVE hArchive)
{
	EXCELCOLDESC tDesc[] =
		{
			{"name", EXCEL_TYPE_STRING, 31, offsetof(TOKENTXT, name), NULL},
			{"token", EXCEL_TYPE_CODE, 0, offsetof(TOKENTXT, token), NULL},
			{"end", EXCEL_TYPE_END, 0, 0, NULL},
	};

	sgptComponentTokenStats = (PTTOKENTXT)DataTblsAllocAndTokenize(hArchive, "composit", tDesc, NULL, sizeof(TOKENTXT));
	return sgptComponentTokenStats;
}

PTTOKENTXT __fastcall TokTblsLoadArmType(HD2ARCHIVE hArchive)
{
	EXCELCOLDESC tDesc[] =
		{
			{"name", EXCEL_TYPE_STRING, 31, offsetof(TOKENTXT, name), NULL},
			{"token", EXCEL_TYPE_CODE, 0, offsetof(TOKENTXT, token), NULL},
			{"end", EXCEL_TYPE_END, 0, 0, NULL},
	};

	sgptArmorTokenStats = (PTTOKENTXT)DataTblsAllocAndTokenize(hArchive, "armtype", tDesc, NULL, sizeof(TOKENTXT));
	return sgptArmorTokenStats;
}

void __fastcall TokTblsFree(void)
{
	if (sgtPlayerTokenDataTblDesc.ptTokenStats)
	{
#line 234
		D2FREEPOOL(NULL, sgtPlayerTokenDataTblDesc.ptTokenStats);
	}
	sgtPlayerTokenDataTblDesc.ptTokenStats = NULL;
	if (sgtMonsterTokenDataTblDesc.ptTokenStats)
	{
#line 239
		D2FREEPOOL(NULL, sgtMonsterTokenDataTblDesc.ptTokenStats);
	}
	sgtMonsterTokenDataTblDesc.ptTokenStats = NULL;
	if (sgtObjectTokenDataTblDesc.ptTokenStats)
	{
#line 244
		D2FREEPOOL(NULL, sgtObjectTokenDataTblDesc.ptTokenStats);
	}
	sgtObjectTokenDataTblDesc.ptTokenStats = NULL;
	if (sgptComponentTokenStats)
		DataTblsFreeBlock(sgptComponentTokenStats);
	sgptComponentTokenStats = NULL;
	if (sgptArmorTokenStats)
		DataTblsFreeBlock(sgptArmorTokenStats);
	sgptArmorTokenStats = NULL;
}

TOKENDATATBLDESC *__fastcall TokTblsGetPlayerDesc(void)
{
	return &sgtPlayerTokenDataTblDesc;
}

TOKENDATATBLDESC *__fastcall TokTblsGetMonsterDesc(void)
{
	return &sgtMonsterTokenDataTblDesc;
}

TOKENDATATBLDESC *__fastcall TokTblsGetObjectDesc(void)
{
	return &sgtObjectTokenDataTblDesc;
}

PTTOKENTXT __stdcall TokTblsGetPlayerToken(DWORD nIndex, int nType)
{
	if (nIndex < (DWORD)sgtPlayerTokenDataTblDesc.nSize)
	{
#line 290
		D2ASSERT(sgtPlayerTokenDataTblDesc.ptTokenStats);
		switch (nType)
		{
		case 0:
#line 293
			D2ASSERT((sgtPlayerTokenDataTblDesc.ptTypeStats + nIndex));
			return sgtPlayerTokenDataTblDesc.ptTypeStats + nIndex;
		case 1:
#line 296
			D2ASSERT((sgtPlayerTokenDataTblDesc.ptModeStats + nIndex));
			return sgtPlayerTokenDataTblDesc.ptModeStats + nIndex;
		}
	}
	return NULL;
}

PTTOKENTXT __stdcall TokTblsGetMonsterToken(DWORD nIndex, int nType)
{
	if (nIndex < (DWORD)sgtMonsterTokenDataTblDesc.nSize)
	{
		switch (nType)
		{
		case 0:
#line 312
			D2ASSERT((sgtMonsterTokenDataTblDesc.ptTypeStats + nIndex));
			return sgtMonsterTokenDataTblDesc.ptTypeStats + nIndex;
		case 1:
#line 315
			D2ASSERT((sgtMonsterTokenDataTblDesc.ptModeStats + nIndex));
			return sgtMonsterTokenDataTblDesc.ptModeStats + nIndex;
		}
	}
	return NULL;
}

PTTOKENTXT __stdcall TokTblsGetObjectToken(DWORD nIndex, int nType)
{
	if (nIndex < (DWORD)sgtObjectTokenDataTblDesc.nSize)
	{
		switch (nType)
		{
		case 0:
#line 331
			D2ASSERT((sgtObjectTokenDataTblDesc.ptTypeStats + nIndex));
			return sgtObjectTokenDataTblDesc.ptTypeStats + nIndex;
		case 1:
#line 334
			D2ASSERT((sgtObjectTokenDataTblDesc.ptModeStats + nIndex));
			return sgtObjectTokenDataTblDesc.ptModeStats + nIndex;
		}
	}
	return NULL;
}

PTTOKENTXT __stdcall TokTblsGetComponent(int eComponent)
{
#line 345
	D2ASSERT((sgptComponentTokenStats + eComponent));
	return sgptComponentTokenStats + eComponent;
}

PTTOKENTXT __stdcall TokTblsGetArmor(int nIndex)
{
#line 354
	D2ASSERT((sgptArmorTokenStats + nIndex));
	return sgptArmorTokenStats + nIndex;
}

void __fastcall TokTblsLoadNothing(HD2ARCHIVE hArchive)
{
}

void __fastcall TokTblsFreeNothing(void)
{
}
