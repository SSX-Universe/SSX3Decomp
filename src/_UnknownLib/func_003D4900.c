#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003D4900", func_003D4900);
#ifdef SKIP_ASM
typedef struct {
    int Unknown0;
    int Unknown4;
    char Unknown8[8];
    unsigned int Unknown10;
} tUnknownInfo;

int func_003D32B8(int handle, tUnknownInfo* info);

// Looks a handle up; an invalid one gives an empty result (Unknown4 0, Unknown10 -1). Returns Unknown10 and stores
// Unknown4 through out when it is not null.
int func_003D4900(int handle, int* out)
{
    tUnknownInfo info;
    if (func_003D32B8(handle, &info) < 0) {
        info.Unknown4 = 0;
        info.Unknown10 = 0xFFFFFFFF;
    }
    if (out) {
        *out = info.Unknown4;
    }
    return info.Unknown10;
}
#endif
