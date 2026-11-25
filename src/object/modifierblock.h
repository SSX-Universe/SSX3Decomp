#ifndef OBJECT_MODIFIERBLOCK_H
#define OBJECT_MODIFIERBLOCK_H

#include "common.h"

#include "object/transformmodifier.h"

// The modifiers attached to a moving object. Names from the PSP build. Only the members used by decompiled
// code are declared.
struct tModifierBlock {
    tModifierBlock();
    void setBoundBox(const tBoundBox& boundbox);
    void setRadius(float radius);

    /* 0x00 */ cTransformModifier* RootTransform;
    /* 0x04 */ char Unknown04[0x24]; // size of the struct is 0x28
};

#endif /* OBJECT_MODIFIERBLOCK_H */
