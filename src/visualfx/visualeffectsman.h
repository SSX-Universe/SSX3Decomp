#ifndef VISUALFX_VISUALEFFECTSMAN_H
#define VISUALFX_VISUALEFFECTSMAN_H

#include "common.h"

// Owns the visual effect objects (PSP name). Its members aren't declared yet; the vtable pointer follows them.
class cVisualEffectsMan {
public:
    cVisualEffectsMan();
    virtual ~cVisualEffectsMan();

    /* 0x00 */ char Unknown00[0x44];
    /* 0x44 */ // vtable pointer
};

#endif /* VISUALFX_VISUALEFFECTSMAN_H */
