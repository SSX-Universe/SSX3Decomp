#include "common.h"
#include "main/aivisualeffectsmenu.h"
#include "visualfx/avalanche.h"
#include "confman/cfm_sav.h"
#include "worldpainter/worldpainterquery.h"

#ifdef SKIP_ASM
// The avalanche page that the main menu's "Avalanche Effects" item opens (a file static; PSP name).
static cAvalancheMenu __AvalancheMenu;
#endif

#ifndef SKIP_ASM
// This unit's .sdata string literals, for its functions linked from asm.
char D_004A2DF0[] = "Enable";
char D_004A2DF8[] = "Recalc";
char D_004A2E00[] = "Save";
char D_004A2E08[] = "Load";
char D_004A2E10[] = "Update";
char D_004A2E18[] = "Gravity";
char D_004A2E20[] = "Damping";
char D_004A2E28[] = "Seed";
char D_004A2E30[] = "";
#endif

INCLUDE_ASM("main/aivisualeffectsmenu", __14cAvalancheMenu);
#ifdef SKIP_ASM
cAvalancheMenu::cAvalancheMenu()
    : TitleItem("Avalanche Menu"),
      SpaceItem(40),
      EnableItem(ID_Enable, &cAvalanche::m_Enable, 0, 1, "Enable"),
      RecalcItem(ID_Recalc, &cAvalanche::m_Recalc, -1, 1, "Recalc"),
      BrightnessItem(ID_Brightness, &cAvalanche::m_Brightness, 0.0f, 4.0f, "Brightness"),
      UseLightMapColourItem(ID_UseLightMapColour, &cAvalanche::m_UseLightMapColour, 0, 1, "Use Light Map Colour"),
      UseEndColourItem(ID_UseEndColour, &cAvalanche::m_UseEndColour, 0, 1, "Use End Colour"),
      SquareLerpItem(ID_SquareLerp, &cAvalanche::m_SquareLerp, 0, 1, "Square Lerp Value"),
      SaveItem(ID_Save, &cAvalanche::m_Save, 0, 1, "Save"),
      LoadItem(ID_Load, &cAvalanche::m_Load, 0, 1, "Load"),
      MinImpactVelocityItem(ID_MinImpactVelocity, &cAvalanche::m_MinImpactVelocity, 0.0f, 120.0f, "Min Impact Velocity"),
      RenderEmittersItem(ID_RenderEmitters, &cAvalanche::m_RenderEmitters, 0, 1, "Render Emitters"),
      RenderLinesItem(ID_RenderLines, &cAvalanche::m_RenderLines, 0, 63, "Render N Lines"),
      TriggerItem(ID_Trigger, &cAvalanche::m_Trigger, -1, 1, "Trigger Avalanche"),
      UpdateItem(ID_Update, &cAvalanche::m_Update, -1, 1, "Update"),
      UpdateTimeStepItem(ID_UpdateTimeStep, &cAvalanche::m_UpdateTimeStep, 0.0f, 1.0f, "Update Time Step"),
      RotationalVelocityScaleItem(ID_RotationalVelocityScale, &cAvalanche::m_RotationalVelocityScale, 0.0f, 1000.0f, "Rotational Velocity Scale"),
      RandomBounceChanceItem(ID_RandomBounceChance, &cAvalanche::m_RandomBounceChance, 0.0f, 1.0f, "Random Bounce Chance"),
      RandomBounceVelocityScaleXYItem(ID_RandomBounceVelocityScaleXY, &cAvalanche::m_RandomBounceVelocityScaleXY, 0.0f, 1000.0f, "Random Bounce Velocity Scale XY"),
      RandomBounceVelocityScaleZItem(ID_RandomBounceVelocityScaleZ, &cAvalanche::m_RandomBounceVelocityScaleZ, 0.0f, 1000.0f, "Random Bounce Velocity Scale Z"),
      RandomBounceVelocityScaleItem(ID_RandomBounceVelocityScale, &cAvalanche::m_RandomBounceVelocityScale, 1.0f, 1000.0f, "Random Bounce Velocity Scale"),
      AvalancheIdItem(ID_AvalancheId, &cAvalanche::m_AvalancheId, 0, 1000, "Avalanche Id"),
      GravityItem(ID_Gravity, &cAvalanche::m_Gravity, 0.0f, 127.0f, "Gravity"),
      VelocityDampingItem(ID_VelocityDamping, &cAvalanche::m_VelocityDamping, 0.0f, 1.0f, "Velocity Damping"),
      NormalVelocityScaleItem(ID_NormalVelocityScale, &cAvalanche::m_NormalVelocityScale, 0.0f, 1.0f, "Normal Velocity Scale"),
      ForwardVelocityScaleItem(ID_ForwardVelocityScale, &cAvalanche::m_ForwardVelocityScale, 0.0f, 1.0f, "Forward Velocity Scale"),
      NormalToForwardScaleItem(ID_NormalToForwardScale, &cAvalanche::m_NormalToForwardScale, 0.0f, 1.0f, "Normal To Forward Scale"),
      MaxVelocityItem(ID_MaxVelocity, &cAvalanche::m_MaxVelocity, 1.0f, 119.0f, "Max Velocity"),
      DampingItem(ID_Damping, &cAvalanche::m_Damping, 0.0f, 1.0f, "Damping"),
      NumParticlesItem(ID_NumParticles, &cAvalanche::m_NumParticles, 1, 1024, "Num Particles"),
      DefaultSizeItem(ID_DefaultSize, &cAvalanche::m_DefaultSize, 1.0f, 1000.0f, "Default Size"),
      PatchColourScaleItem(ID_PatchColourScale, &cAvalanche::m_PatchColourScale, 0.0f, 10.0f, "Patch Colour Scale"),
      PatchColourScale2Item(ID_PatchColourScale2, &cAvalanche::m_PatchColourScale2, 0.0f, 10.0f, "Patch Colour Scale 2"),
      SeedItem(ID_Seed, &cAvalanche::m_Seed, -1.0f, 1000.0f, "Seed")
{
    addItem(&TitleItem, -1);
    addItem(&SpaceItem, -1);
    addItem(&EnableItem, -1);
    addItem(&RecalcItem, -1);
    addItem(&BrightnessItem, -1);
    addItem(&UseLightMapColourItem, -1);
    addItem(&UseEndColourItem, -1);
    addItem(&SquareLerpItem, -1);
    addItem(&SaveItem, -1);
    addItem(&LoadItem, -1);
    addItem(&MinImpactVelocityItem, -1);
    addItem(&RenderEmittersItem, -1);
    addItem(&RenderLinesItem, -1);
    addItem(&TriggerItem, -1);
    addItem(&UpdateItem, -1);
    addItem(&UpdateTimeStepItem, -1);
    addItem(&RotationalVelocityScaleItem, -1);
    addItem(&RandomBounceChanceItem, -1);
    addItem(&RandomBounceVelocityScaleXYItem, -1);
    addItem(&RandomBounceVelocityScaleZItem, -1);
    addItem(&RandomBounceVelocityScaleItem, -1);
    addItem(&AvalancheIdItem, -1);
    addItem(&GravityItem, -1);
    addItem(&VelocityDampingItem, -1);
    addItem(&NormalVelocityScaleItem, -1);
    addItem(&ForwardVelocityScaleItem, -1);
    addItem(&NormalToForwardScaleItem, -1);
    addItem(&MaxVelocityItem, -1);
    addItem(&DampingItem, -1);
    addItem(&NumParticlesItem, -1);
    addItem(&DefaultSizeItem, -1);
    addItem(&PatchColourScaleItem, -1);
    addItem(&PatchColourScale2Item, -1);
    addItem(&SeedItem, -1);
}
#endif

INCLUDE_ASM("main/aivisualeffectsmenu", __24cAIVisualEffectsMainMenu);
#ifdef SKIP_ASM
cAIVisualEffectsMainMenu::cAIVisualEffectsMainMenu()
    : TitleItem("AIVisual Effects Main Menu"), SpaceItem(40), AvalancheItem(&__AvalancheMenu, "Avalanche Effects")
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

INCLUDE_ASM("main/aivisualeffectsmenu", debugPrintf__FPCce);
#ifdef SKIP_ASM
// An empty variadic function (a compiled-out debug print, going by its shape).
const char* debugPrintf(const char* format, ...)
{
    return format;
}
#endif

INCLUDE_ASM("main/aivisualeffectsmenu", _$_14cAvalancheMenu);
#ifdef SKIP_ASM
// The implicit destructor (no user-declared one: retail doesn't reset the vtable pointer).
#endif

INCLUDE_ASM("main/aivisualeffectsmenu", func_00250CB0);
#ifdef SKIP_ASM
// The static initialiser, which GCC builds from this file's statics and cfm_sav.h's. Its symbol gets this
// name through config/static_inits.txt (scripts/rename_static_init.py).
#endif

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
#ifdef SKIP_ASM
// The implicit destructor (no user-declared one: retail doesn't reset the vtable pointer).
#endif

INCLUDE_ASM("main/aivisualeffectsmenu", func_00251690);
#ifdef SKIP_ASM
// GCC's _GLOBAL_$I$ stub for the static initialiser (named through config/static_inits.txt).
#endif

INCLUDE_ASM("main/aivisualeffectsmenu", func_002516B0);
#ifdef SKIP_ASM
// GCC's _GLOBAL_$D$ stub for the static initialiser (named through config/static_inits.txt).
#endif

INCLUDE_RODATA("main/aivisualeffectsmenu", D_0047FD80);

INCLUDE_RODATA("main/aivisualeffectsmenu", D_0047FD90);

INCLUDE_RODATA("main/aivisualeffectsmenu", D_0047FDA0);

INCLUDE_RODATA("main/aivisualeffectsmenu", D_0047FDB8);

INCLUDE_RODATA("main/aivisualeffectsmenu", D_0047FDC8);

INCLUDE_RODATA("main/aivisualeffectsmenu", D_0047FDE0);

INCLUDE_RODATA("main/aivisualeffectsmenu", D_0047FDF8);

INCLUDE_RODATA("main/aivisualeffectsmenu", D_0047FE08);

INCLUDE_RODATA("main/aivisualeffectsmenu", D_0047FE18);

INCLUDE_RODATA("main/aivisualeffectsmenu", D_0047FE30);

INCLUDE_RODATA("main/aivisualeffectsmenu", D_0047FE48);

INCLUDE_RODATA("main/aivisualeffectsmenu", D_0047FE68);

INCLUDE_RODATA("main/aivisualeffectsmenu", D_0047FE80);

INCLUDE_RODATA("main/aivisualeffectsmenu", D_0047FEA0);

INCLUDE_RODATA("main/aivisualeffectsmenu", D_0047FEC0);

INCLUDE_RODATA("main/aivisualeffectsmenu", D_0047FEE0);

INCLUDE_RODATA("main/aivisualeffectsmenu", D_0047FEF0);

INCLUDE_RODATA("main/aivisualeffectsmenu", D_0047FF08);

INCLUDE_RODATA("main/aivisualeffectsmenu", D_0047FF20);

INCLUDE_RODATA("main/aivisualeffectsmenu", D_0047FF38);

INCLUDE_RODATA("main/aivisualeffectsmenu", D_0047FF50);

INCLUDE_RODATA("main/aivisualeffectsmenu", D_0047FF60);

INCLUDE_RODATA("main/aivisualeffectsmenu", D_0047FF70);

INCLUDE_RODATA("main/aivisualeffectsmenu", D_0047FF80);

INCLUDE_RODATA("main/aivisualeffectsmenu", D_0047FF98);

INCLUDE_RODATA("main/aivisualeffectsmenu", D_0047FFB0);

INCLUDE_RODATA("main/aivisualeffectsmenu", D_0047FFD0);

INCLUDE_RODATA("main/aivisualeffectsmenu", _vt$24cAIVisualEffectsMainMenu);

INCLUDE_RODATA("main/aivisualeffectsmenu", _vt$14cAvalancheMenu);

