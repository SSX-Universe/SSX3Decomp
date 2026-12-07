#include "common.h"
#include "render/ps2graphicsman.h"

INCLUDE_ASM("_Unknown/func_00395CF0", IdentityView__15cPS2GraphicsMan);
#ifdef SKIP_ASM
void cPS2GraphicsMan::IdentityView()
{
    *CurrentView = t4Matrix::Identity;
    Unknown6B90 = 0;
}
#endif
