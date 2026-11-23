#ifndef WORLD_WORLD_H
#define WORLD_WORLD_H

#include "common.h"

class cWorldCache;

// The loaded world. Only the members used by decompiled code are declared.
class cWorld {
public:
    void init();
    void update();
    void resetMap();

    /* 0x0 */ cWorldCache* m_pWorldCache;
};

#endif /* WORLD_WORLD_H */
