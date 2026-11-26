#ifndef BE_BE_H
#define BE_BE_H

#include "common.h"

// The playable characters. The PSP build's list is SSX On Tour's own riders, so the PS2 values are
// not known yet.
enum eBECharacters {
};

enum eBEMedalID {
    kMEDAL_NONE = -1,
    kMEDAL_GOLD = 0,
    kMEDAL_SILVER = 1,
    kMEDAL_BRONZE = 2,
    kMEDAL_NUM = 3,
};

enum eBE_Interface {
    kInt_Newrace = 0,
    kInt_Newplayer = 1,
    kInt_Character = 2,
    kInt_Stat = 3,
    kInt_Option = 4,
    kInt_Save = 5,
    kInt_BAGT = 6,
    kInt_Network = 7,
    kInt_Score = 8,
    kInt_Mission = 9,
    kInt_Economy = 10,
    kInt_Aggression = 11,
    // The PS2 reward interface is 13 (retail passes 0xD before cBERewardInterface calls); the PSP has
    // Reward = 12 and Events = 13. Which one the PS2 has at 12 isn't confirmed.
    kInt_Events = 12,
    kInt_Reward = 13,
    kNum_Interfaces = 14,
};

class cBEInterface;
class cBELibrary;

// Copies a 0x1FE-byte block of each of a profile's ten characters out of the profile library (0x14FC40).
void func_0014FC40(int profile); // copies each character's 0x1FE-byte block; see docs/unnamed_symbols.md

// One state of the back end's game flow. Only getInterface is declared of its virtual functions.
class cBEState {
public:
    /* 0x0 */ int nextState;
    /* 0x4 */ // vtable pointer
    virtual cBEInterface* getInterface(eBE_Interface kind);
};

// The back end (career, unlocks, stats). Only the methods decompiled so far are declared.
class cBE {
public:
    static cBE* getBE();
    cBEInterface* getInterface(eBE_Interface kind);
    unsigned int getDataSize();
    void newProfile(char profile);

    static cBELibrary* library;

    static cBEState* aBEState[3];
    static int currentState;
};

#endif /* BE_BE_H */
