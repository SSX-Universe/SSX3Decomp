#include "common.h"
#include "object/splinemodifier.h"

INCLUDE_ASM("_Unknown/cMultiSplineModifier_getBoundBox", getBoundBox__C20cMultiSplineModifier);
#ifdef SKIP_ASM
const tBoundBox* cMultiSplineModifier::getBoundBox() const
{
    return &Nodes[0].BoundBox;
}
#endif
