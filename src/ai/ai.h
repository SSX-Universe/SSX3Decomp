#ifndef AI_AI_H
#define AI_AI_H

#include "common.h"

// The AI manager. Only the members used by decompiled code are declared.
class cAI {
public:
    int getAITick() { return AITick; }

    /* 0x0 */ char Unknown0[0x8];
    /* 0x8 */ int AITick;
};

#endif /* AI_AI_H */
