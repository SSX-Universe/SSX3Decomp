#ifndef RENDER_2DRENDER_H
#define RENDER_2DRENDER_H

#include "common.h"
#include "vector.h"
#include "argb.h"

// Draws 2D shapes in screen space (PSP name; the PS2 object is allocated as "2DRender" in cSSXApp's constructor).
class c2DRender {
public:
    // A rectangle between two corners in the current view, filled with colour at depth z (PSP signature).
    void drawRect(const t2Vector& min, const t2Vector& max, const tARGB& colour, float z);
};

// The 2D renderer (small data; its name isn't known).
extern c2DRender* D_004A28AC;

#endif /* RENDER_2DRENDER_H */
