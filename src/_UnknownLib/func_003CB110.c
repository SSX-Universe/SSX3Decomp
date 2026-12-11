#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003CB110", SFILTER_timestretchsetratio);
#ifdef SKIP_ASM
typedef struct {
    char Unknown00[0x24];
    float Unknown24; // a ratio, kept between 0.5 and 2
} tUnknownCb110;

// Sets the ratio from a 20.12 fixed point value (4096 = 1.0), clamped to 0.5 .. 2.0.
void SFILTER_timestretchsetratio(tUnknownCb110* self, int fixed)
{
    self->Unknown24 = (float)fixed * 0.000244140625f;
    if (self->Unknown24 < 0.5) {
        self->Unknown24 = 0.5f;
    } else if (self->Unknown24 > 2.0) {
        self->Unknown24 = 2.0f;
    }
}
#endif
