#ifndef CSURFPROPCACHE_H
#define CSURFPROPCACHE_H

#include "common.h"
#include "util/surfprop.h"

class cSurfPropCache {
public:
    void purge();
    const tSurfData* getSurfData(eSurfaceType type) const { return &SurfData[type]; }

    /* 0x000 */ tSurfData SurfData[eST_Num];
};

#endif /* CSURFPROPCACHE_H */
