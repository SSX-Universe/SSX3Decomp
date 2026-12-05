#include "object/rollermodifier.h"

INCLUDE_ASM("_Unknown/func_00361D38", getRootTransform__15cRollerModifierP15tInstanceRecord);
#ifdef SKIP_ASM
const t4Matrix* cRollerModifier::getRootTransform(tInstanceRecord*)
{
    return &Transform;
}
#endif
