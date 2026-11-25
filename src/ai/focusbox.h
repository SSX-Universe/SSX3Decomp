#ifndef AI_FOCUSBOX_H
#define AI_FOCUSBOX_H

#include "common.h"
#include "object/instancenode.h"

// The instances the AI keeps in focus. Only the members used by decompiled code are declared (PS2 offsets).
class cFocusMan {
public:
    void purgesection(unsigned int section);

    /* 0x000 */ char Unknown000[0xD8];
    /* 0x0D8 */ int NumFocusInstances;
    /* 0x0DC */ tInstanceRecord* FocusInstances[512];
};

#endif /* AI_FOCUSBOX_H */
