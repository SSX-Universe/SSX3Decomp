#include "common.h"
#include "object/parentmodifier.h"

INCLUDE_ASM("_Unknown/cPositionModifier_setBoundBox", setBoundBox__17cPositionModifierRC9tBoundBox);
#ifdef SKIP_ASM
void cPositionModifier::setBoundBox(const tBoundBox& box)
{
    BoundBox = box;
}
#endif
