#include "common.h"
#include "main/visualeffectsmenu.h"
#include "object/flagnode.h"

INCLUDE_ASM("main/visualeffectsmenu", __18cRenderTogglesMenu);

INCLUDE_ASM("main/visualeffectsmenu", __22cVisualEffectsTestMenu);

INCLUDE_ASM("main/visualeffectsmenu", __11cPlantsMenu);

INCLUDE_ASM("main/visualeffectsmenu", __14cLightGlowMenu);

INCLUDE_ASM("main/visualeffectsmenu", __13cDepthFogMenu);

INCLUDE_ASM("main/visualeffectsmenu", __14cHeightFogMenu);

INCLUDE_ASM("main/visualeffectsmenu", __17cDetailSystemMenu);

INCLUDE_ASM("main/visualeffectsmenu", cShellRendererMenu_cShellRendererMenu);

INCLUDE_ASM("main/visualeffectsmenu", __15cScreenTintMenu);

INCLUDE_ASM("main/visualeffectsmenu", __11cShadowMenu);

INCLUDE_ASM("main/visualeffectsmenu", __16cSnowSurfaceMenu);

INCLUDE_ASM("main/visualeffectsmenu", __15cBoardTrailMenu);

INCLUDE_ASM("main/visualeffectsmenu", __10cFlagsMenu);
#ifdef SKIP_ASM
cFlagsMenu::cFlagsMenu()
    : TitleItem("Flags Menu"),
      SpaceItem(0x28),
      EnableUpdateItem(0, &cFlags::m_EnableUpdate, 0, 1, "EnableUpdate"),
      EnableRenderItem(1, &cFlags::m_EnableRender, 0, 1, "EnableRender")
{
    addItem(&TitleItem, -1);
    addItem(&SpaceItem, -1);
    addItem(&EnableUpdateItem, -1);
    addItem(&EnableRenderItem, -1);
}
#endif

INCLUDE_ASM("main/visualeffectsmenu", __21cPowerUpFXTogglesMenu);

INCLUDE_ASM("main/visualeffectsmenu", __20cSnowfallTogglesMenu);

INCLUDE_ASM("main/visualeffectsmenu", __18cSplashTogglesMenu);

INCLUDE_ASM("main/visualeffectsmenu", __9cTubeMenu);

INCLUDE_ASM("main/visualeffectsmenu", __14cPathArrowMenu);

INCLUDE_ASM("main/visualeffectsmenu", cVisualEffectsMainMenu_cVisualEffectsMainMenu);

INCLUDE_ASM("main/visualeffectsmenu", func_0024D690);

INCLUDE_ASM("main/visualeffectsmenu", func_0024D6B0);

INCLUDE_ASM("main/visualeffectsmenu", func_0024D6D0);

INCLUDE_ASM("main/visualeffectsmenu", _$_18cRenderTogglesMenu);

INCLUDE_ASM("main/visualeffectsmenu", _$_22cVisualEffectsTestMenu);

INCLUDE_ASM("main/visualeffectsmenu", _$_14cLightGlowMenu);

INCLUDE_ASM("main/visualeffectsmenu", _$_13cDepthFogMenu);

INCLUDE_ASM("main/visualeffectsmenu", _$_15cScreenTintMenu);

INCLUDE_ASM("main/visualeffectsmenu", _$_15cBoardTrailMenu);

INCLUDE_ASM("main/visualeffectsmenu", _$_21cPowerUpFXTogglesMenu);

INCLUDE_ASM("main/visualeffectsmenu", _$_20cSnowfallTogglesMenu);

INCLUDE_ASM("main/visualeffectsmenu", _$_18cSplashTogglesMenu);

INCLUDE_ASM("main/visualeffectsmenu", _$_14cPathArrowMenu);

INCLUDE_ASM("main/visualeffectsmenu", func_0024E8D8);

INCLUDE_ASM("main/visualeffectsmenu", func_0024F6C0);

INCLUDE_ASM("main/visualeffectsmenu", onGainFocus__18cRenderTogglesMenuP8cMenuSys);

INCLUDE_ASM("main/visualeffectsmenu", onLoseFocus__18cRenderTogglesMenu);

INCLUDE_ASM("main/visualeffectsmenu", onGainFocus__22cVisualEffectsTestMenuP8cMenuSys);

INCLUDE_ASM("main/visualeffectsmenu", onLoseFocus__22cVisualEffectsTestMenu);

INCLUDE_ASM("main/visualeffectsmenu", _$_11cPlantsMenu);

INCLUDE_ASM("main/visualeffectsmenu", onGainFocus__11cPlantsMenuP8cMenuSys);
#ifdef SKIP_ASM
void cPlantsMenu::onGainFocus(cMenuSys* menuSys)
{
    cMenu::onGainFocus(menuSys);
}
#endif

INCLUDE_ASM("main/visualeffectsmenu", onLoseFocus__11cPlantsMenu);

INCLUDE_ASM("main/visualeffectsmenu", onGainFocus__14cLightGlowMenuP8cMenuSys);

INCLUDE_ASM("main/visualeffectsmenu", onLoseFocus__14cLightGlowMenu);

INCLUDE_ASM("main/visualeffectsmenu", onGainFocus__13cDepthFogMenuP8cMenuSys);

INCLUDE_ASM("main/visualeffectsmenu", onLoseFocus__13cDepthFogMenu);

INCLUDE_ASM("main/visualeffectsmenu", _$_14cHeightFogMenu);

INCLUDE_ASM("main/visualeffectsmenu", onGainFocus__14cHeightFogMenuP8cMenuSys);

INCLUDE_ASM("main/visualeffectsmenu", onLoseFocus__14cHeightFogMenu);

INCLUDE_ASM("main/visualeffectsmenu", _$_17cDetailSystemMenu);

INCLUDE_ASM("main/visualeffectsmenu", onGainFocus__17cDetailSystemMenuP8cMenuSys);

INCLUDE_ASM("main/visualeffectsmenu", onLoseFocus__17cDetailSystemMenu);

INCLUDE_ASM("main/visualeffectsmenu", _$_18cShellRendererMenu);

INCLUDE_ASM("main/visualeffectsmenu", func_0024FC80);

INCLUDE_ASM("main/visualeffectsmenu", func_0024FCA0);

INCLUDE_ASM("main/visualeffectsmenu", onGainFocus__15cScreenTintMenuP8cMenuSys);

INCLUDE_ASM("main/visualeffectsmenu", onLoseFocus__15cScreenTintMenu);

INCLUDE_ASM("main/visualeffectsmenu", _$_11cShadowMenu);

INCLUDE_ASM("main/visualeffectsmenu", onGainFocus__11cShadowMenuP8cMenuSys);

INCLUDE_ASM("main/visualeffectsmenu", onLoseFocus__11cShadowMenu);

INCLUDE_ASM("main/visualeffectsmenu", _$_16cSnowSurfaceMenu);

INCLUDE_ASM("main/visualeffectsmenu", onGainFocus__16cSnowSurfaceMenuP8cMenuSys);

INCLUDE_ASM("main/visualeffectsmenu", onLoseFocus__16cSnowSurfaceMenu);

INCLUDE_ASM("main/visualeffectsmenu", onGainFocus__15cBoardTrailMenuP8cMenuSys);
#ifdef SKIP_ASM
void cBoardTrailMenu::onGainFocus(cMenuSys* menuSys)
{
    cMenu::onGainFocus(menuSys);
}
#endif

INCLUDE_ASM("main/visualeffectsmenu", onLoseFocus__15cBoardTrailMenu);
#ifdef SKIP_ASM
void cBoardTrailMenu::onLoseFocus()
{
    cMenu::onLoseFocus();
}
#endif

INCLUDE_ASM("main/visualeffectsmenu", _$_10cFlagsMenu);

INCLUDE_ASM("main/visualeffectsmenu", onGainFocus__10cFlagsMenuP8cMenuSys);

INCLUDE_ASM("main/visualeffectsmenu", func_0024FFB0);

INCLUDE_ASM("main/visualeffectsmenu", onGainFocus__21cPowerUpFXTogglesMenuP8cMenuSys);

INCLUDE_ASM("main/visualeffectsmenu", onLoseFocus__21cPowerUpFXTogglesMenu);

INCLUDE_ASM("main/visualeffectsmenu", onGainFocus__20cSnowfallTogglesMenuP8cMenuSys);
#ifdef SKIP_ASM
void cSnowfallTogglesMenu::onGainFocus(cMenuSys* menuSys)
{
    cMenu::onGainFocus(menuSys);
}
#endif

INCLUDE_ASM("main/visualeffectsmenu", onLoseFocus__20cSnowfallTogglesMenu);
#ifdef SKIP_ASM
void cSnowfallTogglesMenu::onLoseFocus()
{
    cMenu::onLoseFocus();
}
#endif

INCLUDE_ASM("main/visualeffectsmenu", onGainFocus__18cSplashTogglesMenuP8cMenuSys);

INCLUDE_ASM("main/visualeffectsmenu", onLoseFocus__18cSplashTogglesMenu);

INCLUDE_ASM("main/visualeffectsmenu", _$_9cTubeMenu);

INCLUDE_ASM("main/visualeffectsmenu", onGainFocus__9cTubeMenuP8cMenuSys);

INCLUDE_ASM("main/visualeffectsmenu", onLoseFocus__9cTubeMenu);

INCLUDE_ASM("main/visualeffectsmenu", onGainFocus__14cPathArrowMenuP8cMenuSys);

INCLUDE_ASM("main/visualeffectsmenu", onLoseFocus__14cPathArrowMenu);

INCLUDE_ASM("main/visualeffectsmenu", func_002501A8);

INCLUDE_ASM("main/visualeffectsmenu", func_002501C8);
