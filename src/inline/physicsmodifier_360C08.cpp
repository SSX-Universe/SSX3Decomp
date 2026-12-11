#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "physicsmodifier.h"
#endif
#include "object/physicsmodifier.h"

INCLUDE_ASM("inline/physicsmodifier_360C08", __16cPhysicsModifier);
#ifdef SKIP_ASM
// Emitted by #pragma implementation: cPhysicsModifier::cPhysicsModifier() (inline in the header).
#endif

INCLUDE_ASM("inline/physicsmodifier_360C08", _$_16cPhysicsModifier);
#ifdef SKIP_ASM
// Emitted by #pragma implementation: cPhysicsModifier::~cPhysicsModifier() (inline in the header).
#endif

INCLUDE_ASM("inline/physicsmodifier_360C08", update__16cPhysicsModifier);
#ifdef SKIP_ASM
void cPhysicsModifier::update() {}
#endif

INCLUDE_ASM("inline/physicsmodifier_360C08", signal__16cPhysicsModifierif);
#ifdef SKIP_ASM
void cPhysicsModifier::signal(int signal, float value) {}
#endif

INCLUDE_ASM("inline/physicsmodifier_360C08", isActive__C16cPhysicsModifier);
#ifdef SKIP_ASM
bool cPhysicsModifier::isActive() const
{
    return Active;
}
#endif

INCLUDE_ASM("inline/physicsmodifier_360C08", getPhysicsType__C16cPhysicsModifier);
#ifdef SKIP_ASM
int cPhysicsModifier::getPhysicsType() const
{
    return 0;
}
#endif
