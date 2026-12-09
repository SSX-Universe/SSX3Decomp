#include "common.h"
#include "render/visualeffectstest.h"

INCLUDE_ASM("_Unknown/func_0038F800", render__18cVisualEffectsTest);
#ifdef SKIP_ASM
void cWorldPainterManRender();

void cVisualEffectsTest::render()
{
    cWorldPainterManRender();
}
#endif
