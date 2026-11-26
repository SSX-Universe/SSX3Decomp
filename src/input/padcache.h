#ifndef INPUT_PADCACHE_H
#define INPUT_PADCACHE_H

#include "common.h"

// Buffers pad input between frames. Only the members used by decompiled code are declared.
class cPadCache {
public:
    int flush() const;
    bool nextInput();

    /* 0x0000 */ char Unknown0000[0x2EE0];
    /* 0x2EE0 */ mutable int CacheReadPos;
    /* 0x2EE4 */ volatile int CacheWritePos;
};

// The game's pad cache (small data).
extern cPadCache* PadCache;

#endif /* INPUT_PADCACHE_H */
