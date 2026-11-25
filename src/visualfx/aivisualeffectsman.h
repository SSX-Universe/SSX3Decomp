#ifndef VISUALFX_AIVISUALEFFECTSMAN_H
#define VISUALFX_AIVISUALEFFECTSMAN_H

#include "common.h"

// Effects driven by the AI. The vtable pointer follows one word of data; only the virtual slots used by
// decompiled code are named.
class cAIVisualEffectsMan {
public:
    virtual ~cAIVisualEffectsMan();
    virtual void update();
    virtual void render();

    /* 0x0 */ int Unknown0;
    // vtable pointer at 0x4
};

#endif /* VISUALFX_AIVISUALEFFECTSMAN_H */
