#include "common.h"
#include "object/magnetmodifier.h"

INCLUDE_ASM("_Unknown/func_00361A28", getBoundBox__C15cMagnetModifier);
#ifdef SKIP_ASM
const tBoundBox* cMagnetModifier::getBoundBox() const
{
    return &BoundBox;
}
#endif
