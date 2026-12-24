#ifndef D2CLIENT_CMNITEMS_H
#define D2CLIENT_CMNITEMS_H
#define D2_CMNITEMS_FILE "..\\D2Common/CmnItems.h"

__inline void ITEMSGetItemDimensions(UNIT *hItem, BYTE *pbInvWidth, BYTE *pbInvHeight)
{
#line 1754
	ITEMSGetTypeInvWidthHeight(hItem, pbInvWidth, pbInvHeight, D2_CMNITEMS_FILE, __LINE__);
}
#endif
