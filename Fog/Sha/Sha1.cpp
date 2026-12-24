#include <windows.h>
#include <stdlib.h>
#include "FogLinkNames.h"
#include "Sha/Sha1.h"

#define SHA_ROTL(x, n) _lrotl(x, n)

#define SHA_CHOOSE(x, y, z) ((~(x) & (z)) | ((x) & (y)))
#define SHA_PARITY(x, y, z) ((x) ^ (y) ^ (z))
#define SHA_MAJORITY(x, y, z) ((((x) | (z)) & (y)) | ((x) & (z)))

static __inline void Sha1StepChoose(DWORD a, DWORD &b, DWORD c, DWORD d, DWORD &e, DWORD &dwWord, DWORD dwAdd)
{
	e += SHA_ROTL(a, 5) + SHA_CHOOSE(b, c, d) + dwWord + dwAdd;
	dwWord = 0;
	b = SHA_ROTL(b, 30);
}

static __inline void Sha1StepParity(DWORD a, DWORD &b, DWORD c, DWORD d, DWORD &e, DWORD &dwWord, DWORD dwAdd)
{
	e += SHA_ROTL(a, 5) + SHA_PARITY(b, c, d) + dwWord + dwAdd;
	dwWord = 0;
	b = SHA_ROTL(b, 30);
}

static __inline void Sha1StepMajority(DWORD a, DWORD &b, DWORD c, DWORD d, DWORD &e, DWORD &dwWord, DWORD dwAdd)
{
	e += SHA_ROTL(a, 5) + SHA_MAJORITY(b, c, d) + dwWord + dwAdd;
	dwWord = 0;
	b = SHA_ROTL(b, 30);
}

#define SHA_FIVE_STEPS(pfnStep, k, i)          \
	pfnStep(a, b, c, d, e, adwWord[i], k);     \
	pfnStep(e, a, b, c, d, adwWord[i + 1], k); \
	pfnStep(d, e, a, b, c, adwWord[i + 2], k); \
	pfnStep(c, d, e, a, b, adwWord[i + 3], k); \
	pfnStep(b, c, d, e, a, adwWord[i + 4], k)

static BYTE sgabPadding[64] = {128};

void __fastcall Sha1Transform(DWORD *pdwState, const BYTE *pbBlock)
{
	DWORD adwWord[80];
	DWORD a, b, c, d, e;
	int i;

	for (i = 0; i < 16; i++)
	{
		adwWord[i] = (((((pbBlock[0] << 8) | pbBlock[1]) << 8) | pbBlock[2]) << 8) | pbBlock[3];
		pbBlock += 4;
	}
	do
	{
		DWORD dwWord = adwWord[i - 3] ^ adwWord[i - 8] ^ adwWord[i - 14] ^ adwWord[i - 16];
		adwWord[i] = SHA_ROTL(dwWord, 1);
		i++;
	} while (i < 80);
	a = pdwState[0];
	b = pdwState[1];
	c = pdwState[2];
	d = pdwState[3];
	e = pdwState[4];
	i = 0;
	do
	{
		SHA_FIVE_STEPS(Sha1StepChoose, 0x5a827999, i);
		i += 5;
	} while (i < 20);
	do
	{
		SHA_FIVE_STEPS(Sha1StepParity, 0x6ed9eba1, i);
		i += 5;
	} while (i < 40);
	do
	{
		SHA_FIVE_STEPS(Sha1StepMajority, 0x8f1bbcdc, i);
		i += 5;
	} while (i < 60);
	do
	{
		SHA_FIVE_STEPS(Sha1StepParity, 0xca62c1d6, i);
		i += 5;
	} while (i < 80);
	pdwState[0] += a;
	pdwState[1] += b;
	pdwState[2] += c;
	pdwState[3] += d;
	pdwState[4] += e;
}

void CSha1::Init(void)
{
	m_nBits = 0;
	m_adwState[0] = 0x67452301;
	m_adwState[1] = 0xefcdab89;
	m_adwState[2] = 0x98badcfe;
	m_adwState[3] = 0x10325476;
	m_adwState[4] = 0xc3d2e1f0;
}

void CSha1::Update(const void *pData, DWORD nBytes)
{
	const BYTE *pbData = (const BYTE *)pData;
	DWORD nUsed;

	nUsed = ((DWORD)m_nBits >> 3) & 63;
	m_nBits += (unsigned __int64)nBytes * 8;
	if (nUsed)
	{
		nBytes += nUsed;
		pbData -= nUsed;
		if (nBytes >= 64)
		{
			for (; nUsed < 64; nUsed++)
				m_abBlock[nUsed] = pbData[nUsed];
			Sha1Transform(m_adwState, m_abBlock);
			pbData += 64;
			nBytes -= 64;
			nUsed = 0;
		}
	}
	while (nBytes >= 64)
	{
		Sha1Transform(m_adwState, pbData);
		pbData += 64;
		nBytes -= 64;
	}
	for (; nUsed < nBytes; nUsed++)
		m_abBlock[nUsed] = pbData[nUsed];
}

void CSha1::Final(BYTE *pbDigest)
{
	BYTE abLength[8];
	unsigned __int64 nBits;
	DWORD dwState;
	int i;
	int j;

	nBits = m_nBits;
	for (i = 7; i >= 0; i--)
	{
		abLength[i] = (BYTE)nBits;
		nBits >>= 8;
	}
	Update(sgabPadding, ((55 - ((DWORD)m_nBits >> 3)) & 63) + 1);
	Update(abLength, 8);
	for (i = 0; i < 5; i++)
	{
		dwState = m_adwState[i];
		for (j = 3; j >= 0; j--)
		{
			pbDigest[i * 4 + j] = (BYTE)dwState;
			dwState >>= 8;
		}
	}
}
