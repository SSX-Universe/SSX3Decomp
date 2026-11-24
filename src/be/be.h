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

// The back end (career, unlocks, stats). Only the methods decompiled so far are declared.
class cBE {
public:
    unsigned int getDataSize();
};

#endif /* BE_BE_H */
