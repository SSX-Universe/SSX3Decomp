#include "common.h"
#include "snd.h"
#include <string.h>


INCLUDE_ASM("snd/mix/sfreson", resonx87__FP10RESONSTATEiPvT2);
#ifdef SKIP_ASM

// Runs count samples through the two-pole filter when its settings are in range, else copies them (FIFA 2005 sfreson.o).
void resonx87(RESONSTATE* self, int count, void* pin, void* pout)
{
    const float* in = (const float*)pin;
    float* out = (float*)pout;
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

INCLUDE_ASM("snd/mix/sfreson", SFILTER_reson__FPviT0T0i);
#ifdef SKIP_ASM
// Reads through the source when there is one, then passes the data on.
int SFILTER_reson(void* pstate, int count, void* arg1, void* arg2, int requester)
{
    RESONSTATE* object = (RESONSTATE*)pstate;
    int result;
    if (object->sfn.pfnnext) {
        result = object->sfn.pfnnext->filterfn(object->sfn.pfnnext, count, arg2, arg1, object->sfn.requester);
        if (result <= 0) {
            return result;
        }
    } else {
        result = count;
    }
    resonx87(object, result, arg1, arg2);
    return result;
}
#endif

INCLUDE_ASM("snd/mix/sfreson", SFILTER_createRESON__FP10RESONSTATE);
#ifdef SKIP_ASM
int SFILTER_createRESON(RESONSTATE* object)
{
    object->sfn.pfnnext = 0;
    object->sfn.filterfn = SFILTER_reson;
    object->sfn.pfnnext2 = 0;
    object->sfn.pfnprev1 = 0;
    object->sfn.pfnprev2 = 0;
    object->sfn.clean = 0;
    object->sfn.restorefn = 0;
    object->Unknown34 = 0.0f;
    object->Unknown38 = 0.0f;
    object->Unknown3C = 0.0f;
    return 0;
}
#endif

INCLUDE_ASM("snd/mix/sfreson", SFILTER_modifyRESON__FP10RESONSTATEPi);
#ifdef SKIP_ASM
typedef struct {
    int Unknown00; // x 256
    int Unknown04; // x 256
    int Unknown08; // x 256
    int Unknown0C;
} tUnknown003CF4D0Params;

// Works out the coefficients of a filter from three 24.8 fixed point values and a gain (FIFA 2005 sfreson.o).
void SFILTER_modifyRESON(RESONSTATE* self, int* pparams)
{
    tUnknown003CF4D0Params* params = (tUnknown003CF4D0Params*)pparams;
    float a = params->Unknown00 >> 8;
    float c = params->Unknown08 >> 8;
    int b = params->Unknown04 >> 8;
    float gain = params->Unknown0C * 0.00390625f;
    float k2;
    float m;
    float series;
    self->Unknown1C = b;
    self->Unknown20 = a;
    self->Unknown24 = c;
    self->Unknown28 = 1.0f - c * 3.14159274f / b;
    k2 = self->Unknown28 * self->Unknown28;
    m = (self->Unknown28 + self->Unknown28) / (k2 + 1.0f) * SNDI_cos(a * 6.28318548f / b);
    self->Unknown2C = m;
    series = SNDI_rootof1plusx(-m * m);
    self->Unknown30 = (1.0f - k2) * gain * series;
}
#endif
