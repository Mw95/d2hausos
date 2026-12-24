#ifndef BNCONNECT_H
#define BNCONNECT_H

typedef char BNNAME[256];
typedef char BNHOSTNAME[256];
typedef char BNSERVERLIST[512];
typedef char *BNADDRLIST[2];
typedef DWORD BNMESSAGEDWORDS[NUM_BNMESSAGES];

extern BNNAME sgszName;
extern BNHOSTNAME sgszGateway;
extern u_long sgdwHostAddress;
extern int sgnStage;
extern HOSTENT sgtHostEnt;
extern BNADDRLIST sgapszHostAddrs;
extern BNRESOLVE sgtResolve;
extern BNSERVERLIST sgszServers;
extern SAFESOCK *sgptConnection;
extern LONG sglPumps;
extern BOOL sgfConnected;
extern BOOL sgfAbort;
extern LONG sglConnectThreads;
extern BNMESSAGEDWORDS sgadwResult;
extern DWORD sgdwCDKeyReplyCode;
extern DWORD sgdwCreateAccountResult;
extern BNMESSAGEDWORDS sgafHandled;
extern BNNAME sgszCDKeyText;
extern BOOL sgfCancelled;
DWORD WINAPI BnConnectPump(LPVOID pArg);
BOOL __fastcall BnConnectSetName(const char *pszName);
BOOL __fastcall BnConnectOnLobbyNotification(BYTE *pbData, DWORD dwLength);
BOOL __fastcall BnConnectOnExtraWork(BYTE *pbData, DWORD dwLength);
BOOL __fastcall BnConnectOnExtraWorkAlways(BYTE *pbData, DWORD dwLength);
void __fastcall BnConnectSetStage(int nStage);
BOOL __fastcall BnConnectRequestServerIni(void);
BOOL __fastcall BnConnectSetCancelled(void);
DWORD __fastcall BnConnectGetCreateAccountResult(void);
DWORD __fastcall BnConnectGetChangePasswordResult(void);
BOOL __fastcall BnConnectReset(void);
BOOL __fastcall BnConnectDispatch(BYTE bMessage, BYTE *pbData, DWORD dwLength);

static __inline int BnConnectSendMessage(BYTE bMessage, const void *pData, DWORD dwLength)
{
	BNHEADER tHeader;
	BYTE abBuffer[8192];
	DWORD dwSize;

	tHeader.bSignature = 255;
	tHeader.bMessage = bMessage;
	tHeader.wLength = (WORD)(dwLength + sizeof(tHeader));
	if (!sgptConnection || sgfAbort)
	{
		BnConnectSetCancelled();
		return 0;
	}
	if (!pData)
		dwLength = 0;
	dwSize = dwLength + sizeof(tHeader);
	SMemCopy(abBuffer, &tHeader, sizeof(tHeader));
	if (pData && dwSize < sizeof(abBuffer))
		SMemCopy(abBuffer + sizeof(tHeader), pData, dwLength);
	return SafesockSend(sgptConnection, (const char *)abBuffer, dwSize);
}

extern BOOL sgfEmailWanted;

#endif
