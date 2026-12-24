#ifndef D2RE_D2GAME_ITEMMODE_H
#define D2RE_D2GAME_ITEMMODE_H

#include "../D2game.h"

struct ITEMHANDINFO;
struct ITEMCODELIST;

void __fastcall ITEMSModeStatChanged(void *pContext, UNIT *hUnit, UNIT *hItem, int nKey, int nOld, int nNew);
void ITEMSModeAddItemSkill(UNIT *hUnit, UNIT *hItem);
void __fastcall ITEMSModeRemoveEffects(GAME *ptGame, UNIT *hItem, UNIT *hUnit, BOOL fForce, BOOL fClamp);
BOOL __fastcall ITEMSModeCanTakeQuestItem(GAME *ptGame, UNIT *hUnit, UNIT *hItem);
void __fastcall ITEMSModePickupToCursor(GAME *ptGame, UNIT *hUnit, DWORD dwItemId, int *pnResult);
void __fastcall ITEMSModePickupGold(GAME *ptGame, UNIT *hUnit, UNIT *hGold);
BOOL __fastcall ITEMSModeFindBodyLoc(UNIT *hUnit, UNIT *hItem, int *pnLoc, BOOL fNoFit);
BOOL __fastcall ITEMSModePickupToInventory(GAME *ptGame, UNIT *hUnit, DWORD dwItemId, int *pnResult);
void __fastcall ITEMSModeDropCursorItem(GAME *ptGame, UNIT *hUnit, DWORD dwItemId);
BOOL __fastcall ITEMSModePlaceCursorItem(const char *szFile, int nLine, GAME *ptGame, UNIT *hUnit, DWORD dwItemId, int nX, int nY, BOOL fAnywhere, BOOL fSend, void *hOtherInventory);
BOOL __fastcall ITEMSModeTakeToCursor(GAME *ptGame, UNIT *hUnit, DWORD dwItemId, int *pnResult, int nSend, BOOL fFlag20, void *hOtherInventory, BOOL fForce);
void __fastcall ITEMSModeRemoveSetBonus(UNIT *hUnit, UNIT *hItem, BOOL fForce);
void __fastcall ITEMSModeApplyHirelingEffects(GAME *ptGame, UNIT *hItem, UNIT *hUnit, BOOL fForce);
void __fastcall ITEMSModeRecheckEquipment(GAME *ptGame, UNIT *hUnit, BOOL fSend);
void __fastcall ITEMSModeCheckEquipment(GAME *ptGame, UNIT *hUnit, BOOL fRecheck, BOOL fSend);
void __fastcall ITEMSModeApplyEffects(GAME *ptGame, UNIT *hItem, UNIT *hUnit, BOOL fForce);
BOOL __fastcall ITEMSModeEquipCursorItem(GAME *ptGame, UNIT *hUnit, DWORD dwItemId, BYTE bLoc, BOOL fNoFitTest, int *pnResult);
void __fastcall ITEMSModeUpdateWeaponSkills(UNIT *hUnit);
BOOL __fastcall ITEMSModeSwapHands(GAME *ptGame, UNIT *hUnit, DWORD dwItemId, BYTE bLoc, BOOL fNoFitTest, int *pnResult);
void __fastcall ITEMSModeDropBeltOverflow(GAME *ptGame, UNIT *hUnit, UNIT *hBelt);
BOOL __fastcall ITEMSModeUnequipToCursor(GAME *ptGame, UNIT *hUnit, BYTE bLoc, BOOL fFlag20, int *pnResult);
BOOL __fastcall ITEMSModeSwapBodyItem(GAME *ptGame, UNIT *hUnit, DWORD dwItemId, BYTE bLoc, BOOL fNoFitTest, int *pnResult);
BOOL __fastcall ITEMSModeEquipTwoHands(GAME *ptGame, UNIT *hUnit, DWORD dwItemId, BYTE bLoc, int *pnResult);
BOOL __fastcall ITEMSModeSwapGridItem(GAME *ptGame, UNIT *hUnit, DWORD dwItemId, DWORD dwGridItemId, int nX, int nY, int *pnResult);
void __fastcall ITEMSModeRemoveGridItem(GAME *ptGame, UNIT *hUnit, UNIT *hItem, BOOL fSend);
void __fastcall ITEMSModeUseUpBeltItem(GAME *ptGame, UNIT *hUnit, UNIT *hItem);
BOOL __fastcall ITEMSModeUseItemOnItem(GAME *ptGame, UNIT *hUnit, DWORD dwItemId, DWORD dwTargetId, int *pnResult);

BOOL __fastcall ITEMSModeUseItem(GAME *ptGame, UNIT *hUnit, DWORD dwItemId, DWORD dwX, DWORD dwY, int *pnResult);
BOOL __fastcall ITEMSModeStackCursorItem(GAME *ptGame, UNIT *hUnit, DWORD dwItemId, DWORD dwTargetId, int *pnResult);
BOOL __fastcall ITEMSModeNone(GAME *ptGame, UNIT *hUnit, DWORD dwItemId, DWORD dwResult);
BOOL __fastcall ITEMSModePutInBelt(GAME *ptGame, UNIT *hUnit, DWORD dwItemId, DWORD dwSlot, BOOL fAnywhere, int *pnResult);
BOOL __fastcall ITEMSModeTakeFromBelt(GAME *ptGame, UNIT *hUnit, DWORD dwItemId, int *pnResult);
BOOL __fastcall ITEMSModeSwapBeltItem(GAME *ptGame, UNIT *hUnit, DWORD dwItemId, DWORD dwBeltItemId, int *pnResult);
void __fastcall ITEMSModeFreeBeltItem(GAME *ptGame, UNIT *hUnit, UNIT *hItem);
void __fastcall ITEMSModeBeltShiftDown(GAME *ptGame, UNIT *hUnit, int dwSlot);
BOOL __fastcall ITEMSModeUseBeltItem(GAME *ptGame, UNIT *hUnit, DWORD dwItemId, DWORD dwX, DWORD dwY, int *pnResult, BOOL fToMerc);
void __fastcall ITEMSModeMarkHandItem(GAME *ptGame, UNIT *hUnit, UNIT *hItem);
BOOL __fastcall ITEMSModeFreeCursorItem(GAME *ptGame, UNIT *hUnit, UNIT *hItem);
BOOL __fastcall ITEMSModeSocketGem(GAME *ptGame, UNIT *hUnit, DWORD dwGemId, DWORD dwItemId, int *pnResult, BOOL fSend, BOOL fClearCursor, BOOL fCheckMode);
BOOL __fastcall ITEMSModeScrollToTome(GAME *ptGame, UNIT *hUnit, DWORD dwScrollId, DWORD dwTomeId, int *pnResult);
BOOL __fastcall ITEMSModePutInCube(GAME *ptGame, UNIT *hUnit, DWORD dwItemId, DWORD dwCubeId, int *pnResult);
BOOL __fastcall ITEMSModeEquipFromGrid(GAME *ptGame, UNIT *hUnit, DWORD dwItemId, BYTE bLoc);
void __fastcall ITEMSModeEventExpire(GAME *ptGame, UNIT *hUnit);
void __fastcall ITEMSModeRunEvent(GAME *ptGame, UNIT *hUnit, int eEventType);
BOOL __fastcall ITEMSModeUseKey(GAME *ptGame, UNIT *hUnit);
BOOL __fastcall ITEMSModeTransmogrify(GAME *ptGame, UNIT *hUnit, UNIT *hItem);
BOOL __fastcall ITEMSModeEquipFromGround(GAME *ptGame, UNIT *hUnit, UNIT *hItem, BOOL fNoFit);
BOOL __fastcall ITEMSTransferDeadBodyItemsToPlayer(GAME *ptGame, UNIT *hPlayer, UNIT *hDeadBody);
void __fastcall ITEMSModeRefreshItems(GAME *ptGame, UNIT *hUnit, BOOL fSend);
void __fastcall ITEMSModeReapplyStats(GAME *ptGame, UNIT *hUnit);
void __fastcall ITEMSModeDeleteItem(GAME *ptGame, UNIT *hUnit, UNIT *hItem);
BOOL __fastcall ITEMSModeHasContents(UNIT *hItem, const char *szFile, int nLine);
BOOL __fastcall ITEMSModeCopySockets(GAME *ptGame, UNIT *hUnit, UNIT *hSource, UNIT *hDest, BOOL fSend);
UNIT *__fastcall ITEMSModeFindTomeFor(GAME *ptGame, UNIT *hUnit, UNIT *hScroll, int *pnFree);
void __fastcall ITEMSModeBreakItem(GAME *ptGame, UNIT *hUnit, UNIT *hItem);
void __fastcall ITEMSModeRepairItem(GAME *ptGame, UNIT *hUnit, UNIT *hItem);
void __fastcall ITEMSModeResetBookSkills(GAME *ptGame, UNIT *hUnit);
BOOL __fastcall ITEMSModeSetHandItem(GAME *ptGame, UNIT *hUnit, UNIT *hItem);
DWORD __fastcall ITEMSModeDrawCode(GAME *ptGame, ITEMCODELIST *ptList, UNIT *hUnit, BOOL fGood);
void __fastcall ITEMSModeUnequipAll(GAME *ptGame, UNIT *hUnit);

static __inline UNIQUEITEMSTXT *ITEMSModeGetUniqueRow(int nIndex)
{
	UNIQUEITEMSTXT *ptRow;

	if (nIndex >= 0 && nIndex < sgptDataTables->nNumUniqueItems)
		ptRow = &sgptDataTables->ptUniqueItemsTxt[nIndex];
	else
		ptRow = NULL;
	return ptRow;
}

static __inline UNIQUEITEMSTXT *ITEMSModeGetCarryOne(UNIT *hItem)
{
	UNIQUEITEMSTXT *ptUnique;

	if (hItem == NULL || hItem->eType != 4 || ITEMSDataGetModType(hItem) != 7 || (int)ITEMSDataGetUniqueOrSetRow(hItem) < 0)
		return NULL;
	ptUnique = ITEMSModeGetUniqueRow(ITEMSDataGetUniqueOrSetRow(hItem));
	if (ptUnique == NULL || !(ptUnique->abFlags[0] & gdwBitMasks[UNIQUEITEMSTXT_FLAG_carry1]))
		return NULL;
	return ptUnique;
}

void __fastcall ITEMSModeUpdateCharms(GAME *ptGame, UNIT *hUnit, BOOL fChanged);
BOOL __fastcall ITEMSModeSwitchWeapons(GAME *ptGame, UNIT *hUnit, int *pnResult);
void __fastcall ITEMSModeResetScrollSkill(UNIT *hUnit, UNIT *hItem);
BOOL __fastcall ITEMSModeRestoreCharges(GAME *ptGame, UNIT *hOwner, UNIT *hItem);
void __fastcall ITEMSModeFillTome(GAME *ptGame, UNIT *hUnit, UNIT *hTome, int nCount);
void __fastcall ITEMSModeIdentifyItem(GAME *ptGame, UNIT *hItem, UNIT *hUnit);
void __fastcall ITEMSModeApplySocketEffects(GAME *ptGame, UNIT *hItem, UNIT *hParent);

void __fastcall INVENTORYModeSendGroundItem(UNIT *hItem, CLIENT *ptClient);
void __fastcall INVENTORYModeSendChangedItem(UNIT *hItem, CLIENT *ptClient);
#endif
