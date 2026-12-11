#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003C6240", SNDMEMI_percentused);
#ifdef SKIP_ASM
typedef struct {
    char Unknown00[0x8];
    int Unknown08;
    int Unknown0C;
    int Unknown10;
} tUnknown0050AB1C;

extern tUnknown0050AB1C* D_0050AB1C[];

// The percentage of Unknown08 that Unknown10 leaves over.
int SNDMEMI_percentused()
{
    tUnknown0050AB1C* state = D_0050AB1C[0];
    return (state->Unknown08 - state->Unknown10) * 100 / state->Unknown08;
}
#endif
