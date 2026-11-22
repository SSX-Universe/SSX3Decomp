#include "common.h"
#include "world/chunkresolve.h"

INCLUDE_ASM("world/chunkresolve", resolveMaterial__13cChunkResolveP15tMaterialRecord);

INCLUDE_ASM("world/chunkresolve", resolveMaterialBlocks__13cChunkResolveiP20tMaterialBlockRecord);

INCLUDE_ASM("world/chunkresolve", resolveAnimation__13cChunkResolveP11tAnimRecordPv);

INCLUDE_ASM("world/chunkresolve", resolveChannel__13cChunkResolveP14tChannelRecordPv);
#ifdef SKIP_ASM
// The segment list is stored as an offset from the start of the chunk.
bool cChunkResolve::resolveChannel(tChannelRecord* channel, void* base)
{
    channel->m_Segments.m_iSegment += (int)base;
    return true;
}
#endif

INCLUDE_ASM("world/chunkresolve", func_003AA8F0);

INCLUDE_ASM("world/chunkresolve", resolveSpline__13cChunkResolveP13tSplineRecord);

