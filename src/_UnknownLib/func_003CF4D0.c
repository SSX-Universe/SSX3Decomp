#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003CF4D0", SFILTER_twopoleset);
#ifdef SKIP_ASM
typedef struct {
    int Unknown00; // x 256
    int Unknown04; // x 256
    int Unknown08; // x 256
    int Unknown0C;
} tUnknown003CF4D0Params;

typedef struct {
    char Unknown00[0x1C];
    int Unknown1C;
    float Unknown20;
    float Unknown24;
    float Unknown28;
    float Unknown2C;
    float Unknown30;
} tUnknown003CF4D0;

float SNDI_cos__Ff(float angle);
float SNDI_sqrtseries(float x);

// Works out the coefficients of a filter from three 24.8 fixed point values and a gain (name unknown).
void SFILTER_twopoleset(tUnknown003CF4D0* self, tUnknown003CF4D0Params* params)
{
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
    m = (self->Unknown28 + self->Unknown28) / (k2 + 1.0f) * SNDI_cos__Ff(a * 6.28318548f / b);
    self->Unknown2C = m;
    series = SNDI_sqrtseries(-m * m);
    self->Unknown30 = (1.0f - k2) * gain * series;
}
#endif
