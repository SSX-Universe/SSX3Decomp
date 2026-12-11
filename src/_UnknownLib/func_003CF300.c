#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003CF300", SFILTER_twopolerun);
#ifdef SKIP_ASM
// The filter set up by SFILTER_twopoleset.
typedef struct {
    char Unknown00[0x1C];
    int Unknown1C;
    float Unknown20;
    float Unknown24;
    float Unknown28;
    float Unknown2C;
    float Unknown30;
    char Unknown34[4];
    float Unknown38; // the last output
    float Unknown3C; // the one before it
} tUnknown003CF300;

// Runs count samples through the two-pole filter when its settings are in range, else copies them (name unknown).
void SFILTER_twopolerun(tUnknown003CF300* self, int count, const float* in, float* out)
{
    if (self->Unknown24 < (float)self->Unknown1C * 2.0f / 3.14159274f && self->Unknown20 > 0.0f
        && self->Unknown20 < (float)(self->Unknown1C >> 1)) {
        if (count > 0) {
            do {
                count--;
                out[0] = self->Unknown30 * (in[0] + 1e-20f)
                    + (self->Unknown28 + self->Unknown28) * self->Unknown2C * self->Unknown38
                    - self->Unknown28 * self->Unknown28 * self->Unknown3C;
                self->Unknown3C = self->Unknown38;
                self->Unknown38 = out[0];
                in++;
                out++;
            } while (count != 0);
        }
    } else {
        if (count > 0) {
            do {
                count--;
                *out++ = *in++;
            } while (count != 0);
        }
    }
}
#endif
