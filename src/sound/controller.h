#ifndef SOUND_CONTROLLER_H
#define SOUND_CONTROLLER_H

#include "common.h"

class cBankManager;

// Starts and tracks sounds. Only the members used by decompiled code are declared.
class cController {
public:
    char Unknown000[0x118];
    // Retail loads [0x118][0] to get the bank manager (as cSSXAudio does); it may be a virtual-base pointer
    // rather than a member.
    /* 0x118 */ cBankManager** Unknown118;
    // The class is polymorphic (monitor callbacks through member pointers test for virtual functions); its
    // slots aren't identified.
    virtual void unknownSlot2();
};

#endif /* SOUND_CONTROLLER_H */
