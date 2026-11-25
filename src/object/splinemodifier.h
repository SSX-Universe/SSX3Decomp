#ifndef OBJECT_SPLINEMODIFIER_H
#define OBJECT_SPLINEMODIFIER_H

#include "common.h"
#include "object/transformmodifier.h"

struct tInstanceRecord;

// The PSP build derives cMultiSplineModifier from cTransformModifier (0x0) and cMultiSplineModifierState
// (0x10, which holds FocusCount); only the first base is declared. Only the members used by decompiled code
// are declared.
class cMultiSplineModifier : public cTransformModifier {
public:
    virtual ~cMultiSplineModifier();
    const t4Matrix* getRootTransform(tInstanceRecord* instance);
    void incFocusCount(tInstanceRecord* instance);
    void decFocusCount(tInstanceRecord* instance);
    virtual void updateRootTransform();
    void updateNodes();
    void postUpdate();
    void allocInstances();
    void setSpeed(float speed);

    /* 0x04 */ int NumModels;
    /* 0x08 */ char Unknown08[0xC]; // OrientType, HeadTweak, OffsetDistance
    /* 0x14 */ float Velocity;
    /* 0x18 */ char Unknown18[0x18];
    /* 0x30 */ bool RootTransformDirty;
    /* 0x34 */ int FocusCount;
    /* 0x38 */ char Unknown38[0x8];  // AnimMats, Nodes (PSP 0x50, 0x54)
    /* 0x40 */ tInstanceRecord* Instance; // PSP 0x58
    /* 0x44 */ tInstanceRecord** NodeInst; // PSP 0x5C
};

// Moves an instance along one spline. Only the members used by decompiled code are declared; the PSP build
// also derives it from cSplineModifierState.
class cSplineModifier : public cTransformModifier {
public:
    virtual ~cSplineModifier();
    void setSpeed(float speed);

    /* 0x04 */ char Unknown04[0x44];
    /* 0x48 */ float Speed;
};

#endif /* OBJECT_SPLINEMODIFIER_H */
