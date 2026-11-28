#include "common.h"
#include "object/splinemodifier.h"

INCLUDE_ASM("_Unknown/cSplineModifier_setBoundBox", setBoundBox__15cSplineModifierRC9tBoundBox);
#ifdef SKIP_ASM
void cSplineModifier::setBoundBox(const tBoundBox& box)
{
    State.BoundBox = box;
}
#endif
