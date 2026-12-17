#include "common.h"
#include "render/visualeffectstest.h"
#include "main/visualeffectsmenu.h"
#include "render/shellrenderer.h"
#include "object/flagnode.h"
#include "render/heightfog.h"
#include "render/tube.h"
#include "render/snowsurface.h"
#include "render/shadow.h"
#include "render/detailsystem.h"
#include "render/depthfog.h"
#include "render/snowfalltoggles.h"
#include "render/plants.h"
#include "render/rendertoggles.h"
#include "render/screentint.h"
#include "visualfx/lightglow.h"
#include "visualfx/boardtrailfx.h"
#include "render/powerupfxtoggles.h"
#include "visualfx/splashfx.h"
#include "visualfx/avalanche.h"
#include "confman/cfm_sav.h"
#include "worldpainter/worldpainterquery.h"

#ifndef SKIP_ASM
// This unit's .sdata string literals, for its functions linked from asm.
char D_004A2CD0[] = "PROG2 x";
char D_004A2CD8[] = "PROG2 y";
char D_004A2CE0[] = "PROG2 z";
char D_004A2CE8[] = "PROG2 w";
char D_004A2CF0[] = "Size X";
char D_004A2CF8[] = "Size Y";
char D_004A2D00[] = "Scale X";
char D_004A2D08[] = "Scale Y";
char D_004A2D10[] = "Alpha";
char D_004A2D18[] = "Red";
char D_004A2D20[] = "Green";
char D_004A2D28[] = "Blue";
char D_004A2D30[] = "Enable";
char D_004A2D38[] = "Size";
char D_004A2D40[] = "Cutoff";
char D_004A2D48[] = "Density";
char D_004A2D50[] = "Colour";
char D_004A2D58[] = "XN Lerp";
char D_004A2D60[] = "Length";
char D_004A2D68[] = "End UV";
char D_004A2D70[] = "Base";
char D_004A2D78[] = "Bump";
char D_004A2D80[] = "Noise";
char D_004A2D88[] = "Base U";
char D_004A2D90[] = "Inner U";
char D_004A2D98[] = "Outer U";
char D_004A2DA0[] = "Render";
char D_004A2DA8[] = "R";
char D_004A2DB0[] = "G";
char D_004A2DB8[] = "B";
char D_004A2DC0[] = "Height";
char D_004A2DC8[] = "A";
char D_004A2DD0[] = "Path Id";
char D_004A2DD8[] = "Plants";
char D_004A2DE0[] = "Shadow";
char D_004A2DE8[] = "Flags";
#endif

INCLUDE_ASM("main/visualeffectsmenu", __18cRenderTogglesMenu);
#ifdef SKIP_ASM
cRenderTogglesMenu::cRenderTogglesMenu()
    : TitleItem("Render Toggles Menu"),
      SpaceItem(40),
      AIUpdatesPerRenderItem(ID_AIUpdatesPerRender, &cRenderToggles::m_AIUpdatesPerRender, 0, 60, "AI Frames per Render Frame"),
      DisplayRenderStatsItem(ID_DisplayRenderStats, &cRenderToggles::m_DisplayRenderStats, 0, 1, "Display Render Stats"),
      ResetStatsItem(ID_ResetStats, &cRenderToggles::m_ResetStats, 0, 1, "Reset Stats"),
      UseSmallTexture0Item(ID_UseSmallTexture0, &cRenderToggles::m_UseSmallTexture0, 0, 1, "Use Small Texture 0"),
      UseSmallTexture1Item(ID_UseSmallTexture1, &cRenderToggles::m_UseSmallTexture1, 0, 1, "Use Small Texture 1"),
      DisablePatchesItem(ID_DisablePatches, &cRenderToggles::m_DisablePatches, 0, 1, "Disable Patches"),
      DisablePatchReflectionItem(ID_DisablePatchReflection, &cRenderToggles::m_DisablePatchReflection, 0, 1, "Disable Patch Reflection"),
      DisablePatchShadowItem(ID_DisablePatchShadow, &cRenderToggles::m_DisablePatchShadow, 0, 1, "Disable Patch Shadows"),
      DisableSparklesItem(ID_DisableSparkles, &cRenderToggles::m_DisableSparkles, 0, 1, "Disable Sparkles"),
      DisableLineStripsItem(ID_DisableLineStrips, &cRenderToggles::m_DisableLineStrips, 0, 1, "Disable Line Strips"),
      DisableTriStripsItem(ID_DisableTriStrips, &cRenderToggles::m_DisableTriStrips, 0, 3, "Disable Tri Strips"),
      DisableTransformStripsItem(ID_DisableTransformStrips, &cRenderToggles::m_DisableTransformStrips, 0, 1, "Disable Transform Strips"),
      DisableMeshesItem(ID_DisableMeshes, &cRenderToggles::m_DisableMeshes, 0, 1, "Disable Meshes"),
      DisableMeshReflectionItem(ID_DisableMeshReflection, &cRenderToggles::m_DisableMeshReflection, 0, 1, "Disable Mesh Reflection"),
      DisableStaticEmittersItem(ID_DisableStaticEmitters, &cRenderToggles::m_DisableStaticEmitters, 0, 1, "Disable Static Emitters"),
      DisableDynamicEmittersItem(ID_DisableDynamicEmitters, &cRenderToggles::m_DisableDynamicEmitters, 0, 1, "Disable Dynamic Emitters"),
      DisableDynamicColourEmittersItem(ID_DisableDynamicColourEmitters, &cRenderToggles::m_DisableDynamicColourEmitters, 0, 1, "Disable Dynamic Colour Emitters"),
      DisableSpritesItem(ID_DisableSprites, &cRenderToggles::m_DisableSprites, 0, 1, "Disable Sprites"),
      Disable3DSpritesItem(ID_Disable3DSprites, &cRenderToggles::m_Disable3DSprites, 0, 1, "Disable 3D Sprites"),
      DisableTextureRectsItem(ID_DisableTextureRects, &cRenderToggles::m_DisableTextureRects, 0, 1, "Disable Texture Rects"),
      DisablePlayerStripsItem(ID_DisablePlayerStrips, &cRenderToggles::m_DisablePlayerStrips, 0, 1, "Disable Player Strips"),
      DisableShadowsItem(ID_DisableShadows, &cRenderToggles::m_DisableShadows, 0, 1, "Disable Shadows"),
      DisableBoardTrailItem(ID_DisableBoardTrail, &cRenderToggles::m_DisableBoardTrail, 0, 1, "Disable Board Trail"),
      DisableAIBoardTrailItem(ID_DisableAIBoardTrail, &cRenderToggles::m_DisableAIBoardTrail, 0, 1, "Disable AI Board Trail"),
      DisableVisibilityRectsItem(ID_DisableVisibilityRects, &cRenderToggles::m_DisableVisibilityRects, 0, 1, "Disable Visibility Rects"),
      DisableSnowFallItem(ID_DisableSnowFall, &cRenderToggles::m_DisableSnowFall, 0, 1, "Disable Snowfall"),
      DisableBoardWakeItem(ID_DisableBoardWake, &cRenderToggles::m_DisableBoardWake, 0, 1, "Disable Board Wake"),
      DisableSkyBoxItem(ID_DisableSkyBox, &cRenderToggles::m_DisableSkyBox, 0, 1, "Disable Sky Box"),
      DisableCharacterSpecularItem(ID_DisableCharacterSpecular, &cRenderToggles::m_DisableCharacterSpecular, 0, 1, "Disable Character Specular"),
      DisableAIVisualFXItem(ID_DisableAIVisualFX, &cRenderToggles::m_DisableAIVisualFX, 0, 1, "Disable AI Visual FX"),
      DisableBoundingBoxesItem(ID_DisableBoundingBoxes, &cRenderToggles::m_DisableBoundingBoxes, 0, 1, "Disable Bounding Boxes"),
      UseReflectionVectorItem(ID_UseReflectionVector, &cRenderToggles::m_UseReflectionVector, 0, 1, "Use Reflection Vector for Sphere Map"),
      DisableHUDItem(ID_DisableHUD, &cRenderToggles::m_DisableHUD, 0, 1, "Disable HUD elements"),
      TestTunnelItem(ID_TestTunnel, &cRenderToggles::m_TestTunnel, 0, 1, "Test Tunnel"),
      ParticleSizeScaleItem(ID_ParticleSizeScale, &cRenderToggles::m_ParticleSizeScale, 1.0f, 2000.0f, "Particle Size Scale"),
      TestSurfaceTypesItem(ID_TestSurfaceTypes, &cRenderToggles::m_TestSurfaceTypes, 0, 1, "Test Surface Types"),
      SoftwareDynamicParticleSystemsItem(ID_SoftwareDynamicParticleSystems, &cRenderToggles::m_SoftwareDynamicParticleSystems, 0, 1, "Software Based Dynamic Systems"),
      TempIntItem(ID_TempInt, &cRenderToggles::m_TempInt, 0, 20, "Temp Int"),
      Prog2xItem(ID_Prog2x, &cRenderToggles::m_Prog2x, -10.0f, 10.0f, "PROG2 x"),
      Prog2yItem(ID_Prog2y, &cRenderToggles::m_Prog2y, -10.0f, 10.0f, "PROG2 y"),
      Prog2zItem(ID_Prog2z, &cRenderToggles::m_Prog2z, -10.0f, 10.0f, "PROG2 z"),
      Prog2wItem(ID_Prog2w, &cRenderToggles::m_Prog2w, -10.0f, 10.0f, "PROG2 w"),
      DebugInfoItem(ID_DebugInfo, &cRenderToggles::m_DebugInfo, 0, 1, "Enable Build Info"),
      DebugNISMemInfoItem(ID_DebugNISMemInfo, &cRenderToggles::m_DebugNISMemInfo, 0, 1, "Enable NIS Mem Usage Info"),
      DebugGameModeInfoItem(ID_DebugGameModeInfo, &cRenderToggles::m_DebugGameModeInfo, 0, 1, "Enable Gameflow Info"),
      ProfileIndividualFXItem(ID_ProfileIndividualFX, &cRenderToggles::m_ProfileIndividualFX, 0, 1, "Profile Individual Effects"),
      ShowSurfaceTypesItem(ID_ShowSurfaceTypes, &cRenderToggles::m_ShowSurfaceTypes, 0, 1, "Show Surface Types")
{
    addItem(&TitleItem, -1);
    addItem(&SpaceItem, -1);
    addItem(&AIUpdatesPerRenderItem, -1);
    addItem(&DisplayRenderStatsItem, -1);
    addItem(&ResetStatsItem, -1);
    addItem(&UseSmallTexture0Item, -1);
    addItem(&UseSmallTexture1Item, -1);
    addItem(&DisablePatchesItem, -1);
    addItem(&DisablePatchReflectionItem, -1);
    addItem(&DisablePatchShadowItem, -1);
    addItem(&DisableSparklesItem, -1);
    addItem(&DisableLineStripsItem, -1);
    addItem(&DisableTriStripsItem, -1);
    addItem(&DisableTransformStripsItem, -1);
    addItem(&DisableMeshesItem, -1);
    addItem(&DisableMeshReflectionItem, -1);
    addItem(&DisableStaticEmittersItem, -1);
    addItem(&DisableDynamicEmittersItem, -1);
    addItem(&DisableDynamicColourEmittersItem, -1);
    addItem(&DisableSpritesItem, -1);
    addItem(&Disable3DSpritesItem, -1);
    addItem(&DisableTextureRectsItem, -1);
    addItem(&DisablePlayerStripsItem, -1);
    addItem(&DisableShadowsItem, -1);
    addItem(&DisableBoardTrailItem, -1);
    addItem(&DisableAIBoardTrailItem, -1);
    addItem(&DisableVisibilityRectsItem, -1);
    addItem(&DisableSnowFallItem, -1);
    addItem(&DisableBoardWakeItem, -1);
    addItem(&DisableSkyBoxItem, -1);
    addItem(&DisableCharacterSpecularItem, -1);
    addItem(&DisableAIVisualFXItem, -1);
    addItem(&DisableBoundingBoxesItem, -1);
    addItem(&UseReflectionVectorItem, -1);
    addItem(&DisableHUDItem, -1);
    addItem(&TestTunnelItem, -1);
    addItem(&ParticleSizeScaleItem, -1);
    addItem(&TestSurfaceTypesItem, -1);
    addItem(&SoftwareDynamicParticleSystemsItem, -1);
    addItem(&TempIntItem, -1);
    addItem(&Prog2xItem, -1);
    addItem(&Prog2yItem, -1);
    addItem(&Prog2zItem, -1);
    addItem(&Prog2wItem, -1);
    addItem(&DebugInfoItem, -1);
    addItem(&DebugNISMemInfoItem, -1);
    addItem(&DebugGameModeInfoItem, -1);
    addItem(&ProfileIndividualFXItem, -1);
    addItem(&ShowSurfaceTypesItem, -1);
}
#endif

INCLUDE_ASM("main/visualeffectsmenu", __22cVisualEffectsTestMenu);
#ifdef SKIP_ASM
cVisualEffectsTestMenu::cVisualEffectsTestMenu()
    : TitleItem("Visual Effects Test Menu"),
      SpaceItem(40),
      HUDEnableItem(ID_HUDEnable, &cVisualEffectsTest::m_HUDEnable, 0, 1, "Show All HUD Graphics"),
      ShowCurrentElementItem(ID_ShowCurrentElement, &cVisualEffectsTest::m_ShowCurrentElement, 0, 1, "Show Current Element"),
      HUDPrintItem(ID_HUDPrint, &cVisualEffectsTest::m_HUDPrint, 0, 1, "Output HUD Data"),
      CurrElementItem(ID_CurrElement, &cVisualEffectsTest::m_CurrElement, 0, 1000, "Current Element Id"),
      PositionXItem(ID_PositionX, &cVisualEffectsTest::m_PositionX, -640, 640, "Position X"),
      PositionYItem(ID_PositionY, &cVisualEffectsTest::m_PositionY, -480, 480, "Position Y"),
      SizeXItem(ID_SizeX, &cVisualEffectsTest::m_SizeX, -640, 640, "Size X"),
      SizeYItem(ID_SizeY, &cVisualEffectsTest::m_SizeY, -640, 640, "Size Y"),
      ScaleXItem(ID_ScaleX, &cVisualEffectsTest::m_ScaleX, -1, 1000, "Scale X"),
      ScaleYItem(ID_ScaleY, &cVisualEffectsTest::m_ScaleY, -1, 1000, "Scale Y"),
      AlphaItem(ID_Alpha, &cVisualEffectsTest::m_Alpha, -0xFF, 0xFF, "Alpha"),
      RedItem(ID_Red, &cVisualEffectsTest::m_Red, -0xFF, 0xFF, "Red"),
      GreenItem(ID_Green, &cVisualEffectsTest::m_Green, -0xFF, 0xFF, "Green"),
      BlueItem(ID_Blue, &cVisualEffectsTest::m_Blue, -0xFF, 0xFF, "Blue"),
      LayerOffsetItem(ID_LayerOffset, &cVisualEffectsTest::m_LayerOffset, -16, 16, "Layer Offset"),
      EnableItem(ID_Enable, &cVisualEffectsTest::m_Enable, 0, 1, "World Painter Display Enable"),
      LayerIdItem(ID_LayerId, &cVisualEffectsTest::m_LayerId, 0, 100, "World Painter LayerId")
{
    addItem(&TitleItem, -1);
    addItem(&SpaceItem, -1);
    addItem(&HUDEnableItem, -1);
    addItem(&ShowCurrentElementItem, -1);
    addItem(&HUDPrintItem, -1);
    addItem(&CurrElementItem, -1);
    addItem(&PositionXItem, -1);
    addItem(&PositionYItem, -1);
    addItem(&SizeXItem, -1);
    addItem(&SizeYItem, -1);
    addItem(&ScaleXItem, -1);
    addItem(&ScaleYItem, -1);
    addItem(&AlphaItem, -1);
    addItem(&RedItem, -1);
    addItem(&GreenItem, -1);
    addItem(&BlueItem, -1);
    addItem(&LayerOffsetItem, -1);
    addItem(&EnableItem, -1);
    addItem(&LayerIdItem, -1);
}
#endif

INCLUDE_ASM("main/visualeffectsmenu", __11cPlantsMenu);
#ifdef SKIP_ASM
cPlantsMenu::cPlantsMenu()
    : TitleItem("Plants Menu"),
      SpaceItem(0x28),
      EnableItem(ID_Enable, &cPlants::m_Enable, 0, 2, "Enable"),
      SwayAmplitudeItem(ID_SwayAmplitude, &cPlants::m_SwayAmplitude, 0.0f, 2.0f, "Sway Amplitude"),
      SwayOffsetItem(ID_SwayOffset, &cPlants::m_SwayOffset, -5.0f, 5.0f, "Sway Offset"),
      BranchAmplitudeItem(ID_BranchAmplitude, &cPlants::m_BranchAmplitude, 0.0f, 2.0f, "Branch Amplitude"),
      RotationAmplitudeItem(ID_RotationAmplitude, &cPlants::m_RotationAmplitude, 0.0f, 2.0f, "Rotation Amplitude"),
      PositionScaleItem(ID_PositionScale, &cPlants::m_PositionScale, 0.0f, 1000.0f, "Position Scale"),
      SwayFrequencyItem(ID_SwayFrequency, &cPlants::m_SwayFrequency, 0, 6000, "Sway Frequency (x/600)Hz"),
      RotationFrequencyItem(ID_RotationFrequency, &cPlants::m_RotationFrequency, 0.0f, 6000.0f, "Rotation Frequency"),
      BranchFrequencyItem(ID_BranchFrequency, &cPlants::m_BranchFrequency, 0.0f, 6000.0f, "Branch Frequency (x/600)Hz"),
      BranchFrequency2Item(ID_BranchFrequency2, &cPlants::m_BranchFrequency2, 0.0f, 6000.0f, "Branch Frequency 2 (x/600)Hz"),
      SwayDirectionItem(ID_SwayDirection, &cPlants::m_SwayDirection, 0.0f, 360.0f, "Sway Direction"),
      BranchDirectionItem(ID_BranchDirection, &cPlants::m_BranchDirection, 0.0f, 360.0f, "Branch Direction")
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
#ifdef SKIP_ASM
cLightGlowMenu::cLightGlowMenu()
    : TitleItem("Light Glow Menu"),
      SpaceItem(40),
      EnableItem(ID_Enable, &cLightGlow::m_Enable, 0, 1, "Enable"),
      OverrideWPItem(ID_OverrideWP, &cLightGlow::m_OverrideWP, 0, 1, "Override World Painter"),
      PS2CaptureSizeItem(ID_PS2CaptureSize, &cLightGlow::m_PS2CaptureSize, 4, 8, "PS2 Capture Size (2^x)"),
      PS2MinIntensityItem(ID_PS2MinIntensity, &cLightGlow::m_PS2MinIntensity, 0.0f, 2.0f, "PS2 Minimum Intensity Cutoff"),
      PS2ModIntensityItem(ID_PS2ModIntensity, &cLightGlow::m_PS2ModIntensity, 0.0f, 2.0f, "PS2 Post-Cutoff Scale"),
      PS2CopyIntensityItem(ID_PS2CopyIntensity, &cLightGlow::m_PS2CopyIntensity, 0.0f, 8.0f, "PS2 Copy Intensity"),
      PS2FrameSrcScaleItem(ID_PS2FrameSrcScale, &cLightGlow::m_PS2FrameSrcScale, 0.0f, 2.0f, "PS2 Frame Source Intensity"),
      PS2FrameDstScaleItem(ID_PS2FrameDstScale, &cLightGlow::m_PS2FrameDstScale, 0.0f, 2.0f, "PS2 Frame Blend Intensity"),
      PS2IntensityTex0Item(ID_PS2IntensityTex0, &cLightGlow::m_PS2IntensityTex0, 0.0f, 2.0f, "PS2 Blend Texture 0"),
      PS2IntensityTex1Item(ID_PS2IntensityTex1, &cLightGlow::m_PS2IntensityTex1, 0.0f, 2.0f, "PS2 Blend Texture 1"),
      PS2IntensityTex2Item(ID_PS2IntensityTex2, &cLightGlow::m_PS2IntensityTex2, 0.0f, 2.0f, "PS2 Blend Texture 2"),
      PS2IntensityTex3Item(ID_PS2IntensityTex3, &cLightGlow::m_PS2IntensityTex3, 0.0f, 2.0f, "PS2 Blend Texture 3"),
      PS2JitterTexItem(ID_PS2JitterTex, &cLightGlow::m_PS2JitterTex, 0.0f, 8.0f, "PS2 Texture Jitter"),
      PS2ShowTexturesItem(ID_PS2ShowTextures, &cLightGlow::m_PS2ShowTextures, 0, 1, "PS2 Show Textures"),
      SizeItem(ID_Size, &cLightGlow::m_Size, 0.0f, 64.0f, "Size"),
      CutoffItem(ID_Cutoff, &cLightGlow::m_Cutoff, 0.0f, 1.0f, "Cutoff"),
      ColourPowerItem(ID_ColourPower, &cLightGlow::m_ColourPower, 0.0f, 4.0f, "Colour Power"),
      ColourScaleItem(ID_ColourScale, &cLightGlow::m_ColourScale, 0.0f, 64.0f, "Colour Scale"),
      ColourAmbientItem(ID_ColourAmbient, &cLightGlow::m_ColourAmbient, 0.0f, 16.0f, "Colour Ambient"),
      SizePowerItem(ID_SizePower, &cLightGlow::m_SizePower, 0.0f, 4.0f, "Size Power"),
      SizeScaleItem(ID_SizeScale, &cLightGlow::m_SizeScale, 0.0f, 64.0f, "Size Scale"),
      SizeAmbientItem(ID_SizeAmbient, &cLightGlow::m_SizeAmbient, 0.0f, 64.0f, "Size Ambient"),
      FadeRateItem(ID_FadeRate, &cLightGlow::m_FadeRate, 0.0f, 1.0f, "Fade Rate"),
      ClearAlphaItem(ID_ClearAlpha, &cLightGlow::m_ClearAlpha, 0, 0xFF, "Background Alpha"),
      IntensityRItem(ID_IntensityR, &cLightGlow::m_IntensityR, 0.0f, 1.0f, "Intensity Red"),
      IntensityGItem(ID_IntensityG, &cLightGlow::m_IntensityG, 0.0f, 1.0f, "Intensity Green"),
      IntensityBItem(ID_IntensityB, &cLightGlow::m_IntensityB, 0.0f, 1.0f, "Intensity Blue"),
      IntensityAItem(ID_IntensityA, &cLightGlow::m_IntensityA, 0.0f, 1.0f, "Intensity Alpha"),
      IntensityScaleItem(ID_IntensityScale, &cLightGlow::m_IntensityScale, 0.0f, 1.0f, "Intensity Scale")
{
    addItem(&TitleItem, -1);
    addItem(&SpaceItem, -1);
    addItem(&EnableItem, -1);
    addItem(&OverrideWPItem, -1);
    addItem(&PS2CaptureSizeItem, -1);
    addItem(&PS2MinIntensityItem, -1);
    addItem(&PS2ModIntensityItem, -1);
    addItem(&PS2CopyIntensityItem, -1);
    addItem(&PS2FrameSrcScaleItem, -1);
    addItem(&PS2FrameDstScaleItem, -1);
    addItem(&PS2IntensityTex0Item, -1);
    addItem(&PS2IntensityTex1Item, -1);
    addItem(&PS2IntensityTex2Item, -1);
    addItem(&PS2IntensityTex3Item, -1);
    addItem(&PS2JitterTexItem, -1);
    addItem(&PS2ShowTexturesItem, -1);
    addItem(&SizeItem, -1);
    addItem(&CutoffItem, -1);
    addItem(&ColourPowerItem, -1);
    addItem(&ColourScaleItem, -1);
    addItem(&ColourAmbientItem, -1);
    addItem(&SizePowerItem, -1);
    addItem(&SizeScaleItem, -1);
    addItem(&SizeAmbientItem, -1);
    addItem(&FadeRateItem, -1);
    addItem(&ClearAlphaItem, -1);
    addItem(&IntensityRItem, -1);
    addItem(&IntensityGItem, -1);
    addItem(&IntensityBItem, -1);
    addItem(&IntensityAItem, -1);
    addItem(&IntensityScaleItem, -1);
}
#endif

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
      EnableItem(ID_Enable, &cHeightFog::m_Enable, 0, 1, "Enable"),
      StartHeightItem(ID_StartHeight, &cHeightFog::m_StartHeight, -100000.0f, 100000.0f, "Start Height"),
      ThicknessItem(ID_Thickness, &cHeightFog::m_Thickness, 0.0001f, 10000.0f, "Thickness")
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

cShellRendererMenu::cShellRendererMenu()
    : TitleItem("Shell Renderer Menu"),
      SpaceItem(0x28),
      EnableItem(ID_Enable, &cShellRenderer::m_Enable, 0, 1, "Enable"),
      ModelTextureIdItem(ID_ModelTextureId, &cShellRenderer::m_ModelTextureId, 0, 200, "Model Texture Id"),
      ShellTextureIdItem(ID_ShellTextureId, &cShellRenderer::m_ShellTextureId, 0, 200, "Shell Texture Id"),
      NearPlaneItem(ID_NearPlane, &cShellRenderer::m_NearPlane, 1, 10000, "Near Plane"),
      FarPlaneItem(ID_FarPlane, &cShellRenderer::m_FarPlane, 1, 10000, "Far Plane"),
      DistScaleItem(ID_DistScale, &cShellRenderer::m_DistScale, 1, 100000, "DistScale"),
      DepthScaleItem(ID_DepthScale, &cShellRenderer::m_DepthScale, 0.00001f, 2.0f, "Depth Scale"),
      DepthBrightnessItem(ID_DepthBrightness, &cShellRenderer::m_DepthBrightness, 0.0f, 1.0f, "Depth Brightness"),
      MaxShellsItem(ID_MaxShells, &cShellRenderer::m_MaxShells, 1, 64, "Max Shells")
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
#ifdef SKIP_ASM
cScreenTintMenu::cScreenTintMenu()
    : TitleItem("Screen Tint Menu"),
      SpaceItem(40),
      EnableItem(ID_Enable, &cScreenTint::m_Enable, 0, 1, "Enable"),
      OverrideWPItem(ID_OverrideWP, &cScreenTint::m_OverrideWP, 0, 1, "Override World Painter"),
      DisplayValuesItem(ID_DisplayValues, &cScreenTint::m_DisplayValues, 0, 1, "Display Values"),
      ColourRItem(ID_ColourR, &cScreenTint::m_ColourR, 0.0f, 2.0f, "Tint Red"),
      ColourGItem(ID_ColourG, &cScreenTint::m_ColourG, 0.0f, 2.0f, "Tint Green"),
      ColourBItem(ID_ColourB, &cScreenTint::m_ColourB, 0.0f, 2.0f, "Tint Blue"),
      FillRItem(ID_FillR, &cScreenTint::m_FillR, 0.0f, 1.0f, "Fill Red"),
      FillGItem(ID_FillG, &cScreenTint::m_FillG, 0.0f, 1.0f, "Fill Green"),
      FillBItem(ID_FillB, &cScreenTint::m_FillB, 0.0f, 1.0f, "Fill Blue"),
      XNColourRItem(ID_XNColourR, &cScreenTint::m_XNColourR, 0.0f, 2.0f, "XN Tint Red"),
      XNColourGItem(ID_XNColourG, &cScreenTint::m_XNColourG, 0.0f, 2.0f, "XN Tint Green"),
      XNColourBItem(ID_XNColourB, &cScreenTint::m_XNColourB, 0.0f, 2.0f, "XN Tint Blue"),
      XNLerpItem(ID_XNLerp, &cScreenTint::m_XNLerp, 0.0f, 2.0f, "XN Lerp"),
      LightningEnableItem(ID_LightningEnable, &cScreenTint::m_LightningEnable, 0, 1, "Enable Lightning"),
      FrameIdItem(ID_FrameId, &cScreenTint::m_FrameId, -1, 1000, "Frame Id"),
      LightningChanceItem(ID_LightningChance, &cScreenTint::m_LightningChance, 0.0f, 1.0f, "Lightning Chance"),
      LightningFadeInItem(ID_LightningFadeIn, &cScreenTint::m_LightningFadeIn, 0, 600, "Flash Fade In"),
      LightningFadeOutItem(ID_LightningFadeOut, &cScreenTint::m_LightningFadeOut, 0, 600, "Flash Sustain"),
      LightningFadeIn2Item(ID_LightningFadeIn2, &cScreenTint::m_LightningFadeIn2, 0, 600, "Inverse Duration"),
      LightningFadeIn3Item(ID_LightningFadeIn3, &cScreenTint::m_LightningFadeIn3, 0, 600, "Recover Fade In"),
      LightningScaleItem(ID_LightningScale, &cScreenTint::m_LightningScale, 0.0f, 2.0f, "Flash Scale"),
      LightningScale2Item(ID_LightningScale2, &cScreenTint::m_LightningScale2, 0.0f, 2.0f, "Inverse Scale"),
      LightningScale3Item(ID_LightningScale3, &cScreenTint::m_LightningScale3, 0.0f, 2.0f, "Recover Scale"),
      LightningColourRItem(ID_LightningColourR, &cScreenTint::m_LightningColourR, 0.0f, 2.0f, "Flash Tint Red"),
      LightningColourGItem(ID_LightningColourG, &cScreenTint::m_LightningColourG, 0.0f, 2.0f, "Flash Tint Green"),
      LightningColourBItem(ID_LightningColourB, &cScreenTint::m_LightningColourB, 0.0f, 2.0f, "Flash Tint Blue"),
      LightningColour2RItem(ID_LightningColour2R, &cScreenTint::m_LightningColour2R, 0.0f, 2.0f, "Inverse Tint Red"),
      LightningColour2GItem(ID_LightningColour2G, &cScreenTint::m_LightningColour2G, 0.0f, 2.0f, "Inverse Tint Green"),
      LightningColour2BItem(ID_LightningColour2B, &cScreenTint::m_LightningColour2B, 0.0f, 2.0f, "Inverse Tint Blue"),
      LightningColour3RItem(ID_LightningColour3R, &cScreenTint::m_LightningColour3R, 0.0f, 2.0f, "Recover Tint Red"),
      LightningColour3GItem(ID_LightningColour3G, &cScreenTint::m_LightningColour3G, 0.0f, 2.0f, "Recover Tint Green"),
      LightningColour3BItem(ID_LightningColour3B, &cScreenTint::m_LightningColour3B, 0.0f, 2.0f, "Recover Tint Blue"),
      GammaEnableItem(ID_GammaEnable, &cScreenTint::m_GammaEnable, 0, 1, "Gamma Enable"),
      GammaPowerItem(ID_GammaPower, &cScreenTint::m_GammaPower, 0.0f, 2.0f, "Gamma Power"),
      GammaColourRItem(ID_GammaColourR, &cScreenTint::m_GammaColourR, 0.0f, 2.0f, "Gamma Tint Red"),
      GammaColourGItem(ID_GammaColourG, &cScreenTint::m_GammaColourG, 0.0f, 2.0f, "Gamma Tint Green"),
      GammaColourBItem(ID_GammaColourB, &cScreenTint::m_GammaColourB, 0.0f, 2.0f, "Gamma Tint Blue"),
      GammaFillRItem(ID_GammaFillR, &cScreenTint::m_GammaFillR, 0.0f, 1.0f, "Gamma Fill Red"),
      GammaFillGItem(ID_GammaFillG, &cScreenTint::m_GammaFillG, 0.0f, 1.0f, "Gamma Fill Green"),
      GammaFillBItem(ID_GammaFillB, &cScreenTint::m_GammaFillB, 0.0f, 1.0f, "Gamma Fill Blue")
{
    addItem(&TitleItem, -1);
    addItem(&SpaceItem, -1);
    addItem(&EnableItem, -1);
    addItem(&OverrideWPItem, -1);
    addItem(&DisplayValuesItem, -1);
    addItem(&ColourRItem, -1);
    addItem(&ColourGItem, -1);
    addItem(&ColourBItem, -1);
    addItem(&FillRItem, -1);
    addItem(&FillGItem, -1);
    addItem(&FillBItem, -1);
    addItem(&XNColourRItem, -1);
    addItem(&XNColourGItem, -1);
    addItem(&XNColourBItem, -1);
    addItem(&XNLerpItem, -1);
    addItem(&LightningEnableItem, -1);
    addItem(&FrameIdItem, -1);
    addItem(&LightningChanceItem, -1);
    addItem(&LightningFadeInItem, -1);
    addItem(&LightningFadeOutItem, -1);
    addItem(&LightningFadeIn2Item, -1);
    addItem(&LightningFadeIn3Item, -1);
    addItem(&LightningScaleItem, -1);
    addItem(&LightningScale2Item, -1);
    addItem(&LightningScale3Item, -1);
    addItem(&LightningColourRItem, -1);
    addItem(&LightningColourGItem, -1);
    addItem(&LightningColourBItem, -1);
    addItem(&LightningColour2RItem, -1);
    addItem(&LightningColour2GItem, -1);
    addItem(&LightningColour2BItem, -1);
    addItem(&LightningColour3RItem, -1);
    addItem(&LightningColour3GItem, -1);
    addItem(&LightningColour3BItem, -1);
    addItem(&GammaEnableItem, -1);
    addItem(&GammaPowerItem, -1);
    addItem(&GammaColourRItem, -1);
    addItem(&GammaColourGItem, -1);
    addItem(&GammaColourBItem, -1);
    addItem(&GammaFillRItem, -1);
    addItem(&GammaFillGItem, -1);
    addItem(&GammaFillBItem, -1);
}
#endif

INCLUDE_ASM("main/visualeffectsmenu", __11cShadowMenu);
#ifdef SKIP_ASM
cShadowMenu::cShadowMenu()
    : TitleItem("Shadow Menu"),
      SpaceItem(0x28),
      EnableItem(ID_Enable, &cShadow::m_Enable, 0, 1, "Enable"),
      ShowShadowPolysItem(ID_ShowShadowPolys, &cShadow::m_ShowShadowPolys, 0, 1, "Show Shadow Polys"),
      ShadowDirXItem(ID_ShadowDirX, &cShadow::m_ShadowDirX, -1.0f, 1.0f, "Shadow Dir X"),
      ShadowDirYItem(ID_ShadowDirY, &cShadow::m_ShadowDirY, -1.0f, 1.0f, "Shadow Dir Y"),
      ShadowDirZItem(ID_ShadowDirZ, &cShadow::m_ShadowDirZ, -1.0f, 1.0f, "Shadow Dir Z"),
      LengthItem(ID_Length, &cShadow::m_Length, 0.1f, 100000.0f, "Length"),
      IntensityItem(ID_Intensity, &cShadow::m_Intensity, 0.0f, 1.0f, "Intensity"),
      StartUVItem(ID_StartUV, &cShadow::m_StartUV, -64.0f, 64.0f, "Start UV"),
      EndUVItem(ID_EndUV, &cShadow::m_EndUV, -64.0f, 64.0f, "End UV")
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
      EnableItem(ID_Enable, &cSnowSurface::m_Enable, 0, 1, "Enable"),
      EnablePatchReflectItem(ID_EnablePatchReflect, &cSnowSurface::m_EnablePatchReflect, 0, 1, "Enable Patch Reflect"),
      BaseItem(ID_Base, &cSnowSurface::m_Base, 0.0f, 32.0f, "Base"),
      BumpItem(ID_Bump, &cSnowSurface::m_Bump, 0.0f, 32.0f, "Bump"),
      NoiseItem(ID_Noise, &cSnowSurface::m_Noise, 0.0f, 32.0f, "Noise"),
      MinColourScaleItem(ID_MinColourScale, &cSnowSurface::m_MinColourScale, 0.0f, 3.0f, "Min Colour Add"),
      MaxColourScaleItem(ID_MaxColourScale, &cSnowSurface::m_MaxColourScale, 0.0f, 3.0f, "Max Colour Scale")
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
#ifdef SKIP_ASM
cBoardTrailMenu::cBoardTrailMenu()
    : TitleItem("Board Trail Menu"),
      SpaceItem(40),
      EnableItem(0, &cBoardTrail::m_Enable, 0, 1, "Enable"),
      InnerWidthScaleItem(1, &cBoardTrail::m_InnerWidthScale, -100.0f, 100.0f, "Inner Width Scale"),
      OuterWidthScaleItem(2, &cBoardTrail::m_OuterWidthScale, -1000.0f, 1000.0f, "Outer Width Scale"),
      HeightScaleItem(3, &cBoardTrail::m_HeightScale, -20.0f, 20.0f, "Height Scale"),
      Depth2HeightScaleItem(4, &cBoardTrail::m_Depth2HeightScale, 0.0f, 1.0f, "Depth to Height Scale"),
      PackedDepthScaleItem(5, &cBoardTrail::m_PackedDepthScale, -100.0f, 100.0f, "Packed Depth Scale"),
      LooseDepthScaleItem(6, &cBoardTrail::m_LooseDepthScale, -100.0f, 100.0f, "Loose Depth Scale"),
      PowderDepthScaleItem(7, &cBoardTrail::m_PowderDepthScale, -1000.0f, 1000.0f, "Powder Depth Scale"),
      DeepPowderDepthScaleItem(8, &cBoardTrail::m_DeepPowderDepthScale, -1000.0f, 1000.0f, "Deep Powder Depth Scale"),
      TopBiasFrontItem(9, &cBoardTrail::m_TopBiasFront, -1000.0f, 1000.0f, "Top Bias Front"),
      TopBiasBehindItem(10, &cBoardTrail::m_TopBiasBehind, -1000.0f, 1000.0f, "Top Bias Behind"),
      TopBiasClearItem(11, &cBoardTrail::m_TopBiasClear, -16777215.0f, 16777215.0f, "Top Bias Clear"),
      InnerPositionJitterItem(12, &cBoardTrail::m_InnerPositionJitter, -10.0f, 10.0f, "Inner Position Jitter"),
      BaseUItem(13, &cBoardTrail::m_BaseU, 0.0f, 1.0f, "Base U"),
      InnerUItem(14, &cBoardTrail::m_InnerU, 0.0f, 1.0f, "Inner U"),
      OuterUItem(15, &cBoardTrail::m_OuterU, 0.0f, 1.0f, "Outer U"),
      OuterNormalOffsetItem(16, &cBoardTrail::m_OuterNormalOffset, -10.0f, 10.0f, "Outer Normal Offset"),
      InnerNormalOffsetItem(17, &cBoardTrail::m_InnerNormalOffset, -10.0f, 10.0f, "Inner Normal Offset"),
      BaseNormalOffsetItem(18, &cBoardTrail::m_BaseNormalOffset, -10.0f, 10.0f, "Base Normal Offset"),
      NumFadeSegmentsItem(19, &cBoardTrail::m_NumFadeSegments, 0, 64, "Num Fade Segments"),
      DrawFixupLayerItem(20, &cBoardTrail::m_DrawFixupLayer, 0, 1, "Draw Fixup Layer"),
      UseSliceCapsItem(21, &cBoardTrail::m_UseSliceCaps, 0, 1, "Use Slice Caps")
{
    addItem(&TitleItem, -1);
    addItem(&SpaceItem, -1);
    addItem(&EnableItem, -1);
    addItem(&InnerWidthScaleItem, -1);
    addItem(&OuterWidthScaleItem, -1);
    addItem(&HeightScaleItem, -1);
    addItem(&Depth2HeightScaleItem, -1);
    addItem(&PackedDepthScaleItem, -1);
    addItem(&LooseDepthScaleItem, -1);
    addItem(&PowderDepthScaleItem, -1);
    addItem(&DeepPowderDepthScaleItem, -1);
    addItem(&TopBiasFrontItem, -1);
    addItem(&TopBiasBehindItem, -1);
    addItem(&TopBiasClearItem, -1);
    addItem(&InnerPositionJitterItem, -1);
    addItem(&BaseUItem, -1);
    addItem(&InnerUItem, -1);
    addItem(&OuterUItem, -1);
    addItem(&OuterNormalOffsetItem, -1);
    addItem(&InnerNormalOffsetItem, -1);
    addItem(&BaseNormalOffsetItem, -1);
    addItem(&NumFadeSegmentsItem, -1);
    addItem(&DrawFixupLayerItem, -1);
    addItem(&UseSliceCapsItem, -1);
}
#endif

INCLUDE_ASM("main/visualeffectsmenu", __10cFlagsMenu);
#ifdef SKIP_ASM
cFlagsMenu::cFlagsMenu()
    : TitleItem("Flags Menu"),
      SpaceItem(0x28),
      EnableUpdateItem(ID_EnableUpdate, &cFlags::m_EnableUpdate, 0, 1, "EnableUpdate"),
      EnableRenderItem(ID_EnableRender, &cFlags::m_EnableRender, 0, 1, "EnableRender")
{
    addItem(&TitleItem, -1);
    addItem(&SpaceItem, -1);
    addItem(&EnableUpdateItem, -1);
    addItem(&EnableRenderItem, -1);
}
#endif

INCLUDE_ASM("main/visualeffectsmenu", __21cPowerUpFXTogglesMenu);
#ifdef SKIP_ASM
cPowerUpFXTogglesMenu::cPowerUpFXTogglesMenu()
    : TitleItem("PowerUpFXToggles Menu"),
      SpaceItem(40),
      EnableSpeedBoostStreamersItem(ID_EnableSpeedBoostStreamers, &cPowerUpFXToggles::m_EnableSpeedBoostStreamers, 0, 1, "Enable Speed Boost Streamers"),
      EnableSpeedBoostScreenBlurItem(ID_EnableSpeedBoostScreenBlur, &cPowerUpFXToggles::m_EnableSpeedBoostScreenBlur, 0, 1, "Enable Speed Boost Screen Blur"),
      SpeedBoostScreenBlurMaxPercentItem(ID_SpeedBoostScreenBlurMaxPercent, &cPowerUpFXToggles::m_SpeedBoostScreenBlurMaxPercent, 0.0f, 1.0f, "Max Screen Blur Percent"),
      SpeedBoostScreenBlurIncreaseRateItem(ID_SpeedBoostScreenBlurIncreaseRate, &cPowerUpFXToggles::m_SpeedBoostScreenBlurIncreaseRate, 0.0f, 60.0f, "Screen Blur Transition On Rate"),
      SpeedBoostScreenBlurDecreaseRateItem(ID_SpeedBoostScreenBlurDecreaseRate, &cPowerUpFXToggles::m_SpeedBoostScreenBlurDecreaseRate, 0.0f, 60.0f, "Screen Blur Transition Off Rate"),
      SpeedBoostMinSpeedItem(ID_SpeedBoostMinSpeed, &cPowerUpFXToggles::m_SpeedBoostMinSpeed, 0.0f, 120.0f, "Screen Blur is not active at this speed"),
      SpeedBoostMaxSpeedItem(ID_SpeedBoostMaxSpeed, &cPowerUpFXToggles::m_SpeedBoostMaxSpeed, 0.0f, 120.0f, "Screen Blur is full at this speed"),
      MinSpeedBoostTimeBeforeBlurItem(ID_MinSpeedBoostTimeBeforeBlur, &cPowerUpFXToggles::m_MinSpeedBoostTimeBeforeBlur, 0, 100, "Speed Boost Time before Blur"),
      TestTrickBoostItem(ID_TestTrickBoost, &cPowerUpFXToggles::m_TestTrickBoost, 0, 1, "Test Trick Boost"),
      EnableSpeedBoostFXItem(ID_EnableSpeedBoostFX, &cPowerUpFXToggles::m_EnableSpeedBoostFX, 0, 1, "Enable SpeedBoostFX"),
      UberStateTestItem(ID_UberStateTest, &cPowerUpFXToggles::m_UberStateTest, 0, 1, "Uber State Test"),
      SuperUberStateTestItem(ID_SuperUberStateTest, &cPowerUpFXToggles::m_SuperUberStateTest, 0, 1, "Super Uber State Test"),
      TestSpeedBoostRibbonItem(ID_TestSpeedBoostRibbon, &cPowerUpFXToggles::m_TestSpeedBoostRibbon, 0, 1, "Test Speed Boost Ribbon"),
      TestRedRibbonItem(ID_TestRedRibbon, &cPowerUpFXToggles::m_TestRedRibbon, 0, 1, "Test Red Ribbon"),
      TestOrangeRibbonItem(ID_TestOrangeRibbon, &cPowerUpFXToggles::m_TestOrangeRibbon, 0, 1, "Test Orange Ribbon")
{
    addItem(&TitleItem, -1);
    addItem(&SpaceItem, -1);
    addItem(&EnableSpeedBoostStreamersItem, -1);
    addItem(&EnableSpeedBoostScreenBlurItem, -1);
    addItem(&SpeedBoostScreenBlurMaxPercentItem, -1);
    addItem(&SpeedBoostScreenBlurIncreaseRateItem, -1);
    addItem(&SpeedBoostScreenBlurDecreaseRateItem, -1);
    addItem(&SpeedBoostMinSpeedItem, -1);
    addItem(&SpeedBoostMaxSpeedItem, -1);
    addItem(&MinSpeedBoostTimeBeforeBlurItem, -1);
    addItem(&TestTrickBoostItem, -1);
    addItem(&EnableSpeedBoostFXItem, -1);
    addItem(&UberStateTestItem, -1);
    addItem(&SuperUberStateTestItem, -1);
    addItem(&TestSpeedBoostRibbonItem, -1);
    addItem(&TestRedRibbonItem, -1);
    addItem(&TestOrangeRibbonItem, -1);
}
#endif

INCLUDE_ASM("main/visualeffectsmenu", __20cSnowfallTogglesMenu);
#ifdef SKIP_ASM
cSnowfallTogglesMenu::cSnowfallTogglesMenu()
    : TitleItem("Snowfall Toggles"),
      SpaceItem(0x28),
      EnableTestItem(ID_EnableTest, &cSnowfallToggles::m_EnableTest, 0, 1, "Enable Test Values"),
      TestSnowIntensityItem(ID_TestSnowIntensity, &cSnowfallToggles::m_TestSnowIntensity, 0.0f, 4.0f, "Test Snowfall Intensity"),
      TestWindIntensityItem(ID_TestWindIntensity, &cSnowfallToggles::m_TestWindIntensity, 0.0f, 100.0f, "Test Snowfall Wind"),
      TestFlakeSizeItem(ID_TestFlakeSize, &cSnowfallToggles::m_TestFlakeSize, 0.1f, 10.0f, "Test Snowflake Size"),
      TestWindRotationItem(ID_TestWindRotation, &cSnowfallToggles::m_TestWindRotation, 0.0f, 360.0f, "Test Wind Rotation"),
      TestSnowFlurriesItem(ID_TestSnowFlurries, &cSnowfallToggles::m_TestSnowFlurries, 0.0f, 1.0f, "Test Snow Flurries"),
      SnowGravityMultiplierItem(ID_SnowGravityMultiplier, &cSnowfallToggles::m_SnowGravityMultiplier, -2.0f, 5.0f, "Snow Gravity Multiplier"),
      SnowFluffItensityItem(ID_SnowFluffItensity, &cSnowfallToggles::m_SnowFluffItensity, 0.0f, 1.0f, "Snow Fluff Intensity"),
      SnowFluffWindIntensityItem(ID_SnowFluffWindIntensity, &cSnowfallToggles::m_SnowFluffWindIntensity, 0.0f, 100.0f, "Snow Fluff Wind Intensity"),
      SnowFlakeColourItem(ID_SnowFlakeColour, "Snow Flake Colour", &cSnowfallToggles::m_SnowFlakeColour),
      SnowFluffColourItem(ID_SnowFluffColour, "Snow Fluff Colour", &cSnowfallToggles::m_SnowFluffColour),
      TestAdditiveItem(ID_TestAdditive, &cSnowfallToggles::m_TestAdditive, 0, 1, "Test Additive Snowfall")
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
#ifdef SKIP_ASM
cSplashTogglesMenu::cSplashTogglesMenu()
    : TitleItem("Camera Splash Menu"),
      SpaceItem(40),
      EnableItem(ID_Enable, &cSplashToggles::m_Enable, 0, 1, "Enable"),
      RenderItem(ID_Render, &cSplashToggles::m_Render, 0, 1, "Render"),
      NumDropsItem(ID_NumDrops, &cSplashToggles::m_NumDrops, 1, 30, "Max Drops"),
      NumIceCrystalsItem(ID_NumIceCrystals, &cSplashToggles::m_NumIceCrystals, 1, 30, "Max Crystals"),
      PercentageIceCrystalItem(ID_PercentageIceCrystal, &cSplashToggles::m_PercentageIceCrystal, 0.0f, 1.0f, "Percentage Ice Crystals"),
      PercentageIceCrystalSpawnChanceItem(ID_PercentageIceCrystalSpawnChance, &cSplashToggles::m_PercentageIceCrystalSpawnChance, 0.0f, 1.0f, "Percentage Ice Crystal Spawn"),
      IceCrystalMinGroupingItem(ID_IceCrystalMinGrouping, &cSplashToggles::m_IceCrystalMinGrouping, 1, 10, "Ice Crystal Minimum in Group"),
      IceCrystalMaxGroupingItem(ID_IceCrystalMaxGrouping, &cSplashToggles::m_IceCrystalMaxGrouping, 1, 10, "Ice Crystal Maximum in Group"),
      MaxSpawnPerCrystalItem(ID_MaxSpawnPerCrystal, &cSplashToggles::m_MaxSpawnPerCrystal, 1, 10, "Max Spawn Per Crystal"),
      FarthestImpactDistanceItem(ID_FarthestImpactDistance, &cSplashToggles::m_FarthestImpactDistance, 0.0f, 2000.0f, "Farthest Impact Distance"),
      LowestImpactItensityItem(ID_LowestImpactItensity, &cSplashToggles::m_LowestImpactItensity, 0.0f, 120.0f, "Lowest Impact Intensity"),
      MinimumSnowfallForImpactsItem(ID_MinimumSnowfallForImpacts, &cSplashToggles::m_MinimumSnowfallForImpacts, 0.0f, 10.0f, "Lowest Snowfall For Impacts"),
      ImpactMultiplierItem(ID_ImpactMultiplier, &cSplashToggles::m_ImpactMultiplier, 0.0f, 10.0f, "Impact Multiplier"),
      LowestSnowfallAmountItem(ID_LowestSnowfallAmount, &cSplashToggles::m_LowestSnowfallAmount, 0.0f, 10.0f, "Lowest Snowfall Amount"),
      SnowfallMultiplierItem(ID_SnowfallMultiplier, &cSplashToggles::m_SnowfallMultiplier, 0.0f, 10.0f, "Snowfall Multiplier"),
      MinVelocityForPushoffItem(ID_MinVelocityForPushoff, &cSplashToggles::m_MinVelocityForPushoff, 0.0f, 10.0f, "Min Velocity For Pushoff"),
      DropMinLifeSpanItem(ID_DropMinLifeSpan, &cSplashToggles::m_DropMinLifeSpan, 0.0f, 100.0f, "Drop Min Life Span"),
      DropMaxLifeSpanItem(ID_DropMaxLifeSpan, &cSplashToggles::m_DropMaxLifeSpan, 0.0f, 100.0f, "Drop Max Life Span"),
      DropMinSizeItem(ID_DropMinSize, &cSplashToggles::m_DropMinSize, 0.0f, 40.0f, "Drop Min Size"),
      DropMaxSizeItem(ID_DropMaxSize, &cSplashToggles::m_DropMaxSize, 0.0f, 40.0f, "Drop Max Size"),
      DropMaxWidthHeightDifferenceItem(ID_DropMaxWidthHeightDifference, &cSplashToggles::m_DropMaxWidthHeightDifference, 0.0f, 10.0f, "Drop Max Width Height Difference"),
      DropMinVelocityJiggleXItem(ID_DropMinVelocityJiggleX, &cSplashToggles::m_DropMinVelocityJiggleX, -10.0f, 10.0f, "Drop Min Velocity Jiggle X"),
      DropMaxVelocityJiggleXItem(ID_DropMaxVelocityJiggleX, &cSplashToggles::m_DropMaxVelocityJiggleX, -10.0f, 10.0f, "Drop Max Velocity Jiggle X"),
      DropMinVelocityJiggleYItem(ID_DropMinVelocityJiggleY, &cSplashToggles::m_DropMinVelocityJiggleY, -10.0f, 10.0f, "Drop Min Velocity Jiggle Y"),
      DropMaxVelocityJiggleYItem(ID_DropMaxVelocityJiggleY, &cSplashToggles::m_DropMaxVelocityJiggleY, -10.0f, 10.0f, "Drop Max Velocity Jiggle Y"),
      DropMinSizeGrowthItem(ID_DropMinSizeGrowth, &cSplashToggles::m_DropMinSizeGrowth, -10.0f, 10.0f, "Drop Min Size Growth"),
      DropMaxSizeGrowthItem(ID_DropMaxSizeGrowth, &cSplashToggles::m_DropMaxSizeGrowth, -10.0f, 10.0f, "Drop Max Size Growth"),
      DropMinPushOffSpeedItem(ID_DropMinPushOffSpeed, &cSplashToggles::m_DropMinPushOffSpeed, 0.0f, 10.0f, "Drop Min Push Off Speed"),
      DropMaxPushOffSpeedItem(ID_DropMaxPushOffSpeed, &cSplashToggles::m_DropMaxPushOffSpeed, 0.0f, 10.0f, "Drop Max Push Off Speed"),
      DropMaxVelocityItem(ID_DropMaxVelocity, &cSplashToggles::m_DropMaxVelocity, 0.0f, 100.0f, "Drop Maximum Velocity"),
      DropMinVelocityUsageItem(ID_DropMinVelocityUsage, &cSplashToggles::m_DropMinVelocityUsage, 0.0f, 10.0f, "Drop Min Velocity Usage"),
      DropMaxVelocityUsageItem(ID_DropMaxVelocityUsage, &cSplashToggles::m_DropMaxVelocityUsage, 0.0f, 10.0f, "Drop Max Velocity Usage"),
      DropMaxRotationChangeItem(ID_DropMaxRotationChange, &cSplashToggles::m_DropMaxRotationChange, 0.0f, 720.0f, "Crystal Max Rotation Overall Change"),
      DropTintMinItem(ID_DropTintMin, "Drop Tint Min", &cSplashToggles::m_DropTintMin),
      DropTintMaxItem(ID_DropTintMax, "Drop Tint Max", &cSplashToggles::m_DropTintMax),
      CrystalGroupSpacingXItem(ID_CrystalGroupSpacingX, &cSplashToggles::m_CrystalGroupSpacingX, 0.0f, 100.0f, "Crystal Group Spacing X"),
      CrystalGroupSpacingYItem(ID_CrystalGroupSpacingY, &cSplashToggles::m_CrystalGroupSpacingY, 0.0f, 100.0f, "Crystal Group Spacing Y"),
      CrystalMinLifeSpanItem(ID_CrystalMinLifeSpan, &cSplashToggles::m_CrystalMinLifeSpan, 0.0f, 100.0f, "Crystal Min Life Span"),
      CrystalMaxLifeSpanItem(ID_CrystalMaxLifeSpan, &cSplashToggles::m_CrystalMaxLifeSpan, 0.0f, 100.0f, "Crystal Max Life Span"),
      CrystalMinSizeItem(ID_CrystalMinSize, &cSplashToggles::m_CrystalMinSize, 0.0f, 40.0f, "Crystal Min Size"),
      CrystalMaxSizeItem(ID_CrystalMaxSize, &cSplashToggles::m_CrystalMaxSize, 0.0f, 40.0f, "Crystal Max Size"),
      CrystalMaxWidthHeightDifferenceItem(ID_CrystalMaxWidthHeightDifference, &cSplashToggles::m_CrystalMaxWidthHeightDifference, 0.0f, 10.0f, "Crystal Max Width Height Difference"),
      CrystalMinVelocityJiggleXItem(ID_CrystalMinVelocityJiggleX, &cSplashToggles::m_CrystalMinVelocityJiggleX, -10.0f, 10.0f, "Crystal Min Velocity Jiggle X"),
      CrystalMaxVelocityJiggleXItem(ID_CrystalMaxVelocityJiggleX, &cSplashToggles::m_CrystalMaxVelocityJiggleX, -10.0f, 10.0f, "Crystal Max Velocity Jiggle X"),
      CrystalMinVelocityJiggleYItem(ID_CrystalMinVelocityJiggleY, &cSplashToggles::m_CrystalMinVelocityJiggleY, -10.0f, 10.0f, "Crystal Min Velocity Jiggle Y"),
      CrystalMaxVelocityJiggleYItem(ID_CrystalMaxVelocityJiggleY, &cSplashToggles::m_CrystalMaxVelocityJiggleY, -10.0f, 10.0f, "Crystal Max Velocity Jiggle Y"),
      CrystalMinJiggleTimeItem(ID_CrystalMinJiggleTime, &cSplashToggles::m_CrystalMinJiggleTime, 0.0f, 10.0f, "Crsytal Min Time In One Jiggle Direction"),
      CrystalMaxJiggleTimeItem(ID_CrystalMaxJiggleTime, &cSplashToggles::m_CrystalMaxJiggleTime, 0.0f, 10.0f, "Crsytal Max Time In One Jiggle Direction"),
      CrystalMinSizeGrowthItem(ID_CrystalMinSizeGrowth, &cSplashToggles::m_CrystalMinSizeGrowth, -10.0f, 10.0f, "Crystal Min Size Growth"),
      CrystalMaxSizeGrowthItem(ID_CrystalMaxSizeGrowth, &cSplashToggles::m_CrystalMaxSizeGrowth, -10.0f, 10.0f, "Crystal Max Size Growth"),
      CrystalMinPushOffSpeedItem(ID_CrystalMinPushOffSpeed, &cSplashToggles::m_CrystalMinPushOffSpeed, 0.0f, 10.0f, "Crystal Min Push Off Speed"),
      CrystalMaxPushOffSpeedItem(ID_CrystalMaxPushOffSpeed, &cSplashToggles::m_CrystalMaxPushOffSpeed, 0.0f, 10.0f, "Crystal Max Push Off Speed"),
      CrystalMaxVelocityItem(ID_CrystalMaxVelocity, &cSplashToggles::m_CrystalMaxVelocity, 0.0f, 100.0f, "Crystal Maximum Velocity"),
      CrystalMaxRotationChangeItem(ID_CrystalMaxRotationChange, &cSplashToggles::m_CrystalMaxRotationChange, 0.0f, 720.0f, "Crystal Max Rotation Overall Change"),
      CrystalTintMinItem(ID_CrystalTintMin, "Crystal Tint Min", &cSplashToggles::m_CrystalTintMin),
      CrystalTintMaxItem(ID_CrystalTintMax, "Crystal Tint Max", &cSplashToggles::m_CrystalTintMax)
{
    addItem(&TitleItem, -1);
    addItem(&SpaceItem, -1);
    addItem(&EnableItem, -1);
    addItem(&RenderItem, -1);
    addItem(&NumDropsItem, -1);
    addItem(&NumIceCrystalsItem, -1);
    addItem(&PercentageIceCrystalItem, -1);
    addItem(&PercentageIceCrystalSpawnChanceItem, -1);
    addItem(&IceCrystalMinGroupingItem, -1);
    addItem(&IceCrystalMaxGroupingItem, -1);
    addItem(&MaxSpawnPerCrystalItem, -1);
    addItem(&FarthestImpactDistanceItem, -1);
    addItem(&LowestImpactItensityItem, -1);
    addItem(&MinimumSnowfallForImpactsItem, -1);
    addItem(&ImpactMultiplierItem, -1);
    addItem(&LowestSnowfallAmountItem, -1);
    addItem(&SnowfallMultiplierItem, -1);
    addItem(&MinVelocityForPushoffItem, -1);
    addItem(&DropMinLifeSpanItem, -1);
    addItem(&DropMaxLifeSpanItem, -1);
    addItem(&DropMinSizeItem, -1);
    addItem(&DropMaxSizeItem, -1);
    addItem(&DropMaxWidthHeightDifferenceItem, -1);
    addItem(&DropMinVelocityJiggleXItem, -1);
    addItem(&DropMaxVelocityJiggleXItem, -1);
    addItem(&DropMinVelocityJiggleYItem, -1);
    addItem(&DropMaxVelocityJiggleYItem, -1);
    addItem(&DropMinSizeGrowthItem, -1);
    addItem(&DropMaxSizeGrowthItem, -1);
    addItem(&DropMinPushOffSpeedItem, -1);
    addItem(&DropMaxPushOffSpeedItem, -1);
    addItem(&DropMaxVelocityItem, -1);
    addItem(&DropMinVelocityUsageItem, -1);
    addItem(&DropMaxVelocityUsageItem, -1);
    addItem(&DropMaxRotationChangeItem, -1);
    addItem(&DropTintMinItem, -1);
    addItem(&DropTintMaxItem, -1);
    addItem(&CrystalGroupSpacingXItem, -1);
    addItem(&CrystalGroupSpacingYItem, -1);
    addItem(&CrystalMinLifeSpanItem, -1);
    addItem(&CrystalMaxLifeSpanItem, -1);
    addItem(&CrystalMinSizeItem, -1);
    addItem(&CrystalMaxSizeItem, -1);
    addItem(&CrystalMaxWidthHeightDifferenceItem, -1);
    addItem(&CrystalMinVelocityJiggleXItem, -1);
    addItem(&CrystalMaxVelocityJiggleXItem, -1);
    addItem(&CrystalMinVelocityJiggleYItem, -1);
    addItem(&CrystalMaxVelocityJiggleYItem, -1);
    addItem(&CrystalMinJiggleTimeItem, -1);
    addItem(&CrystalMaxJiggleTimeItem, -1);
    addItem(&CrystalMinSizeGrowthItem, -1);
    addItem(&CrystalMaxSizeGrowthItem, -1);
    addItem(&CrystalMinPushOffSpeedItem, -1);
    addItem(&CrystalMaxPushOffSpeedItem, -1);
    addItem(&CrystalMaxVelocityItem, -1);
    addItem(&CrystalMaxRotationChangeItem, -1);
    addItem(&CrystalTintMinItem, -1);
    addItem(&CrystalTintMaxItem, -1);
}
#endif

INCLUDE_ASM("main/visualeffectsmenu", __9cTubeMenu);
#ifdef SKIP_ASM
cTubeMenu::cTubeMenu()
    : TitleItem("Tube Menu"),
      SpaceItem(0x28),
      EnableItem(ID_Enable, &cTube::m_Enable, 0, 1, "Enable"),
      ScaleWidthItem(ID_ScaleWidth, &cTube::m_ScaleWidth, 0.0f, 1000.0f, "Scale Width"),
      ScaleHeightItem(ID_ScaleHeight, &cTube::m_ScaleHeight, 0.0f, 1000.0f, "Scale Height"),
      RItem(ID_R, &cTube::m_R, 0, 0xFF, "R"),
      GItem(ID_G, &cTube::m_G, 0, 0xFF, "G"),
      BItem(ID_B, &cTube::m_B, 0, 0xFF, "B")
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
#ifdef SKIP_ASM
cPathArrowMenu::cPathArrowMenu()
    : TitleItem("PathArrow Menu"),
      SpaceItem(40),
      EnableItem(ID_Enable, &cPathArrow::m_Enable, 0, 1, "Enable"),
      ScaleForwardWidthItem(ID_ScaleForwardWidth, &cPathArrow::m_ScaleForwardWidth, 0.0f, 1000.0f, "Forward Width"),
      ScaleMiddleWidthItem(ID_ScaleMiddleWidth, &cPathArrow::m_ScaleMiddleWidth, 0.0f, 1000.0f, "Middle Width"),
      ScaleRearWidthItem(ID_ScaleRearWidth, &cPathArrow::m_ScaleRearWidth, 0.0f, 1000.0f, "Rear Width"),
      ScaleFowardLengthItem(ID_ScaleFowardLength, &cPathArrow::m_ScaleFowardLength, 0.0f, 1000.0f, "Forward Length"),
      ScaleRearLengthItem(ID_ScaleRearLength, &cPathArrow::m_ScaleRearLength, 0.0f, 1000.0f, "Rear Length"),
      ScaleHeightItem(ID_ScaleHeight, &cPathArrow::m_ScaleHeight, 0.0f, 1000.0f, "Height"),
      RItem(ID_R, &cPathArrow::m_R, 0, 0xFF, "R"),
      GItem(ID_G, &cPathArrow::m_G, 0, 0xFF, "G"),
      BItem(ID_B, &cPathArrow::m_B, 0, 0xFF, "B"),
      AItem(ID_A, &cPathArrow::m_A, 0, 0xFF, "A"),
      MoveSpeedItem(ID_MoveSpeed, &cPathArrow::m_MoveSpeed, 0.0f, 1000.0f, "Move Speed"),
      DrawSpeedItem(ID_DrawSpeed, &cPathArrow::m_DrawSpeed, 0.0f, 1000.0f, "Draw Speed"),
      DistanceItem(ID_Distance, &cPathArrow::m_Distance, 50.0f, 1000.0f, "Distance"),
      PathIdItem(ID_PathId, &cPathArrow::m_PathId, 0, 1000, "Path Id"),
      MaxTickItem(ID_MaxTick, &cPathArrow::m_MaxTick, 1, 18000, "Max Tick")
{
    addItem(&TitleItem, -1);
    addItem(&SpaceItem, -1);
    addItem(&EnableItem, -1);
    addItem(&ScaleForwardWidthItem, -1);
    addItem(&ScaleMiddleWidthItem, -1);
    addItem(&ScaleRearWidthItem, -1);
    addItem(&ScaleFowardLengthItem, -1);
    addItem(&ScaleRearLengthItem, -1);
    addItem(&ScaleHeightItem, -1);
    addItem(&RItem, -1);
    addItem(&GItem, -1);
    addItem(&BItem, -1);
    addItem(&AItem, -1);
    addItem(&MoveSpeedItem, -1);
    addItem(&DrawSpeedItem, -1);
    addItem(&DistanceItem, -1);
    addItem(&PathIdItem, -1);
    addItem(&MaxTickItem, -1);
}
#endif

INCLUDE_ASM("main/visualeffectsmenu", __22cVisualEffectsMainMenu);
#ifdef SKIP_ASM
// The sub-menu objects, with their PSP names (the debug map's __RenderTogglesMenu .. __PathArrowMenu, same order).
// They are defined here so that the static initialiser
// (func_0024E8D8) builds them, after cfm_sav.h's colours.
cRenderTogglesMenu __RenderTogglesMenu;
cVisualEffectsTestMenu __VisualEffectsTestMenu;
cLightGlowMenu __LightGlowMenu;
cPlantsMenu __PlantsMenu;
cDepthFogMenu __DepthFogMenu;
cHeightFogMenu __HeightFogMenu;
cDetailSystemMenu __DetailSystemMenu;
cScreenTintMenu __ScreenTintMenu;
cShadowMenu __ShadowMenu;
cSnowSurfaceMenu __SnowSurfaceMenu;
cBoardTrailMenu __BoardTrailMenu;
cFlagsMenu __FlagsMenu;
cPowerUpFXTogglesMenu __PowerUpFXTogglesMenu;
cSnowfallTogglesMenu __SnowfallTogglesMenu;
cSplashTogglesMenu __SplashTogglesMenu;
cTubeMenu __TubeMenu;
cPathArrowMenu __PathArrowMenu;

cVisualEffectsMainMenu::cVisualEffectsMainMenu()
    : TitleItem("Visual Effects Main Menu"),
      SpaceItem(40),
      RenderTogglesItem(&__RenderTogglesMenu, "Render Toggles"),
      VisualEffectsTestItem(&__VisualEffectsTestMenu, "Visual Effects Test"),
      LightGlowItem(&__LightGlowMenu, "Light Glow"),
      PlantsItem(&__PlantsMenu, "Plants"),
      DepthFogItem(&__DepthFogMenu, "Depth Fog"),
      HeightFogItem(&__HeightFogMenu, "Height Fog"),
      DetailSystemItem(&__DetailSystemMenu, "Detail System"),
      ScreenTintItem(&__ScreenTintMenu, "Screen Tint"),
      ShadowItem(&__ShadowMenu, "Shadow"),
      SnowSurfaceItem(&__SnowSurfaceMenu, "Snow Surface"),
      BoardTrailItem(&__BoardTrailMenu, "Board Trail"),
      FlagsItem(&__FlagsMenu, "Flags"),
      PowerUpFXTogglesItem(&__PowerUpFXTogglesMenu, "Power Up Effects Toggles"),
      SnowfallTogglesItem(&__SnowfallTogglesMenu, "Snowfall Test Effects"),
      SplashTogglesItem(&__SplashTogglesMenu, "Camera Snow Splash Effects"),
      TubeItem(&__TubeMenu, "Tube Effects"),
      PathArrowItem(&__PathArrowMenu, "Path Arrow Effects")
{
    addItem(&RenderTogglesItem, -1);
    addItem(&VisualEffectsTestItem, -1);
    addItem(&LightGlowItem, -1);
    addItem(&PlantsItem, -1);
    addItem(&DepthFogItem, -1);
    addItem(&HeightFogItem, -1);
    addItem(&DetailSystemItem, -1);
    addItem(&ScreenTintItem, -1);
    addItem(&ShadowItem, -1);
    addItem(&SnowSurfaceItem, -1);
    addItem(&BoardTrailItem, -1);
    addItem(&FlagsItem, -1);
    addItem(&PowerUpFXTogglesItem, -1);
    addItem(&SnowfallTogglesItem, -1);
    addItem(&SplashTogglesItem, -1);
    addItem(&TubeItem, -1);
    addItem(&PathArrowItem, -1);
}
#endif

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

INCLUDE_ASM("main/visualeffectsmenu", debugPrintf__Fie);
#ifdef SKIP_ASM
// A variadic function with an empty body that returns its first argument.
int debugPrintf(int value, ...)
{
    return value;
}
#endif

INCLUDE_ASM("main/visualeffectsmenu", _$_18cRenderTogglesMenu);
#ifdef SKIP_ASM
// cRenderTogglesMenu's implicit destructor (emitted with the vtable).
#endif

INCLUDE_ASM("main/visualeffectsmenu", _$_22cVisualEffectsTestMenu);
#ifdef SKIP_ASM
// cVisualEffectsTestMenu's implicit destructor (emitted with the vtable).
#endif

INCLUDE_ASM("main/visualeffectsmenu", _$_14cLightGlowMenu);
#ifdef SKIP_ASM
// cLightGlowMenu's implicit destructor (emitted with the vtable).
#endif

INCLUDE_ASM("main/visualeffectsmenu", _$_13cDepthFogMenu);
#ifdef SKIP_ASM
// cDepthFogMenu's implicit destructor (emitted with the vtable).
#endif

INCLUDE_ASM("main/visualeffectsmenu", _$_15cScreenTintMenu);
#ifdef SKIP_ASM
// cScreenTintMenu's implicit destructor (emitted with the vtable).
#endif

INCLUDE_ASM("main/visualeffectsmenu", _$_15cBoardTrailMenu);
#ifdef SKIP_ASM
// cBoardTrailMenu's implicit destructor (emitted with the vtable).
#endif

INCLUDE_ASM("main/visualeffectsmenu", _$_21cPowerUpFXTogglesMenu);
#ifdef SKIP_ASM
// cPowerUpFXTogglesMenu's implicit destructor (emitted with the vtable).
#endif

INCLUDE_ASM("main/visualeffectsmenu", _$_20cSnowfallTogglesMenu);
#ifdef SKIP_ASM
// cSnowfallTogglesMenu's implicit destructor (emitted with the vtable).
#endif

INCLUDE_ASM("main/visualeffectsmenu", _$_18cSplashTogglesMenu);
#ifdef SKIP_ASM
// cSplashTogglesMenu's implicit destructor (emitted with the vtable).
#endif

INCLUDE_ASM("main/visualeffectsmenu", _$_14cPathArrowMenu);
#ifdef SKIP_ASM
// cPathArrowMenu's implicit destructor (emitted with the vtable).
#endif

INCLUDE_ASM("main/visualeffectsmenu", func_0024E8D8);
#ifdef SKIP_ASM
// The static initialiser and destroyer, which GCC builds from cfm_sav.h's colours and the sub-menus above.
// Its symbol and its two stubs (func_002501A8, func_002501C8) get these names through config/static_inits.txt.
#endif

INCLUDE_ASM("main/visualeffectsmenu", _$_22cVisualEffectsMainMenu);
#ifdef SKIP_ASM
// cVisualEffectsMainMenu's implicit destructor (emitted with the vtable).
#endif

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
#ifdef SKIP_ASM
// cPlantsMenu's implicit destructor (emitted with the vtable).
#endif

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
#ifdef SKIP_ASM
// cHeightFogMenu's implicit destructor (emitted with the vtable).
#endif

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
#ifdef SKIP_ASM
// cDetailSystemMenu's implicit destructor (emitted with the vtable).
#endif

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
#ifdef SKIP_ASM
// cShellRendererMenu's implicit destructor (emitted with the vtable).
#endif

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
#ifdef SKIP_ASM
// cShadowMenu's implicit destructor (emitted with the vtable).
#endif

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
#ifdef SKIP_ASM
// cSnowSurfaceMenu's implicit destructor (emitted with the vtable).
#endif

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
#ifdef SKIP_ASM
// cFlagsMenu's implicit destructor (emitted with the vtable).
#endif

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
#ifdef SKIP_ASM
// cTubeMenu's implicit destructor (emitted with the vtable).
#endif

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
#ifdef SKIP_ASM
// GCC's _GLOBAL_$I$ stub for the static initialiser (named through config/static_inits.txt).
#endif

INCLUDE_ASM("main/visualeffectsmenu", func_002501C8);
#ifdef SKIP_ASM
// GCC's _GLOBAL_$D$ stub for the static initialiser (named through config/static_inits.txt).
#endif

INCLUDE_RODATA("main/visualeffectsmenu", D_0047DBF8);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047DC10);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047DC30);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047DC48);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047DC58);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047DC70);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047DC88);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047DC98);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047DCB8);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047DCD0);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047DCE8);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047DD00);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047DD18);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047DD38);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047DD48);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047DD60);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047DD78);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047DD98);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047DDB8);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047DDC8);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047DDE0);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047DDF8);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047DE10);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047DE20);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047DE38);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047DE50);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047DE70);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047DE88);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047DEA0);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047DEB0);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047DED0);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047DEE8);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047DF00);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047DF28);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047DF40);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047DF50);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047DF68);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047DF80);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047DFA0);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047DFB0);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047DFC8);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047DFE8);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047E000);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047E020);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047E038);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047E058);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047E070);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047E088);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047E098);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047E0B0);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047E0C0);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047E0D0);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047E0E0);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047E100);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047E118);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047E128);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047E138);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047E148);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047E160);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047E178);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047E188);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047E1A8);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047E1C0);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047E1E0);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047E200);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047E210);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047E228);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047E238);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047E250);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047E268);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047E288);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047E2A0);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047E2B8);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047E2D8);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047E2F8);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047E310);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047E328);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047E340);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047E358);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047E370);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047E388);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047E398);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047E3A8);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047E3B8);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047E3C8);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047E3D8);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047E3E8);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047E3F8);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047E410);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047E420);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047E430);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047E440);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047E450);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047E460);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047E470);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047E480);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047E490);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047E4A0);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047E4C0);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047E4D0);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047E4E0);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047E4F0);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047E508);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047E520);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047E538);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047E550);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047E570);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047E590);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047E5A8);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047E5C0);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047E5D8);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047E5F0);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047E608);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047E620);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047E638);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047E648);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047E658);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047E670);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047E680);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047E698);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047E6A8);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047E6B8);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047E6C8);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047E6D8);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047E6E8);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047E6F8);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047E708);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047E718);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047E728);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047E738);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047E750);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047E760);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047E778);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047E788);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047E798);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047E7B0);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047E7C0);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047E7D0);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047E7E0);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047E7F0);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047E800);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047E818);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047E828);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047E840);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047E858);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047E870);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047E888);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047E8A0);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047E8B8);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047E8C8);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047E8D8);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047E8E8);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047E900);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047E910);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047E920);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047E938);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047E948);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047E958);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047E970);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047E980);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047E990);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047E9A0);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047E9B0);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047E9C0);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047E9D8);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047E9F0);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047EA00);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047EA18);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047EA30);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047EA48);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047EA60);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047EA70);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047EA88);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047EAA0);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047EAB8);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047EAD0);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047EAE8);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047EAF8);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047EB08);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047EB18);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047EB30);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047EB48);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047EB60);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047EB78);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047EB90);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047EBA8);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047EBB8);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047EBC8);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047EBD8);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047EBE8);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047EC00);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047EC20);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047EC40);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047EC58);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047EC78);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047EC98);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047ECC0);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047ECE8);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047ED08);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047ED20);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047ED38);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047ED48);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047ED60);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047ED78);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047ED88);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047EDA0);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047EDB8);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047EDD0);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047EDE8);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047EE00);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047EE18);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047EE30);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047EE48);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047EE60);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047EE78);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047EE98);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047EEB0);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047EEC8);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047EEE0);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047EEF8);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047EF08);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047EF18);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047EF30);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047EF50);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047EF70);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047EF90);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047EFA8);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047EFC8);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047EFE0);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047F000);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047F018);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047F030);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047F048);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047F068);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047F080);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047F098);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047F0A8);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047F0B8);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047F0E0);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047F100);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047F120);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047F140);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047F160);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047F178);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047F190);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047F1A8);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047F1C0);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047F1D8);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047F1F0);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047F208);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047F230);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047F240);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047F250);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047F268);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047F280);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047F298);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047F2B0);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047F2C8);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047F2E0);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047F308);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047F328);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047F348);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047F368);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047F388);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047F3B8);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047F3E8);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047F400);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047F418);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047F438);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047F458);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047F478);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047F490);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047F4A8);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047F4B8);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047F4C8);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047F4D8);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047F4E8);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047F4F8);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047F508);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047F518);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047F528);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047F538);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047F548);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047F558);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047F568);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047F578);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047F598);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047F5A8);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047F5C0);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047F5D0);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047F5E0);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047F5F0);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047F600);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047F610);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047F620);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047F630);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047F650);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047F668);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047F688);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047F698);

INCLUDE_RODATA("main/visualeffectsmenu", D_0047F6B0);

INCLUDE_RODATA("main/visualeffectsmenu", _vt$14cPathArrowMenu);

INCLUDE_RODATA("main/visualeffectsmenu", _vt$9cTubeMenu);

INCLUDE_RODATA("main/visualeffectsmenu", _vt$18cSplashTogglesMenu);

INCLUDE_RODATA("main/visualeffectsmenu", _vt$20cSnowfallTogglesMenu);

INCLUDE_RODATA("main/visualeffectsmenu", _vt$21cPowerUpFXTogglesMenu);

INCLUDE_RODATA("main/visualeffectsmenu", _vt$10cFlagsMenu);

INCLUDE_RODATA("main/visualeffectsmenu", _vt$15cBoardTrailMenu);

INCLUDE_RODATA("main/visualeffectsmenu", _vt$16cSnowSurfaceMenu);

INCLUDE_RODATA("main/visualeffectsmenu", _vt$11cShadowMenu);

INCLUDE_RODATA("main/visualeffectsmenu", _vt$15cScreenTintMenu);

INCLUDE_RODATA("main/visualeffectsmenu", _vt$18cShellRendererMenu);

INCLUDE_RODATA("main/visualeffectsmenu", _vt$17cDetailSystemMenu);

INCLUDE_RODATA("main/visualeffectsmenu", _vt$14cHeightFogMenu);

INCLUDE_RODATA("main/visualeffectsmenu", _vt$13cDepthFogMenu);

INCLUDE_RODATA("main/visualeffectsmenu", _vt$14cLightGlowMenu);

INCLUDE_RODATA("main/visualeffectsmenu", _vt$11cPlantsMenu);

INCLUDE_RODATA("main/visualeffectsmenu", _vt$22cVisualEffectsTestMenu);

INCLUDE_RODATA("main/visualeffectsmenu", _vt$18cRenderTogglesMenu);

