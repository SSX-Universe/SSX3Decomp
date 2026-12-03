#include "common.h"
#include "object/keyframeanim.h"

// 94.45%: same instructions; only the saved-register assignment differs (see docs/problematic_functions.md).
INCLUDE_ASM("_Unknown/func_00351538", update__10cAnimFramef);
#ifdef SKIP_ASM
// Evaluates every active channel at time into Vals.
void cAnimFrame::update(float time)
{
    cAnimChannel** channel = reinterpret_cast<cAnimChannel**>(AnimRecord->m_pChannels);
    float* val = Vals;
    int* seg = Seg;
    unsigned int bit = 1;
    for (int i = 0; i < 16; i++, bit <<= 1, val++) {
        cAnimChannel* current = *channel;
        if (AnimRecord->m_ChannelMask & bit) {
            cAnimSegment* segment = current->getSegment(*seg);
            if (!segment->checkTime(time)) {
                segment = current->nextSegment(*seg, time);
            }
            channel++;
            seg++;
            *val = segment->getValue(time);
        }
    }
}
#endif
