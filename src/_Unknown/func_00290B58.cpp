#include "common.h"
#include "sound/ssxaudio.h"

INCLUDE_ASM("_Unknown/func_00290B58", TABLE_Scale__FP10AudioTablef);
#ifdef SKIP_ASM
// 99.6%: same behaviour; y[i-1] and y[i] load in the other order (docs/problematic_functions.md).
// Linear interpolation along the curve; below the first point its value, from the last point on the last value.
float TABLE_Scale(AudioTable* table, float value)
{
    for (int i = 1; i < 5; i++) {
        if (table->x[i - 1] <= value && value < table->x[i]) {
            return table->y[i - 1]
                   + (value - table->x[i - 1]) * (table->y[i] - table->y[i - 1]) / (table->x[i] - table->x[i - 1]);
        }
    }
    if (value < table->x[0]) {
        return table->y[0];
    }
    if (table->x[4] <= value) {
        return table->y[4];
    }
    return 0.0f;
}
#endif
