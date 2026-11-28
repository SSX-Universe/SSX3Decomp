#include "common.h"
#include "object/transformmodifier.h"

INCLUDE_ASM("_Unknown/cTransformModifier_intersect", intersect__18cTransformModifierR19cWorldIntersectTypeP14tIntersectInfoii);
#ifdef SKIP_ASM
int cTransformModifier::intersect(cWorldIntersectType& type, tIntersectInfo* info, int mesh, int flags)
{
    return 0;
}
#endif
