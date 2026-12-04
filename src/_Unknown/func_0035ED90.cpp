#include "common.h"
#include "object/rollermodifier.h"

INCLUDE_ASM("_Unknown/func_0035ED90", translateMe__15cRollerModifierRC8t4Vector);
#ifdef SKIP_ASM
void cRollerModifier::translateMe(const t4Vector& offset)
{
    Pose.P += offset;
    SphTree.MoveOffset(offset);
}
#endif
