#include "common.h"
#include "fe/ovstatehud.h"

INCLUDE_ASM("_Unknown/func_001F16C0", func_001F16C0__13cOVStateHUD1PiiiiiPCQ213cOVStateHUD1P7tHUDDefiiPC8t2VectorT9PC5tARGB);
#ifdef SKIP_ASM
// renderTime placed, scaled and coloured by element idx of defs: its position plus posOff and its scale times
// scaleMul when given, its colour unless color overrides it, its pivots and the reflect flags (devvy: renderTime1).
void cOVStateHUD1P::func_001F16C0(int hour, int min, int sec, int frac, int flags, const tHUDDef* defs, int idx,
                                  int reflect, const t2Vector* scaleMul, const t2Vector* posOff, const tARGB* color)
{
    t2Vector pos;
    t2Vector scale;
    tARGB col;
    const tHUDDef* def = &defs[idx];
    def->getPos(pos);
    def->getScale(scale);
    if (scaleMul != 0) {
        scale.x *= scaleMul->x;
        scale.y *= scaleMul->y;
    }
    if (posOff != 0) {
        pos.x += posOff->x;
        pos.y += posOff->y;
    }
    if (color == 0) {
        def->getColour(col);
    } else {
        col = *color;
    }
    renderTime(hour, min, sec, frac, flags, pos, scale, col, defs[idx].pivotX, defs[idx].pivotY, reflect);
}
#endif
