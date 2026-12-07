#include "common.h"
#include "render/graphicsman.h"
#include "visualfx/lensfx.h"

INCLUDE_ASM("_Unknown/func_002E3668", endDrawFrame__10cLensFxMan);
#ifdef SKIP_ASM
// Drops the draw state beginDrawFrame pushed.
void cLensFxMan::endDrawFrame()
{
    cGraphicsMan::TheGraphicsMan->PopDrawState();
}
#endif
