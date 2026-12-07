#include "common.h"
#include "render/ps2graphicsman.h"
#include "eamath.h"

INCLUDE_ASM("_Unknown/func_00395D60", RotateView__15cPS2GraphicsManfRC8t4Vector);
#ifdef SKIP_ASM
void cPS2GraphicsMan::RotateView(float angle, const t4Vector& axis)
{
    CurrentView->rotate(axis, angle);
    Unknown6B90 = 0;
}
#endif
