#include "common.h"
#include "render/ps2bezierman.h"

INCLUDE_ASM("_Unknown/cPS2BezierMan_GetVifCache", GetVifCache__13cPS2BezierManii);
#ifdef SKIP_ASM
tUnknownVifCacheEntry* cPS2BezierMan::GetVifCache(int entry, int buffer)
{
    return &VifCache[buffer][entry];
}
#endif
