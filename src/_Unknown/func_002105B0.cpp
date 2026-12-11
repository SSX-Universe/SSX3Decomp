#include "common.h"

INCLUDE_ASM("_Unknown/func_002105B0", func_002105B0__Fi);
#ifdef SKIP_ASM
// One rider's record. Size 0x18; only the flag is known.
struct tUnknownAIRecord {
    /* 0x00 */ int Unknown00;
    /* 0x04 */ char Unknown04[0x14];
};
extern tUnknownAIRecord gRadarRiderInfo[];

void func_002105B0(int aiIndex)
{
    gRadarRiderInfo[aiIndex].Unknown00 = 1;
}
#endif
