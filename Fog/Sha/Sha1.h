#ifndef D2RE_SHA1_H
#define D2RE_SHA1_H

class CSha1
{
public:
	void Init(void);
	void Update(const void *pData, DWORD nBytes);
	void Final(BYTE *pbDigest);

private:
	unsigned __int64 m_nBits;
	DWORD m_adwState[5];
	BYTE m_abBlock[64];
};

#endif
