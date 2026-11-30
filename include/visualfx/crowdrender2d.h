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

// The 0x20-byte object func_002DB9C8 builds (DevvyDont calls it cCrowdAnim2D; no PSP counterpart). The field
// meanings are not known yet.
struct tUnknownCrowdAnim2D {
    /* 0x00 */ int Unknown00;
    /* 0x04 */ int Unknown04;
    /* 0x08 */ int Unknown08; // 4 when built
    /* 0x0C */ int Unknown0C;
    /* 0x10 */ int Unknown10; // copied from D_00445DD0
    /* 0x14 */ int Unknown14; // 3 when built
    /* 0x18 */ int Unknown18; // TheAppMan->Tick when built
    /* 0x1C */ void* Data;
};

// A table of 0xFFFFFFFF words in .data; only its first word is read (by func_002DB9C8).
extern int D_00445DD0[];

// 2D crowd rendering. These functions have no PSP counterpart and keep func_ names until the class is known
// (see docs/unnamed_symbols.md).
void* func_002DB6D8(void* object);
void func_002DB700(void* object, int flags);
void func_002DB748();
int func_002DB890(int* object);
void* func_002DB980(void* data);
void func_002DBAC0(void* anim); // advances a crowd animation
void* func_002DB9C8(void* memory, void* data);
int func_002DBA08(void* object, int frame, int numFrames, eAnimPlayType* playType);

extern const char D_004875D8[];

#endif /* CROWDRENDER2D_H */
