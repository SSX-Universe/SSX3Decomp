#include "common.h"
#include "object/magnetmodifier.h"

INCLUDE_ASM("_Unknown/func_00361A30", setBoundBox__15cMagnetModifierRC9tBoundBox);
#ifdef SKIP_ASM
void cMagnetModifier::setBoundBox(const tBoundBox& box)
{
    BoundBox = box;
}
#endif
