#ifndef AI_COMPUTER_H
#define AI_COMPUTER_H

#include "common.h"

class cRider;

// The computer rider's command while wiped out (PSP layout).
struct tWipeoutCmd {
    unsigned int Count : 12;
    unsigned int Reset : 1;
    unsigned int Recover : 1;
};

// A computer-controlled rider. Only the members used by decompiled code are declared.
class cComputer {
public:
    void initRiderDifficulty();
    void updateRiderDifficulty();
    void resetCounters();
    bool checkForReset();
    void getWipeoutCmd(tWipeoutCmd& cmd);
    bool checkForAttack(int aiIndex);
    int myOpponentIndex();
    cRider* getRival();

    /* 0x000 */ char Unknown000[0x18];
    /* 0x018 */ cRider* Rider;
    /* 0x01C */ char Unknown01C[0xE60];
    /* 0xE7C */ int GrabHistoryCounter[15];
    /* 0xEB8 */ int UberHistoryCounter[15];
    /* 0xEF4 */ int TweakHistoryCounter[15];
};

#endif /* AI_COMPUTER_H */
