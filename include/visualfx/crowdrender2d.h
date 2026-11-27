#ifndef CROWDRENDER2D_H
#define CROWDRENDER2D_H

#include "common.h"

// How a 2D crowd animation steps through its frames (PSP names).
enum eAnimPlayType {
    kAT_Fwd = 0,
    kAT_Bck = 1,
    kAT_CycF = 2,
    kAT_CycB = 3,
    kAT_CycLoop = 4,
};

// 2D crowd rendering. These functions have no PSP counterpart and keep func_ names until the class is known
// (see docs/unnamed_symbols.md).
void* func_002DB6D8(void* object);
void func_002DB700(void* object, int flags);
void func_002DB748();
int func_002DB890(int* object);
void* func_002DB980(void* data);
void* func_002DB9C8(void* memory, void* data);
int func_002DBA08(void* object, int frame, int numFrames, eAnimPlayType* playType);

extern const char D_004875D8[];

#endif /* CROWDRENDER2D_H */
