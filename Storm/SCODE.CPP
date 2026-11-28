#define D2_THIS_FILE "C:\\D2\\3rdParty\\STORM\\SOURCE\\SCODE.CPP"
#include "Storm.h"
#include "StormTpl.h"

static const char sgcszCodeSlots[] = "DST01";

static const char sgcszCodeFields[] = " WDSTABC01";

static const char sgcszCodeOps[] = "=&|^+-~@";

static const char *const scpszCodeOpNames[8] =
{
	"move ",
	"and  ",
	"or   ",
	"xor  ",
	"add  ",
	"sub  ",
	"not  ",
	"ror  ",
};

static const char sgcszCodeLetters[] = "?wdstabc01";

static const BYTE sgcabCodeOpcodes[8][3][2] =
{
	{ { 139, 0 }, { 137, 0 }, { 199, 0 } },
	{ { 35, 0 }, { 33, 0 }, { 129, 4 } },
	{ { 11, 0 }, { 9, 0 }, { 129, 1 } },
	{ { 51, 0 }, { 49, 0 }, { 129, 6 } },
	{ { 3, 0 }, { 1, 0 }, { 129, 0 } },
	{ { 43, 0 }, { 41, 0 }, { 129, 5 } },
	{ { 247, 2 }, { 247, 2 }, { 247, 2 } },
	{ { 193, 1 }, { 193, 1 }, { 193, 1 } },
};

static const BYTE sgcabCodeRegs[10] =
{
	4, 0, 7, 6, 5, 1, 2, 3, 0, 0,
};

static const BYTE sgcabCodeByteRegs[10][2] =
{
	{ 0, 0 },
	{ 0, 4 },
	{ 0, 0 },
	{ 0, 0 },
	{ 0, 0 },
	{ 1, 5 },
	{ 2, 6 },
	{ 3, 7 },
	{ 0, 0 },
	{ 0, 0 },
};

#define CODEFIELD_W			1
#define CODEFIELD_D			2
#define CODEFIELD_S			3
#define CODEFIELD_T			4
#define CODEFIELD_0			8
#define CODEFIELD_1			9

#define CODEUSE_NONE		0
#define CODEUSE_REGISTER	1
#define CODEUSE_READ		2
#define CODEUSE_POINTER		3
#define CODEUSE_ALLOCATED	4

#define CODEOP_MOVE			0
#define CODEOP_OR			2
#define CODEOP_XOR			3
#define CODEOP_ADD			4
#define CODEOP_NOT			6
#define CODEOP_ROR			7

#define SMEM_ZERO			8

union CODEOPERAND
{
	struct
	{
	BYTE		bField;
	BYTE		bByte;
	BYTE		bIndex;
	BYTE		bPointer;
	};
	DWORD		dwOperand;
};

struct INST : TSLinkedNode<INST>
{
	CODEOPERAND	tDest;
	CODEOPERAND	tSource;
	DWORD		dwOp;
	int			field_14;
};

struct CODEBUFFER
{
	BYTE		*pbBuffer;
	DWORD		dwBytes;
};
struct CODEGEN
{
	CODEBUFFER	tBody;
	TSList<INST, TSGetLink<INST> >	tInstList;
	CODEBUFFER	tEnd;
	virtual BYTE *WriteInst(BYTE *pbOut, INST *ptInst) = 0;
	virtual BYTE *WriteEnd(BYTE *pbOut) = 0;
	void SCodeGenClear();
	int SCodeGenMaxSize(BYTE bField);
	void SCodeGenAddInst(int nSize, CODEOPERAND tDest, CODEOPERAND tSource, CODEOPERAND tOperand, char chOp);
	BOOL SCodeGenerate(const char *pszSpec, const char **ppszError);
	const BYTE *Body() const { return tBody.pbBuffer; }
	DWORD BodyBytes() const { return tBody.dwBytes; }
	const BYTE *End() const { return tEnd.pbBuffer; }
	DWORD EndBytes() const { return tEnd.dwBytes; }
	CODEGEN()
	{
		SMemZero(&tBody, sizeof(CODEBUFFER));
		SMemZero(&tEnd, sizeof(CODEBUFFER));
	}
	~CODEGEN()
	{
		if (tBody.pbBuffer)
		{
#line 152
			SMemFree(tBody.pbBuffer, D2_THIS_FILE, __LINE__, 0);
		}
		if (tEnd.pbBuffer)
		{
#line 153
			SMemFree(tEnd.pbBuffer, D2_THIS_FILE, __LINE__, 0);
		}
		tInstList.DeleteAll();
	}
};
struct CODEEMIT : CODEGEN
{
	virtual BYTE *WriteInst(BYTE *pbOut, INST *ptInst);
	virtual BYTE *WriteEnd(BYTE *pbOut);
};
struct CODEDUMP : CODEGEN
{
	virtual BYTE *WriteInst(BYTE *pbOut, INST *ptInst);
	virtual BYTE *WriteEnd(BYTE *pbOut);
};

#define CODE_OPERAND(tOp, bNumber)	((tOp).bField = (bNumber), (tOp).bByte = 0, (tOp).bIndex = 0, \
									(tOp).bPointer = 0)
#define CODE_SAME(tA, tB)	((tA).dwOperand == (tB).dwOperand)

struct STREAM : TSLinkedNode<STREAM>
{
	DWORD		dwFlags;
	DWORD		dwJumpKey;
	BYTE		*pbEntry;
	BYTE		*pbPrologue;
	DWORD		dwPrologueBytes;
	BYTE		*apbPrologueEntries[4];
	BYTE		*pbTail;
	DWORD		dwTailBytes;
	BYTE		*apbTailEntries[4];
	BYTE		*pbBody;
	DWORD		dwBodyBytes;
	BYTE		*apbEntries[1];
	~STREAM()
	{
		if (pbPrologue)
		{
#line 105
			SMemFree(pbPrologue, D2_THIS_FILE, __LINE__, 0);
		}
		if (pbTail)
		{
#line 106
			SMemFree(pbTail, D2_THIS_FILE, __LINE__, 0);
		}
		if (pbBody)
		{
#line 107
			SMemFree(pbBody, D2_THIS_FILE, __LINE__, 0);
		}
	}
};

struct CStormCrit : CRITICAL_SECTION
{
	CStormCrit() { InitializeCriticalSection(this); }
	~CStormCrit() { DeleteCriticalSection(this); }
	void Enter() { EnterCriticalSection(this); }
	void Leave() { LeaveCriticalSection(this); }
};

static CStormCrit sgtCodeCrit;

static TSList<STREAM, TSGetLink<STREAM> > sgtCodeList;

static CODEOPERAND sgtCodeNone = { 0 };

void CODEGEN::SCodeGenClear()
{
	tInstList.DeleteAll();
}

static __inline BOOL SCodeFieldRead(const char *pch, BYTE bField, BOOL fStep)
{
	char chField = sgcszCodeFields[bField];

	for (;;)
		if (!*pch || (*pch == ' ' && fStep))
			return FALSE;
		else if (*pch == chField && pch[1] != '=')
			return TRUE;
		else
			pch++;
}

BOOL CODEGEN::SCodeGenerate(const char *pszSpec, const char **ppszError)
{
	CODEGEN *ptGen = this;
	int anFields[10];
	int nField;
	BOOL fSeen;
	BOOL fRead;
	BOOL fWrittenBefore;
	BOOL fWritten;
	const char *pch;
	BYTE abSlotRegs[5];
	BYTE *pbSlot;
	BYTE bField;
	BYTE bOwner;
	CODEOPERAND tDest;
	CODEOPERAND tSource;
	CODEOPERAND tOperand;
	CODEOPERAND tStep;
	CODEOPERAND tLoad;
	CODEOPERAND tAdd;
	CODEOPERAND *ptOperand;
	char chOp;
	int nSize;
	BOOL fBlank;
	BOOL fMore;
	int nPass;
	int nSide;
	int nSlot;
	int nForm;
	int nUse;
	BOOL fReused;
	BYTE bReg;
	BYTE bRead;
	int nOperand;
	int nS;
	int nT;
	int nD;
	INST *ptInst;
	INST *ptNext;
	INST *ptPrev;
	BOOL fDrop;
	INST *ptNew;
	BOOL fMove;
	BOOL fNot;
	BOOL fOnes;
	CODEOPERAND *ptX;
	CODEOPERAND *ptY;
	BYTE bX;
	int nPlace;
	int nFirst;
	int anRead[10];
	BYTE *pbOut;

	if (ppszError)
		*ppszError = NULL;
	VALIDATEBEGIN;
	VALIDATE(pszSpec);
	VALIDATEEND;
	if (SStrLen(pszSpec) < 3)
	{
		if (ppszError)
			*ppszError = pszSpec;
		ptGen->SCodeGenClear();
		return FALSE;
	}

	for (nField = 1; nField < 10; nField++)
	{
		fSeen = FALSE;
		fRead = FALSE;
		fWrittenBefore = FALSE;
		fWritten = FALSE;
		pch = pszSpec;
		while (*pch)
		{
			if (*pch == sgcszCodeFields[nField])
			{
				if (pch[1] == '=' || (pch[1] && SStrChr("1234", pch[1]) && pch[2] == '='))
				{
					fSeen = TRUE;
					fWritten = TRUE;
				}
				else
				{
					fSeen = TRUE;
					if (!fWrittenBefore)
						fRead = TRUE;
				}
			}
			if (*pch == ' ')
			{
				fWrittenBefore = fWritten;
				fWritten = FALSE;
			}
			pch++;
		}
		switch (nField)
		{
		case 1:
			anFields[nField] = CODEUSE_REGISTER;
			break;
		case 2:
		case 3:
		case 4:
			anFields[nField] = fSeen ? CODEUSE_POINTER : CODEUSE_NONE;
			break;
		case 8:
		case 9:
			anFields[nField] = CODEUSE_READ;
			break;
		default:
			anFields[nField] = fSeen ? (fRead ? CODEUSE_READ : CODEUSE_REGISTER) : CODEUSE_NONE;
			break;
		}
	}
	ptGen->SCodeGenClear();

	abSlotRegs[0] = 0;
	abSlotRegs[1] = 0;
	abSlotRegs[2] = 0;
	abSlotRegs[3] = 0;
	abSlotRegs[4] = 0;
	pch = pszSpec;
	CODE_OPERAND(tDest, 0);
	CODE_OPERAND(tSource, 0);
	chOp = 0;
	nSize = 4;
	do
	{
		if (*pch && (pch == pszSpec || pch[-1] == ' ') && SStrChr("124", *pch))
			nSize = *pch - '0';
		else if (*pch && SStrChr("&|^+-", *pch))
			chOp = *pch;
		else if (!*pch || *pch == ' ' || SStrChr("WSDTABC01", *pch))
		{
			if (*pch && *pch != ' ')
				fBlank = FALSE;
			else
				fBlank = TRUE;
			CODE_OPERAND(tOperand, 0);
			if (!fBlank)
			{
				tOperand.bField = (BYTE)(SStrChr(sgcszCodeFields, *pch) - sgcszCodeFields);
				tOperand.bPointer = anFields[tOperand.bField] == CODEUSE_POINTER;
				do
				{
					fMore = FALSE;
					if (pch[1] && SStrChr("WABC", pch[1]))
					{
						tOperand.bIndex = (BYTE)(SStrChr(sgcszCodeFields, pch[1]) - sgcszCodeFields);
						pch++;
						fMore = TRUE;
					}
					if (pch[1] && SStrChr("1234", pch[1]))
					{
						tOperand.bByte = (BYTE)(pch[1] - '0');
						pch++;
						fMore = TRUE;
					}
					if (fMore && (tOperand.bField == CODEFIELD_0 || tOperand.bField == CODEFIELD_1))
						{ if (ppszError) *ppszError = pch; ptGen->SCodeGenClear(); return FALSE; }
				}
				while (fMore);
			}
			if (!tDest.bField)
			{
				if (pch[1] == '=')
				{
					if (tOperand.bField == CODEFIELD_0 || tOperand.bField == CODEFIELD_1)
						{ if (ppszError) *ppszError = pch; ptGen->SCodeGenClear(); return FALSE; }
					else
					{
						pch++;
						tDest = tOperand;
						tSource.dwOperand = 0;
						chOp = 0;
					}
				}
				else
				{
					if (!fBlank)
					{
						pch++;
						{ if (ppszError) *ppszError = pch; ptGen->SCodeGenClear(); return FALSE; }
					}
				}
			}
			else if (!tSource.bField)
			{
				chOp = 0;
				tSource = tOperand;
			}
			else
			{
				if (!fBlank || anFields[tDest.bField] == CODEUSE_POINTER)
				{
					for (nPass = 0; nPass <= 1; nPass++)
					{
						for (nSlot = 0; nSlot <= 3; nSlot++)
						{
							ptOperand = nPass ? &tOperand : &tSource;
							pbSlot = &abSlotRegs[nSlot];
							switch (nSlot)
							{
							case 0:
								nForm = CODEFIELD_D;
								nUse = CODEUSE_POINTER;
								break;
							case 1:
								nForm = CODEFIELD_S;
								nUse = CODEUSE_POINTER;
								break;
							case 2:
								nForm = CODEFIELD_T;
								nUse = CODEUSE_POINTER;
								break;
							case 3:
								nForm = CODEFIELD_0;
								nUse = CODEUSE_READ;
								break;
							case 4:
								nForm = CODEFIELD_1;
								nUse = CODEUSE_READ;
								break;
							default:
								__assume(0);
							}
							if (ptOperand->bField == nForm && anFields[nForm] == nUse &&
								(nSlot == 0 || nSlot == 1 || nSlot == 2 || !chOp || !SStrChr("&|^+-", chOp)))
							{
								if (*pbSlot && !ptOperand->bIndex)
								{
									ptOperand->bField = *pbSlot;
									ptOperand->bPointer = 0;
								}
								else
								{
									fReused = SCodeFieldRead(pch + 1, (BYTE)nForm, FALSE) && !ptOperand->bIndex;
									bReg = 0;
									if (fReused || tSource.bField == CODEFIELD_W)
									{
										for (bField = 9; bField >= 1; bField--)
										{
											if (bField != CODEFIELD_W && (anFields[bField] == CODEUSE_NONE ||
												(anFields[bField] == CODEUSE_REGISTER &&
												!SStrChr(pch, sgcszCodeFields[bField]))))
											{
												bReg = bField;
												break;
											}
										}
										if (!bReg)
										{
											for (bField = 9; bField >= 1; bField--)
											{
												if (anFields[bField] == CODEUSE_ALLOCATED)
												{
													bOwner = 0;
													for (nOperand = 0; nOperand < 5; nOperand++)
														if (abSlotRegs[nOperand] == bField)
															bOwner = (BYTE)(SStrChr(sgcszCodeFields,
																sgcszCodeSlots[nOperand]) - sgcszCodeFields);
													if (bOwner)
														bReg = SCodeFieldRead(pch, bOwner, FALSE) ? 0 : bField;
												}
											}
										}
									}
									if (!bReg)
									{
										if (tDest.bField && !tDest.bIndex && !tDest.bByte && !tDest.bPointer &&
											anFields[tDest.bField] == CODEUSE_REGISTER &&
											tSource.bField != tDest.bField &&
											!SCodeFieldRead(pch, tDest.bField, TRUE))
											bReg = tDest.bField;
										else if (tSource.bField != CODEFIELD_W)
											bReg = CODEFIELD_W;
										else
											{ if (ppszError) *ppszError = pch; ptGen->SCodeGenClear(); return FALSE; }
									}
									CODE_OPERAND(tLoad, bReg);
									ptGen->SCodeGenAddInst(nSize, tLoad, *ptOperand, sgtCodeNone, 0);
									if (fReused && bReg != CODEFIELD_W)
									{
										*pbSlot = bReg;
										anFields[*pbSlot] = CODEUSE_ALLOCATED;
									}
									*ptOperand = tLoad;
								}
							}
						}
					}
				}
				CODE_OPERAND(tStep, CODEFIELD_W);
				if (fBlank)
				{
					tStep = tDest;
					tDest.dwOperand = 0;
				}
				else
				{
			if (!SCodeFieldRead(pch + 1, tDest.bField, TRUE) && anFields[tDest.bField] != CODEUSE_POINTER &&
						!tDest.bIndex && !tDest.bPointer)
						tStep = tDest;
					else if (tSource.bField == CODEFIELD_W && !tSource.bIndex && !tSource.bPointer)
						tStep = tSource;
					else if (tOperand.bField == CODEFIELD_W && !tOperand.bIndex && !tOperand.bPointer)
						tStep = tOperand;
					else
					{
						for (nSide = 0; nSide <= 1; nSide++)
						{
							ptOperand = nSide ? &tOperand : &tSource;
							if (!(ptOperand->bIndex || ptOperand->bPointer) &&
								(anFields[ptOperand->bField] == CODEUSE_REGISTER ||
								anFields[ptOperand->bField] == CODEUSE_ALLOCATED))
							{
								bRead = ptOperand->bField;
								if (anFields[ptOperand->bField] == CODEUSE_ALLOCATED)
								{
									for (nOperand = 0; nOperand < 5; nOperand++)
										if (abSlotRegs[nOperand] == ptOperand->bField)
											bRead = (BYTE)(SStrChr(sgcszCodeFields, sgcszCodeSlots[nOperand]) -
												sgcszCodeFields);
								}
						if (!SCodeFieldRead(pch + 1, bRead, FALSE))
									tStep = *ptOperand;
							}
						}
					}
				}
				if (fBlank)
				{
					if (tStep.bField != tSource.bField || tStep.bByte != tSource.bByte)
						ptGen->SCodeGenAddInst(nSize, tStep, tSource, sgtCodeNone, 0);
				}
				else
					ptGen->SCodeGenAddInst(nSize, tStep, tSource, tOperand, chOp);
				if (fBlank)
					tSource.dwOperand = 0;
				else
					tSource = tStep;
				chOp = 0;
			}
		}
		else
			{ if (ppszError) *ppszError = pch; ptGen->SCodeGenClear(); return FALSE; }
	}
	while (*pch++);

	if (!ptGen->tInstList.Head())
		return FALSE;

	nS = ptGen->SCodeGenMaxSize(CODEFIELD_S);
	nT = ptGen->SCodeGenMaxSize(CODEFIELD_T);
	nD = ptGen->SCodeGenMaxSize(CODEFIELD_D);
	CODE_OPERAND(tAdd, 0);
	if (nS)
	{
		tAdd.bField = CODEFIELD_S;
		ptGen->SCodeGenAddInst(nS, tAdd, sgtCodeNone, sgtCodeNone, '+');
	}
	if (nT)
	{
		tAdd.bField = CODEFIELD_T;
		ptGen->SCodeGenAddInst(nT, tAdd, sgtCodeNone, sgtCodeNone, '+');
	}
	if (nD)
	{
		tAdd.bField = CODEFIELD_D;
		ptGen->SCodeGenAddInst(nD, tAdd, sgtCodeNone, sgtCodeNone, '+');
	}

	{
	STORM_ITERATE(INST, ptGen->tInstList, ptRotate)
	{
		for (nOperand = 0; nOperand <= 1; nOperand++)
		{
			if (nOperand)
			{
				ptX = &ptRotate->tDest;
				ptY = &ptRotate->tSource;
			}
			else
			{
				ptX = &ptRotate->tSource;
				ptY = &ptRotate->tDest;
			}
			if (ptX->bByte > 2)
			{
			if (ptX->bField == ptY->bIndex || (ptX->bField == ptY->bField && ptY->bByte <= 2))
			{
				if (ppszError)
					*ppszError = pszSpec + SStrLen(pszSpec);
				ptGen->SCodeGenClear();
				return FALSE;
			}
			CODEOPERAND tReg;

			CODE_OPERAND(tReg, ptX->bField);
			for (nPlace = 0; nPlace <= 1; nPlace++)
			{
				ptNew = ptGen->tInstList.NewNode(0, 0, 0);
				ptNew->tDest = tReg;
				ptNew->tSource = sgtCodeNone;
				ptNew->dwOp = CODEOP_ROR;
				ptNew->field_14 = 4;
				ptGen->tInstList.LinkNode(ptNew, nPlace ? LINK_AFTER : LINK_BEFORE, ptRotate);
			}
			bX = ptX->bField;
			ptX->bByte -= 2;
			if (ptY->bField == bX)
				ptY->bByte -= 2;
			}
		}
	}
	}

	{
	STORM_ITERATE(INST, ptGen->tInstList, ptFirst)
	{
		if (ptFirst->dwOp != CODEOP_ROR)
			continue;
		nFirst = StormMax((INT_PTR)ptFirst->m_link.m_next, 0);
		for (ptNext = (INST *)nFirst; (INT_PTR)ptNext > 0; ptNext = ptGen->tInstList.LinkNext(ptNext))
		{
			if (ptNext->dwOp == CODEOP_ROR && ptNext->tDest.bField == ptFirst->tDest.bField)
			{
				ptGen->tInstList.DeleteElement(ptNext);
				ptGen->tInstList.DeleteElement(ptFirst);
				ptFirst = ptGen->tInstList.Head();
				break;
			}
			bX = ptFirst->tDest.bField;
			if (ptNext->tDest.bField == bX || ptNext->tSource.bField == bX ||
				ptNext->tDest.bIndex == bX || ptNext->tSource.bIndex == bX)
				break;
		}
	}
	}

	{
	STORM_ITERATE(INST, ptGen->tInstList, ptConst)
	{
		fDrop = FALSE;
		fMove = FALSE;
		fOnes = FALSE;
		fNot = FALSE;
		if (ptConst->tSource.bField == CODEFIELD_0)
		{
			switch (ptConst->dwOp)
			{
			case 0:
				fMove = TRUE;
				break;
			case 1:
				fMove = TRUE;
				break;
			case 2:
				fDrop = TRUE;
				break;
			case 3:
				fDrop = TRUE;
				break;
			case 4:
				fDrop = TRUE;
				break;
			case 5:
				fDrop = TRUE;
				break;
			}
		}
		else if (ptConst->tSource.bField == CODEFIELD_1)
		{
			switch (ptConst->dwOp)
			{
			case 0:
				fDrop = TRUE;
				break;
			case 2:
				fOnes = TRUE;
				break;
			case 3:
				fNot = TRUE;
				break;
			}
		}
		if (fMove || fOnes)
		{
			CODEOPERAND tConst;

			ptConst->dwOp = CODEOP_MOVE;
			CODE_OPERAND(tConst, fOnes ? CODEFIELD_1 : CODEFIELD_0);
			ptConst->tSource = tConst;
		}
		else if (fNot)
		{
			ptConst->dwOp = CODEOP_NOT;
			ptConst->tSource = sgtCodeNone;
		}
		if (fDrop)
			STORM_ITERATE_DELETE
	}
	}

	ptPrev = ptGen->tInstList.Head();
	for (ptInst = ptPrev->m_link.Next(); ptInst; ptInst = ptInst->m_link.Next())
	{
		if ((ptInst->tSource.bField && ptInst->tSource.bField == ptPrev->tDest.bField) ||
			(ptInst->tSource.bIndex && ptInst->tSource.bIndex == ptPrev->tDest.bField) ||
			(ptInst->tDest.bField && ptInst->tDest.bField == ptPrev->tDest.bField &&
			ptInst->dwOp != CODEOP_MOVE))
		{
			int anWritten[10];

			SMemZero(anWritten, sizeof(anWritten));
			SMemZero(anRead, sizeof(anRead));
			for (ptNext = ptInst; (INT_PTR)ptNext > 0;
				ptNext = ptGen->tInstList.LinkNext(ptNext))
			{
				if ((DWORD)ptNext > (DWORD)ptInst &&
					!(ptNext->tSource.bField && anWritten[ptNext->tSource.bField]) &&
					!(ptNext->tSource.bIndex && anWritten[ptNext->tSource.bIndex]) &&
					(!ptNext->tDest.bField ||
					(!anWritten[ptNext->tDest.bField] && !anRead[ptNext->tDest.bField])))
				{
					ptGen->tInstList.LinkNode(ptNext, LINK_BEFORE, ptInst);
					break;
				}
				anWritten[ptNext->tDest.bField] = TRUE;
				anRead[ptNext->tSource.bField] = TRUE;
				anRead[ptNext->tSource.bIndex] = TRUE;
			}
		}
		ptPrev = ptInst;
	}

	if (!ptGen->tBody.pbBuffer)
	{
#line 669
		ptGen->tBody.pbBuffer = (BYTE *)SMemAlloc(1024, D2_THIS_FILE, __LINE__, 0);
	}
	if (!ptGen->tEnd.pbBuffer)
	{
#line 671
		ptGen->tEnd.pbBuffer = (BYTE *)SMemAlloc(1024, D2_THIS_FILE, __LINE__, 0);
	}
	pbOut = ptGen->tBody.pbBuffer;
	{
	STORM_ITERATE(INST, ptGen->tInstList, ptWrite)
		pbOut = ptGen->WriteInst(pbOut, ptWrite);
	}

	ptGen->tBody.dwBytes = (DWORD)(pbOut - ptGen->Body());
	ptGen->tEnd.dwBytes = (DWORD)(ptGen->WriteEnd(ptGen->tEnd.pbBuffer) -
		ptGen->tEnd.pbBuffer);
	ptGen->SCodeGenClear();
	return TRUE;

}

int CODEGEN::SCodeGenMaxSize(BYTE bField)
{
	CODEGEN *ptGen = this;
	int nMax;

	nMax = 0;
	STORM_ITERATE(INST, ptGen->tInstList, ptInst)
	{
		if ((ptInst->tDest.bField == bField && !ptInst->tDest.bIndex &&
			ptInst->tDest.bPointer) ||
			(ptInst->tSource.bField == bField && !ptInst->tSource.bIndex &&
			ptInst->tSource.bPointer))
		{
			if (ptInst->field_14 > nMax)
				nMax = ptInst->field_14;
		}
	}
	return nMax;
}

void CODEGEN::SCodeGenAddInst(int nSize, CODEOPERAND tDest, CODEOPERAND tSource,
	CODEOPERAND tOperand, char chOp)
{
	CODEGEN *ptGen = this;
	BYTE bDestByte;
	BYTE bOperandByte;
	BYTE bSourceByte;
	CODEOPERAND tSwap;
	CODEOPERAND tZero;
	INST *ptInst;

	bDestByte = tDest.bByte;
	bOperandByte = tOperand.bByte;
	bSourceByte = tSource.bByte;
	if (bDestByte || bSourceByte || bOperandByte)
		nSize = 1;
	if (nSize == 1)
	{
		if (!bDestByte && !tDest.bIndex && !tDest.bPointer)
		{
			if (tDest.bField == tSource.bField && bSourceByte)
				tDest.bByte = bSourceByte;
			else if (tDest.bField == tOperand.bField && bOperandByte)
				tDest.bByte = bOperandByte;
			else
				tDest.bByte = 1;
		}
		if (!bSourceByte && !tSource.bIndex && !tSource.bPointer)
			tSource.bByte = 1;
		if (tOperand.bField && !bOperandByte && !tOperand.bIndex && !tOperand.bPointer)
			tOperand.bByte = 1;
	}
	if ((tOperand.bField && chOp && (CODE_SAME(tDest, tOperand) && !CODE_SAME(tDest, tSource))) ||
		((tSource.bField == CODEFIELD_0 || tSource.bField == CODEFIELD_1) &&
		tOperand.bField != CODEFIELD_0 && tOperand.bField != CODEFIELD_1))
	{
		tSwap = tSource;
		tSource = tOperand;
		tOperand = tSwap;
	}
	if (tOperand.bField && chOp && !CODE_SAME(tDest, tSource) && !CODE_SAME(tDest, tOperand))
	{
		CODE_OPERAND(tZero, 0);
		ptGen->SCodeGenAddInst(nSize, tDest, tSource, tZero, 0);
		tSource = tDest;
	}
	ptInst = ptGen->tInstList.NewNode(LINK_BEFORE, 0, 0);
	ptInst->tDest = tDest;
	ptInst->tSource = tOperand.bField ? tOperand : tSource;
	ptInst->dwOp = chOp ? (DWORD)(SStrChr(sgcszCodeOps, chOp) - sgcszCodeOps) : CODEOP_MOVE;
	ptInst->field_14 = nSize;
}

BYTE * CODEDUMP::WriteInst(BYTE *pbOut, INST *ptInst)
{
	CODEGEN *ptGen = this;
	int nOperand;
	CODEOPERAND *ptOperand;

	if (ptInst->dwOp == CODEOP_ADD && !ptInst->tSource.bField)
	{
		wsprintfA((char *)pbOut, "inc  %c,%u\n", sgcszCodeLetters[ptInst->tDest.bField], ptInst->field_14);
		return pbOut + SStrLen((char *)pbOut);
	}
	pbOut += SStrCopy((char *)pbOut, scpszCodeOpNames[ptInst->dwOp], 2147483647);
	for (nOperand = 1; nOperand >= 0; nOperand--)
	{
		ptOperand = nOperand ? &ptInst->tDest : &ptInst->tSource;
		if (!ptOperand->bField)
			continue;
		if (!nOperand)
			*pbOut++ = ',';
		if (ptOperand->bPointer || ptOperand->bIndex)
			*pbOut++ = '[';
		if (ptOperand->bField == CODEFIELD_1)
		{
			switch (ptInst->field_14)
			{
			case 1:
				pbOut += SStrCopy((char *)pbOut, "0FFh", 2147483647);
				break;
			case 2:
				pbOut += SStrCopy((char *)pbOut, "0FFFFh", 2147483647);
				break;
			case 4:
				pbOut += SStrCopy((char *)pbOut, "0FFFFFFFFh", 2147483647);
				break;
			}
		}
		else
			*pbOut++ = sgcszCodeLetters[ptOperand->bField];
		if (ptInst->field_14 < 4 && !ptOperand->bPointer && !ptOperand->bIndex)
		{
			if (ptInst->field_14 == 2)
				*pbOut = 'x';
			else
				*pbOut = ptOperand->bByte == 1 ? 'l' : 'h';
			pbOut++;
		}
		if (ptOperand->bIndex)
		{
			*pbOut++ = '+';
			*pbOut++ = sgcszCodeLetters[ptOperand->bIndex];
		}
		if (ptOperand->bPointer || ptOperand->bIndex)
			*pbOut++ = ']';
	}
	*pbOut = '\n';
	return pbOut + 1;
}

BYTE * CODEDUMP::WriteEnd(BYTE *pbOut)
{
	CODEGEN *ptGen = this;
	return pbOut + SStrCopy((char *)pbOut, "ret\n", 2147483647);
}

static __inline BYTE SCodeRegCode(CODEOPERAND *ptOp)
{
	if (ptOp->bByte)
		return sgcabCodeByteRegs[ptOp->bField][ptOp->bByte - 1];
	return sgcabCodeRegs[ptOp->bField];
}

static __inline int SCodeRegField(CODEOPERAND *ptOp)
{
	if (ptOp->bByte)
		return sgcabCodeByteRegs[ptOp->bField][ptOp->bByte - 1] << 3;
	return sgcabCodeRegs[ptOp->bField] << 3;
}

BYTE * CODEEMIT::WriteInst(BYTE *pbOut, INST *ptInst)
{
	CODEGEN *ptGen = this;
	int nForm;
	BYTE bOpcode;
	BYTE bRegField;
	BYTE bSIB;
	BOOL fSIB;
	CODEOPERAND *ptReg;
	CODEOPERAND *ptMem;
	BYTE bModRM;

	if (ptInst->dwOp == CODEOP_ADD && !ptInst->tSource.bField)
	{
		*pbOut++ = ptInst->field_14 > 1 ? 129 : 255;
		*pbOut++ = sgcabCodeRegs[ptInst->tDest.bField] | 192;
		if (ptInst->field_14 > 1)
		{
			*(int *)pbOut = ptInst->field_14;
			pbOut += 4;
		}
		return pbOut;
	}
	if (ptInst->dwOp == CODEOP_MOVE && ptInst->tDest.bField == CODEFIELD_0 &&
		!ptInst->tSource.bPointer && !ptInst->tSource.bIndex)
	{
		ptInst->dwOp = CODEOP_XOR;
		ptInst->tDest = sgtCodeNone;
	}
	nForm = 0;
	if (ptInst->tSource.bField == CODEFIELD_0 || ptInst->tSource.bField == CODEFIELD_1 ||
		!ptInst->tSource.bField)
		nForm = 2;
	else if (ptInst->tDest.bPointer || ptInst->tDest.bIndex)
		nForm = 1;
	bOpcode = sgcabCodeOpcodes[ptInst->dwOp][nForm][0];
	bRegField = sgcabCodeOpcodes[ptInst->dwOp][nForm][1];
	if (ptInst->field_14 == 1)
		bOpcode &= 254;
	bSIB = 0;
	fSIB = FALSE;
	if (nForm)
	{
		ptReg = &ptInst->tSource;
		ptMem = &ptInst->tDest;
	}
	else
	{
		ptReg = &ptInst->tDest;
		ptMem = &ptInst->tSource;
	}
	if (ptMem->bPointer && !ptMem->bIndex &&
		(ptMem->bField == CODEFIELD_S || ptMem->bField == CODEFIELD_D))
		bModRM = sgcabCodeRegs[ptMem->bField];
	else if (ptMem->bPointer || ptMem->bIndex)
	{
		fSIB = TRUE;
		bModRM = 4;
		if (ptMem->bField == CODEFIELD_T)
		{
			if (ptMem->bIndex)
				bSIB = sgcabCodeRegs[ptMem->bIndex] | sgcabCodeRegs[CODEFIELD_T] << 3;
			else
				bModRM = 69;
		}
		else
			bSIB = sgcabCodeRegs[ptMem->bIndex] << 3 | sgcabCodeRegs[ptMem->bField];
	}
	else
		bModRM = SCodeRegCode(ptMem) | 192;
	if (nForm != 2 && !bRegField)
		bModRM |= SCodeRegField(ptReg);
	else
		bModRM |= bRegField << 3;
	if (ptInst->field_14 == 2)
		*pbOut++ = 102;
	*pbOut++ = bOpcode;
	*pbOut++ = bModRM;
	if (fSIB)
		*pbOut++ = bSIB;
	if (ptInst->dwOp == CODEOP_ROR)
	{
		*pbOut++ = 16;
		return pbOut;
	}
	if (ptInst->tSource.bField == CODEFIELD_0 || ptInst->tSource.bField == CODEFIELD_1)
	{
		*(DWORD *)pbOut = ptInst->tSource.bField == CODEFIELD_1 ? 0xFFFFFFFF : 0;
		pbOut += ptInst->field_14;
	}
	return pbOut;
}

BYTE * CODEEMIT::WriteEnd(BYTE *pbOut)
{
	CODEGEN *ptGen = this;
	*pbOut++ = 233;
	*(DWORD *)pbOut = 0;
	return pbOut + 4;
}

BOOL __stdcall SCodeCompile(const char *pszPrologue, const char *pszCode, const char **ppszError,
	DWORD dwMaxIterations, DWORD dwFlags, HANDLE *phCode)
{
	char szPrologue[256];
	char szCode[256];
	const char *pszStart;
	BOOL fPrefix;
	STREAM *ptStream;

	if (ppszError)
		*ppszError = NULL;
	VALIDATEBEGIN;
	VALIDATE(pszCode);
	VALIDATE(*pszCode);
	VALIDATE(dwMaxIterations >= 1);
	VALIDATE(phCode);
	VALIDATEEND;
	fPrefix = (dwFlags & SCODE_PREFIX) != 0;
	SStrCopy(szPrologue, "W=0 ", 2147483647);
	szCode[0] = 0;
	pszStart = szPrologue;
	if (pszPrologue)
	{
		if (fPrefix)
			SStrCopy(szPrologue, pszPrologue, 2147483647);
		else
		{
			pszStart = szPrologue + SStrLen(szPrologue);
			SStrAppend(szPrologue, pszPrologue, sizeof(szPrologue));
		}
	}
	SStrCopy(szCode, pszCode, 2147483647);
	if (fPrefix)
	{
		if (szPrologue[0] == '#')
			szPrologue[0] = '1';
		if (szCode[0] == '#')
			szCode[0] = '4';
	}
	_strupr(szPrologue);
	_strupr(szCode);

	ptStream = sgtCodeList.NewNode(0, dwMaxIterations * sizeof(BYTE *), SMEM_ZERO);
	ptStream->dwFlags = dwFlags;
	ptStream->dwJumpKey = (DWORD)-1;
	CODEEMIT tGen;

	{
		BOOL fResult;
		DWORD dwCopies;
		DWORD dwCopy;
		BYTE *pbOut;
		BYTE *pbTail;

		fResult = tGen.SCodeGenerate(szPrologue, ppszError);
		if (ppszError && *ppszError)
			*ppszError = pszPrologue + (*ppszError - pszStart);
		if (!fResult)
			return SCodeDelete(ptStream);
		dwCopies = fPrefix ? 3 : 1;
		ptStream->dwPrologueBytes = tGen.BodyBytes() * dwCopies + tGen.EndBytes();
#line 1088
		ptStream->pbPrologue = (BYTE *)SMemAlloc(ptStream->dwPrologueBytes, D2_THIS_FILE, __LINE__, 0);
		if (fPrefix)
		{
			ptStream->dwTailBytes = tGen.BodyBytes() * dwCopies + tGen.EndBytes();
#line 1092
			ptStream->pbTail = (BYTE *)SMemAlloc(ptStream->dwTailBytes, D2_THIS_FILE, __LINE__, 0);
		}
		pbTail = ptStream->pbTail;
		pbOut = ptStream->pbPrologue;
		for (dwCopy = dwCopies; dwCopy > 0; dwCopy--)
		{
			SMemCopy(pbOut, tGen.Body(), tGen.BodyBytes());
			pbOut += tGen.BodyBytes();
			if (fPrefix)
			{
				SMemCopy(pbTail, tGen.Body(), tGen.BodyBytes());
				pbTail += tGen.BodyBytes();
			}
		}
		SMemCopy(pbOut, tGen.End(), tGen.EndBytes());
		if (fPrefix)
		{
			SMemCopy(pbTail, tGen.End(), tGen.EndBytes());
			for (dwCopy = 0; dwCopy <= dwCopies; dwCopy++)
			{
				ptStream->apbPrologueEntries[dwCopy] = ptStream->pbPrologue + tGen.BodyBytes() * (dwCopies
					- dwCopy);
				ptStream->apbTailEntries[dwCopy] = ptStream->pbTail + tGen.BodyBytes() * (dwCopies - dwCopy);
			}
		}
	}
	{
		BOOL fResult;
		BYTE *pbOut;
		DWORD dwCopy;

		fResult = tGen.SCodeGenerate(szCode, ppszError);
		if (ppszError && *ppszError)
			*ppszError = pszCode + (*ppszError - szCode);
		if (!fResult)
			return SCodeDelete(ptStream);
		ptStream->dwBodyBytes = tGen.BodyBytes() * dwMaxIterations + tGen.EndBytes();
#line 1134
		ptStream->pbBody = (BYTE *)SMemAlloc(ptStream->dwBodyBytes, D2_THIS_FILE, __LINE__, 0);
		pbOut = ptStream->pbBody;
		for (dwCopy = dwMaxIterations; dwCopy > 0; dwCopy--)
		{
			SMemCopy(pbOut, tGen.Body(), tGen.BodyBytes());
			pbOut += tGen.BodyBytes();
		}
		SMemCopy(pbOut, tGen.End(), tGen.EndBytes());
		for (dwCopy = 0; dwCopy <= dwMaxIterations; dwCopy++)
			ptStream->apbEntries[dwCopy] = ptStream->pbBody + tGen.BodyBytes() * (dwMaxIterations - dwCopy);
	}

	sgtCodeCrit.Enter();
	sgtCodeList.LinkNode(ptStream, LINK_AFTER, NULL);
	sgtCodeCrit.Leave();
	*phCode = ptStream;
	return TRUE;
}

BOOL __stdcall SCodeDelete(HANDLE hCode)
{
	STREAM *ptStream;

	ptStream = (STREAM *)hCode;
	VALIDATEBEGIN;
	VALIDATE(ptStream);
	VALIDATEEND;
	sgtCodeCrit.Enter();
	sgtCodeList.DeleteElement(ptStream);
	sgtCodeCrit.Leave();
	return TRUE;
}

BOOL __fastcall SCodeDestroy(void)
{
	sgtCodeCrit.Enter();
	while (sgtCodeList.Head())
	{
		SErrReportUnreleasedHandle("HSCODESTREAM");
		SCodeDelete((HANDLE)sgtCodeList.Head());
	}
	sgtCodeCrit.Leave();
	return TRUE;
}

BOOL __stdcall SCodeExecute(HANDLE hCode, SCODEPARAM *ptParam)
{
	STREAM *ptCode;
	DWORD dwColumnCount;

	ptCode = (STREAM *)hCode;
	dwColumnCount = ptParam->nColumns;
	if (ptCode->dwFlags & SCODE_PREFIX)
	{
		DWORD dwKey;

		dwKey = (dwColumnCount << 2) ^ ((DWORD)ptParam->pbDest & 3);
		if (ptCode->dwJumpKey != dwKey)
		{
			DWORD dwBeforeDwords;
			DWORD dwDwordCount;
			DWORD dwAfterDwords;
			DWORD dwStepRow;
			DWORD dwStepRowAlt;

			ptCode->dwJumpKey = dwKey;
			dwBeforeDwords = (4 - ((DWORD)ptParam->pbDest & 3)) & 3;
			if (dwBeforeDwords > dwColumnCount)
				dwBeforeDwords = dwColumnCount;
			dwColumnCount -= dwBeforeDwords;
			dwDwordCount = dwColumnCount >> 2;
			dwAfterDwords = dwColumnCount & 3;
			__asm
			{
				mov dwStepRow, offset CodeStepRows
				mov dwStepRowAlt, offset CodeStepRowsAlt
			}
			if (dwBeforeDwords != 0 || dwAfterDwords != 0)
			{
				ptCode->pbEntry = ptCode->apbPrologueEntries[dwBeforeDwords];
				*(DWORD *)(ptCode->pbPrologue + ptCode->dwPrologueBytes - 4) =
					(DWORD)ptCode->apbEntries[dwDwordCount] - (DWORD)(ptCode->pbPrologue
						+ ptCode->dwPrologueBytes);
				*(DWORD *)(ptCode->pbBody + ptCode->dwBodyBytes - 4)
					= (DWORD)ptCode->apbTailEntries[dwAfterDwords] -
					(DWORD)(ptCode->pbBody + ptCode->dwBodyBytes);
				*(DWORD *)(ptCode->pbTail + ptCode->dwTailBytes - 4) =
					((ptCode->dwFlags & SCODE_ALTERNATE) ? dwStepRowAlt : dwStepRow) -
					(DWORD)(ptCode->pbTail + ptCode->dwTailBytes);
			}
			else
			{
				ptCode->pbEntry = ptCode->apbEntries[dwDwordCount];
				*(DWORD *)(ptCode->pbBody + ptCode->dwBodyBytes - 4) =
					((ptCode->dwFlags & SCODE_ALTERNATE) ? dwStepRowAlt : dwStepRow) -
					(DWORD)(ptCode->pbBody + ptCode->dwBodyBytes);
			}
		}
	}
	else if (ptCode->dwJumpKey != dwColumnCount)
	{
		DWORD dwStepRow;
		DWORD dwStepRowAlt;

		ptCode->dwJumpKey = dwColumnCount;
		__asm
		{
			mov dwStepRow, offset CodeStepRows
			mov dwStepRowAlt, offset CodeStepRowsAlt
		}
		ptCode->pbEntry = ptCode->pbPrologue;
		*(DWORD *)(ptCode->pbPrologue + ptCode->dwPrologueBytes - 4)
			= (DWORD)ptCode->apbEntries[dwColumnCount] -
			(DWORD)(ptCode->pbPrologue + ptCode->dwPrologueBytes);
		*(DWORD *)(ptCode->pbBody + ptCode->dwBodyBytes - 4) =
			((ptCode->dwFlags & SCODE_ALTERNATE) ? dwStepRowAlt : dwStepRow) -
			(DWORD)(ptCode->pbBody + ptCode->dwBodyBytes);
	}
	__asm
	{
		push edi
		push esi
		push ebp
		mov eax, ptParam
		mov ebx, ptCode
		sub esp, 20
		mov ecx, [eax + 12]
		mov esi, [eax + 20]
		mov edi, [eax + 16]
		mov ebx, [ebx + 16]
		mov [esp + 8], eax
		mov [esp], ebx
		mov [esp + 4], ecx
		mov [esp + 12], esi
		mov [esp + 16], edi
		mov edi, [eax + 24]
		mov esi, [eax + 28]
		mov ebp, [eax + 32]
		mov ecx, [eax + 36]
		mov edx, [eax + 40]
		mov ebx, [eax + 44]
		mov eax, [esp]
		jmp eax
		align 16
CodeStepRows:
		dec dword ptr [esp + 4]
		mov eax, [esp]
		je CodeRowsDone
		add esi, [esp + 12]
		add edi, [esp + 16]
		jmp eax
		align 16
CodeStepRowsAlt:
		test dword ptr [esp + 4], 1
		jne CodeAltOdd
		dec dword ptr [esp + 4]
		mov eax, [esp]
		add esi, [esp + 12]
		add edi, [esp + 16]
		jmp eax
CodeAltOdd:
		dec dword ptr [esp + 4]
		je CodeRowsDone
		mov eax, [esp + 8]
		add esi, [eax + 52]
		add edi, [eax + 48]
		mov eax, [esp]
		jmp eax
CodeRowsDone:
		add esp, 20
		pop ebp
		pop esi
		pop edi
		mov eax, ptParam
		mov [eax + 36], ecx
		mov [eax + 40], edx
		mov [eax + 44], ebx
	}
	return TRUE;
}
BOOL __stdcall SCodeGetJumps(HANDLE hCode, BYTE ***pppbEntries, DWORD **ppdwPrologueJump,
	DWORD **ppdwBodyJump, DWORD **ppdwTailJump)
{
	STREAM *ptStream;
	ptStream = (STREAM *)hCode;
	VALIDATEBEGIN;
	VALIDATE(ptStream);
	VALIDATEEND;
	if (pppbEntries)
		*pppbEntries = ptStream->apbEntries;
	if (ppdwPrologueJump)
		*ppdwPrologueJump = (DWORD *)(ptStream->pbPrologue + ptStream->dwPrologueBytes - 4);
	if (ppdwBodyJump)
		*ppdwBodyJump = (DWORD *)(ptStream->pbBody + ptStream->dwBodyBytes - 4);
	if (ppdwTailJump)
		*ppdwTailJump = (DWORD *)(ptStream->pbTail + ptStream->dwTailBytes - 4);
	return TRUE;
}

BOOL __stdcall SCodeGetListing(const char *pszCode, char *pszBuffer, DWORD dwBufferSize)
{
	char szCode[256];

	VALIDATEBEGIN;
	VALIDATE(pszCode);
	VALIDATE(*pszCode);
	VALIDATE(pszBuffer);
	VALIDATE(dwBufferSize);
	VALIDATEEND;
	SStrCopy(szCode, pszCode, sizeof(szCode));
	_strupr(szCode);
	CODEDUMP tGen;

	if (!tGen.SCodeGenerate(szCode, NULL))
	{
		*pszBuffer = 0;
		return FALSE;
	}
	SStrCopy(pszBuffer, (const char *)tGen.Body(),
		dwBufferSize >= tGen.BodyBytes() + 1 ? tGen.BodyBytes() + 1 : dwBufferSize);
	return TRUE;
}
