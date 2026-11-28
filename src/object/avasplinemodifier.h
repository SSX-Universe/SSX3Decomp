#ifndef OBJECT_AVASPLINEMODIFIER_H
#define OBJECT_AVASPLINEMODIFIER_H

#include "common.h"
#include "object/transformmodifier.h"

// A root-transform modifier that follows an avalanche spline. The bound box starts the PSP build\x27s
// cAvaSplineModifierState. Only what decompiled code uses is declared.
class cAvaSplineModifier : public cTransformModifier {
public:
    virtual void setBoundBox(const tBoundBox& box);

    /* 0x10 */ tBoundBox BoundBox;
};

#endif /* OBJECT_AVASPLINEMODIFIER_H */
