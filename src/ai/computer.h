#ifndef AI_COMPUTER_H
#define AI_COMPUTER_H

#include "common.h"

class cRider;

// A computer-controlled rider. Only the members used by decompiled code are declared.
class cComputer {
public:
    void initRiderDifficulty();
    void updateRiderDifficulty();
    void resetCounters();
    bool checkForAttack(int aiIndex);

    /* 0x000 */ char Unknown000[0x18];
    /* 0x018 */ cRider* Rider;
    /* 0x01C */ char Unknown01C[0xE60];
    /* 0xE7C */ int GrabHistoryCounter[15];
    /* 0xEB8 */ int UberHistoryCounter[15];
    /* 0xEF4 */ int TweakHistoryCounter[15];
};

#endif /* AI_COMPUTER_H */
