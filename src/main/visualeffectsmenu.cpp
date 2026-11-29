#include "common.h"
#include "main/visualeffectsmenu.h"
#include "object/flagnode.h"
#include "render/heightfog.h"
#include "render/tube.h"
#include "render/snowsurface.h"
#include "render/shadow.h"
#include "render/detailsystem.h"
#include "render/depthfog.h"
#include "render/snowfalltoggles.h"
#include "render/plants.h"

INCLUDE_ASM("main/visualeffectsmenu", __18cRenderTogglesMenu);

INCLUDE_ASM("main/visualeffectsmenu", __22cVisualEffectsTestMenu);

INCLUDE_ASM("main/visualeffectsmenu", __11cPlantsMenu);
#ifdef SKIP_ASM
cPlantsMenu::cPlantsMenu()
    : TitleItem("Plants Menu"),
      SpaceItem(0x28),
      EnableItem(0, &cPlants::m_Enable, 0, 2, "Enable"),
      SwayAmplitudeItem(1, &cPlants::m_SwayAmplitude, 0.0f, 2.0f, "Sway Amplitude"),
      SwayOffsetItem(2, &cPlants::m_SwayOffset, -5.0f, 5.0f, "Sway Offset"),
      BranchAmplitudeItem(3, &cPlants::m_BranchAmplitude, 0.0f, 2.0f, "Branch Amplitude"),
      RotationAmplitudeItem(4, &cPlants::m_RotationAmplitude, 0.0f, 2.0f, "Rotation Amplitude"),
      PositionScaleItem(5, &cPlants::m_PositionScale, 0.0f, 1000.0f, "Position Scale"),
      SwayFrequencyItem(6, &cPlants::m_SwayFrequency, 0, 6000, "Sway Frequency (x/600)Hz"),
      RotationFrequencyItem(7, &cPlants::m_RotationFrequency, 0.0f, 6000.0f, "Rotation Frequency"),
      BranchFrequencyItem(8, &cPlants::m_BranchFrequency, 0.0f, 6000.0f, "Branch Frequency (x/600)Hz"),
      BranchFrequency2Item(9, &cPlants::m_BranchFrequency2, 0.0f, 6000.0f, "Branch Frequency 2 (x/600)Hz"),
      SwayDirectionItem(10, &cPlants::m_SwayDirection, 0.0f, 360.0f, "Sway Direction"),
      BranchDirectionItem(11, &cPlants::m_BranchDirection, 0.0f, 360.0f, "Branch Direction")
{
    addItem(&TitleItem, -1);
    addItem(&SpaceItem, -1);
    addItem(&EnableItem, -1);
    addItem(&SwayAmplitudeItem, -1);
    addItem(&SwayOffsetItem, -1);
    addItem(&BranchAmplitudeItem, -1);
    addItem(&RotationAmplitudeItem, -1);
    addItem(&PositionScaleItem, -1);
    addItem(&SwayFrequencyItem, -1);
    addItem(&RotationFrequencyItem, -1);
    addItem(&BranchFrequencyItem, -1);
    addItem(&BranchFrequency2Item, -1);
    addItem(&SwayDirectionItem, -1);
    addItem(&BranchDirectionItem, -1);
}
#endif

INCLUDE_ASM("main/visualeffectsmenu", __14cLightGlowMenu);

INCLUDE_ASM("main/visualeffectsmenu", __13cDepthFogMenu);
#ifdef SKIP_ASM
cDepthFogMenu::cDepthFogMenu()
    : TitleItem("Depth Fog Menu"),
      SpaceItem(0x28),
      EnableItem(0, &cDepthFog::m_Enable, 0, 1, "Enable"),
      OverrideWPItem(1, &cDepthFog::m_OverrideWP, 0, 1, "Override World Painter"),
      NearPlaneItem(2, &cDepthFog::m_NearPlane, 1.0f, 100000.0f, "Near Plane"),
      FarPlaneItem(3, &cDepthFog::m_FarPlane, 1.0f, 100000.0f, "Far Plane"),
      ExponentItem(4, &cDepthFog::m_Exponent, 0, 2, "Exponent"),
      DensityItem(5, &cDepthFog::m_Density, 0.0f, 100.0f, "Density"),
      XBoxDensityScaleItem(6, &cDepthFog::m_XBoxDensityScale, 0.0f, 1.0f, "XBox Skybox Density Scale"),
      ColourItem(7, "Colour", &cDepthFog::m_Colour)
{
    addItem(&TitleItem, -1);
    addItem(&SpaceItem, -1);
    addItem(&EnableItem, -1);
    addItem(&OverrideWPItem, -1);
    addItem(&NearPlaneItem, -1);
    addItem(&FarPlaneItem, -1);
    addItem(&ExponentItem, -1);
    addItem(&DensityItem, -1);
    addItem(&XBoxDensityScaleItem, -1);
    addItem(&ColourItem, -1);
}
#endif

INCLUDE_ASM("main/visualeffectsmenu", __14cHeightFogMenu);
#ifdef SKIP_ASM
cHeightFogMenu::cHeightFogMenu()
    : TitleItem("Height Fog Menu"),
      SpaceItem(0x28),
      EnableItem(0, &cHeightFog::m_Enable, 0, 1, "Enable"),
      StartHeightItem(1, &cHeightFog::m_StartHeight, -100000.0f, 100000.0f, "Start Height"),
      ThicknessItem(2, &cHeightFog::m_Thickness, 0.0001f, 10000.0f, "Thickness")
{
    addItem(&TitleItem, -1);
    addItem(&SpaceItem, -1);
    addItem(&EnableItem, -1);
    addItem(&StartHeightItem, -1);
    addItem(&ThicknessItem, -1);
}
#endif

INCLUDE_ASM("main/visualeffectsmenu", __17cDetailSystemMenu);
#ifdef SKIP_ASM
cDetailSystemMenu::cDetailSystemMenu()
    : TitleItem("Detail System Menu"),
      SpaceItem(0x28),
      EnableItem(0, &cDetailSystem::m_Enable, 0, 1, "Enable"),
      SpinScaleItem(1, &cDetailSystem::m_SpinScale, -1.0f, 1.0f, "Sparkle Spin Scale"),
      PS2SparkleCountItem(2, &cDetailSystem::m_PS2SparkleCount, 0.0f, 20.0f, "PS2 Sparkle Count"),
      PS2SparkleSizeItem(3, &cDetailSystem::m_PS2SparkleSize, 0.0f, 500.0f, "PS2 Sparkle World Size"),
      PS2MinSparkleSizeItem(4, &cDetailSystem::m_PS2MinSparkleSize, 0.0f, 100.0f, "PS2 Min Sparkle Screen Size"),
      PS2MaxSparkleSizeItem(5, &cDetailSystem::m_PS2MaxSparkleSize, 0.0f, 100.0f, "PS2 Max Sparkle Screen Size"),
      XBoxNumSparklesItem(6, &cDetailSystem::m_XBoxNumSparkles, 1.0f, 300.0f, "XBox Sparkle Count"),
      XBoxSizeItem(7, &cDetailSystem::m_XBoxSize, 0.0f, 500.0f, "XBox - World Size"),
      XBoxMinSizeItem(8, &cDetailSystem::m_XBoxMinSize, 0.0f, 100.0f, "XBox - Min Screen Size"),
      XBoxMaxSizeItem(9, &cDetailSystem::m_XBoxMaxSize, 0.0f, 100.0f, "XBox - Max Screen Size")
{
    addItem(&TitleItem, -1);
    addItem(&SpaceItem, -1);
    addItem(&EnableItem, -1);
    addItem(&SpinScaleItem, -1);
    addItem(&PS2SparkleCountItem, -1);
    addItem(&PS2SparkleSizeItem, -1);
    addItem(&PS2MinSparkleSizeItem, -1);
    addItem(&PS2MaxSparkleSizeItem, -1);
    addItem(&XBoxNumSparklesItem, -1);
    addItem(&XBoxSizeItem, -1);
    addItem(&XBoxMinSizeItem, -1);
    addItem(&XBoxMaxSizeItem, -1);
}
#endif

INCLUDE_ASM("main/visualeffectsmenu", __18cShellRendererMenu);
#ifdef SKIP_ASM
// The shell renderer's settings have no known names.
extern int D_004A46B8;
extern int D_004A46BC;
extern int D_004A46C0;
extern int D_004A46C4;
extern int D_004A46C8;
extern int D_004A46CC;
extern float D_004A46D0;
extern float D_004A46D4;
extern int D_004A46D8;

cShellRendererMenu::cShellRendererMenu()
    : TitleItem("Shell Renderer Menu"),
      SpaceItem(0x28),
      EnableItem(0, &D_004A46B8, 0, 1, "Enable"),
      ModelTextureIdItem(1, &D_004A46BC, 0, 200, "Model Texture Id"),
      ShellTextureIdItem(2, &D_004A46C0, 0, 200, "Shell Texture Id"),
      NearPlaneItem(3, &D_004A46C4, 1, 10000, "Near Plane"),
      FarPlaneItem(4, &D_004A46C8, 1, 10000, "Far Plane"),
      DistScaleItem(5, &D_004A46CC, 1, 100000, "DistScale"),
      DepthScaleItem(6, &D_004A46D0, 0.00001f, 2.0f, "Depth Scale"),
      DepthBrightnessItem(7, &D_004A46D4, 0.0f, 1.0f, "Depth Brightness"),
      MaxShellsItem(8, &D_004A46D8, 1, 64, "Max Shells")
{
    addItem(&TitleItem, -1);
    addItem(&SpaceItem, -1);
    addItem(&EnableItem, -1);
    addItem(&ModelTextureIdItem, -1);
    addItem(&ShellTextureIdItem, -1);
    addItem(&NearPlaneItem, -1);
    addItem(&FarPlaneItem, -1);
    addItem(&DistScaleItem, -1);
    addItem(&DepthScaleItem, -1);
    addItem(&DepthBrightnessItem, -1);
    addItem(&MaxShellsItem, -1);
}
#endif

INCLUDE_ASM("main/visualeffectsmenu", __15cScreenTintMenu);

INCLUDE_ASM("main/visualeffectsmenu", __11cShadowMenu);
#ifdef SKIP_ASM
cShadowMenu::cShadowMenu()
    : TitleItem("Shadow Menu"),
      SpaceItem(0x28),
      EnableItem(0, &cShadow::m_Enable, 0, 1, "Enable"),
      ShowShadowPolysItem(1, &cShadow::m_ShowShadowPolys, 0, 1, "Show Shadow Polys"),
      ShadowDirXItem(2, &cShadow::m_ShadowDirX, -1.0f, 1.0f, "Shadow Dir X"),
      ShadowDirYItem(3, &cShadow::m_ShadowDirY, -1.0f, 1.0f, "Shadow Dir Y"),
      ShadowDirZItem(4, &cShadow::m_ShadowDirZ, -1.0f, 1.0f, "Shadow Dir Z"),
      LengthItem(5, &cShadow::m_Length, 0.1f, 100000.0f, "Length"),
      IntensityItem(6, &cShadow::m_Intensity, 0.0f, 1.0f, "Intensity"),
      StartUVItem(7, &cShadow::m_StartUV, -64.0f, 64.0f, "Start UV"),
      EndUVItem(8, &cShadow::m_EndUV, -64.0f, 64.0f, "End UV")
{
    addItem(&TitleItem, -1);
    addItem(&SpaceItem, -1);
    addItem(&EnableItem, -1);
    addItem(&ShowShadowPolysItem, -1);
    addItem(&ShadowDirXItem, -1);
    addItem(&ShadowDirYItem, -1);
    addItem(&ShadowDirZItem, -1);
    addItem(&LengthItem, -1);
    addItem(&IntensityItem, -1);
    addItem(&StartUVItem, -1);
    addItem(&EndUVItem, -1);
}
#endif

INCLUDE_ASM("main/visualeffectsmenu", __16cSnowSurfaceMenu);
#ifdef SKIP_ASM
cSnowSurfaceMenu::cSnowSurfaceMenu()
    : TitleItem("Snow Surface Menu"),
      SpaceItem(0x28),
      EnableItem(0, &cSnowSurface::m_Enable, 0, 1, "Enable"),
      EnablePatchReflectItem(1, &cSnowSurface::m_EnablePatchReflect, 0, 1, "Enable Patch Reflect"),
      BaseItem(2, &cSnowSurface::m_Base, 0.0f, 32.0f, "Base"),
      BumpItem(3, &cSnowSurface::m_Bump, 0.0f, 32.0f, "Bump"),
      NoiseItem(4, &cSnowSurface::m_Noise, 0.0f, 32.0f, "Noise"),
      MinColourScaleItem(5, &cSnowSurface::m_MinColourScale, 0.0f, 3.0f, "Min Colour Add"),
      MaxColourScaleItem(6, &cSnowSurface::m_MaxColourScale, 0.0f, 3.0f, "Max Colour Scale")
{
    addItem(&TitleItem, -1);
    addItem(&SpaceItem, -1);
    addItem(&EnableItem, -1);
    addItem(&EnablePatchReflectItem, -1);
    addItem(&BaseItem, -1);
    addItem(&BumpItem, -1);
    addItem(&NoiseItem, -1);
    addItem(&MinColourScaleItem, -1);
    addItem(&MaxColourScaleItem, -1);
}
#endif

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
#ifdef SKIP_ASM
cSnowfallTogglesMenu::cSnowfallTogglesMenu()
    : TitleItem("Snowfall Toggles"),
      SpaceItem(0x28),
      EnableTestItem(0, &cSnowfallToggles::m_EnableTest, 0, 1, "Enable Test Values"),
      TestSnowIntensityItem(1, &cSnowfallToggles::m_TestSnowIntensity, 0.0f, 4.0f, "Test Snowfall Intensity"),
      TestWindIntensityItem(2, &cSnowfallToggles::m_TestWindIntensity, 0.0f, 100.0f, "Test Snowfall Wind"),
      TestFlakeSizeItem(3, &cSnowfallToggles::m_TestFlakeSize, 0.1f, 10.0f, "Test Snowflake Size"),
      TestWindRotationItem(4, &cSnowfallToggles::m_TestWindRotation, 0.0f, 360.0f, "Test Wind Rotation"),
      TestSnowFlurriesItem(5, &cSnowfallToggles::m_TestSnowFlurries, 0.0f, 1.0f, "Test Snow Flurries"),
      SnowGravityMultiplierItem(6, &cSnowfallToggles::m_SnowGravityMultiplier, -2.0f, 5.0f, "Snow Gravity Multiplier"),
      SnowFluffItensityItem(7, &cSnowfallToggles::m_SnowFluffItensity, 0.0f, 1.0f, "Snow Fluff Intensity"),
      SnowFluffWindIntensityItem(8, &cSnowfallToggles::m_SnowFluffWindIntensity, 0.0f, 100.0f, "Snow Fluff Wind Intensity"),
      SnowFlakeColourItem(9, "Snow Flake Colour", &cSnowfallToggles::m_SnowFlakeColour),
      SnowFluffColourItem(10, "Snow Fluff Colour", &cSnowfallToggles::m_SnowFluffColour),
      TestAdditiveItem(11, &cSnowfallToggles::m_TestAdditive, 0, 1, "Test Additive Snowfall")
{
    addItem(&TitleItem, -1);
    addItem(&SpaceItem, -1);
    addItem(&EnableTestItem, -1);
    addItem(&TestSnowIntensityItem, -1);
    addItem(&TestWindIntensityItem, -1);
    addItem(&TestFlakeSizeItem, -1);
    addItem(&TestWindRotationItem, -1);
    addItem(&TestSnowFlurriesItem, -1);
    addItem(&SnowGravityMultiplierItem, -1);
    addItem(&SnowFluffItensityItem, -1);
    addItem(&SnowFluffWindIntensityItem, -1);
    addItem(&SnowFlakeColourItem, -1);
    addItem(&SnowFluffColourItem, -1);
    addItem(&TestAdditiveItem, -1);
}
#endif

INCLUDE_ASM("main/visualeffectsmenu", __18cSplashTogglesMenu);

INCLUDE_ASM("main/visualeffectsmenu", __9cTubeMenu);
#ifdef SKIP_ASM
cTubeMenu::cTubeMenu()
    : TitleItem("Tube Menu"),
      SpaceItem(0x28),
      EnableItem(0, &cTube::m_Enable, 0, 1, "Enable"),
      ScaleWidthItem(1, &cTube::m_ScaleWidth, 0.0f, 1000.0f, "Scale Width"),
      ScaleHeightItem(2, &cTube::m_ScaleHeight, 0.0f, 1000.0f, "Scale Height"),
      RItem(3, &cTube::m_R, 0, 0xFF, "R"),
      GItem(4, &cTube::m_G, 0, 0xFF, "G"),
      BItem(5, &cTube::m_B, 0, 0xFF, "B")
{
    addItem(&TitleItem, -1);
    addItem(&SpaceItem, -1);
    addItem(&EnableItem, -1);
    addItem(&ScaleWidthItem, -1);
    addItem(&ScaleHeightItem, -1);
    addItem(&RItem, -1);
    addItem(&GItem, -1);
    addItem(&BItem, -1);
}
#endif

INCLUDE_ASM("main/visualeffectsmenu", __14cPathArrowMenu);

INCLUDE_ASM("main/visualeffectsmenu", cVisualEffectsMainMenu_cVisualEffectsMainMenu);

INCLUDE_ASM("main/visualeffectsmenu", onGainFocus__22cVisualEffectsMainMenuP8cMenuSys);
#ifdef SKIP_ASM
void cVisualEffectsMainMenu::onGainFocus(cMenuSys* menuSys)
{
    cMenu::onGainFocus(menuSys);
}
#endif

INCLUDE_ASM("main/visualeffectsmenu", onLoseFocus__22cVisualEffectsMainMenu);
#ifdef SKIP_ASM
void cVisualEffectsMainMenu::onLoseFocus()
{
    cMenu::onLoseFocus();
}
#endif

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
#ifdef SKIP_ASM
void cRenderTogglesMenu::onGainFocus(cMenuSys* menuSys)
{
    cMenu::onGainFocus(menuSys);
}
#endif

INCLUDE_ASM("main/visualeffectsmenu", onLoseFocus__18cRenderTogglesMenu);
#ifdef SKIP_ASM
void cRenderTogglesMenu::onLoseFocus()
{
    cMenu::onLoseFocus();
}
#endif

INCLUDE_ASM("main/visualeffectsmenu", onGainFocus__22cVisualEffectsTestMenuP8cMenuSys);
#ifdef SKIP_ASM
void cVisualEffectsTestMenu::onGainFocus(cMenuSys* menuSys)
{
    cMenu::onGainFocus(menuSys);
}
#endif

INCLUDE_ASM("main/visualeffectsmenu", onLoseFocus__22cVisualEffectsTestMenu);
#ifdef SKIP_ASM
void cVisualEffectsTestMenu::onLoseFocus()
{
    cMenu::onLoseFocus();
}
#endif

INCLUDE_ASM("main/visualeffectsmenu", _$_11cPlantsMenu);

INCLUDE_ASM("main/visualeffectsmenu", onGainFocus__11cPlantsMenuP8cMenuSys);
#ifdef SKIP_ASM
void cPlantsMenu::onGainFocus(cMenuSys* menuSys)
{
    cMenu::onGainFocus(menuSys);
}
#endif

INCLUDE_ASM("main/visualeffectsmenu", onLoseFocus__11cPlantsMenu);
#ifdef SKIP_ASM
void cPlantsMenu::onLoseFocus()
{
    cMenu::onLoseFocus();
}
#endif

INCLUDE_ASM("main/visualeffectsmenu", onGainFocus__14cLightGlowMenuP8cMenuSys);
#ifdef SKIP_ASM
void cLightGlowMenu::onGainFocus(cMenuSys* menuSys)
{
    cMenu::onGainFocus(menuSys);
}
#endif

INCLUDE_ASM("main/visualeffectsmenu", onLoseFocus__14cLightGlowMenu);
#ifdef SKIP_ASM
void cLightGlowMenu::onLoseFocus()
{
    cMenu::onLoseFocus();
}
#endif

INCLUDE_ASM("main/visualeffectsmenu", onGainFocus__13cDepthFogMenuP8cMenuSys);
#ifdef SKIP_ASM
void cDepthFogMenu::onGainFocus(cMenuSys* menuSys)
{
    cMenu::onGainFocus(menuSys);
}
#endif

INCLUDE_ASM("main/visualeffectsmenu", onLoseFocus__13cDepthFogMenu);
#ifdef SKIP_ASM
void cDepthFogMenu::onLoseFocus()
{
    cMenu::onLoseFocus();
}
#endif

INCLUDE_ASM("main/visualeffectsmenu", _$_14cHeightFogMenu);

INCLUDE_ASM("main/visualeffectsmenu", onGainFocus__14cHeightFogMenuP8cMenuSys);
#ifdef SKIP_ASM
void cHeightFogMenu::onGainFocus(cMenuSys* menuSys)
{
    cMenu::onGainFocus(menuSys);
}
#endif

INCLUDE_ASM("main/visualeffectsmenu", onLoseFocus__14cHeightFogMenu);
#ifdef SKIP_ASM
void cHeightFogMenu::onLoseFocus()
{
    cMenu::onLoseFocus();
}
#endif

INCLUDE_ASM("main/visualeffectsmenu", _$_17cDetailSystemMenu);

INCLUDE_ASM("main/visualeffectsmenu", onGainFocus__17cDetailSystemMenuP8cMenuSys);
#ifdef SKIP_ASM
void cDetailSystemMenu::onGainFocus(cMenuSys* menuSys)
{
    cMenu::onGainFocus(menuSys);
}
#endif

INCLUDE_ASM("main/visualeffectsmenu", onLoseFocus__17cDetailSystemMenu);
#ifdef SKIP_ASM
void cDetailSystemMenu::onLoseFocus()
{
    cMenu::onLoseFocus();
}
#endif

INCLUDE_ASM("main/visualeffectsmenu", _$_18cShellRendererMenu);

INCLUDE_ASM("main/visualeffectsmenu", onGainFocus__18cShellRendererMenuP8cMenuSys);
#ifdef SKIP_ASM
void cShellRendererMenu::onGainFocus(cMenuSys* menuSys)
{
    cMenu::onGainFocus(menuSys);
}
#endif

INCLUDE_ASM("main/visualeffectsmenu", onLoseFocus__18cShellRendererMenu);
#ifdef SKIP_ASM
void cShellRendererMenu::onLoseFocus()
{
    cMenu::onLoseFocus();
}
#endif

INCLUDE_ASM("main/visualeffectsmenu", onGainFocus__15cScreenTintMenuP8cMenuSys);
#ifdef SKIP_ASM
void cScreenTintMenu::onGainFocus(cMenuSys* menuSys)
{
    cMenu::onGainFocus(menuSys);
}
#endif

INCLUDE_ASM("main/visualeffectsmenu", onLoseFocus__15cScreenTintMenu);
#ifdef SKIP_ASM
void cScreenTintMenu::onLoseFocus()
{
    cMenu::onLoseFocus();
}
#endif

INCLUDE_ASM("main/visualeffectsmenu", _$_11cShadowMenu);

INCLUDE_ASM("main/visualeffectsmenu", onGainFocus__11cShadowMenuP8cMenuSys);
#ifdef SKIP_ASM
void cShadowMenu::onGainFocus(cMenuSys* menuSys)
{
    cMenu::onGainFocus(menuSys);
}
#endif

INCLUDE_ASM("main/visualeffectsmenu", onLoseFocus__11cShadowMenu);
#ifdef SKIP_ASM
void cShadowMenu::onLoseFocus()
{
    cMenu::onLoseFocus();
}
#endif

INCLUDE_ASM("main/visualeffectsmenu", _$_16cSnowSurfaceMenu);

INCLUDE_ASM("main/visualeffectsmenu", onGainFocus__16cSnowSurfaceMenuP8cMenuSys);
#ifdef SKIP_ASM
void cSnowSurfaceMenu::onGainFocus(cMenuSys* menuSys)
{
    cMenu::onGainFocus(menuSys);
}
#endif

INCLUDE_ASM("main/visualeffectsmenu", onLoseFocus__16cSnowSurfaceMenu);
#ifdef SKIP_ASM
void cSnowSurfaceMenu::onLoseFocus()
{
    cMenu::onLoseFocus();
}
#endif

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
#ifdef SKIP_ASM
void cFlagsMenu::onGainFocus(cMenuSys* menuSys)
{
    cMenu::onGainFocus(menuSys);
}
#endif

INCLUDE_ASM("main/visualeffectsmenu", onLoseFocus__10cFlagsMenu);
#ifdef SKIP_ASM
void cFlagsMenu::onLoseFocus()
{
    cMenu::onLoseFocus();
}
#endif

INCLUDE_ASM("main/visualeffectsmenu", onGainFocus__21cPowerUpFXTogglesMenuP8cMenuSys);
#ifdef SKIP_ASM
void cPowerUpFXTogglesMenu::onGainFocus(cMenuSys* menuSys)
{
    cMenu::onGainFocus(menuSys);
}
#endif

INCLUDE_ASM("main/visualeffectsmenu", onLoseFocus__21cPowerUpFXTogglesMenu);
#ifdef SKIP_ASM
void cPowerUpFXTogglesMenu::onLoseFocus()
{
    cMenu::onLoseFocus();
}
#endif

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
#ifdef SKIP_ASM
void cSplashTogglesMenu::onGainFocus(cMenuSys* menuSys)
{
    cMenu::onGainFocus(menuSys);
}
#endif

INCLUDE_ASM("main/visualeffectsmenu", onLoseFocus__18cSplashTogglesMenu);
#ifdef SKIP_ASM
void cSplashTogglesMenu::onLoseFocus()
{
    cMenu::onLoseFocus();
}
#endif

INCLUDE_ASM("main/visualeffectsmenu", _$_9cTubeMenu);

INCLUDE_ASM("main/visualeffectsmenu", onGainFocus__9cTubeMenuP8cMenuSys);
#ifdef SKIP_ASM
void cTubeMenu::onGainFocus(cMenuSys* menuSys)
{
    cMenu::onGainFocus(menuSys);
}
#endif

INCLUDE_ASM("main/visualeffectsmenu", onLoseFocus__9cTubeMenu);
#ifdef SKIP_ASM
void cTubeMenu::onLoseFocus()
{
    cMenu::onLoseFocus();
}
#endif

INCLUDE_ASM("main/visualeffectsmenu", onGainFocus__14cPathArrowMenuP8cMenuSys);
#ifdef SKIP_ASM
void cPathArrowMenu::onGainFocus(cMenuSys* menuSys)
{
    cMenu::onGainFocus(menuSys);
}
#endif

INCLUDE_ASM("main/visualeffectsmenu", onLoseFocus__14cPathArrowMenu);
#ifdef SKIP_ASM
void cPathArrowMenu::onLoseFocus()
{
    cMenu::onLoseFocus();
}
#endif

INCLUDE_ASM("main/visualeffectsmenu", func_002501A8);

INCLUDE_ASM("main/visualeffectsmenu", func_002501C8);
