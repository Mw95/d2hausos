#ifndef D2GAME_D2MACROS_H
#define D2GAME_D2MACROS_H

#include "Macros.h"
#include "GameData.h"

#ifndef D2_THIS_FILE
#error "D2_THIS_FILE must be defined per translation unit by the build (CPP-CONVENTIONS 2.3)"
#endif

#define D2REALLOCPOOL(pPool, p, nSize)	ErrorManagerPoolRealloc((pPool), (p), (nSize), D2_THIS_FILE, __LINE__, 0)

#endif
