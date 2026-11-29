//Known file in project
#ifndef RENDER_BEZIERCACHE_H
#define RENDER_BEZIERCACHE_H

#include "common.h"

// The cache that cPS2BezierMan holds at 0x10 (render/beziercache; no source name). Size 0x32C as far as the
// holder's layout shows; none of its members are declared yet.
struct tUnknownBezierCache {
    tUnknownBezierCache();
    // Unnamed (see docs/unnamed_symbols.md).
    void func_003739D0();

    /* 0x000 */ char Unknown000[0x32C];
};

#endif /* RENDER_BEZIERCACHE_H */
