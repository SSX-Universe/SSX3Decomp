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
    // Unnamed overloads (the PSP build has more drawRect and drawRotRect overloads): a textured quad from the four
    // vertices' colours, at rect with the texture range uv; drawRotRect turns the texture 90 degrees.
    void drawRect(struct tBxVertex* verts, const struct tRect& rect, const struct tRect& uv);
    void drawRotRect(struct tBxVertex* verts, const struct tRect& rect, const struct tRect& uv);
    // The same with every corner transformed by transform (PSP overloads; _Unknown/func_0038E880 and
    // _Unknown/func_0038EA60).
    void drawRect(struct tBxVertex* verts, const struct tRect& rect, const struct tRect& uv,
                  const struct t3Matrix& transform);
    void drawRotRect(struct tBxVertex* verts, const struct tRect& rect, const struct tRect& uv,
                     const struct t3Matrix& transform);
};

// The 2D renderer (small data; its name isn't known).
extern c2DRender* G2D;

#endif /* RENDER_2DRENDER_H */
