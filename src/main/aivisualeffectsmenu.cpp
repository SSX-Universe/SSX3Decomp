#include "common.h"
#include "main/aivisualeffectsmenu.h"

INCLUDE_ASM("main/aivisualeffectsmenu", __14cAvalancheMenu);

INCLUDE_ASM("main/aivisualeffectsmenu", __24cAIVisualEffectsMainMenu);
#ifdef SKIP_ASM
// The avalanche page (unnamed; see docs/unnamed_symbols.md).
extern cAvalancheMenu D_004D1C88;

cAIVisualEffectsMainMenu::cAIVisualEffectsMainMenu()
    : TitleItem("AIVisual Effects Main Menu"), SpaceItem(40), AvalancheItem(&D_004D1C88, "Avalanche Effects")
{
    addItem(&AvalancheItem, -1);
}
#endif

INCLUDE_ASM("main/aivisualeffectsmenu", onGainFocus__24cAIVisualEffectsMainMenuP8cMenuSys);
#ifdef SKIP_ASM
void cAIVisualEffectsMainMenu::onGainFocus(cMenuSys* menuSys)
{
    cMenu::onGainFocus(menuSys);
}
#endif

INCLUDE_ASM("main/aivisualeffectsmenu", onLoseFocus__24cAIVisualEffectsMainMenu);
#ifdef SKIP_ASM
void cAIVisualEffectsMainMenu::onLoseFocus()
{
    cMenu::onLoseFocus();
}
#endif

INCLUDE_ASM("main/aivisualeffectsmenu", func_00250AA0__FPCce);
#ifdef SKIP_ASM
// An empty variadic function (a compiled-out debug print, going by its shape).
const char* func_00250AA0(const char* format, ...)
{
    return format;
}
#endif

INCLUDE_ASM("main/aivisualeffectsmenu", _$_14cAvalancheMenu);

INCLUDE_ASM("main/aivisualeffectsmenu", func_00250CB0);

INCLUDE_ASM("main/aivisualeffectsmenu", onGainFocus__14cAvalancheMenuP8cMenuSys);
#ifdef SKIP_ASM
void cAvalancheMenu::onGainFocus(cMenuSys* menuSys)
{
    cMenu::onGainFocus(menuSys);
}
#endif

INCLUDE_ASM("main/aivisualeffectsmenu", onLoseFocus__14cAvalancheMenu);
#ifdef SKIP_ASM
void cAvalancheMenu::onLoseFocus()
{
    cMenu::onLoseFocus();
}
#endif

INCLUDE_ASM("main/aivisualeffectsmenu", _$_24cAIVisualEffectsMainMenu);

INCLUDE_ASM("main/aivisualeffectsmenu", func_00251690);

INCLUDE_ASM("main/aivisualeffectsmenu", func_002516B0);
