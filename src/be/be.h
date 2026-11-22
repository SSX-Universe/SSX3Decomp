#ifndef BE_BE_H
#define BE_BE_H

#include "common.h"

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
