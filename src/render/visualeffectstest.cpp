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

#ifdef SKIP_ASM
// .data/.sdata/.rodata at this point of the file in retail (the linked build takes it from the asm piece).
int cVisualEffectsTest::m_HUDEnable = 0;
int cVisualEffectsTest::m_ShowCurrentElement = 0;
int cVisualEffectsTest::m_HUDPrint = 0;
int cVisualEffectsTest::m_CurrElement = 0;
int cVisualEffectsTest::m_PositionX = 0;
int cVisualEffectsTest::m_PositionY = 0;
int cVisualEffectsTest::m_SizeX = 0;
int cVisualEffectsTest::m_SizeY = 0;
int cVisualEffectsTest::m_ScaleX = 100;
int cVisualEffectsTest::m_ScaleY = 100;
int cVisualEffectsTest::m_Alpha = 0;
int cVisualEffectsTest::m_Red = 0;
int cVisualEffectsTest::m_Green = 0;
int cVisualEffectsTest::m_Blue = 0;
int cVisualEffectsTest::m_LayerOffset = 0;
int cVisualEffectsTest::m_Enable = 0;
int cVisualEffectsTest::m_LayerId = 0;
#endif
