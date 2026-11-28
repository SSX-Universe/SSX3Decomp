#include "common.h"
#include "object/transformmodifier.h"

INCLUDE_ASM("_Unknown/cTransformModifier_hasIntersect", hasIntersect__C18cTransformModifier);
#ifdef SKIP_ASM
bool cTransformModifier::hasIntersect() const
{
    return false;
}
#endif
