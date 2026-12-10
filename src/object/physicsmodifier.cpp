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

INCLUDE_ASM("object/physicsmodifier", update__16cPhysicsModifier);
#ifdef SKIP_ASM
void cPhysicsModifier::update() {}
#endif

INCLUDE_ASM("object/physicsmodifier", signal__16cPhysicsModifierif);
#ifdef SKIP_ASM
void cPhysicsModifier::signal(int signal, float value) {}
#endif

INCLUDE_ASM("object/physicsmodifier", isActive__C16cPhysicsModifier);
#ifdef SKIP_ASM
bool cPhysicsModifier::isActive() const
{
    return Active;
}
#endif

INCLUDE_ASM("object/physicsmodifier", getPhysicsType__C16cPhysicsModifier);
#ifdef SKIP_ASM
int cPhysicsModifier::getPhysicsType() const
{
    return 0;
}
#endif
