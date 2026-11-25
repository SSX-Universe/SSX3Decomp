#ifndef NETWORK_COMMSYSTEM_H
#define NETWORK_COMMSYSTEM_H

#include "common.h"
#include "mutex.h"

// One pooled network message (0xFC bytes in the PSP build); no members decompiled yet.
struct tCommMsgElem {
    char Unknown00[0xFC];
};

// Network communication system (a singleton). Size 0x34 on the PS2. Only the members used by decompiled code
// are declared.
class cCommSystem {
public:
    cCommSystem();
    ~cCommSystem();
    static void construct();
    static void destroy();

    /* 0x00 */ char Unknown00[0x4];
    /* 0x04 */ MUTEX mCommMsgAllocMutex;
    /* 0x14 */ tCommMsgElem* mPool;
    /* 0x18 */ tCommMsgElem* mFree;
    /* 0x1C */ char Unknown1C[0x18];

    static cCommSystem* mCommSystem;
};

#endif /* NETWORK_COMMSYSTEM_H */
