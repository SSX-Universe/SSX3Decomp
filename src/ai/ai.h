#ifndef AI_AI_H
#define AI_AI_H

#include "common.h"

// The AI manager. Only the members used by decompiled code are declared.
class cFocusMan {
public:
    void reset();
};

class cDangerMan {
public:
    void Reset();
};

class cAIStateHandler;

// From the PSP debug build's DWARF.
enum tAIState {
    AIS_Null = 0,
};

class cAI {
public:
    int getAITick() { return AITick; }
    void initAIActors(int numberOfActors);
    void initComputerActors();
    void restart(tAIState mode);
    void setAIState(tAIState state);
    void commonInit(bool shouldInitHuman);

    /* 0x00 */ tAIState CurrentAIState; // cAIState base
    /* 0x04 */ char Unknown4[0x4];
    /* 0x08 */ int AITick;
    /* 0x0C */ char UnknownC[0x88];
    /* 0x94 */ int NumberOfActorsRequired;
    /* 0x98 */ cAIStateHandler* CurrentAIStateHandler;
    /* 0x9C */ char Unknown9C[0x8];
    /* 0xA4 */ cFocusMan* FocusMan;
    /* 0xA8 */ cDangerMan* DangerMan;
};

#endif /* AI_AI_H */
