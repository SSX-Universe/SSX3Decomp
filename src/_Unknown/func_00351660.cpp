#include "common.h"
#include "object/keyframeanim.h"

// 97.60%: only s0/s1 (the value and segment pointers) are swapped (see docs/problematic_functions.md).
INCLUDE_ASM("_Unknown/func_00351660", getDeriv__10cAnimFramefR8t4VectorT2);
#ifdef SKIP_ASM
// The rates of change of the position (channels 0-2) and the angles (3-5, negated) at time.
void cAnimFrame::getDeriv(float time, t4Vector& pos, t4Vector& rot)
{
    float vals[16];
    cAnimChannel** channel = reinterpret_cast<cAnimChannel**>(AnimRecord->m_pChannels);
    float* val = vals;
    int* seg = Seg;
    unsigned int bit = 1;
    for (int i = 0; i < 16; i++, bit <<= 1, val++) {
        cAnimChannel* current = *channel;
        if (AnimRecord->m_ChannelMask & bit) {
            cAnimSegment* segment = current->getSegment(*seg);
            if (!segment->checkTime(time)) {
                segment = current->nextSegment(*seg, time);
            }
            *val = segment->getDeriv(time);
            channel++;
            seg++;
        } else {
            *val = 0.0f;
        }
    }
    pos = t4Vector(vals[0], vals[1], vals[2], 0.0f);
    rot = t4Vector(-vals[3], -vals[4], -vals[5], 0.0f);
}
#endif
