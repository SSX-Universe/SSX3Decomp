#ifndef UI_UISTATESTACK_H
#define UI_UISTATESTACK_H

#include "common.h"

// The stack of active UI states. Size 0x38. Only the methods used by decompiled code are declared.
class cUIStateStack {
public:
    void pop(int count);

    /* 0x00 */ char Unknown00[0x38];
};

#endif /* UI_UISTATESTACK_H */
