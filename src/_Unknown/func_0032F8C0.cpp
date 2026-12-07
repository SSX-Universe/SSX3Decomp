#include "common.h"
#include "intersect/worldrider.h"

INCLUDE_ASM("_Unknown/func_0032F8C0", GetIdealParam__C11cWorldRider);
#ifdef SKIP_ASM
float cWorldRider::GetIdealParam() const
{
    return mPrecision != kIntPrecision_Low ? st->boundRad * 2.0f : -1.0f;
}
#endif
