#ifndef OBJECT_MODIFIERBLOCK_H
#define OBJECT_MODIFIERBLOCK_H

#include "common.h"

#include "object/transformmodifier.h"
#include "object/effectmodifier.h"
#include "object/railmodifier.h"

class cUVScrollModifier;
class cTexFlipModifier;
class cPhysicsModifier;

// The modifiers attached to a moving object. Names from the PSP build. Only the members used by decompiled
// code are declared.
struct tModifierBlock {
    tModifierBlock();
    void setBoundBox(const tBoundBox& boundbox);
    void setRadius(float radius);
    float getRadius() const;
    void remUVScrollModifier();
    void remTexFlipModifier();
    void remPhysicsModifier();

    /* 0x00 */ cTransformModifier* RootTransform;
    /* 0x04 */ cUVScrollModifier* UVScroll;
    /* 0x08 */ cTexFlipModifier* TexFlip;
    /* 0x0C */ cPhysicsModifier* Physics;
    /* 0x10 */ cEffectLink Effect;
    /* 0x1C */ cRailLink Rail;
};

#endif /* OBJECT_MODIFIERBLOCK_H */
