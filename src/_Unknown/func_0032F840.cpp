#include "common.h"
#include "intersect/worldrider.h"

INCLUDE_ASM("_Unknown/func_0032F840", Transform__11cWorldRiderRC8t4Matrixf);
#ifdef SKIP_ASM
void cWorldRider::Transform(const t4Matrix& matrix, float scale)
{
    localTree = *st;
    st = &localTree;
    localTree.ApplyTransform(matrix, scale);
    isTransformed = true;
}
#endif
