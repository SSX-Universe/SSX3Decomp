#ifndef INPUT_PADCACHE_H
#define INPUT_PADCACHE_H

#include "common.h"

// Buffers pad input between frames. Only the members used by decompiled code are declared.
class cPadCache {
public:
    int flush() const;
};

// The game's pad cache (small data).
extern cPadCache* PadCache;

#endif /* INPUT_PADCACHE_H */
