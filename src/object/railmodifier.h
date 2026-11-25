#ifndef OBJECT_RAILMODIFIER_H
#define OBJECT_RAILMODIFIER_H

#include "common.h"

// A link in an instance's rail list. Size 0xC, vtable pointer at 0x8. The links of a tModifierBlock are
// zeroed by the block's constructor.
class cRailLink {
public:
    cRailLink() {}
    virtual ~cRailLink();

    /* 0x0 */ cRailLink* Next;
    /* 0x4 */ cRailLink* Prev;
};

#endif /* OBJECT_RAILMODIFIER_H */
