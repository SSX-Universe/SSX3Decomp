#include "common.h"
#include "render/ps2graphicsman.h"

INCLUDE_ASM("_Unknown/func_003956E0", SetShinyBoarder__15cPS2GraphicsManb);

#ifdef SKIP_ASM
void cPS2GraphicsMan::SetShinyBoarder(bool shiny)
{
    Unknown6D14 = shiny;
}
#endif
