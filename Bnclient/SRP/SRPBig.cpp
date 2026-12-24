/* The statement logic of SrpBigShl, AddUnsigned, SubtractUnsigned, Mul, DivUnsigned, Mod, ModUnsigned, MulMod, PowModUnsigned and IsPrime follows redivivus (https://github.com/jaenster/redivivus), MIT License, Copyright (c) 2026 the Redivivus contributors; licence text: LICENSE-redivivus. */
#include "SRP.h"

BIGDATA *__fastcall SrpBigFromUnsigned(DWORD dwValue)
{
	BIGDATA *ptBig;

	SBigNew(&ptBig);
	SBigFromUnsigned(ptBig, dwValue);
	return ptBig;
}

BIGDATA *__fastcall SrpBigFromBinary(const BYTE *pbData, DWORD dwBytes)
{
	BIGDATA *ptBig;

	SBigNew(&ptBig);
	SBigFromBinary(ptBig, pbData, dwBytes);
	return ptBig;
}

DWORD __fastcall SrpBigToBinary(BIGDATA *ptBig, BYTE *pbBuffer, DWORD dwBytes)
{
	DWORD dwWritten;

	SBigToBinaryBuffer(ptBig, pbBuffer, dwBytes, &dwWritten);
	if (dwWritten < dwBytes)
		SMemZero(pbBuffer + dwWritten, dwBytes - dwWritten);
	return dwWritten;
}

int __fastcall SrpBigCompare(BIGDATA *ptA, BIGDATA *ptB)
{
	return SBigCompare(ptA, ptB);
}

int __fastcall SrpBigCompareUnsigned(BIGDATA *ptA, DWORD dwValue)
{
	BIGDATA *ptBig;
	int nResult;

	SBigNew(&ptBig);
	SBigFromUnsigned(ptBig, dwValue);
	nResult = SBigCompare(ptA, ptBig);
	SBigDel(ptBig);
	return nResult;
}

void __fastcall SrpBigShl(BIGDATA *ptDest, BIGDATA *ptA, DWORD dwBits)
{
	SBigShl(ptDest, ptA, dwBits);
}

void __fastcall SrpBigAdd(BIGDATA *ptDest, BIGDATA *ptA, BIGDATA *ptB)
{
	SBigAdd(ptDest, ptA, ptB);
}

void __fastcall SrpBigAddUnsigned(BIGDATA *ptDest, BIGDATA *ptA, DWORD dwValue)
{
	BIGDATA *ptBig;

	SBigNew(&ptBig);
	SBigFromUnsigned(ptBig, dwValue);
	SBigAdd(ptDest, ptA, ptBig);
	SBigDel(ptBig);
}

void __fastcall SrpBigSubtract(BIGDATA *ptDest, BIGDATA *ptA, BIGDATA *ptB)
{
	SBigSubtract(ptDest, ptA, ptB);
}

void __fastcall SrpBigSubtractUnsigned(BIGDATA *ptDest, BIGDATA *ptA, DWORD dwValue)
{
	BIGDATA *ptBig;

	SBigNew(&ptBig);
	SBigFromUnsigned(ptBig, dwValue);
	SBigSubtract(ptDest, ptA, ptBig);
	SBigDel(ptBig);
}

void __fastcall SrpBigMul(BIGDATA *ptDest, BIGDATA *ptA, BIGDATA *ptB)
{
	SBigMul(ptDest, ptA, ptB);
}

void __fastcall SrpBigMulUnsigned(BIGDATA *ptDest, BIGDATA *ptA, DWORD dwValue)
{
	BIGDATA *ptBig;

	SBigNew(&ptBig);
	SBigFromUnsigned(ptBig, dwValue);
	SBigMul(ptDest, ptA, ptBig);
	SBigDel(ptBig);
}

void __fastcall SrpBigDivUnsigned(BIGDATA *ptDest, BIGDATA *ptA, DWORD dwValue)
{
	BIGDATA *ptBig;

	SBigNew(&ptBig);
	SBigFromUnsigned(ptBig, dwValue);
	SBigDiv(ptDest, ptA, ptBig);
	SBigDel(ptBig);
}

void __fastcall SrpBigMod(BIGDATA *ptDest, BIGDATA *ptA, BIGDATA *ptMod)
{
	SBigMod(ptDest, ptA, ptMod);
}

DWORD __fastcall SrpBigModUnsigned(BIGDATA *ptA, DWORD dwMod)
{
	BIGDATA *ptMod;
	BIGDATA *ptRest;
	BYTE abRest[4];

	SBigNew(&ptMod);
	SBigNew(&ptRest);
	SBigFromUnsigned(ptMod, dwMod);
	SBigMod(ptRest, ptA, ptMod);
	abRest[0] = abRest[1] = abRest[2] = abRest[3] = 0;
	SBigToBinaryBuffer(ptRest, abRest, sizeof(abRest), NULL);
	SBigDel(ptMod);
	SBigDel(ptRest);
	return ((((abRest[3] << 8) | abRest[2]) << 8 | abRest[1]) << 8) | abRest[0];
}

void __fastcall SrpBigMulMod(BIGDATA *ptDest, BIGDATA *ptA, BIGDATA *ptB, BIGDATA *ptMod)
{
	SBigMul(ptDest, ptA, ptB);
	SBigMod(ptDest, ptDest, ptMod);
}

void __fastcall SrpBigPowMod(BIGDATA *ptDest, BIGDATA *ptBase, BIGDATA *ptExp, BIGDATA *ptMod)
{
	SBigPowMod(ptDest, ptBase, ptExp, ptMod);
}

void __fastcall SrpBigPowModUnsigned(BIGDATA *ptDest, BIGDATA *ptBase, DWORD dwExp, BIGDATA *ptMod)
{
	BIGDATA *ptBig;

	SBigNew(&ptBig);
	SBigFromUnsigned(ptBig, dwExp);
	SBigPowMod(ptDest, ptBase, ptBig, ptMod);
	SBigDel(ptBig);
}

BOOL __fastcall SrpBigIsPrime(BIGDATA *ptBig)
{
	return SBigIsPrime(ptBig);
}

void __fastcall SrpBigDel(BIGDATA *ptBig)
{
	SBigDel(ptBig);
}
