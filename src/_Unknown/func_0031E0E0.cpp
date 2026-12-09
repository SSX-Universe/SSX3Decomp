#include "common.h"
#include "bx/cubicspline.h"

INCLUDE_ASM("_Unknown/func_0031E0E0", SpewGraphPoints__23cCubicSplineInterpolant);
#ifdef SKIP_ASM
// Steps through the spline's range in 99 steps, evaluating it at each and discarding the values (what is left of a
// debug dump; a first loop over the same steps is empty). Nothing calls it.
void cCubicSplineInterpolant::SpewGraphPoints()
{
    float end = MaxX;
    float start = CubicSplines->X0;
    float step = (end - start) * 0.010101010091602802f;
    for (float firstPassT = start; firstPassT <= end; firstPassT += step) {
    }
    for (float sampleT = start; sampleT <= end; sampleT += step) {
        evaluate(sampleT);
    }
}
#endif
