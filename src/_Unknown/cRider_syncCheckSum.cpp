#include "common.h"
#include "ai/rider.h"

INCLUDE_ASM("_Unknown/cRider_syncCheckSum", syncCheckSum__6cRider);
#ifdef SKIP_ASM
unsigned int cRider::syncCheckSum()
{
    // The bits of the sum of the rider position and orientation components.
    union {
        float Value;
        unsigned int Bits;
    } checkSum;
    float position = Orientation.P.x + Orientation.P.y + Orientation.P.z;
    checkSum.Value = position + (Orientation.Q.x + Orientation.Q.y + Orientation.Q.z + Orientation.Q.w);
    return checkSum.Bits;
}
#endif
