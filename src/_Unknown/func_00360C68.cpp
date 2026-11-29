#include "common.h"
#include "object/physicsmodifier.h"

INCLUDE_ASM("_Unknown/func_00360C68", isActive__C16cPhysicsModifier);
#ifdef SKIP_ASM
bool cPhysicsModifier::isActive() const
{
    return Active;
}
#endif
