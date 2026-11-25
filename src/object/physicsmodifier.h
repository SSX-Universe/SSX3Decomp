#ifndef OBJECT_PHYSICSMODIFIER_H
#define OBJECT_PHYSICSMODIFIER_H

#include "common.h"

// The base of an object's physics modifiers. Size 0x8. Only what decompiled code uses is declared.
class cPhysicsModifier {
public:
    cPhysicsModifier();
    virtual ~cPhysicsModifier();

    /* 0x0 */ bool Active;
    // vtable pointer at 0x4
};

#endif /* OBJECT_PHYSICSMODIFIER_H */
