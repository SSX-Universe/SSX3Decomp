#ifndef NETWORK_COMMSYSTEM_H
#define NETWORK_COMMSYSTEM_H

#include "common.h"

// Network communication system (a singleton). Size 0x34 on the PS2. Only the members used by decompiled code
// are declared.
class cCommSystem {
public:
    cCommSystem();
    static void construct();

    /* 0x00 */ char Unknown00[0x34];

    static cCommSystem* mCommSystem;
};

#endif /* NETWORK_COMMSYSTEM_H */
