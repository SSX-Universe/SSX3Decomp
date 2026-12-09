#include "common.h"
#include "render/visualeffectstest.h"

INCLUDE_ASM("render/visualeffectstest", update__18cVisualEffectsTest);
#ifdef SKIP_ASM
void cVisualEffectsTest::update() {}
#endif

INCLUDE_ASM("render/visualeffectstest", render__18cVisualEffectsTest);
#ifdef SKIP_ASM
void cWorldPainterManRender();

void cVisualEffectsTest::render()
{
    cWorldPainterManRender();
}
#endif

