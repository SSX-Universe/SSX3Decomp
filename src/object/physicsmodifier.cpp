#include "common.h"
#include "object/physicsmodifier.h"

INCLUDE_ASM("object/physicsmodifier", __16cPhysicsModifier);
#ifdef SKIP_ASM
cPhysicsModifier::cPhysicsModifier()
{
    Active = true;
}
#endif

INCLUDE_ASM("object/physicsmodifier", func_00360C28);

