#ifndef MATCH_D2MACROS_H
#define MATCH_D2MACROS_H

#include "Macros.h"
#include "GameData.h"


#define D2ASSERTEXPR(expr) \
	((expr) ? (void)0 : (ErrorManagerAssert(#expr, D2_THIS_FILE, __LINE__), exit(-1)))

#endif
