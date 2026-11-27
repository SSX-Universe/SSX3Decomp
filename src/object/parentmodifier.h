#ifndef OBJECT_PARENTMODIFIER_H
#define OBJECT_PARENTMODIFIER_H

#include "common.h"
#include "object/transformmodifier.h"

// Only what decompiled code uses is declared. Names and bases from the PSP build.
class cPositionModifier : public cTransformModifier {
public:
    cPositionModifier(const t4Vector& position);
    /* 0x04 */ char Unknown04[0x8C];
};

class cParentModifierState {
public:
    /* 0x0 */ int Mesh;
};

// Keeps an object attached to a mesh of a parent instance. Size 0xB0.
class cParentModifier : public cPositionModifier, public cParentModifierState {
public:
    cParentModifier(tInstanceRecord* parent, int mesh, const t4Vector& offset);
    virtual ~cParentModifier();

    /* 0x94 */ char Unknown94[0xC];
    /* 0xA0 */ tInstanceRecord* ParentInst; // PSP 0x94
    /* 0xA4 */ char UnknownA4[0xC];
};

#endif /* OBJECT_PARENTMODIFIER_H */
