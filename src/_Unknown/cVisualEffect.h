#ifndef CVISUALEFFECT_H
#define CVISUALEFFECT_H

// Inline methods have out-of-line copies in _Unknown units (#pragma implementation).
#pragma interface

#include "common.h"

class cVisualEffect {
public:
    // Retail vtable at 0x00488680; the PSP build's base of the visual effects.
    virtual ~cVisualEffect() {}
    virtual void update();
    virtual void render();
    virtual void deferredRender();
};

// Inline bodies (their out-of-line copies are in inline/cVisualEffect_2F7BF0).
inline void cVisualEffect::update() {}

inline void cVisualEffect::render() {}

inline void cVisualEffect::deferredRender() {}

#endif /* CVISUALEFFECT_H */
