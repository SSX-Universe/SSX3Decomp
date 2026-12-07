#include "common.h"
#include "render/ps2graphicsman.h"

INCLUDE_ASM("_Unknown/func_00395C70", AppendView__15cPS2GraphicsManRC8t4Matrix);

#ifdef SKIP_ASM
void cPS2GraphicsMan::AppendView(const t4Matrix& view)
{
    *CurrentView *= view;
    Unknown6B90 = 0;
}
#endif
