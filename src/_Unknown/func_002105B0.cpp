#include "common.h"
#include "fe/radarriderinfo.h"

INCLUDE_ASM("_Unknown/func_002105B0", func_002105B0__Fi);
#ifdef SKIP_ASM
extern tRadarRiderInfo gRadarRiderInfo[];

void func_002105B0(int aiIndex)
{
    gRadarRiderInfo[aiIndex].NeedsReset = 1;
}
#endif
