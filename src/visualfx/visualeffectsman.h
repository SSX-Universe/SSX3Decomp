#ifndef VISUALFX_VISUALEFFECTSMAN_H
#define VISUALFX_VISUALEFFECTSMAN_H

#include "common.h"

// Owns the visual effect objects (PSP name). Its members aren't declared yet; the vtable pointer follows them.
class cVisualEffectsMan {
public:
    cVisualEffectsMan();
    static cVisualEffectsMan* construct(); // the platform's manager
    virtual ~cVisualEffectsMan();
    // Called by cVisualEffectsObjNode's update and render.
    virtual void update();
    virtual void render();

    /* 0x00 */ char Unknown00[0x44];
    /* 0x44 */ // vtable pointer
};

// The PS2 implementation. Size 0x48.
class cPS2VisualEffectsMan : public cVisualEffectsMan {
public:
    cPS2VisualEffectsMan();
};

#endif /* VISUALFX_VISUALEFFECTSMAN_H */
