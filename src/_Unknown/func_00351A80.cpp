#include "common.h"
#include "world/chunkresolve.h"
#include "object/keyframeanim.h"

INCLUDE_ASM("_Unknown/func_00351A80", nextSegment__12cAnimChannelRif);
#ifdef SKIP_ASM
cAnimSegment* cAnimChannel::nextSegment(int& seg, const float time)
{
    cAnimSegment* segment;
    seg++;
    if (seg < m_NumSegments) {
        segment = getSegment(seg);
        if (segment->checkTime(time)) {
            return segment;
        }
    }
    segment = getSegment(0);
    for (seg = 0; seg < m_NumSegments - 1; seg++, segment++) {
        if (segment->checkEndTime(time)) {
            return segment;
        }
    }
    return segment;
}
#endif
