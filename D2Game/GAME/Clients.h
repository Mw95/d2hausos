#ifndef D2RE_D2GAME_CLIENTS_H
#define D2RE_D2GAME_CLIENTS_H

#include "../D2game.h"

CLIENT *__fastcall ClientsFindInGame(GAME *ptGame, DWORD dwClientId);
UNIT *__stdcall ClientGetPlayerUnit(CLIENT *ptClient, BOOL bNoCheck);
DWORD __fastcall ClientTestSeesOtherTags(CLIENT *ptClient);

void __fastcall ClientSetRoom(CLIENT *ptClient, GAMEROOM *hRoom);
BYTE __fastcall ClientGetAct(CLIENT *ptClient);
void __fastcall ClientSetAct(CLIENT *ptClient, BYTE bAct);
void __fastcall ClientSetDataRequested(CLIENT *ptClient);
DWORD __fastcall ClientGetChecksum(CLIENT *ptClient);
void __fastcall ClientSetChecksum(CLIENT *ptClient, DWORD dwValue);
void __fastcall ClientSetState(CLIENT *ptClient, DWORD dwState);
void __fastcall ClientSetField42c(CLIENT *ptClient, DWORD dwValue);
void __fastcall ClientSetSaveField2c(CLIENT *ptClient, DWORD dwValue);
DWORD __fastcall ClientGetSaveField2c(CLIENT *ptClient);
GAME *__fastcall ClientGetGame(CLIENT *ptClient);
WORD __fastcall ClientGetGuildField(CLIENT *ptClient);
void __fastcall ClientGetGuildTag(CLIENT *ptClient, DWORD *pdwValue);
void __fastcall ClientGetGuildName(CLIENT *ptClient, char *pszOut);
void __fastcall ClientsInitLists(void);
int __fastcall ClientsCountExpansion(void);
void __fastcall ClientsTermLists(void);
void __fastcall ClientPlacePlayer(CLIENT *ptClient, UNIT *hUnit, GAME *ptGame, GAMEROOM *hRoom, int nX, int nY);
void __fastcall ClientsInitGame(GAME *ptGame);
void __fastcall ClientsRemove(GAME *ptGame, DWORD dwClientId, BOOL fReport);
void __fastcall ClientsFreeAll(GAME *ptGame);
void __fastcall ClientUpdateNearPlayers(CLIENT *ptClient, DWORD dwMaxNear);
void __fastcall ClientUpdateRoom(GAME *ptGame, CLIENT *ptClient);
BOOL __fastcall ClientsIsInGame(GAME *ptGame, DWORD dwClientId);
DWORD __fastcall ClientGetId(CLIENT *ptClient);
DWORD __fastcall ClientGetSaveField34(CLIENT *ptClient);
DWORD __fastcall ClientGetFlags(CLIENT *ptClient);
char *__fastcall ClientGetName(CLIENT *ptClient);
BOOL __fastcall ClientsIsInState(DWORD dwClientId, DWORD dwState);
void __fastcall ClientsUpdatePing(DWORD dwClientId, DWORD dwTick, DWORD dwDelay);
BOOL __fastcall ClientsIdIsFree(DWORD dwClientId, char *pszName);
DWORD __fastcall ClientsGetIdByName(const char *szName);
BOOL __fastcall ClientsNameIsFree(const char *szName, char *pszName);
BOOL __fastcall ClientsAppendData(DWORD dwClientId, const BYTE *pbData, int nLength, int nTotal, BOOL fDataRequested, DWORD dwUnused6, DWORD dwUnused7);
void __fastcall ClientFreeBuffer(CLIENT *ptClient);
DWORD __fastcall ClientTestDataSending(CLIENT *ptClient);
void __fastcall ClientSetHost(CLIENT *ptClient);
DWORD __fastcall ClientIsHost(CLIENT *ptClient);
CLIENT *__fastcall ClientsGetFirst(GAME *ptGame);
CLIENT *__fastcall ClientsGetNext(CLIENT *ptClient);
void __fastcall ClientGetGuildEmblem(CLIENT *ptClient, BYTE *pbEmblemIcon, BYTE *pbEmblemColor1, BYTE *pbEmblemColor2);
CLIENTSENTSTATS *__fastcall ClientGetSentStats(CLIENT *hClient);
DWORD __fastcall ClientTestFlags(CLIENT *ptClient, WORD wMask);

BOOL __fastcall ClientSeesUnit(UNIT *hUnit, CLIENT *ptClient);

void __fastcall ClientSetPair(CLIENT *ptClient, int nIndex, int nSkillId, DWORD dwHand, DWORD dwItemId);

void __fastcall ClientSetStep(CLIENT *ptClient, int nLow, int nHigh);

int __fastcall ClientLoadCharacter(CLIENT *ptClient, GAME *ptGame, DWORD dwArg, DWORD dwArg2, DWORD dwArg3, DWORD dwArg4);
BYTE __fastcall ClientsGetWeaponSwitch(CLIENT *ptClient);
void __fastcall ClientsSetWeaponSwitch(CLIENT *ptClient, BYTE bSwitch);
void __fastcall ClientsSetExpLoss(CLIENT *ptClient, int nExpLoss);
void __fastcall ClientSetLifeManaUnit(CLIENT *ptClient, UNIT *hUnit);
void __fastcall ClientChangeFlags(CLIENT *ptClient, WORD wMask, BOOL bSet);
int __fastcall ClientsGetExpLoss(CLIENT *ptClient);
DWORD __fastcall ClientGetClass(CLIENT *ptClient);
void __fastcall ClientSetClass(CLIENT *ptClient, DWORD dwClass);
void __fastcall ClientSetFlags(CLIENT *ptClient, WORD wFlags);
void __fastcall ClientSetPlayerUnit(CLIENT *ptClient, UNIT *hUnit);
BYTE __fastcall ClientGetCharTemplate(CLIENT *ptClient);
BYTE * __fastcall ClientGetBuffer(CLIENT *ptClient);
int __fastcall ClientGetBufferUsed(CLIENT *ptClient);
void __fastcall ClientSetBuffer(CLIENT *ptClient, const BYTE *pbData, int nSize);
void __fastcall ClientSetDataSending(CLIENT *ptClient);
void __fastcall ClientGetPair(CLIENT *ptClient, int nIndex, int *pnSkillId, DWORD *pdwHand, DWORD *pdwItemId);
void __fastcall ClientMarkNew(CLIENT *ptClient);
void __fastcall ClientSetGuildField(CLIENT *ptClient, WORD wValue);
void __fastcall ClientSetGuildTag(CLIENT *ptClient, const DWORD *pdwValue);
void __fastcall ClientSetGuildName(CLIENT *ptClient, const char *pszValue);
void __fastcall ClientSetGuildEmblem(CLIENT *ptClient, BYTE bEmblemIcon, BYTE bEmblemColor1, BYTE bEmblemColor2);

void __fastcall ClientQueueAppend(CLIENT *ptClient, CLIENTNODE178 *ptNode);
void __fastcall ClientQueuePushFront(CLIENT *ptClient, CLIENTNODE178 *ptNode);
CLIENTNODE178 *__fastcall ClientQueuePop(CLIENT *ptClient);
CLIENTNODE178 *__fastcall ClientGetQueueTail(CLIENT *ptClient);
CLIENTNODE178 *__fastcall ClientGetQueueHead(CLIENT *ptClient);
void __fastcall ClientGetAccount(CLIENT *ptClient, char *szOut);
void __fastcall ClientGetTokenResult(CLIENT *ptClient, DWORD *pdwOut);
void __fastcall ClientGetDatabase(CLIENT *ptClient, DWORD *pdwOut);
void __fastcall ClientSetDatabase(CLIENT *ptClient, DWORD dwDatabase);
void __fastcall ClientMarkLongMove(GAME *ptGame, UNIT *hUnit);
BOOL __fastcall ClientLongMovesFull(GAME *ptGame, UNIT *hUnit);
void __fastcall GuildsClientCreated(CLIENT *ptClient, int nRank, BOOL fNew);
#endif
