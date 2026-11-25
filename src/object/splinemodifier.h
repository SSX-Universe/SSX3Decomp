#ifndef OBJECT_SPLINEMODIFIER_H
#define OBJECT_SPLINEMODIFIER_H

#include "common.h"

struct tInstanceRecord;

// The PSP build derives cMultiSplineModifier from cTransformModifier (0x0) and cMultiSplineModifierState
// (0x10, which holds FocusCount); the bases aren't declared yet. Only the members used by decompiled code
// are declared.
class cMultiSplineModifier {
public:
    void incFocusCount(tInstanceRecord* instance);
    void decFocusCount(tInstanceRecord* instance);
    void updateRootTransform();
    void updateNodes();
    void postUpdate();

    /* 0x00 */ char Unknown00[0x34];
    /* 0x34 */ int FocusCount;
    /* 0x38 */ char Unknown38[0x8];  // AnimMats, Nodes (PSP 0x50, 0x54)
    /* 0x40 */ tInstanceRecord* Instance; // PSP 0x58
};

#endif /* OBJECT_SPLINEMODIFIER_H */
