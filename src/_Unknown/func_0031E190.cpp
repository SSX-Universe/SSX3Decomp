#include "common.h"
#include "bx/cubicspline.h"

INCLUDE_ASM("_Unknown/func_0031E190", SpewSplineNumbers__23cCubicSplineInterpolant);
#ifdef SKIP_ASM
// No PSP counterpart (the PSP build dropped this loop): an accessor so the segment count is read per pass, as retail does.
static inline int getNumSplines(cCubicSplineInterpolant* spline)
{
    return spline->NumSplines;
}

// An empty loop over the segments: what remains of a debug dump of the spline numbers. Nothing calls it.
void cCubicSplineInterpolant::SpewSplineNumbers()
{
    for (int i = 0; i < getNumSplines(this); i++) {
    }
}
#endif
