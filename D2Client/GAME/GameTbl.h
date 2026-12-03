#ifndef D2RE_D2CLIENT_GAMETBL_H
#define D2RE_D2CLIENT_GAMETBL_H

#include "CelList.h"

#define TAG_SGAMEDATA				".?AUSGAMEDATA@@"
#define TAG_SGAMEDATA_CHUNK			".?AV?$TSHashObjectChunk@USGAMEDATA@@VHASHKEY_NONE@@@@"
#define TAG_SGAMEDATA_LIST			".?AV?$TSExplicitList@USGAMEDATA@@$0?CCCCCCCD@@@"

struct SGAMEDATA : TSHashObject<SGAMEDATA, HASHKEY_NONE>
{
 	DWORD		unobserved_18[12364 / 4];
};

inline const char *StormTypeTag(SGAMEDATA *) { return TAG_SGAMEDATA; }
inline const char *StormTypeTag(TSHashObjectChunk<SGAMEDATA, HASHKEY_NONE> *) { return TAG_SGAMEDATA_CHUNK; }
inline const char *StormTypeTag(TSExplicitList<SGAMEDATA, (int)0xCCCCCCCD> *) { return TAG_SGAMEDATA_LIST; }

typedef struct HSGAMEDATA__ { int unused; } *HSGAMEDATA;
typedef struct HSGAMEDATALOCK__ { int unused; } *HSGAMEDATALOCK;

typedef TSExportTableSync<SGAMEDATA, HSGAMEDATA, HSGAMEDATALOCK, CCritSect, 0> GAMEDATATBL;

inline void GameDataTblConstruct(CLIENTGAMEDATATBL *ptStorage) { ((GAMEDATATBL *)ptStorage)->GAMEDATATBL::TSExportTableSync(); }
inline void GameDataTblDestruct(CLIENTGAMEDATATBL *ptStorage)
{
	((GAMEDATATBL *)ptStorage)->GAMEDATATBL::~GAMEDATATBL();
}

inline CLIENTGAMEDATATBL::CLIENTGAMEDATATBL() { GameDataTblConstruct(this); }
inline CLIENTGAMEDATATBL::~CLIENTGAMEDATATBL() { GameDataTblDestruct(this); }

#endif
