#ifndef OBJECT_PHYSICSMODIFIER_H
#define OBJECT_PHYSICSMODIFIER_H

#include "common.h"

// The base of an object's physics modifiers. Size 0x8. Only what decompiled code uses is declared.
class cPhysicsModifier {
public:
    cPhysicsModifier();
    virtual ~cPhysicsModifier();
    // Slots 2-4, in the PSP declaration order.
    virtual void update();
    virtual void signal(int signal, float value);
    virtual bool isActive() const;

    /* 0x0 */ bool Active;
    // vtable pointer at 0x4
};

struct tAddBoostData;
struct tInstanceRecord;

// A boost pad. Size 0x50; only the constructor is declared.
class cBoostModifier : public cPhysicsModifier {
public:
    cBoostModifier(const tAddBoostData& data, tInstanceRecord* instance);

    /* 0x08 */ char Unknown08[0x48];
};

#endif /* OBJECT_PHYSICSMODIFIER_H */
