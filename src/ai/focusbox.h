#ifndef AI_FOCUSBOX_H
#define AI_FOCUSBOX_H

#include "common.h"
#include "object/instancenode.h"

// The instances the AI keeps in focus. Only the members used by decompiled code are declared (PS2 offsets).
class cFocusMan {
public:
    void reset();
    void purgesection(unsigned int section);

    /* 0x000 */ char Unknown000[0xD0];
    /* 0x0D0 */ int LastUpdateTick;
    /* 0x0D4 */ char Unknown0D4[4];
    /* 0x0D8 */ int NumFocusInstances;
    /* 0x0DC */ tInstanceRecord* FocusInstances[512];
};

#endif /* AI_FOCUSBOX_H */
