#ifndef OBJECT_AVASPLINEMODIFIER_H
#define OBJECT_AVASPLINEMODIFIER_H

#include "common.h"
#include "object/transformmodifier.h"

// A root-transform modifier that follows an avalanche spline. The bound box starts the PSP build's
// cAvaSplineModifierState. Only what decompiled code uses is declared.
class cAvaSplineModifier : public cTransformModifier {
public:
    cAvaSplineModifier(tInstanceRecord* instance);
    cAvaSplineModifier(class cBxReplayFrame* frame);
    virtual void setBoundBox(const tBoundBox& box);

    /* 0x10 */ tBoundBox BoundBox;
    /* 0x30 */ float Radius; // PSP name (getRadius/setRadius)
    /* 0x34 */ char Unknown34[0xC];
    /* 0x40 */ t4Matrix Transform;
    /* 0x80 */ tInstanceRecord* Instance;
};

#endif /* OBJECT_AVASPLINEMODIFIER_H */
