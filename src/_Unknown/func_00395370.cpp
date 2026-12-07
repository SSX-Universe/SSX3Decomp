#include "common.h"
#include "render/ps2graphicsman.h"
#include "util/menu.h"

INCLUDE_ASM("_Unknown/func_00395370", SetViewportWindow__15cPS2GraphicsManRC5tRectb);
#ifdef SKIP_ASM
void cPS2GraphicsMan::SetViewportWindow(const tRect& rect, bool flag)
{
    SetViewportWindow(rect.X, rect.Y, rect.W, rect.H, flag);
}
#endif
