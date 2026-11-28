#include "common.h"
#include "object/avasplinemodifier.h"

INCLUDE_ASM("_Unknown/cAvaSplineModifier_setBoundBox", setBoundBox__18cAvaSplineModifierRC9tBoundBox);
#ifdef SKIP_ASM
void cAvaSplineModifier::setBoundBox(const tBoundBox& box)
{
    BoundBox = box;
}
#endif
