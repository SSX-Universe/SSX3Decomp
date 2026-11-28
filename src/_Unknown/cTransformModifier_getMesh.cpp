#include "common.h"
#include "object/transformmodifier.h"

INCLUDE_ASM("_Unknown/cTransformModifier_getMesh", getMesh__C18cTransformModifier);
#ifdef SKIP_ASM
int cTransformModifier::getMesh() const
{
    return 0;
}
#endif
