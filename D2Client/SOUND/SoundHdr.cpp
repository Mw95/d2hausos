/* The statement logic of SoundHdrLoadTables, SoundHdrShutdown, SoundHdrMakeRoom, SoundHdrGetNumSounds and SoundHdrGetNumEnvirons follows redivivus (https://github.com/jaenster/redivivus), MIT License, Copyright (c) 2026 the Redivivus contributors; licence text: LICENSE-redivivus. */
#define D2_THIS_FILE "C:\\projects\\D2\\head\\Diablo2\\Source\\D2Client\\Sound\\SoundHdr.cpp"
#include "../D2Client.h"
#include "../DataTbls.h"
#include "D2Macros.h"
static int *sgpnSoundHdrSongs = 0;
SOUNDHEADER *sgptSoundHeaderTable = 0;
static int sgnSoundHdrSounds = 0;
SOUNDENVIRON *sgptSoundEnvironTable = 0;
static int sgnSoundHdrEnvirons = 0;
static int sgnSoundHdrFirstSong = 0;
static int sgnSoundHdrLastSong = 0;
static SOUNDHDRNODE *sgptSoundHdrLoaded = 0;
DWORD sgdwSoundHdrTick = 0;
DWORD sgdwSoundHdr10145f08 = 0;
DWORD sgdwSoundHdr10145f0c = 0;
DWORD sgdwSoundHdrAsyncCount = 0;
DWORD sgdwSoundHdrBudget = 0;
DWORD sgdwSoundHdrBytes = 0;

void __fastcall SoundHdrUpdateWaves(DWORD dwTick);
void __fastcall SoundHdrUnloadWave(int eSound);

#define ESOUNDENVIRON_NONE		0
#define ESOUNDDATASTATE_NONE	0
#define ESOUND_FIRST_LOCAL		2934
#define ESOUND_LAST_LOCAL		4656
#define ESOUND_FIRST_MUSIC		4657
#define ESOUND_LAST_MUSIC		4698

static void __fastcall SoundHdrLoadTables(void);

static void SoundHdrAsyncDone(SOUNDHEADER *ptHeader)
{
#line 64
	D2ASSERT(ptHeader->eDataState == ESOUNDDATASTATE_ASYNCLOADING);
	ptHeader->pbWaveData = AsyncDataGetBuffer(ptHeader->ptAsyncData);
	ptHeader->dwWaveSize = AsyncDataGetSize(ptHeader->ptAsyncData);
	ptHeader->eDataState = ESOUNDDATASTATE_LOADED;
	SoundChanReadHeaderWave(ptHeader);
	sgdwSoundHdrAsyncCount--;
}

SOUNDHEADER * __fastcall SoundHdrGet(int eSound)
{
	if (!sgptSoundHeaderTable)
		return NULL;
	if (eSound < ESOUND_NONE || eSound >= sgnSoundHdrSounds)
		return NULL;
	return &sgptSoundHeaderTable[eSound];
}

int __fastcall SoundHdrGetGroupFirst(int eSound)
{
	if (!sgptSoundHeaderTable)
		return 0;
	return SoundHdrGet(eSound)->nGroupFirst;
}

BYTE __fastcall SoundHdrGetGroupSize(int eSound)
{
	if (!sgptSoundHeaderTable)
		return 0;
	return SoundHdrGet(eSound)->GroupSize;
}

DWORD __fastcall SoundHdrGetLoop(int eSound)
{
	if (!sgptSoundHeaderTable)
		return 0;
	return SoundHdrGet(eSound)->Loop;
}

DWORD __fastcall SoundHdrGetPlayerLevelId(void)
{
	UNIT *ptPlayer;
	GAMEROOM *hRoom;

	ptPlayer = UnitGetPlayer();
	if (!ptPlayer)
		return 0;
	hRoom = UnitGetPathRoom(ptPlayer);
	if (!hRoom)
		return 0;
	return DungeonRoomGetLevelId(hRoom);
}

DWORD __fastcall SoundHdrGetPlayerSoundEnv(void)
{
	UNIT *ptPlayer;
	GAMEROOM *hRoom;
	DWORD dwLevel;

	dwLevel = 0;
	ptPlayer = UnitGetPlayer();
	if (ptPlayer)
	{
		hRoom = UnitGetPathRoom(ptPlayer);
		if (hRoom)
			dwLevel = DungeonRoomGetLevelId(hRoom);
	}
	if (!dwLevel)
		return 0;
	return (LvlTblsGetLevelData(dwLevel))->SoundEnv;
}

/* STAND-IN: dead functions: without a caller in 1.14d; the lines 64 - 252 around them are the same in 1.10 */
int __fastcall SoundHdrGetNumSounds(void)
{
	return sgnSoundHdrSounds;
}

int __fastcall SoundHdrGetNumEnvirons(void)
{
	return sgnSoundHdrEnvirons;
}

SOUNDENVIRON * __fastcall SoundHdrGetEnviron(int eSoundEnviron)
{
	if (sgptSoundEnvironTable && eSoundEnviron >= ESOUNDENVIRON_NONE && eSoundEnviron < sgnSoundHdrEnvirons)
		return &sgptSoundEnvironTable[eSoundEnviron];
	return NULL;
}

int __fastcall SoundHdrGetFirstSong(void)
{
	return sgnSoundHdrFirstSong;
}

int __fastcall SoundHdrGetLastSong(void)
{
	return sgnSoundHdrLastSong;
}

int * __fastcall SoundHdrGetSongs(void)
{
	return sgpnSoundHdrSongs;
}

void __fastcall SoundHdrInit(void)
{
	if (!D2SoundGetDirectSound())
		return;
	SoundHdrLoadTables();
	SoundChanInit();
	SoundInstInit();
	SoundSongInit();
	UnitSndInit();
	D2SoundSmpSetMasterVolume(255);
	sgdwSoundHdrTick = 0;
	sgdwSoundHdr10145f08 = 0;
	sgdwSoundHdr10145f0c = 0;
	sgdwSoundHdrAsyncCount = 0;
}

static void __fastcall SoundHdrLoadTables(void)
{
	EXCELFIELD atSoundCols[] =
	{
		{ "Filename",       EXCEL_TYPE_STRING, 59, 0 },
		{ "Volume",         EXCEL_TYPE_BYTE,   0,    60 },
		{ "Group Size",     EXCEL_TYPE_BYTE,   0,    61 },
		{ "Loop",           EXCEL_TYPE_BYTE,   0,    62 },
		{ "Fade In",        EXCEL_TYPE_BYTE,   0,    63 },
		{ "Fade Out",       EXCEL_TYPE_BYTE,   0,    64 },
		{ "Defer Inst",     EXCEL_TYPE_BYTE,   0,    65 },
		{ "Stop Inst",      EXCEL_TYPE_BYTE,   0,    66 },
		{ "Duration",       EXCEL_TYPE_WORD,   0,    67 },
		{ "Compound",       EXCEL_TYPE_WORD,   0,    69 },
		{ "Falloff",        EXCEL_TYPE_DWORD,  0,    71 },
		{ "Reverb",         EXCEL_TYPE_BYTE,   0,    75 },
		{ "Cache",          EXCEL_TYPE_BYTE,   0,    76 },
		{ "Async Only",     EXCEL_TYPE_BYTE,   0,    77 },
		{ "Priority",       EXCEL_TYPE_BYTE,   0,    78 },
		{ "Stream",         EXCEL_TYPE_BYTE,   0,    79 },
		{ "Stereo",         EXCEL_TYPE_BYTE,   0,    80 },
		{ "Tracking",       EXCEL_TYPE_BYTE,   0,    81 },
		{ "Solo",           EXCEL_TYPE_BYTE,   0,    82 },
		{ "Music Vol",      EXCEL_TYPE_BYTE,   0,    83 },
		{ "Block 1",        EXCEL_TYPE_DWORD,  0,    84 },
		{ "Block 2",        EXCEL_TYPE_DWORD,  0,    88 },
		{ "Block 3",        EXCEL_TYPE_DWORD,  0,    92 },
		{ "end",            EXCEL_TYPE_END,    0,    0 },
	};
	EXCELFIELD atEnvironCols[] =
	{
		{ "Song",               EXCEL_TYPE_DWORD,  0,    0 },
		{ "Day Ambience",       EXCEL_TYPE_DWORD,  0,    4 },
		{ "Night Ambience",     EXCEL_TYPE_DWORD,  0,    8 },
		{ "Day Event",          EXCEL_TYPE_DWORD,  0,    12 },
		{ "Night Event",        EXCEL_TYPE_DWORD,  0,    16 },
		{ "Event Delay",        EXCEL_TYPE_DWORD,  0,    20 },
		{ "Indoors",            EXCEL_TYPE_BYTE,   0,    24 },
		{ "Material 1",         EXCEL_TYPE_DWORD,  0,    28 },
		{ "Material 2",         EXCEL_TYPE_DWORD,  0,    32 },
		{ "EAX Environ",        EXCEL_TYPE_DWORD,  0,    36 },
		{ "EAX Env Size",       EXCEL_TYPE_DWORD,  0,    40 },
		{ "EAX Env Diff",       EXCEL_TYPE_DWORD,  0,    44 },
		{ "EAX Room Vol",       EXCEL_TYPE_DWORD,  0,    48 },
		{ "EAX Room HF",        EXCEL_TYPE_DWORD,  0,    52 },
		{ "EAX Decay Time",     EXCEL_TYPE_DWORD,  0,    56 },
		{ "EAX Decay HF",       EXCEL_TYPE_DWORD,  0,    60 },
		{ "EAX Reflect",        EXCEL_TYPE_DWORD,  0,    64 },
		{ "EAX Reflect Delay",  EXCEL_TYPE_DWORD,  0,    68 },
		{ "EAX Reverb",         EXCEL_TYPE_DWORD,  0,    72 },
		{ "EAX Rev Delay",      EXCEL_TYPE_DWORD,  0,    76 },
		{ "EAX Room Roll",      EXCEL_TYPE_DWORD,  0,    80 },
		{ "EAX Air Absorb",     EXCEL_TYPE_DWORD,  0,    84 },
		{ "end",                EXCEL_TYPE_END,    0,    0 },
	};
	char szPath[MAX_PATH];
	DWORD dwSize;
	char *pBuffer;
	EXCELFILE *hFile;
	int i;
	int eSound;
	int nFirst;
	int nGroup;
	int nSong;
	int nSongs;
	SOUNDENVIRON *ptEnviron;
	SOUNDHEADER *ptHeader;
	BYTE nBlock;

#line 252
	D2ASSERT(sgptSoundHeaderTable == NULL);
	D2ASSERT(sgptSoundEnvironTable == NULL);

	wsprintfA(szPath, "%s\\sounds.txt", "DATA\\GLOBAL\\EXCEL");
	pBuffer = (char *)ArchiveAllocBufferAndRead(D2WinArchiveGetArchive(),
		szPath, &dwSize, D2_THIS_FILE, __LINE__);
	hFile = ExcelOpen(pBuffer, dwSize);
	sgnSoundHdrSounds = ExcelGetRowCount(hFile);
#line 262
	sgptSoundHeaderTable = (SOUNDHEADER *)D2ALLOC2(sgnSoundHdrSounds * sizeof(SOUNDHEADER));
	memset(sgptSoundHeaderTable, 0, sgnSoundHdrSounds * sizeof(SOUNDHEADER));
	ExcelReadRecords(hFile, atSoundCols, sgptSoundHeaderTable, sgnSoundHdrSounds, sizeof(SOUNDHEADER));
	ExcelClose(hFile);

	wsprintfA(szPath, "%s\\soundenviron.txt", "DATA\\GLOBAL\\EXCEL");
	pBuffer = (char *)ArchiveAllocBufferAndRead(D2WinArchiveGetArchive(),
		szPath, &dwSize, D2_THIS_FILE, __LINE__);
	hFile = ExcelOpen(pBuffer, dwSize);
	sgnSoundHdrEnvirons = ExcelGetRowCount(hFile);
#line 274
	sgptSoundEnvironTable = (SOUNDENVIRON *)D2ALLOC2(sgnSoundHdrEnvirons * sizeof(SOUNDENVIRON));
	memset(sgptSoundEnvironTable, 0, sgnSoundHdrEnvirons * sizeof(SOUNDENVIRON));
	ExcelReadRecords(hFile, atEnvironCols, sgptSoundEnvironTable, sgnSoundHdrEnvirons, sizeof(SOUNDENVIRON));
	ExcelClose(hFile);

	nFirst = 0;
	nGroup = 1;
	for (eSound = 1; eSound < sgnSoundHdrSounds; eSound++)
	{
		ptHeader = &sgptSoundHeaderTable[eSound];
		if (nFirst != 0 && eSound >= nFirst && eSound < nFirst + nGroup)
			ptHeader->nGroupFirst = nFirst;
		else
			ptHeader->nGroupFirst = eSound;
		if (ptHeader->GroupSize)
		{
			nFirst = eSound;
			nGroup = ptHeader->GroupSize;
		}
		else
			ptHeader->GroupSize = 1;
		for (nBlock = 0; nBlock < 3; nBlock++)
		{
			if (ptHeader->adwBlocks[nBlock] == -1)
				break;
		}
		ptHeader->bNumBlocks = nBlock;
	}

	sgnSoundHdrFirstSong = sgnSoundHdrSounds;
	sgnSoundHdrLastSong = 0;
	ptEnviron = sgptSoundEnvironTable;
	for (i = 0; i < sgnSoundHdrEnvirons; i++, ptEnviron++)
	{
		nSong = ptEnviron->nSong;
		if (nSong > 0)
		{
			if (nSong < sgnSoundHdrFirstSong)
				sgnSoundHdrFirstSong = nSong;
			if (nSong > sgnSoundHdrLastSong)
				sgnSoundHdrLastSong = nSong;
		}
	}
	nSongs = sgnSoundHdrLastSong - sgnSoundHdrFirstSong + 1;
#line 327
	sgpnSoundHdrSongs = (int *)D2ALLOC2(nSongs * sizeof(int));
	memset(sgpnSoundHdrSongs, 0, nSongs * sizeof(int));
}

void __fastcall SoundHdrShutdown(void)
{
	int eSound;

	if (!D2SoundGetDirectSound())
		return;
	SoundChanStopAll();
	SoundInstStopAll();
	SoundInstShutdown();
	SoundChanShutdownForHdr();
	if (sgptSoundEnvironTable)
	{
#line 385
		D2FREE2(sgptSoundEnvironTable);
		sgptSoundEnvironTable = NULL;
		sgnSoundHdrEnvirons = 0;
	}
	if (sgptSoundHeaderTable)
	{
		for (eSound = 1; eSound < sgnSoundHdrSounds; eSound++)
			SoundHdrUnloadWave(eSound);
#line 398
		D2FREE2(sgptSoundHeaderTable);
		sgptSoundHeaderTable = NULL;
		sgnSoundHdrSounds = 0;
	}
	sgnSoundHdrFirstSong = 0;
	sgnSoundHdrLastSong = 0;
}

void __fastcall SoundHdrChangeRefCount(int eSound, int nDelta)
{
	SOUNDHEADER *ptFirst;
	SOUNDHEADER *ptHeader;
	int eMember;

	if (!eSound || !sgptSoundHeaderTable)
		return;
	ptFirst = SoundHdrGet(eSound);
	if (!ptFirst)
		return;
	if (!ptFirst->dwRefCount && nDelta == -1)
		return;
	for (eMember = ptFirst->nGroupFirst; eMember < ptFirst->nGroupFirst + ptFirst->GroupSize; eMember++)
	{
		ptHeader = SoundHdrGet(eMember);
#line 476
		D2ASSERT(ptHeader->dwRefCount > 0 || nDelta != -1);
		ptHeader->dwRefCount += nDelta;
	}
}

void __fastcall SoundHdrClearRefCount(int eSound)
{
	SOUNDHEADER *ptHeader;
	int eMember;

	if (!eSound)
		return;
	ptHeader = SoundHdrGet(eSound);
	if (!ptHeader)
		return;
	for (eMember = ptHeader->nGroupFirst; eMember < ptHeader->nGroupFirst + ptHeader->GroupSize; eMember++)
		SoundHdrGet(eMember)->dwRefCount = 0;
}

void __fastcall SoundHdrUpdateWaves(DWORD dwTick)
{
	BOOL fFirst;
	int eSound;
	SOUNDHEADER *ptHeader;

	if (!sgptSoundHeaderTable)
		return;
	fFirst = dwTick == 0;
	if (dwTick && dwTick - sgdwSoundHdr10145f08 < 25)
		return;
	for (eSound = 1; eSound <= ESOUND_FIRST_LOCAL - 1; eSound++)
	{
		ptHeader = &sgptSoundHeaderTable[eSound];
		if (ptHeader->eDataState == ESOUNDDATASTATE_NONE && (ptHeader->dwRefCount || ptHeader->Cache))
		{
			if (!fFirst && (sgdwSoundHdrAsyncCount >= 15 || dwTick - sgdwSoundHdr10145f0c < 250))
				continue;
			SoundHdrLoadWave(eSound, fFirst, TRUE);
		}
		if (ptHeader->eDataState == ESOUNDDATASTATE_ASYNCLOADING && AsyncDataIsLoaded(ptHeader->ptAsyncData))
			SoundHdrAsyncDone(ptHeader);
	}
	sgdwSoundHdr10145f08 = dwTick;
}
DWORD __fastcall SoundHdrGetTick(void)
{
	return sgdwSoundHdrTick;
}

void __fastcall SoundHdrUpdateFrame(void)
{
	if (!SoundChanGetActive())
		return;
	SoundEnvUpdate(sgdwSoundHdrTick);
	SoundSongUpdate(sgdwSoundHdrTick);
	SoundHdrUpdateWaves(sgdwSoundHdrTick);
	SoundInstUpdate(sgdwSoundHdrTick);
	SoundChanReleaseFinished();
	sgdwSoundHdrTick++;
	Sleep(0);
}

void __fastcall SoundHdrStopAll(void)
{
	SoundChanStopAll();
	SoundInstStopAll();
}

void __fastcall SoundHdrUnloadWave(int eSound)
{
	SOUNDHEADER *ptHeader;

	ptHeader = SoundHdrGet(eSound);
	if (ptHeader->eDataState == ESOUNDDATASTATE_NONE)
		return;
#line 601
	D2ASSERT(!SoundChannelFind(eSound));
	sgdwSoundHdrBytes -= ptHeader->dwWaveSize;
	D2SoundUtilListRemove((D2SOUNDLISTNODE **)&sgptSoundHdrLoaded, (void *)eSound);
	ptHeader->dwLastUseTick = 0;
	if (ptHeader->ptAsyncData)
	{
		AsyncDataFree(ptHeader->ptAsyncData);
		ptHeader->ptAsyncData = 0;
	}
	else
	{
#line 626
		D2FREE2(ptHeader->pbWaveData);
	}
	ptHeader->pbWaveData = NULL;
	ptHeader->eDataState = ESOUNDDATASTATE_NONE;
}

static BOOL SoundHdrMakeRoom(DWORD dwSize, BOOL fAll, BOOL fRecent)
{
	SOUNDHDRNODE *ptNode;
	SOUNDHEADER *ptOther;
	int eOther;
	DWORD dwLimit;
	DWORD dwNow;
	BOOL fFreed;
	int nPass;

	dwLimit = sgdwSoundHdrBytes - dwSize;
	dwNow = sgdwSoundHdrTick;
	while (sgdwSoundHdrBytes > dwLimit)
	{
		fFreed = FALSE;
		for (nPass = 0; nPass <= 1; nPass++)
		{
			for (ptNode = sgptSoundHdrLoaded; ptNode; ptNode = ptNode->ptNext)
			{
				eOther = ptNode->eSound;
				ptOther = SoundHdrGet(eOther);
				if (nPass == 0 && (ptOther->dwRefCount || ptOther->Cache))
					continue;
				if (fRecent && dwNow - ptOther->dwLastUseTick < 750)
					continue;
				if (SoundChannelFind(eOther))
					continue;
				SoundHdrUnloadWave(eOther);
				fFreed = TRUE;
				break;
			}
			if (!fAll)
				break;
		}
		if (!fFreed)
			return FALSE;
	}
	return TRUE;
}

void __fastcall SoundHdrLoadWave(int eSound, BOOL fWait, BOOL fRecent)
{
	SOUNDHEADER *ptHeader;
	DWORD dwNow;
	DWORD dwNow2;
	DWORD dwLimit;
	DWORD dwSize;
	char szFilename[MAX_SOUND_PATH];
	DWORD *pdwSize;
	ASYNCDATA *hAsync;
	HANDLE hFile;

	ptHeader = SoundHdrGet(eSound);
	dwNow = sgdwSoundHdrTick;
	if (ptHeader->bUnplayable)
		return;
	if (ptHeader->eDataState == ESOUNDDATASTATE_LOADED)
		return;
	if (ptHeader->eDataState == ESOUNDDATASTATE_ASYNCLOADING && !fWait)
		return;
	if (ptHeader->eDataState == ESOUNDDATASTATE_ASYNCLOADING && fWait)
	{
		SoundHdrAsyncDone(ptHeader);
		return;
	}
	if (ptHeader->eDataState != ESOUNDDATASTATE_NONE)
		return;
	SoundHdrWriteFilename(eSound, szFilename);
	if (!SafesockOpenStormFile(szFilename, &hFile))
	{
		ptHeader->bUnplayable = 1;
		return;
	}
	dwSize = SafesockGetStormFileSize(hFile, 0);
	SafesockCloseStormFile(hFile);
	if (sgdwSoundHdrBytes + dwSize > sgdwSoundHdrBudget)
	{
		if (!SoundHdrMakeRoom(sgdwSoundHdrBytes + dwSize - sgdwSoundHdrBudget, fWait, fRecent))
		{
			sgdwSoundHdr10145f0c = dwNow;
			return;
		}
	}
	if (fWait)
	{

		pdwSize = &ptHeader->dwWaveSize;
		ptHeader->pbWaveData = ArchiveAllocBufferAndRead(D2WinArchiveGetArchive(),
#line 769
			szFilename, pdwSize, D2_THIS_FILE, __LINE__);
		D2ASSERT(ptHeader->pbWaveData && ptHeader->dwWaveSize);
		sgdwSoundHdrBytes += ptHeader->dwWaveSize;
		SoundHdrMarkWaveUsed(eSound);
		ptHeader->eDataState = ESOUNDDATASTATE_LOADED;
		SoundChanReadHeaderWave(ptHeader);
		return;
	}
#line 795
	hAsync = AsyncDataLoad(0, szFilename, 1, 0, -1, 0, 0, -2, D2_THIS_FILE, __LINE__);
	ptHeader->ptAsyncData = hAsync;
	if (!ptHeader->ptAsyncData)
		return;
	ptHeader->dwWaveSize = AsyncDataGetSize(ptHeader->ptAsyncData);
	sgdwSoundHdrBytes += ptHeader->dwWaveSize;
	SoundHdrMarkWaveUsed(eSound);
	ptHeader->eDataState = ESOUNDDATASTATE_ASYNCLOADING;
	sgdwSoundHdrAsyncCount++;
}

float __fastcall SoundHdrGetFalloffNear(int eSound)
{
	switch (SoundHdrGet(eSound)->Falloff)
	{
	case 0:
		return 60.0f;
	case 1:
		return 60.0f;
	case 2:
		return 200.0f;
	case 3:
		return 400.0f;
	case 4:
		return 2000.0f;
	default:
		return 60.0f;
	}
}

float __fastcall SoundHdrGetFalloffFar(int eSound)
{
	switch (SoundHdrGet(eSound)->Falloff)
	{
	case 0:
		return 400.0f;
	case 2:
		return 1000.0f;
	case 3:
		return 1500.0f;
	case 4:
		return 2000.0f;
	case 1:
	default:
		return 700.0f;
	}
}

int __fastcall SoundHdrRollGroupSound(int eSound)
{
	SOUNDHEADER *ptHeader;
	int nAvoid;
	int nSound;
	int i;
	BOOL fPlayed;

	if (!sgptSoundHeaderTable)
		return eSound;
	ptHeader = SoundHdrGet(eSound);
	if (ptHeader->GroupSize <= 1)
		return eSound;
	nAvoid = ptHeader->GroupSize - 1;
	if (nAvoid >= 2)
		nAvoid = 2;
	if (ptHeader->GroupSize <= 3 && !SoundSongRollBelow(ptHeader->GroupSize + 1))
		nAvoid--;
	do
	{
		nSound = SoundSongRollBelow(ptHeader->GroupSize) + eSound;
		fPlayed = FALSE;
		for (i = 0; i < nAvoid; i++)
		{
			if (nSound == (&ptHeader->nLastPlayed)[i])
			{
				fPlayed = TRUE;
				break;
			}
		}
	}
	while (fPlayed);
	return nSound;
}

void __fastcall SoundHdrSetWaveBudget(DWORD dwBytes)
{
	sgdwSoundHdrBudget = dwBytes;
}

void __fastcall SoundHdrWriteFilename(int eSound, char *szFilename)
{
	SOUNDHEADER *ptHeader;

	ptHeader = SoundHdrGet(eSound);
	if (eSound >= ESOUND_FIRST_LOCAL && eSound <= ESOUND_LAST_LOCAL)
		strcpy(szFilename, "DATA\\LOCAL");
	else
		strcpy(szFilename, "DATA\\GLOBAL");
	if (eSound >= ESOUND_FIRST_MUSIC && eSound <= ESOUND_LAST_MUSIC)
		strcat(szFilename, "\\MUSIC\\");
	else
		strcat(szFilename, "\\SFX\\");
#line 939
	D2ASSERT(strlen(szFilename) + strlen(ptHeader->szFilename) < MAX_SOUND_PATH);
	strcat(szFilename, ptHeader->szFilename);
}

void __fastcall SoundHdrMarkWaveUsed(int eSound)
{
	SoundHdrGet(eSound)->dwLastUseTick = sgdwSoundHdrTick;
	D2SoundUtilListRemove((D2SOUNDLISTNODE **)&sgptSoundHdrLoaded, (void *)eSound);
	D2SoundUtilListAppend((D2SOUNDLISTNODE **)&sgptSoundHdrLoaded, (void *)eSound);
}

void __fastcall SoundHdrNothing(void)
{
}
