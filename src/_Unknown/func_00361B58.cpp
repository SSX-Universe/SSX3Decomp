#include "common.h"
#include "object/splinemodifier.h"

INCLUDE_ASM("_Unknown/func_00361B58", getBoundBox__C15cSplineModifier);
#ifdef SKIP_ASM
const tBoundBox* cSplineModifier::getBoundBox() const
{
    return &State.BoundBox;
}
#endif
