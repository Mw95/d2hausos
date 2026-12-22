/* The statement logic of SrpBigShl, AddUnsigned, SubtractUnsigned, Mul, DivUnsigned, Mod, ModUnsigned, MulMod, PowModUnsigned and IsPrime follows redivivus (https://github.com/jaenster/redivivus), MIT License, Copyright (c) 2026 the Redivivus contributors; licence text: LICENSE-redivivus. */
#include "SRP.h"

BIGDATA *__fastcall SrpBigFromUnsigned(DWORD dwValue)
{
	BIGDATA *ptBig;

	StormSBigNew(&ptBig);
	StormSBigFromUnsigned(ptBig, dwValue);
	return ptBig;
}

BIGDATA *__fastcall SrpBigFromBinary(const BYTE *pbData, DWORD dwBytes)
{
	BIGDATA *ptBig;

	StormSBigNew(&ptBig);
	StormSBigFromBinary(ptBig, pbData, dwBytes);
	return ptBig;
}

DWORD __fastcall SrpBigToBinary(BIGDATA *ptBig, BYTE *pbBuffer, DWORD dwBytes)
{
	DWORD dwWritten;

	StormSBigToBinaryBuffer(ptBig, pbBuffer, dwBytes, &dwWritten);
	if (dwWritten < dwBytes)
		StormSMemZero(pbBuffer + dwWritten, dwBytes - dwWritten);
	return dwWritten;
}

int __fastcall SrpBigCompare(BIGDATA *ptA, BIGDATA *ptB)
{
	return StormSBigCompare(ptA, ptB);
}

int __fastcall SrpBigCompareUnsigned(BIGDATA *ptA, DWORD dwValue)
{
	BIGDATA *ptBig;
	int nResult;

	StormSBigNew(&ptBig);
	StormSBigFromUnsigned(ptBig, dwValue);
	nResult = StormSBigCompare(ptA, ptBig);
	StormSBigDel(ptBig);
	return nResult;
}

void __fastcall SrpBigShl(BIGDATA *ptDest, BIGDATA *ptA, DWORD dwBits)
{
	StormSBigShl(ptDest, ptA, dwBits);
}

void __fastcall SrpBigAdd(BIGDATA *ptDest, BIGDATA *ptA, BIGDATA *ptB)
{
	StormSBigAdd(ptDest, ptA, ptB);
}

void __fastcall SrpBigAddUnsigned(BIGDATA *ptDest, BIGDATA *ptA, DWORD dwValue)
{
	BIGDATA *ptBig;

	StormSBigNew(&ptBig);
	StormSBigFromUnsigned(ptBig, dwValue);
	StormSBigAdd(ptDest, ptA, ptBig);
	StormSBigDel(ptBig);
}

void __fastcall SrpBigSubtract(BIGDATA *ptDest, BIGDATA *ptA, BIGDATA *ptB)
{
	StormSBigSubtract(ptDest, ptA, ptB);
}

void __fastcall SrpBigSubtractUnsigned(BIGDATA *ptDest, BIGDATA *ptA, DWORD dwValue)
{
	BIGDATA *ptBig;

	StormSBigNew(&ptBig);
	StormSBigFromUnsigned(ptBig, dwValue);
	StormSBigSubtract(ptDest, ptA, ptBig);
	StormSBigDel(ptBig);
}

void __fastcall SrpBigMul(BIGDATA *ptDest, BIGDATA *ptA, BIGDATA *ptB)
{
	StormSBigMul(ptDest, ptA, ptB);
}

void __fastcall SrpBigMulUnsigned(BIGDATA *ptDest, BIGDATA *ptA, DWORD dwValue)
{
	BIGDATA *ptBig;

	StormSBigNew(&ptBig);
	StormSBigFromUnsigned(ptBig, dwValue);
	StormSBigMul(ptDest, ptA, ptBig);
	StormSBigDel(ptBig);
}

void __fastcall SrpBigDivUnsigned(BIGDATA *ptDest, BIGDATA *ptA, DWORD dwValue)
{
	BIGDATA *ptBig;

	StormSBigNew(&ptBig);
	StormSBigFromUnsigned(ptBig, dwValue);
	StormSBigDiv(ptDest, ptA, ptBig);
	StormSBigDel(ptBig);
}

void __fastcall SrpBigMod(BIGDATA *ptDest, BIGDATA *ptA, BIGDATA *ptMod)
{
	StormSBigMod(ptDest, ptA, ptMod);
}

DWORD __fastcall SrpBigModUnsigned(BIGDATA *ptA, DWORD dwMod)
{
	BIGDATA *ptMod;
	BIGDATA *ptRest;
	BYTE abRest[4];

	StormSBigNew(&ptMod);
	StormSBigNew(&ptRest);
	StormSBigFromUnsigned(ptMod, dwMod);
	StormSBigMod(ptRest, ptA, ptMod);
	abRest[0] = abRest[1] = abRest[2] = abRest[3] = 0;
	StormSBigToBinaryBuffer(ptRest, abRest, sizeof(abRest), NULL);
	StormSBigDel(ptMod);
	StormSBigDel(ptRest);
	return ((((abRest[3] << 8) | abRest[2]) << 8 | abRest[1]) << 8) | abRest[0];
}

void __fastcall SrpBigMulMod(BIGDATA *ptDest, BIGDATA *ptA, BIGDATA *ptB, BIGDATA *ptMod)
{
	StormSBigMul(ptDest, ptA, ptB);
	StormSBigMod(ptDest, ptDest, ptMod);
}

void __fastcall SrpBigPowMod(BIGDATA *ptDest, BIGDATA *ptBase, BIGDATA *ptExp, BIGDATA *ptMod)
{
	StormSBigPowMod(ptDest, ptBase, ptExp, ptMod);
}

void __fastcall SrpBigPowModUnsigned(BIGDATA *ptDest, BIGDATA *ptBase, DWORD dwExp, BIGDATA *ptMod)
{
	BIGDATA *ptBig;

	StormSBigNew(&ptBig);
	StormSBigFromUnsigned(ptBig, dwExp);
	StormSBigPowMod(ptDest, ptBase, ptBig, ptMod);
	StormSBigDel(ptBig);
}

BOOL __fastcall SrpBigIsPrime(BIGDATA *ptBig)
{
	return StormSBigIsPrime(ptBig);
}

void __fastcall SrpBigDel(BIGDATA *ptBig)
{
	StormSBigDel(ptBig);
}
