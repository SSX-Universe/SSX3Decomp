#include "common.h"
#include "input/padcache.h"

INCLUDE_ASM("input/padcache", purge__9cPadCache);

INCLUDE_ASM("input/padcache", clearAllVibrations__9cPadCache);

INCLUDE_ASM("input/padcache", nextInput__9cPadCache);

INCLUDE_ASM("input/padcache", cacheInput__9cPadCache);

INCLUDE_ASM("input/padcache", flush__C9cPadCache);
#ifdef SKIP_ASM
// Drops everything cached but the newest input; returns how many entries were dropped.
int cPadCache::flush() const
{
    int writePos = CacheWritePos;
    int readPos = CacheReadPos;
    CacheReadPos = (writePos + 29) % 30;
    return (writePos - readPos + 30) % 30;
}
#endif

