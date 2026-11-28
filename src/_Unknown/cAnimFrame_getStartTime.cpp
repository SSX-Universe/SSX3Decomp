#include "common.h"
#include "world/chunkresolve.h"
#include "object/keyframeanim.h"

INCLUDE_ASM("_Unknown/cAnimFrame_getStartTime", getStartTime__C10cAnimFrame);
#ifdef SKIP_ASM
// The start of the first channel's first segment, or zero when there is none.
float cAnimFrame::getStartTime() const
{
    float time = 0.0f;
    tChannelID* channels = AnimRecord->m_pChannels;
    tChannelRecord* channel = channels[0].m_pChannel;
    if (channels != 0 && channel != 0 && channel->m_Segments.m_pSegment != 0) {
        time = channel->m_Segments.m_pSegment->m_fStart;
    }
    return time;
}
#endif
