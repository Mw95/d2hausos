#define D2_THIS_FILE "C:\\projects\\D2\\head\\Diablo2\\Source\\D2Common\\DATATBLS\\TokTbls.cpp"
#include "../D2Common.h"
#include "Macros.h"
#include "DataTbls.h"
#include <stddef.h>

static PTTOKENTXT sgptArmorTokenStats;
static TOKENDATATBLDESC sgtMonsterTokenDataTblDesc;
static PTTOKENTXT sgptComponentTokenStats;
static TOKENDATATBLDESC sgtObjectTokenDataTblDesc;
static TOKENDATATBLDESC sgtPlayerTokenDataTblDesc;

void __stdcall TokTblsGetFrameData(PTMONSEQTXT ptFrames, int nFrame, int nOldFrame, DWORD *pdwMode, DWORD *pdwFrame, DWORD *pdwDirection, DWORD *pdwEvent)
{
	PTMONSEQTXT ptRec;
	int nLast;
	int i;

	if (ptFrames == NULL)
	{
		*pdwMode = 0;
		*pdwFrame = 0;
		*pdwDirection = 0;
		*pdwEvent = 0;
		return;
	}
	nLast = nFrame >> 8;
	ptRec = &ptFrames[nLast];
	*pdwMode = ptRec->mode;
	*pdwFrame = ptRec->frame;
	*pdwDirection = ptRec->dir;
	if (nFrame == nOldFrame)
	{
		*pdwEvent = ptRec->event;
		return;
	}
	*pdwEvent = 0;
	i = (nOldFrame >> 8) + 1;
	for (ptRec = &ptFrames[i]; i <= nLast; i++, ptRec++)
	{
		if (ptRec->event)
			*pdwEvent = ptRec->event;
	}
}

void __stdcall TokTblsGetFrameClass(PTMONSEQTXT ptFrames, int nFrame, DWORD *pdwClass)
{

	if (ptFrames == NULL)
	{
		*pdwClass = 0;
		return;
	}
	*pdwClass = ptFrames[nFrame >> 8].event;
}

void __fastcall TokTblsLoadPlrTypeModes(HD2ARCHIVE hArchive)
{
	EXCELFIELD tDesc[] =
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
#line 55
	ptTokenStats = (PTTOKENTXT)D2ALLOCPOOL(NULL, nTokens * sizeof(TOKENTXT));
#line 56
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
	EXCELFIELD tDesc[] =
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
	int nModes;
	PTTOKENTXT ptModes;

	ptModes = (PTTOKENTXT)DataTblsAllocAndTokenize(hArchive, "monmode", tDesc, &nModes, sizeof(TOKENTXT));
	sgtMonsterTokenDataTblDesc.nSize = nModes;
	sgtMonsterTokenDataTblDesc.ptTokenStats = ptModes;
	sgtMonsterTokenDataTblDesc.ptTypeStats = ptModes;
	sgtMonsterTokenDataTblDesc.ptModeStats = ptModes;
}

void __fastcall TokTblsLoadObjTypeModes(HD2ARCHIVE hArchive)
{
	EXCELFIELD tDesc[] =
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
#line 148
	ptTokenStats = (PTTOKENTXT)D2ALLOCPOOL(NULL, nTokens * sizeof(TOKENTXT));
#line 149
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
	EXCELFIELD tDesc[] =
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
	EXCELFIELD tDesc[] =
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
#line 214
		D2FREEPOOL(NULL, sgtPlayerTokenDataTblDesc.ptTokenStats);
	}
	sgtPlayerTokenDataTblDesc.ptTokenStats = NULL;
	if (sgtMonsterTokenDataTblDesc.ptTokenStats)
		DataTblsFreeBlock(sgtMonsterTokenDataTblDesc.ptTokenStats);
	sgtMonsterTokenDataTblDesc.ptTokenStats = NULL;
	if (sgtObjectTokenDataTblDesc.ptTokenStats)
	{
#line 226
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
#line 272
		D2ASSERT(sgtPlayerTokenDataTblDesc.ptTokenStats);
		switch (nType)
		{
		case 0:
#line 275
			D2ASSERT((sgtPlayerTokenDataTblDesc.ptTypeStats + nIndex));
			return sgtPlayerTokenDataTblDesc.ptTypeStats + nIndex;
		case 1:
#line 278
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
#line 294
			D2ASSERT((sgtMonsterTokenDataTblDesc.ptTypeStats + nIndex));
			return sgtMonsterTokenDataTblDesc.ptTypeStats + nIndex;
		case 1:
#line 297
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
#line 313
			D2ASSERT((sgtObjectTokenDataTblDesc.ptTypeStats + nIndex));
			return sgtObjectTokenDataTblDesc.ptTypeStats + nIndex;
		case 1:
#line 316
			D2ASSERT((sgtObjectTokenDataTblDesc.ptModeStats + nIndex));
			return sgtObjectTokenDataTblDesc.ptModeStats + nIndex;
		}
	}
	return NULL;
}

PTTOKENTXT __stdcall TokTblsGetComponent(int eComponent)
{
#line 327
	D2ASSERT((sgptComponentTokenStats + eComponent));
	return sgptComponentTokenStats + eComponent;
}

PTTOKENTXT __stdcall TokTblsGetArmor(int nIndex)
{
#line 336
	D2ASSERT((sgptArmorTokenStats + nIndex));
	return sgptArmorTokenStats + nIndex;
}
