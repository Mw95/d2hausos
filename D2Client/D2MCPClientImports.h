#ifndef MATCHC_D2MCPCLIENT_IMPORTS_WRAPPERS_H
#define MATCHC_D2MCPCLIENT_IMPORTS_WRAPPERS_H

#include "D2MCPClient.imports.h"

#ifndef D2MCPClientD2MCPSetLadderCallback
#define D2MCPClientD2MCPSetLadderCallback(pfn) \
	D2MCPSetLadderCallback((DWORD)(pfn))
#endif

#ifndef D2MCPClientToMCPSendDeleteCharacter
#define D2MCPClientToMCPSendDeleteCharacter(wToken) \
	(ToMCPSendDeleteCharacter((wToken)))
#endif

#ifndef D2MCPClientToMCPSendLadder
#define D2MCPClientToMCPSendLadder(bValue) \
	(ToMCPSendLadder((DWORD)(bValue)))
#endif

#endif
