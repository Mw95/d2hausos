#ifndef D2RE_GAME_H
#define D2RE_GAME_H

#include <windows.h>

#pragma pack(push, 1)
struct INIT_PARAMS
{
	BOOL fExpansion;
	BYTE bWindow;
	BYTE b3dfx;
	BYTE bOpenGL;
	BYTE bRave;
	BYTE bD3D;
	BYTE bPerspective;
	BYTE bQuality;
	DWORD dwGamma;
	BYTE bVSync;
	DWORD dwFrameRate;
	DWORD dwGameType;
	WORD wJoinId;
	char szGameName[24];
	char szServerIp[24];
	char szBattleNetIp[24];
	char szMcpIp[24];
	BYTE field_076[4];
	BYTE bNoPk;
	BYTE bOpenC;
	BYTE bAmazon;
	BYTE bPaladin;
	BYTE bSorceress;
	BYTE bNecromancer;
	BYTE bBarbarian;
	BYTE field_085[2];
	BYTE bInvincible;
	BYTE abAccountLogin[48];
	char szName[16];
	BYTE field_0c2[8];
	char szCharRealm[24];
	BYTE abSummary[256];
	BYTE bCTemp;
	BYTE bClass;
	WORD wCharFlags;
	BYTE bNoMonsters;
	DWORD dwMonsterClass;
	BYTE bMonsterInfo;
	DWORD dwMonsterDebug;
	BYTE bRare;
	BYTE bUnique;
	BYTE field_1da[2];
	int nAct;
	BYTE bNoPreload;
	BYTE bDirect;
	BYTE bLowEnd;
	BYTE bNoCompress;
	WORD wArena;
	DWORD dwGameFlags;
	BYTE field_1ea[3];
	BYTE bDifficulty;
	BOOL(__cdecl *pfnAlwaysTrue)(void);
	BYTE bTxt;
	BYTE bLog;
	BYTE bMsgLog;
	BYTE bSafeMode;
	BYTE bNoSave;
	DWORD dwSeed;
	BYTE bCheats;
	BYTE bTeen;
	BYTE bNoSound;
	BYTE bQuests;
	BYTE field_1f9;
	BYTE bBuild;
	DWORD dwComInt;
	BYTE abGameToken[4];
	char szRealm[24];
	BYTE bGamePassword;
	BYTE field_21b[279];
	BYTE bSkipToBnet;
	BYTE bConnectMode;
	BYTE bShownLogo;
	BYTE field_335;
	BYTE abChannel[32];
	BYTE abFirstChannel[32];
	BYTE abCharGfx[16];
	BYTE abCharColors[16];
	BYTE bCharLevel;
	BYTE bCharLadder;
	DWORD dwPasswordHash;
	DWORD dwPasswordLength;
	WORD wCharSaveFlags;
};
#pragma pack(pop)

enum
{
	OPTION_FLAG = 0,
	OPTION_INT = 1,
	OPTION_STRING = 2,
};

#endif
