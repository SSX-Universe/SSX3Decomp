#include "common.h"
#include "render/ps2graphicsman.h"

INCLUDE_ASM("_Unknown/func_00395D28", TranslateView__15cPS2GraphicsManRC8t4Vector);

#ifdef SKIP_ASM
void cPS2GraphicsMan::TranslateView(const t4Vector& translation)
{
    CurrentView->translate(translation);
    Unknown6B90 = 0;
}
#endif
