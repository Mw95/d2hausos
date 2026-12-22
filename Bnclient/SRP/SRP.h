#ifndef D2RE_SRP_H
#define D2RE_SRP_H
#include <windows.h>
#include <stdlib.h>
#include <string.h>
#include "StormImports.h"

extern "C" DWORD __stdcall StormOrdinal494(DWORD, DWORD);
extern "C" DWORD __stdcall StormOrdinal506(DWORD);
#define StormSMemZero(pDest, dwBytes) \
	StormOrdinal494((DWORD)(pDest), (DWORD)(dwBytes))
#define StormSStrLen(pszString) \
	StormOrdinal506((DWORD)(pszString))

struct BIGDATA;
extern "C" void __stdcall StormOrdinal601(BIGDATA *ptDest, BIGDATA *ptA, BIGDATA *ptB);
extern "C" int __stdcall StormOrdinal603(BIGDATA *ptA, BIGDATA *ptB);
extern "C" void __stdcall StormOrdinal606(BIGDATA *ptBig);
extern "C" void __stdcall StormOrdinal607(BIGDATA *ptQuot, BIGDATA *ptA, BIGDATA *ptB);
extern "C" void __stdcall StormOrdinal609(BIGDATA *ptBig, const BYTE *pbData, DWORD dwBytes);
extern "C" void __stdcall StormOrdinal612(BIGDATA *ptBig, DWORD dwValue);
extern "C" BOOL __stdcall StormOrdinal619(BIGDATA *ptBig);
extern "C" void __stdcall StormOrdinal621(BIGDATA *ptRem, BIGDATA *ptA, BIGDATA *ptB);
extern "C" void __stdcall StormOrdinal622(BIGDATA *ptDest, BIGDATA *ptA, BIGDATA *ptB);
extern "C" void __stdcall StormOrdinal624(BIGDATA **pptBig);
extern "C" void __stdcall StormOrdinal628(BIGDATA *ptDest, BIGDATA *ptBase, BIGDATA *ptExp, BIGDATA *ptMod);
extern "C" void __stdcall StormOrdinal633(BIGDATA *ptDest, BIGDATA *ptSource, DWORD dwBits);
extern "C" void __stdcall StormOrdinal636(BIGDATA *ptDest, BIGDATA *ptA, BIGDATA *ptB);
extern "C" void __stdcall StormOrdinal638(BIGDATA *ptBig, BYTE *pbBuffer, DWORD dwBufferBytes, DWORD *pdwBytes);
#define StormSBigAdd StormOrdinal601
#define StormSBigCompare StormOrdinal603
#define StormSBigDel StormOrdinal606
#define StormSBigDiv StormOrdinal607
#define StormSBigFromBinary StormOrdinal609
#define StormSBigFromUnsigned StormOrdinal612
#define StormSBigIsPrime StormOrdinal619
#define StormSBigMod StormOrdinal621
#define StormSBigMul StormOrdinal622
#define StormSBigNew StormOrdinal624
#define StormSBigPowMod StormOrdinal628
#define StormSBigShl StormOrdinal633
#define StormSBigSubtract StormOrdinal636
#define StormSBigToBinaryBuffer StormOrdinal638

inline void __cdecl operator delete(void *pMemory)
{
	if (pMemory)
		StormSMemFree(pMemory, "delete", -1, 0);
}
#ifndef __PLACEMENT_NEW_INLINE
#define __PLACEMENT_NEW_INLINE
inline void *__cdecl operator new(size_t, void *pMemory)
{
	return pMemory;
}
#endif
#define SRP_NEW(type) (new(StormSMemAlloc(sizeof(type), D2_THIS_FILE, __LINE__, 0)) type)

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

struct SRPLOGON
{
	char	szName[32];
	char	szPassword[32];
	BYTE	abPrivate[32];
	BYTE	abPublic[32];
	BYTE	abKey[40];
	BYTE	abProof[20];
};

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
