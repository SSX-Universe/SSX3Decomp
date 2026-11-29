#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "physicsmodifier.h"
#endif
#include "object/physicsmodifier.h"

INCLUDE_ASM("object/physicsmodifier", __16cPhysicsModifier);
#ifdef SKIP_ASM
// Emitted by #pragma implementation: cPhysicsModifier::cPhysicsModifier() (inline in the header).
#endif

INCLUDE_ASM("object/physicsmodifier", _$_16cPhysicsModifier);
#ifdef SKIP_ASM
// Emitted by #pragma implementation: cPhysicsModifier::~cPhysicsModifier() (inline in the header).
#endif

INCLUDE_ASM("object/physicsmodifier", func_00360C58__Fv);
#ifdef SKIP_ASM
void func_00360C58() {}
#endif

INCLUDE_ASM("object/physicsmodifier", func_00360C60__Fv);
#ifdef SKIP_ASM
void func_00360C60() {}
#endif

INCLUDE_ASM("object/physicsmodifier", isActive__C16cPhysicsModifier);
#ifdef SKIP_ASM
bool cPhysicsModifier::isActive() const
{
    return Active;
}
#endif

INCLUDE_ASM("object/physicsmodifier", getType__C16cPhysicsModifier);
#ifdef SKIP_ASM
int cPhysicsModifier::getType() const
{
    return 0;
}
#endif
