#include "common.h"
#include "eamath.h"
#include "ai/rider.h"
#include "util/surfprop.h"

INCLUDE_ASM("_Unknown/cRider_setupLean", setupLean__6cRiderf);
#ifdef SKIP_ASM
// Slides the lean towards the new value; below full speed the lean is scaled down.
void cRider::setupLean(float lean)
{
    float speedScale = ~Velocity / 694.5388f;
    if (speedScale < 1.0f) {
        lean *= speedScale;
    }
    float speed = bracket(0.1f, 12.002403f * EA::Math::fAbs(lean - Lean.Value), 14.001209f);
    float rate = speed;
    if (SurfaceType == eST_Snow_Powder || SurfaceType == eST_Snow_DeepPowder || SurfaceType == eST_Impassable) {
        rate *= 0.756134f;
    }
    Lean.RateSlide(lean, rate * (1.0f / 60.0f));
}
#endif
