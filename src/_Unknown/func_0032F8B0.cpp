#include "common.h"
#include "intersect/worldrider.h"

INCLUDE_ASM("_Unknown/func_0032F8B0", UnTransform__11cWorldRider);
#ifdef SKIP_ASM
void cWorldRider::UnTransform()
{
    st = origSt;
    isTransformed = false;
}
#endif
