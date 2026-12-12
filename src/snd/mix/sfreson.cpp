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
    if (self->bw < (float)self->samplerate * 2.0f / 3.14159274f && self->resonfreq > 0.0f
        && self->resonfreq < (float)(self->samplerate >> 1)) {
        if (count > 0) {
            do {
                count--;
                out[0] = self->a0 * (in[0] + 1e-20f)
                    + (self->r + self->r) * self->costheta * self->ynminus1
                    - self->r * self->r * self->ynminus2;
                self->ynminus2 = self->ynminus1;
                self->ynminus1 = out[0];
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
    object->xn = 0.0f;
    object->ynminus1 = 0.0f;
    object->ynminus2 = 0.0f;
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
    self->samplerate = b;
    self->resonfreq = a;
    self->bw = c;
    self->r = 1.0f - c * 3.14159274f / b;
    k2 = self->r * self->r;
    m = (self->r + self->r) / (k2 + 1.0f) * SNDI_cos(a * 6.28318548f / b);
    self->costheta = m;
    series = SNDI_rootof1plusx(-m * m);
    self->a0 = (1.0f - k2) * gain * series;
}
#endif
