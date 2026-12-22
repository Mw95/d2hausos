/* The statement logic of SRPSTATE::ServerSessionKey, SRP::GetParams, InitServerLogon, ServerPublic, CheckClientProof and ServerProof follows redivivus (https://github.com/jaenster/redivivus), MIT License, Copyright (c) 2026 the Redivivus contributors; licence text: LICENSE-redivivus. */
#define D2_THIS_FILE "C:\\Projects\\D2109r-pin\\Diablo2\\Source\\SRP\\SRP.cpp"
#include "SRP.h"
#include <time.h>

static const char *sgpszSeparator = ":";

struct SRPSEED
{
	time_t tTime;
	DWORD dwSeed;
	int nRandom;
};

SRPSTATE::SRPSTATE() : fValid(0), dwPoolLeft(0)
{
}

void SRPSTATE::InitRandom(DWORD dwSeed)
{
	SRPSEED tSeed;
	SHACONTEXT tContext;

	time(&tSeed.tTime);
	tSeed.dwSeed = dwSeed;
	srand(dwSeed);
	tSeed.nRandom = rand();
	ShaInit(&tContext);
	ShaUpdate(&tContext, (const BYTE *)&tSeed, sizeof(tSeed));
	ShaFinal(abSeed, &tContext);
	memcpy(abSeedCopy, abSeed, sizeof(abSeedCopy));
	memset(abPool, 0, sizeof(abPool));
	dwPoolLeft = 0;
}

void SRP::RandomBytes(BYTE *pbBuffer, DWORD dwBytes)
{
	SHACONTEXT tContext;

	if (!dwBytes)
		return;
	while (dwBytes > m_ptState->dwPoolLeft)
	{
		memcpy(pbBuffer, &m_ptState->abPool[sizeof(m_ptState->abPool) - m_ptState->dwPoolLeft], m_ptState->dwPoolLeft);
		pbBuffer += m_ptState->dwPoolLeft;
		dwBytes -= m_ptState->dwPoolLeft;
		ShaInit(&tContext);
		ShaUpdate(&tContext, m_ptState->abSeed, 20);
		ShaUpdate(&tContext, m_ptState->abPool, 20);
		ShaUpdate(&tContext, m_ptState->abSeedCopy, 20);
		ShaFinal(m_ptState->abPool, &tContext);
		m_ptState->dwPoolLeft = 20;
	}
	if (dwBytes > 0)
	{
		memcpy(pbBuffer, &m_ptState->abPool[sizeof(m_ptState->abPool) - m_ptState->dwPoolLeft], dwBytes);
		m_ptState->dwPoolLeft -= dwBytes;
	}
}

void SRPSTATE::PrivateKey(const BYTE *pbSalt, const char *pszName, const char *pszPassword, BIGDATA **pptResult)
{
	SHACONTEXT tContext;
	BYTE abDigest[20];

	ShaInit(&tContext);
	ShaUpdate(&tContext, (const BYTE *)pszName, StormSStrLen(pszName));
	ShaUpdate(&tContext, (const BYTE *)sgpszSeparator, StormSStrLen(sgpszSeparator));
	ShaUpdate(&tContext, (const BYTE *)pszPassword, StormSStrLen(pszPassword));
	ShaFinal(abDigest, &tContext);
	ShaInit(&tContext);
	ShaUpdate(&tContext, pbSalt, 32);
	ShaUpdate(&tContext, abDigest, 20);
	ShaFinal(abDigest, &tContext);
	*pptResult = SrpBigFromBinary(abDigest, 20);
}

void SRPSTATE::PowMod(BIGDATA *const &ptExp, BIGDATA *const &ptResult)
{
	SrpBigPowMod(ptResult, ptGenerator, ptExp, ptModulus);
}

void SRPSTATE::HashToUnsigned(BIGDATA *const &ptBig, DWORD *pdwValue)
{
	BYTE abBuffer[32];
	SHACONTEXT tContext;
	BYTE abDigest[20];
	DWORD dwBytes;

	dwBytes = SrpBigToBinary(ptBig, abBuffer, 32);
	ShaInit(&tContext);
	ShaUpdate(&tContext, abBuffer, dwBytes);
	ShaFinal(abDigest, &tContext);
	*pdwValue = ((((abDigest[0] << 8) | abDigest[1]) << 8 | abDigest[2]) << 8) | abDigest[3];
}

BOOL SRPSTATE::SessionKey(BIGDATA *const &ptSecret, BIGDATA *const &ptPublic, BIGDATA *const &ptExp, BIGDATA *const &ptKey)
{
	DWORD dwScrambler;
	BIGDATA *ptPower;
	BIGDATA *ptBase;
	BIGDATA *ptTemp;

	if (SrpBigCompare(ptPublic, ptModulus) < 0)
	{
		if (SrpBigCompareUnsigned(ptPublic, 0))
		{
			HashToUnsigned(ptPublic, &dwScrambler);
			if (dwScrambler)
			{
				ptPower = SrpBigFromUnsigned(0);
				PowMod(ptExp, ptPower);
				ptBase = SrpBigFromUnsigned(0);
				ptTemp = SrpBigFromUnsigned(0);
				if (SrpBigCompare(ptPublic, ptPower) < 0)
				{
					SrpBigAdd(ptTemp, ptPublic, ptModulus);
					SrpBigSubtract(ptBase, ptTemp, ptPower);
				}
				else
					SrpBigSubtract(ptBase, ptPublic, ptPower);
				SrpBigMulUnsigned(ptTemp, ptExp, dwScrambler);
				SrpBigAdd(ptTemp, ptTemp, ptSecret);
				SrpBigPowMod(ptKey, ptBase, ptTemp, ptModulus);
				SrpBigDel(ptTemp);
				SrpBigDel(ptBase);
				SrpBigDel(ptPower);
				return TRUE;
			}
		}
	}
	return FALSE;
}

BOOL SRPSTATE::ServerSessionKey(BIGDATA *const &ptClientPublic, BIGDATA *const &ptPublic, BIGDATA *const &ptPrivate, BIGDATA *const &ptVerifier, BIGDATA *const &ptKey)
{
	DWORD dwScrambler;
	BIGDATA *ptBase;
	BIGDATA *ptTemp;
	int nResult;

	HashToUnsigned(ptPublic, &dwScrambler);
	if (!dwScrambler)
		return FALSE;
	ptBase = SrpBigFromUnsigned(0);
	SrpBigPowModUnsigned(ptBase, ptVerifier, dwScrambler, ptModulus);
	SrpBigMulMod(ptBase, ptClientPublic, ptBase, ptModulus);
	if (SrpBigCompareUnsigned(ptBase, 1) > 0)
	{
		ptTemp = SrpBigFromUnsigned(0);
		SrpBigAddUnsigned(ptTemp, ptBase, 1);
		nResult = SrpBigCompare(ptTemp, ptModulus);
		SrpBigDel(ptTemp);
		if (nResult)
		{
			SrpBigPowMod(ptKey, ptBase, ptPrivate, ptModulus);
			SrpBigDel(ptBase);
			return TRUE;
		}
	}
	SrpBigDel(ptBase);
	return FALSE;
}

void SRPSTATE::Proof(const char *pszName, const BYTE *pbSalt, const BYTE *pbPublic, const BYTE *pbServerPublic, const BYTE *pbKey, BYTE *pbProof)
{
	BYTE abHash[20];
	BYTE abBuffer[32];
	SHACONTEXT tContext;
	BYTE abHashGenerator[20];
	DWORD dwBytes;
	int i;

	dwBytes = SrpBigToBinary(ptModulus, abBuffer, 32);
	ShaInit(&tContext);
	ShaUpdate(&tContext, abBuffer, dwBytes);
	ShaFinal(abHash, &tContext);
	dwBytes = SrpBigToBinary(ptGenerator, abBuffer, 32);
	ShaInit(&tContext);
	ShaUpdate(&tContext, abBuffer, dwBytes);
	ShaFinal(abHashGenerator, &tContext);
	for (i = 0; i < 20; i++)
		abBuffer[i] = abHashGenerator[i] ^ abHash[i];
	ShaInit(&tContext);
	ShaUpdate(&tContext, (const BYTE *)pszName, StormSStrLen(pszName));
	ShaFinal(abHash, &tContext);
	ShaInit(&tContext);
	ShaUpdate(&tContext, abBuffer, 20);
	ShaUpdate(&tContext, abHash, 20);
	ShaUpdate(&tContext, pbSalt, 32);
	ShaUpdate(&tContext, pbPublic, 32);
	ShaUpdate(&tContext, pbServerPublic, 32);
	ShaUpdate(&tContext, pbKey, 40);
	ShaFinal(pbProof, &tContext);
}

void SRPSTATE::ServerProof(const BYTE *pbPublic, const BYTE *pbProof, const BYTE *pbKey, BYTE *pbDigest)
{
	SHACONTEXT tContext;

	ShaInit(&tContext);
	ShaUpdate(&tContext, pbPublic, 32);
	ShaUpdate(&tContext, pbProof, 20);
	ShaUpdate(&tContext, pbKey, 40);
	ShaFinal(pbDigest, &tContext);
}

BOOL __fastcall SrpIsValid(SRPSTATE *ptState)
{
	return ptState->fValid != 0;
}

SRP::SRP()
{
#line 344
	m_ptState = SRP_NEW(SRPSTATE);
}

SRP::~SRP()
{
	delete m_ptState;
}

BOOL SRP::GetParams(DWORD *pdwGeneratorBytes, BYTE *pbGenerator, DWORD *pdwModulusBytes, BYTE *pbModulus)
{
	if (!m_ptState->fValid)
		return FALSE;
	*pdwGeneratorBytes = SrpBigToBinary(m_ptState->ptGenerator, pbGenerator, 32);
	*pdwModulusBytes = SrpBigToBinary(m_ptState->ptModulus, pbModulus, 32);
	return TRUE;
}

BOOL SRP::Init(DWORD dwGeneratorBytes, const BYTE *pbGenerator, DWORD dwModulusBytes, const BYTE *pbModulus)
{
	if (m_ptState->fValid)
	{
		SrpBigDel(m_ptState->ptModulus);
		SrpBigDel(m_ptState->ptGenerator);
	}
	m_ptState->ptGenerator = SrpBigFromBinary(pbGenerator, dwGeneratorBytes);
	m_ptState->ptModulus = SrpBigFromBinary(pbModulus, dwModulusBytes);
	m_ptState->fValid = TRUE;
	if (!SrpIsValid(m_ptState))
	{
		SrpBigDel(m_ptState->ptModulus);
		SrpBigDel(m_ptState->ptGenerator);
		m_ptState->fValid = FALSE;
	}
	return m_ptState->fValid;
}

void SRP::InitRandom(DWORD dwSeed)
{
	m_ptState->InitRandom(dwSeed);
}

void SRP::Release(void)
{
	if (m_ptState->fValid)
	{
		SrpBigDel(m_ptState->ptModulus);
		SrpBigDel(m_ptState->ptGenerator);
	}
	m_ptState->fValid = FALSE;
}

void SRP::MakeVerifier(const char *pszName, const char *pszPassword, BYTE *pbSalt, BYTE *pbVerifier)
{
	BIGDATA *ptExp;
	BIGDATA *ptVerifier;

	RandomBytes(pbSalt, 32);
	m_ptState->PrivateKey(pbSalt, pszName, pszPassword, &ptExp);
	ptVerifier = SrpBigFromUnsigned(0);
	m_ptState->PowMod(ptExp, ptVerifier);
	SrpBigToBinary(ptVerifier, pbVerifier, 32);
	SrpBigDel(ptExp);
	SrpBigDel(ptVerifier);
}

void SRP::InitLogon(SRPLOGON *ptLogon, const char *pszName, const char *pszPassword)
{
	BIGDATA *ptPrivate;
	BIGDATA *ptPublic;

	StormSStrCopy(ptLogon->szName, pszName, 2147483647);
	StormSStrCopy(ptLogon->szPassword, pszPassword, 2147483647);
	RandomBytes(ptLogon->abPrivate, 32);
	ptPrivate = SrpBigFromBinary(ptLogon->abPrivate, 32);
	ptPublic = SrpBigFromUnsigned(0);
	SrpBigPowMod(ptPublic, m_ptState->ptGenerator, ptPrivate, m_ptState->ptModulus);
	SrpBigDel(ptPrivate);
	SrpBigToBinary(ptPublic, ptLogon->abPublic, 32);
	SrpBigDel(ptPublic);
}

BOOL SRP::LogonProof(SRPLOGON *ptLogon, const BYTE *pbSalt, const BYTE *pbServerPublic)
{
	BIGDATA *ptKey;
	BIGDATA *ptServerPublic;
	BIGDATA *ptPrivate;
	BIGDATA *ptExp;
	BYTE abKey[32];
	BOOL fResult;
	DWORD dwBytes;

	ptServerPublic = SrpBigFromBinary(pbServerPublic, 32);
	if (SrpBigCompareUnsigned(ptServerPublic, 0) != 1)
	{
		SrpBigDel(ptServerPublic);
		return FALSE;
	}
	m_ptState->PrivateKey(pbSalt, ptLogon->szName, ptLogon->szPassword, &ptExp);
	ptKey = SrpBigFromUnsigned(0);
	ptPrivate = SrpBigFromBinary(ptLogon->abPrivate, 32);
	fResult = m_ptState->SessionKey(ptPrivate, ptServerPublic, ptExp, ptKey);
	SrpBigDel(ptPrivate);
	SrpBigDel(ptServerPublic);
	SrpBigDel(ptExp);
	if (!fResult)
	{
		SrpBigDel(ptKey);
		return FALSE;
	}
	dwBytes = SrpBigToBinary(ptKey, abKey, 32);
	ShaInterleave(ptLogon->abKey, abKey, dwBytes);
	SrpBigDel(ptKey);
	m_ptState->Proof(ptLogon->szName, pbSalt, ptLogon->abPublic, pbServerPublic, ptLogon->abKey, ptLogon->abProof);
	return TRUE;
}

BOOL SRP::CheckServerProof(SRPLOGON *ptLogon, const BYTE *pbServerProof)
{
	BYTE abDigest[20];

	m_ptState->ServerProof(ptLogon->abPublic, ptLogon->abProof, ptLogon->abKey, abDigest);
	return memcmp(abDigest, pbServerProof, sizeof(abDigest)) == 0;
}

BOOL __stdcall SRP::InitServerLogon(SRPSERVERLOGON *ptLogon, const char *pszName, const BYTE *pbSalt, const BYTE *pbVerifier, const BYTE *pbClientPublic)
{
	BIGDATA *ptClientPublic;
	int nResult;

	StormSStrCopy(ptLogon->szName, pszName, 2147483647);
	memcpy(ptLogon->abSalt, pbSalt, sizeof(ptLogon->abSalt));
	memcpy(ptLogon->abVerifier, pbVerifier, sizeof(ptLogon->abVerifier));
	memcpy(ptLogon->abClientPublic, pbClientPublic, sizeof(ptLogon->abClientPublic));
	ptClientPublic = SrpBigFromBinary(pbClientPublic, 32);
	nResult = SrpBigCompareUnsigned(ptClientPublic, 0);
	SrpBigDel(ptClientPublic);
	return nResult == 1;
}

void SRP::ServerPublic(SRPSERVERLOGON *ptLogon)
{
	BIGDATA *ptVerifier;
	BIGDATA *ptPrivate;
	BIGDATA *ptPublic;

	ptVerifier = SrpBigFromBinary(ptLogon->abVerifier, 32);
	RandomBytes(ptLogon->abPrivate, 32);
	ptPrivate = SrpBigFromBinary(ptLogon->abPrivate, 32);
	ptPublic = SrpBigFromUnsigned(0);
	SrpBigPowMod(ptPublic, m_ptState->ptGenerator, ptPrivate, m_ptState->ptModulus);
	SrpBigAdd(ptPublic, ptPublic, ptVerifier);
	while (SrpBigCompare(ptPublic, m_ptState->ptModulus) > 0)
		SrpBigSubtract(ptPublic, ptPublic, m_ptState->ptModulus);
	SrpBigDel(ptPrivate);
	SrpBigDel(ptVerifier);
	SrpBigToBinary(ptPublic, ptLogon->abPublic, 32);
	SrpBigDel(ptPublic);
}

BOOL SRP::CheckClientProof(SRPSERVERLOGON *ptLogon, const BYTE *pbClientProof)
{
	BIGDATA *ptKey;
	BIGDATA *ptVerifier;
	BIGDATA *ptPrivate;
	BIGDATA *ptPublic;
	BIGDATA *ptClientPublic;
	BYTE abKey[32];
	DWORD dwBytes;

	ptKey = SrpBigFromUnsigned(0);
	ptVerifier = SrpBigFromBinary(ptLogon->abVerifier, 32);
	ptPrivate = SrpBigFromBinary(ptLogon->abPrivate, 32);
	ptPublic = SrpBigFromBinary(ptLogon->abPublic, 32);
	ptClientPublic = SrpBigFromBinary(ptLogon->abClientPublic, 32);
	m_ptState->ServerSessionKey(ptClientPublic, ptPublic, ptPrivate, ptVerifier, ptKey);
	SrpBigDel(ptClientPublic);
	SrpBigDel(ptPublic);
	SrpBigDel(ptPrivate);
	SrpBigDel(ptVerifier);
	dwBytes = SrpBigToBinary(ptKey, abKey, 32);
	SrpBigDel(ptKey);
	ShaInterleave(ptLogon->abKey, abKey, dwBytes);
	m_ptState->Proof(ptLogon->szName, ptLogon->abSalt, ptLogon->abClientPublic, ptLogon->abPublic, ptLogon->abKey, ptLogon->abClientProof);
	return memcmp(ptLogon->abClientProof, pbClientProof, sizeof(ptLogon->abClientProof)) == 0;
}

void SRP::ServerProof(SRPSERVERLOGON *ptLogon)
{
	m_ptState->ServerProof(ptLogon->abClientPublic, ptLogon->abClientProof, ptLogon->abKey, ptLogon->abProof);
}
