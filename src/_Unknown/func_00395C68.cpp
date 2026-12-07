#include "common.h"
#include "render/ps2graphicsman.h"

INCLUDE_ASM("_Unknown/func_00395C68", GetView__15cPS2GraphicsMan);

#ifdef SKIP_ASM
const t4Matrix& cPS2GraphicsMan::GetView()
{
    return *CurrentView;
}
#endif
