#ifndef AI_COMPUTER_H
#define AI_COMPUTER_H

#include "common.h"

// A computer-controlled rider. Only the members used by decompiled code are declared.
class cComputer {
public:
    void initRiderDifficulty();
    void updateRiderDifficulty();
    void resetCounters();

    /* 0x000 */ char Unknown000[0xE7C];
    /* 0xE7C */ int GrabHistoryCounter[15];
    /* 0xEB8 */ int UberHistoryCounter[15];
    /* 0xEF4 */ int TweakHistoryCounter[15];
};

#endif /* AI_COMPUTER_H */
