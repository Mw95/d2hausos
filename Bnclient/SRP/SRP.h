#ifndef D2RE_SRP_H
#define D2RE_SRP_H
/* 1.09: Source\SRP (SRP.cpp, SHA.cpp and the Storm big-number wrappers), a static library linked after the C
   runtime (the original's .text has it behind LIBCMT, its Storm SBig* stubs behind it). Names are ours; the layout
   of each structure is read from the 1.09 code. */
#include <windows.h>
#include <stdlib.h>
#include <string.h>
#include "Storm.h"

struct BIGDATA;

void __stdcall SBigAdd(BIGDATA *ptDest, BIGDATA *ptA, BIGDATA *ptB);
int __stdcall SBigCompare(BIGDATA *ptA, BIGDATA *ptB);
void __stdcall SBigDel(BIGDATA *ptBig);
void __stdcall SBigDiv(BIGDATA *ptQuot, BIGDATA *ptA, BIGDATA *ptB);
void __stdcall SBigFromBinary(BIGDATA *ptBig, const BYTE *pbData, DWORD dwBytes);
void __stdcall SBigFromUnsigned(BIGDATA *ptBig, DWORD dwValue);
BOOL __stdcall SBigIsPrime(BIGDATA *ptBig);
void __stdcall SBigMod(BIGDATA *ptRem, BIGDATA *ptA, BIGDATA *ptB);
void __stdcall SBigMul(BIGDATA *ptDest, BIGDATA *ptA, BIGDATA *ptB);
void __stdcall SBigNew(BIGDATA **pptBig);
void __stdcall SBigPowMod(BIGDATA *ptDest, BIGDATA *ptBase, BIGDATA *ptExponent, BIGDATA *ptMod);
void __stdcall SBigShl(BIGDATA *ptDest, BIGDATA *ptSource, DWORD dwBits);
void __stdcall SBigSubtract(BIGDATA *ptDest, BIGDATA *ptA, BIGDATA *ptB);
void __stdcall SBigToBinaryBuffer(BIGDATA *ptBig, BYTE *pbOut, DWORD dwMax, DWORD *pdwBytes);
void __stdcall SMemZero(void *pDest, DWORD dwBytes);
DWORD __stdcall SStrLen(const char *pszString);

/* Storm's big numbers (Storm.def 601 - 639; prototypes from Storm/SBig.cpp) */
struct BIGDATA;

/* the library's Storm allocation (Storm's own header form: inline, "delete" / -1 as D2's other modules) */
inline void __cdecl operator delete(void *pMemory)
{
	if (pMemory)
		SMemFree(pMemory, "delete", -1, 0);
}
#ifndef __PLACEMENT_NEW_INLINE
#define __PLACEMENT_NEW_INLINE
inline void *__cdecl operator new(size_t, void *pMemory)
{
	return pMemory;
}
#endif
#define SRP_NEW(type) (new(SMemAlloc(sizeof(type), D2_THIS_FILE, __LINE__, 0)) type)

/* SHA.cpp: SHA-1 (state, bit count, block) */
struct SHACONTEXT
{
	DWORD	adwState[5];
	DWORD	adwCount[2];
	BYTE	abBuffer[64];
};
void __fastcall ShaInit(SHACONTEXT *ptContext);
void __fastcall ShaUpdate(SHACONTEXT *ptContext, const BYTE *pbData, DWORD dwLength);
void __fastcall ShaFinal(BYTE *pbDigest, SHACONTEXT *ptContext);
BYTE * __fastcall ShaInterleave(BYTE *pbKey, const BYTE *pbSecret, DWORD dwSecretLength);

/* the big-number wrappers */
BIGDATA * __fastcall SrpBigFromUnsigned(DWORD dwValue);
BIGDATA * __fastcall SrpBigFromBinary(const BYTE *pbData, DWORD dwBytes);
DWORD __fastcall SrpBigToBinary(BIGDATA *ptBig, BYTE *pbBuffer, DWORD dwBytes);
int __fastcall SrpBigCompare(BIGDATA *ptA, BIGDATA *ptB);
int __fastcall SrpBigCompareUnsigned(BIGDATA *ptA, DWORD dwValue);
void __fastcall SrpBigAdd(BIGDATA *ptDest, BIGDATA *ptA, BIGDATA *ptB);
void __fastcall SrpBigSubtract(BIGDATA *ptDest, BIGDATA *ptA, BIGDATA *ptB);
void __fastcall SrpBigMulUnsigned(BIGDATA *ptDest, BIGDATA *ptA, DWORD dwValue);
void __fastcall SrpBigPowMod(BIGDATA *ptDest, BIGDATA *ptBase, BIGDATA *ptExp, BIGDATA *ptMod);
void __fastcall SrpBigDel(BIGDATA *ptBig);

void __fastcall SrpBigShl(BIGDATA *ptDest, BIGDATA *ptA, DWORD dwBits);
void __fastcall SrpBigAddUnsigned(BIGDATA *ptDest, BIGDATA *ptA, DWORD dwValue);
void __fastcall SrpBigSubtractUnsigned(BIGDATA *ptDest, BIGDATA *ptA, DWORD dwValue);
void __fastcall SrpBigMul(BIGDATA *ptDest, BIGDATA *ptA, BIGDATA *ptB);
void __fastcall SrpBigDivUnsigned(BIGDATA *ptDest, BIGDATA *ptA, DWORD dwValue);
void __fastcall SrpBigMod(BIGDATA *ptDest, BIGDATA *ptA, BIGDATA *ptMod);
DWORD __fastcall SrpBigModUnsigned(BIGDATA *ptA, DWORD dwMod);
void __fastcall SrpBigMulMod(BIGDATA *ptDest, BIGDATA *ptA, BIGDATA *ptB, BIGDATA *ptMod);
void __fastcall SrpBigPowModUnsigned(BIGDATA *ptDest, BIGDATA *ptBase, DWORD dwExp, BIGDATA *ptMod);
BOOL __fastcall SrpBigIsPrime(BIGDATA *ptBig);

/* SRP.cpp: the logon record a client fills (name, password, private a, public A, session key K, proof M) */
struct SRPLOGON
{
	char	szName[32];
	char	szPassword[32];
	BYTE	abPrivate[32];
	BYTE	abPublic[32];
	BYTE	abKey[40];
	BYTE	abProof[20];
};

/* the server's side of one logon (salt, verifier v, name, public A, private b, public B, key K, both proofs) */
struct SRPSERVERLOGON
{
	BYTE	abSalt[32];
	BYTE	abVerifier[32];
	char	szName[32];
	BYTE	abClientPublic[32];
	BYTE	abPrivate[32];
	BYTE	abPublic[32];
	BYTE	abKey[40];
	BYTE	abClientProof[20];
	BYTE	abProof[20];
};

struct SRPSTATE
{
	BOOL		fValid;
	BIGDATA		*ptGenerator;
	BIGDATA		*ptModulus;
	BYTE		abSeed[20];
	BYTE		abSeedCopy[20];
	BYTE		abPool[20];
	DWORD		dwPoolLeft;

	SRPSTATE();
	void InitRandom(DWORD dwSeed);
	void PrivateKey(const BYTE *pbSalt, const char *pszName, const char *pszPassword, BIGDATA **pptResult);
	void PowMod(BIGDATA *const &ptExp, BIGDATA *const &ptResult);
	void HashToUnsigned(BIGDATA *const &ptBig, DWORD *pdwValue);
	BOOL SessionKey(BIGDATA *const &ptSecret, BIGDATA *const &ptPublic, BIGDATA *const &ptExp, BIGDATA *const &ptKey);
	BOOL ServerSessionKey(BIGDATA *const &ptClientPublic, BIGDATA *const &ptPublic, BIGDATA *const &ptPrivate, BIGDATA *const &ptVerifier, BIGDATA *const &ptKey);
	void Proof(const char *pszName, const BYTE *pbSalt, const BYTE *pbPublic, const BYTE *pbServerPublic, const BYTE *pbKey, BYTE *pbProof);
	void ServerProof(const BYTE *pbPublic, const BYTE *pbProof, const BYTE *pbKey, BYTE *pbDigest);
};

class SRP
{
	SRPSTATE	*m_ptState;
public:
	SRP();
	~SRP();
	void RandomBytes(BYTE *pbBuffer, DWORD dwBytes);
	BOOL GetParams(DWORD *pdwGeneratorBytes, BYTE *pbGenerator, DWORD *pdwModulusBytes, BYTE *pbModulus);
	BOOL Init(DWORD dwGeneratorBytes, const BYTE *pbGenerator, DWORD dwModulusBytes, const BYTE *pbModulus);
	void InitRandom(DWORD dwSeed);
	void Release(void);
	void MakeVerifier(const char *pszName, const char *pszPassword, BYTE *pbSalt, BYTE *pbVerifier);
	void InitLogon(SRPLOGON *ptLogon, const char *pszName, const char *pszPassword);
	BOOL LogonProof(SRPLOGON *ptLogon, const BYTE *pbSalt, const BYTE *pbServerPublic);
	BOOL CheckServerProof(SRPLOGON *ptLogon, const BYTE *pbServerProof);
	static BOOL __stdcall InitServerLogon(SRPSERVERLOGON *ptLogon, const char *pszName, const BYTE *pbSalt, const BYTE *pbVerifier, const BYTE *pbClientPublic);
	void ServerPublic(SRPSERVERLOGON *ptLogon);
	BOOL CheckClientProof(SRPSERVERLOGON *ptLogon, const BYTE *pbClientProof);
	void ServerProof(SRPSERVERLOGON *ptLogon);
};

#endif
