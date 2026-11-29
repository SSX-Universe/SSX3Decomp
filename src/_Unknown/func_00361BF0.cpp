#include "common.h"
#include "object/splinemodifier.h"

INCLUDE_ASM("_Unknown/func_00361BF0", setBoundBox__20cMultiSplineModifierRC9tBoundBox);
#ifdef SKIP_ASM
void cMultiSplineModifier::setBoundBox(const tBoundBox& box)
{
    Nodes->BoundBox = box;
}
#endif
