#ifndef OBJECT_RAILMODIFIER_H
#define OBJECT_RAILMODIFIER_H

#include "common.h"
#include "wscript/wscriptman.h"

// A link in an instance's rail list. Size 0xC, vtable pointer at 0x8. The links of a tModifierBlock are
// zeroed by the block's constructor.
class cRailLink {
public:
    cRailLink() {}
    virtual ~cRailLink();

    /* 0x0 */ cRailLink* Next;
    /* 0x4 */ cRailLink* Prev;
};

// The saved state of a rail modifier. Size 0x30.
struct cRailModifierState {
    /* 0x00 */ char Unknown00[0x20]; // BoundBox
    /* 0x20 */ tResourceID SplineId;
    /* 0x24 */ int Mesh;
} __attribute__((aligned(16)));

// A rail attached to a moving object. Only the members used by decompiled code are declared.
class cRailModifier : public cRailLink, public cRailModifierState {
};

#endif /* OBJECT_RAILMODIFIER_H */
