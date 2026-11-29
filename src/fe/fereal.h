#ifndef FE_FEREAL_H
#define FE_FEREAL_H

#include "common.h"

// Flags of the front end's movies to play (small data; see docs/unnamed_symbols.md).
extern unsigned int D_004A19CC;

// A 0xC-byte connection manager embedded in cRealFE; its real class name is not known.
struct tUnknownConnMan {
    char Unknown0[0xC];
};
class cGameConnMan;

// The front end's real-time scenes. Only what decompiled code uses is declared.
class cRealFE {
public:
    static void playAttractMovie() { D_004A19CC |= 4; }
    // Loads the front end's character animations into the animation database and the game's map.
    static void func_001A2B00();
    static void setStartState(int state) { mStartState = state; }
    tUnknownConnMan* getConnMan();

    static int mStartState;

    /* 0x00000 */ char Unknown00000[0xB5AB0];
    /* 0xB5AB0 */ tUnknownConnMan ConnMan;
    cGameConnMan* getGameConnMan();


    /* 0x00000 */ char Unknown00000[0xB5ABC];
    // The embedded game connection manager; its class isn't laid out yet.
    /* 0xB5ABC */ char UnknownB5ABC[0x4];
};

#endif /* FE_FEREAL_H */
