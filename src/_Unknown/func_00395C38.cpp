#include "common.h"
#include "render/ps2graphicsman.h"

INCLUDE_ASM("_Unknown/func_00395C38", SetView__15cPS2GraphicsManRC8t4Matrix);

#ifdef SKIP_ASM
void cPS2GraphicsMan::SetView(const t4Matrix& view)
{
    *CurrentView = view;
    Unknown6B90 = 0;
}
#endif
