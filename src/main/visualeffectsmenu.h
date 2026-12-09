#ifndef MAIN_VISUALEFFECTSMENU_H
#define MAIN_VISUALEFFECTSMENU_H

#include "common.h"
#include "util/menu.h"

class cBoardTrailMenu : public cMenu {
public:
    cBoardTrailMenu();
    virtual void onGainFocus(cMenuSys* menuSys);
    virtual void onLoseFocus();

    /* 0x130 */ cNullMenuItem TitleItem;
    /* 0x14C */ cSpaceMenuItem SpaceItem;
    /* 0x164 */ cIntMenuItem EnableItem;
    /* 0x194 */ cFloatMenuItem InnerWidthScaleItem;
    /* 0x1C8 */ cFloatMenuItem OuterWidthScaleItem;
    /* 0x1FC */ cFloatMenuItem HeightScaleItem;
    /* 0x230 */ cFloatMenuItem Depth2HeightScaleItem;
    /* 0x264 */ cFloatMenuItem PackedDepthScaleItem;
    /* 0x298 */ cFloatMenuItem LooseDepthScaleItem;
    /* 0x2CC */ cFloatMenuItem PowderDepthScaleItem;
    /* 0x300 */ cFloatMenuItem DeepPowderDepthScaleItem;
    /* 0x334 */ cFloatMenuItem TopBiasFrontItem;
    /* 0x368 */ cFloatMenuItem TopBiasBehindItem;
    /* 0x39C */ cFloatMenuItem TopBiasClearItem;
    /* 0x3D0 */ cFloatMenuItem InnerPositionJitterItem;
    /* 0x404 */ cFloatMenuItem BaseUItem;
    /* 0x438 */ cFloatMenuItem InnerUItem;
    /* 0x46C */ cFloatMenuItem OuterUItem;
    /* 0x4A0 */ cFloatMenuItem OuterNormalOffsetItem;
    /* 0x4D4 */ cFloatMenuItem InnerNormalOffsetItem;
    /* 0x508 */ cFloatMenuItem BaseNormalOffsetItem;
    /* 0x53C */ cIntMenuItem NumFadeSegmentsItem;
    /* 0x56C */ cIntMenuItem DrawFixupLayerItem;
    /* 0x59C */ cIntMenuItem UseSliceCapsItem;
};

class cSnowfallTogglesMenu : public cMenu {
public:
    // Menu item IDs (PSP names; the PS2 items match them in order).
    enum tMenuIDs {
        ID_EnableTest = 0,
        ID_TestSnowIntensity = 1,
        ID_TestWindIntensity = 2,
        ID_TestFlakeSize = 3,
        ID_TestWindRotation = 4,
        ID_TestSnowFlurries = 5,
        ID_SnowGravityMultiplier = 6,
        ID_SnowFluffItensity = 7,
        ID_SnowFluffWindIntensity = 8,
        ID_SnowFlakeColour = 9,
        ID_SnowFluffColour = 10,
        ID_TestAdditive = 11,
    };

    cSnowfallTogglesMenu();
    virtual void onGainFocus(cMenuSys* menuSys);
    virtual void onLoseFocus();

    /* 0x130 */ cNullMenuItem TitleItem;
    /* 0x14C */ cSpaceMenuItem SpaceItem;
    /* 0x164 */ cIntMenuItem EnableTestItem;
    /* 0x194 */ cFloatMenuItem TestSnowIntensityItem;
    /* 0x1C8 */ cFloatMenuItem TestWindIntensityItem;
    /* 0x1FC */ cFloatMenuItem TestFlakeSizeItem;
    /* 0x230 */ cFloatMenuItem TestWindRotationItem;
    /* 0x264 */ cFloatMenuItem TestSnowFlurriesItem;
    /* 0x298 */ cFloatMenuItem SnowGravityMultiplierItem;
    /* 0x2CC */ cFloatMenuItem SnowFluffItensityItem;
    /* 0x300 */ cFloatMenuItem SnowFluffWindIntensityItem;
    /* 0x334 */ cARGBMenuItem SnowFlakeColourItem;
    /* 0x990 */ cARGBMenuItem SnowFluffColourItem;
    /* 0xFEC */ cIntMenuItem TestAdditiveItem;
};

// The plants page of the visual effects debug menu. Only the members used by decompiled code are declared.
class cPlantsMenu : public cMenu {
public:
    // Menu item IDs (PSP names; the PS2 items match them in order).
    enum tMenuIDs {
        ID_Enable = 0,
        ID_SwayAmplitude = 1,
        ID_SwayOffset = 2,
        ID_BranchAmplitude = 3,
        ID_RotationAmplitude = 4,
        ID_PositionScale = 5,
        ID_SwayFrequency = 6,
        ID_RotationFrequency = 7,
        ID_BranchFrequency = 8,
        ID_BranchFrequency2 = 9,
        ID_SwayDirection = 10,
        ID_BranchDirection = 11,
    };

    cPlantsMenu();
    virtual void onGainFocus(cMenuSys* menuSys);
    virtual void onLoseFocus();

    /* 0x130 */ cNullMenuItem TitleItem;
    /* 0x14C */ cSpaceMenuItem SpaceItem;
    /* 0x164 */ cIntMenuItem EnableItem;
    /* 0x194 */ cFloatMenuItem SwayAmplitudeItem;
    /* 0x1C8 */ cFloatMenuItem SwayOffsetItem;
    /* 0x1FC */ cFloatMenuItem BranchAmplitudeItem;
    /* 0x230 */ cFloatMenuItem RotationAmplitudeItem;
    /* 0x264 */ cFloatMenuItem PositionScaleItem;
    /* 0x298 */ cIntMenuItem SwayFrequencyItem;
    /* 0x2C8 */ cFloatMenuItem RotationFrequencyItem;
    /* 0x2FC */ cFloatMenuItem BranchFrequencyItem;
    /* 0x330 */ cFloatMenuItem BranchFrequency2Item;
    /* 0x364 */ cFloatMenuItem SwayDirectionItem;
    /* 0x398 */ cFloatMenuItem BranchDirectionItem;
};

// The cloth flags page.
class cFlagsMenu : public cMenu {
public:
    // Menu item IDs (PSP names; the PS2 items match them in order).
    enum tMenuIDs {
        ID_EnableUpdate = 0,
        ID_EnableRender = 1,
    };

    cFlagsMenu();
    virtual void onGainFocus(cMenuSys* menuSys);
    virtual void onLoseFocus();

    /* 0x130 */ cNullMenuItem TitleItem;
    /* 0x14C */ cSpaceMenuItem SpaceItem;
    /* 0x164 */ cIntMenuItem EnableUpdateItem;
    /* 0x194 */ cIntMenuItem EnableRenderItem;
};

// The height fog page.
class cHeightFogMenu : public cMenu {
public:
    // Menu item IDs (PSP names; the PS2 items match them in order).
    enum tMenuIDs {
        ID_Enable = 0,
        ID_StartHeight = 1,
        ID_Thickness = 2,
    };

    cHeightFogMenu();
    virtual void onGainFocus(cMenuSys* menuSys);
    virtual void onLoseFocus();

    /* 0x130 */ cNullMenuItem TitleItem;
    /* 0x14C */ cSpaceMenuItem SpaceItem;
    /* 0x164 */ cIntMenuItem EnableItem;
    /* 0x194 */ cFloatMenuItem StartHeightItem;
    /* 0x1C8 */ cFloatMenuItem ThicknessItem;
};

// The tube effect page.
class cTubeMenu : public cMenu {
public:
    // Menu item IDs (PSP names; the PS2 items match them in order).
    enum tMenuIDs {
        ID_Enable = 0,
        ID_ScaleWidth = 1,
        ID_ScaleHeight = 2,
        ID_R = 3,
        ID_G = 4,
        ID_B = 5,
    };

    cTubeMenu();
    virtual void onGainFocus(cMenuSys* menuSys);
    virtual void onLoseFocus();

    /* 0x130 */ cNullMenuItem TitleItem;
    /* 0x14C */ cSpaceMenuItem SpaceItem;
    /* 0x164 */ cIntMenuItem EnableItem;
    /* 0x194 */ cFloatMenuItem ScaleWidthItem;
    /* 0x1C8 */ cFloatMenuItem ScaleHeightItem;
    /* 0x1FC */ cIntMenuItem RItem;
    /* 0x22C */ cIntMenuItem GItem;
    /* 0x25C */ cIntMenuItem BItem;
};

// The snow surface page.
class cSnowSurfaceMenu : public cMenu {
public:
    // Menu item IDs (PSP names; the PS2 items match them in order).
    enum tMenuIDs {
        ID_Enable = 0,
        ID_EnablePatchReflect = 1,
        ID_Base = 2,
        ID_Bump = 3,
        ID_Noise = 4,
        ID_MinColourScale = 5,
        ID_MaxColourScale = 6,
    };

    cSnowSurfaceMenu();
    virtual void onGainFocus(cMenuSys* menuSys);
    virtual void onLoseFocus();

    /* 0x130 */ cNullMenuItem TitleItem;
    /* 0x14C */ cSpaceMenuItem SpaceItem;
    /* 0x164 */ cIntMenuItem EnableItem;
    /* 0x194 */ cIntMenuItem EnablePatchReflectItem;
    /* 0x1C4 */ cFloatMenuItem BaseItem;
    /* 0x1F8 */ cFloatMenuItem BumpItem;
    /* 0x22C */ cFloatMenuItem NoiseItem;
    /* 0x260 */ cFloatMenuItem MinColourScaleItem;
    /* 0x294 */ cFloatMenuItem MaxColourScaleItem;
};

// The shadow page.
class cShadowMenu : public cMenu {
public:
    // Menu item IDs (PSP names; the PS2 items match them in order).
    enum tMenuIDs {
        ID_Enable = 0,
        ID_ShowShadowPolys = 1,
        ID_ShadowDirX = 2,
        ID_ShadowDirY = 3,
        ID_ShadowDirZ = 4,
        ID_Length = 5,
        ID_Intensity = 6,
        ID_StartUV = 7,
        ID_EndUV = 8,
    };

    cShadowMenu();
    virtual void onGainFocus(cMenuSys* menuSys);
    virtual void onLoseFocus();

    /* 0x130 */ cNullMenuItem TitleItem;
    /* 0x14C */ cSpaceMenuItem SpaceItem;
    /* 0x164 */ cIntMenuItem EnableItem;
    /* 0x194 */ cIntMenuItem ShowShadowPolysItem;
    /* 0x1C4 */ cFloatMenuItem ShadowDirXItem;
    /* 0x1F8 */ cFloatMenuItem ShadowDirYItem;
    /* 0x22C */ cFloatMenuItem ShadowDirZItem;
    /* 0x260 */ cFloatMenuItem LengthItem;
    /* 0x294 */ cFloatMenuItem IntensityItem;
    /* 0x2C8 */ cFloatMenuItem StartUVItem;
    /* 0x2FC */ cFloatMenuItem EndUVItem;
};

// The detail system (sparkle) page. The PS2 has no PSP settings items.
class cDetailSystemMenu : public cMenu {
public:
    cDetailSystemMenu();
    virtual void onGainFocus(cMenuSys* menuSys);
    virtual void onLoseFocus();

    /* 0x130 */ cNullMenuItem TitleItem;
    /* 0x14C */ cSpaceMenuItem SpaceItem;
    /* 0x164 */ cIntMenuItem EnableItem;
    /* 0x194 */ cFloatMenuItem SpinScaleItem;
    /* 0x1C8 */ cFloatMenuItem PS2SparkleCountItem;
    /* 0x1FC */ cFloatMenuItem PS2SparkleSizeItem;
    /* 0x230 */ cFloatMenuItem PS2MinSparkleSizeItem;
    /* 0x264 */ cFloatMenuItem PS2MaxSparkleSizeItem;
    /* 0x298 */ cFloatMenuItem XBoxNumSparklesItem;
    /* 0x2CC */ cFloatMenuItem XBoxSizeItem;
    /* 0x300 */ cFloatMenuItem XBoxMinSizeItem;
    /* 0x334 */ cFloatMenuItem XBoxMaxSizeItem;
};

// The depth fog page. The PS2 has no PSP density item.
class cDepthFogMenu : public cMenu {
public:
    cDepthFogMenu();
    virtual void onGainFocus(cMenuSys* menuSys);
    virtual void onLoseFocus();

    /* 0x130 */ cNullMenuItem TitleItem;
    /* 0x14C */ cSpaceMenuItem SpaceItem;
    /* 0x164 */ cIntMenuItem EnableItem;
    /* 0x194 */ cIntMenuItem OverrideWPItem;
    /* 0x1C4 */ cFloatMenuItem NearPlaneItem;
    /* 0x1F8 */ cFloatMenuItem FarPlaneItem;
    /* 0x22C */ cIntMenuItem ExponentItem;
    /* 0x25C */ cFloatMenuItem DensityItem;
    /* 0x290 */ cFloatMenuItem XBoxDensityScaleItem;
    /* 0x2C4 */ cARGBMenuItem ColourItem;
};

// The shell (fur) renderer page.
class cShellRendererMenu : public cMenu {
public:
    // Menu item IDs (PSP names; the PS2 items match them in order).
    enum tMenuIDs {
        ID_Enable = 0,
        ID_ModelTextureId = 1,
        ID_ShellTextureId = 2,
        ID_NearPlane = 3,
        ID_FarPlane = 4,
        ID_DistScale = 5,
        ID_DepthScale = 6,
        ID_DepthBrightness = 7,
        ID_MaxShells = 8,
    };

    cShellRendererMenu();
    virtual void onGainFocus(cMenuSys* menuSys);
    virtual void onLoseFocus();

    /* 0x130 */ cNullMenuItem TitleItem;
    /* 0x14C */ cSpaceMenuItem SpaceItem;
    /* 0x164 */ cIntMenuItem EnableItem;
    /* 0x194 */ cIntMenuItem ModelTextureIdItem;
    /* 0x1C4 */ cIntMenuItem ShellTextureIdItem;
    /* 0x1F4 */ cIntMenuItem NearPlaneItem;
    /* 0x224 */ cIntMenuItem FarPlaneItem;
    /* 0x254 */ cIntMenuItem DistScaleItem;
    /* 0x284 */ cFloatMenuItem DepthScaleItem;
    /* 0x2B8 */ cFloatMenuItem DepthBrightnessItem;
    /* 0x2EC */ cIntMenuItem MaxShellsItem;
};

// The remaining visual effects debug pages (PSP names and layouts).
class cVisualEffectsMainMenu : public cMenu {
public:
    // Menu item IDs (PSP names; the PS2 items match them in order).
    enum tMenuIDs {
        ID_RenderToggles = 0,
        ID_VisualEffectsTest = 1,
        ID_LightGlow = 2,
        ID_Plants = 3,
        ID_DepthFog = 4,
        ID_HeightFog = 5,
        ID_DetailSystem = 6,
        ID_ScreenTint = 7,
        ID_Shadow = 8,
        ID_SnowSurface = 9,
        ID_BoardTrail = 10,
        ID_Flags = 11,
        ID_PowerUpFXToggles = 12,
        ID_SnowfallToggles = 13,
        ID_SplashToggles = 14,
        ID_Tube = 15,
        ID_PathArrow = 16,
    };

    cVisualEffectsMainMenu();
    virtual void onGainFocus(cMenuSys* menuSys);
    virtual void onLoseFocus();

    /* 0x130 */ cNullMenuItem TitleItem;
    /* 0x14C */ cSpaceMenuItem SpaceItem;
    /* 0x164 */ cSubMenuItem RenderTogglesItem;
    /* 0x180 */ cSubMenuItem VisualEffectsTestItem;
    /* 0x19C */ cSubMenuItem LightGlowItem;
    /* 0x1B8 */ cSubMenuItem PlantsItem;
    /* 0x1D4 */ cSubMenuItem DepthFogItem;
    /* 0x1F0 */ cSubMenuItem HeightFogItem;
    /* 0x20C */ cSubMenuItem DetailSystemItem;
    /* 0x228 */ cSubMenuItem ScreenTintItem;
    /* 0x244 */ cSubMenuItem ShadowItem;
    /* 0x260 */ cSubMenuItem SnowSurfaceItem;
    /* 0x27C */ cSubMenuItem BoardTrailItem;
    /* 0x298 */ cSubMenuItem FlagsItem;
    /* 0x2B4 */ cSubMenuItem PowerUpFXTogglesItem;
    /* 0x2D0 */ cSubMenuItem SnowfallTogglesItem;
    /* 0x2EC */ cSubMenuItem SplashTogglesItem;
    /* 0x308 */ cSubMenuItem TubeItem;
    /* 0x324 */ cSubMenuItem PathArrowItem;
};

class cRenderTogglesMenu : public cMenu {
public:
    // Menu item IDs (PSP names; the PS2 items match them in order).
    enum tMenuIDs {
        ID_AIUpdatesPerRender = 0,
        ID_DisplayRenderStats = 1,
        ID_ResetStats = 2,
        ID_UseSmallTexture0 = 3,
        ID_UseSmallTexture1 = 4,
        ID_DisablePatches = 5,
        ID_DisablePatchReflection = 6,
        ID_DisablePatchShadow = 7,
        ID_DisableSparkles = 8,
        ID_DisableLineStrips = 9,
        ID_DisableTriStrips = 10,
        ID_DisableTransformStrips = 11,
        ID_DisableMeshes = 12,
        ID_DisableMeshReflection = 13,
        ID_DisableStaticEmitters = 14,
        ID_DisableDynamicEmitters = 15,
        ID_DisableDynamicColourEmitters = 16,
        ID_DisableSprites = 17,
        ID_Disable3DSprites = 18,
        ID_DisableTextureRects = 19,
        ID_DisablePlayerStrips = 20,
        ID_DisableShadows = 21,
        ID_DisableBoardTrail = 22,
        ID_DisableAIBoardTrail = 23,
        ID_DisableVisibilityRects = 24,
        ID_DisableSnowFall = 25,
        ID_DisableBoardWake = 26,
        ID_DisableSkyBox = 27,
        ID_DisableCharacterSpecular = 28,
        ID_DisableAIVisualFX = 29,
        ID_DisableBoundingBoxes = 30,
        ID_UseReflectionVector = 31,
        ID_DisableHUD = 32,
        ID_TestTunnel = 33,
        ID_ParticleSizeScale = 34,
        ID_TestSurfaceTypes = 35,
        ID_SoftwareDynamicParticleSystems = 36,
        ID_TempInt = 37,
        ID_Prog2x = 38,
        ID_Prog2y = 39,
        ID_Prog2z = 40,
        ID_Prog2w = 41,
        ID_DebugInfo = 42,
        ID_DebugNISMemInfo = 43,
        ID_DebugGameModeInfo = 44,
        ID_ProfileIndividualFX = 45,
        ID_ShowSurfaceTypes = 46,
    };

    cRenderTogglesMenu();
    virtual void onGainFocus(cMenuSys* menuSys);
    virtual void onLoseFocus();

    /* 0x130 */ cNullMenuItem TitleItem;
    /* 0x14C */ cSpaceMenuItem SpaceItem;
    /* 0x164 */ cIntMenuItem AIUpdatesPerRenderItem;
    /* 0x194 */ cIntMenuItem DisplayRenderStatsItem;
    /* 0x1C4 */ cIntMenuItem ResetStatsItem;
    /* 0x1F4 */ cIntMenuItem UseSmallTexture0Item;
    /* 0x224 */ cIntMenuItem UseSmallTexture1Item;
    /* 0x254 */ cIntMenuItem DisablePatchesItem;
    /* 0x284 */ cIntMenuItem DisablePatchReflectionItem;
    /* 0x2B4 */ cIntMenuItem DisablePatchShadowItem;
    /* 0x2E4 */ cIntMenuItem DisableSparklesItem;
    /* 0x314 */ cIntMenuItem DisableLineStripsItem;
    /* 0x344 */ cIntMenuItem DisableTriStripsItem;
    /* 0x374 */ cIntMenuItem DisableTransformStripsItem;
    /* 0x3A4 */ cIntMenuItem DisableMeshesItem;
    /* 0x3D4 */ cIntMenuItem DisableMeshReflectionItem;
    /* 0x404 */ cIntMenuItem DisableStaticEmittersItem;
    /* 0x434 */ cIntMenuItem DisableDynamicEmittersItem;
    /* 0x464 */ cIntMenuItem DisableDynamicColourEmittersItem;
    /* 0x494 */ cIntMenuItem DisableSpritesItem;
    /* 0x4C4 */ cIntMenuItem Disable3DSpritesItem;
    /* 0x4F4 */ cIntMenuItem DisableTextureRectsItem;
    /* 0x524 */ cIntMenuItem DisablePlayerStripsItem;
    /* 0x554 */ cIntMenuItem DisableShadowsItem;
    /* 0x584 */ cIntMenuItem DisableBoardTrailItem;
    /* 0x5B4 */ cIntMenuItem DisableAIBoardTrailItem;
    /* 0x5E4 */ cIntMenuItem DisableVisibilityRectsItem;
    /* 0x614 */ cIntMenuItem DisableSnowFallItem;
    /* 0x644 */ cIntMenuItem DisableBoardWakeItem;
    /* 0x674 */ cIntMenuItem DisableSkyBoxItem;
    /* 0x6A4 */ cIntMenuItem DisableCharacterSpecularItem;
    /* 0x6D4 */ cIntMenuItem DisableAIVisualFXItem;
    /* 0x704 */ cIntMenuItem DisableBoundingBoxesItem;
    /* 0x734 */ cIntMenuItem UseReflectionVectorItem;
    /* 0x764 */ cIntMenuItem DisableHUDItem;
    /* 0x794 */ cIntMenuItem TestTunnelItem;
    /* 0x7C4 */ cFloatMenuItem ParticleSizeScaleItem;
    /* 0x7F8 */ cIntMenuItem TestSurfaceTypesItem;
    /* 0x828 */ cIntMenuItem SoftwareDynamicParticleSystemsItem;
    /* 0x858 */ cIntMenuItem TempIntItem;
    /* 0x888 */ cFloatMenuItem Prog2xItem;
    /* 0x8BC */ cFloatMenuItem Prog2yItem;
    /* 0x8F0 */ cFloatMenuItem Prog2zItem;
    /* 0x924 */ cFloatMenuItem Prog2wItem;
    /* 0x958 */ cIntMenuItem DebugInfoItem;
    /* 0x988 */ cIntMenuItem DebugNISMemInfoItem;
    /* 0x9B8 */ cIntMenuItem DebugGameModeInfoItem;
    /* 0x9E8 */ cIntMenuItem ProfileIndividualFXItem;
    /* 0xA18 */ cIntMenuItem ShowSurfaceTypesItem;
};

class cVisualEffectsTestMenu : public cMenu {
public:
    // Menu item IDs (PSP names; the PS2 items match them in order).
    enum tMenuIDs {
        ID_HUDEnable = 0,
        ID_ShowCurrentElement = 1,
        ID_HUDPrint = 2,
        ID_CurrElement = 3,
        ID_PositionX = 4,
        ID_PositionY = 5,
        ID_SizeX = 6,
        ID_SizeY = 7,
        ID_ScaleX = 8,
        ID_ScaleY = 9,
        ID_Alpha = 10,
        ID_Red = 11,
        ID_Green = 12,
        ID_Blue = 13,
        ID_LayerOffset = 14,
        ID_Enable = 15,
        ID_LayerId = 16,
    };

    cVisualEffectsTestMenu();
    virtual void onGainFocus(cMenuSys* menuSys);
    virtual void onLoseFocus();

    /* 0x130 */ cNullMenuItem TitleItem;
    /* 0x14C */ cSpaceMenuItem SpaceItem;
    /* 0x164 */ cIntMenuItem HUDEnableItem;
    /* 0x194 */ cIntMenuItem ShowCurrentElementItem;
    /* 0x1C4 */ cIntMenuItem HUDPrintItem;
    /* 0x1F4 */ cIntMenuItem CurrElementItem;
    /* 0x224 */ cIntMenuItem PositionXItem;
    /* 0x254 */ cIntMenuItem PositionYItem;
    /* 0x284 */ cIntMenuItem SizeXItem;
    /* 0x2B4 */ cIntMenuItem SizeYItem;
    /* 0x2E4 */ cIntMenuItem ScaleXItem;
    /* 0x314 */ cIntMenuItem ScaleYItem;
    /* 0x344 */ cIntMenuItem AlphaItem;
    /* 0x374 */ cIntMenuItem RedItem;
    /* 0x3A4 */ cIntMenuItem GreenItem;
    /* 0x3D4 */ cIntMenuItem BlueItem;
    /* 0x404 */ cIntMenuItem LayerOffsetItem;
    /* 0x434 */ cIntMenuItem EnableItem;
    /* 0x464 */ cIntMenuItem LayerIdItem;
};

class cLightGlowMenu : public cMenu {
public:
    // Menu item IDs (PSP names; the PS2 items match them in order).
    enum tMenuIDs {
        ID_Enable = 0,
        ID_OverrideWP = 1,
        ID_PS2CaptureSize = 2,
        ID_PS2MinIntensity = 3,
        ID_PS2ModIntensity = 4,
        ID_PS2CopyIntensity = 5,
        ID_PS2FrameSrcScale = 6,
        ID_PS2FrameDstScale = 7,
        ID_PS2IntensityTex0 = 8,
        ID_PS2IntensityTex1 = 9,
        ID_PS2IntensityTex2 = 10,
        ID_PS2IntensityTex3 = 11,
        ID_PS2JitterTex = 12,
        ID_PS2ShowTextures = 13,
        ID_Size = 14,
        ID_Cutoff = 15,
        ID_ColourPower = 16,
        ID_ColourScale = 17,
        ID_ColourAmbient = 18,
        ID_SizePower = 19,
        ID_SizeScale = 20,
        ID_SizeAmbient = 21,
        ID_FadeRate = 22,
        ID_ClearAlpha = 23,
        ID_IntensityR = 24,
        ID_IntensityG = 25,
        ID_IntensityB = 26,
        ID_IntensityA = 27,
        ID_IntensityScale = 28,
    };

    cLightGlowMenu();
    virtual void onGainFocus(cMenuSys* menuSys);
    virtual void onLoseFocus();

    /* 0x130 */ cNullMenuItem TitleItem;
    /* 0x14C */ cSpaceMenuItem SpaceItem;
    /* 0x164 */ cIntMenuItem EnableItem;
    /* 0x194 */ cIntMenuItem OverrideWPItem;
    /* 0x1C4 */ cIntMenuItem PS2CaptureSizeItem;
    /* 0x1F4 */ cFloatMenuItem PS2MinIntensityItem;
    /* 0x228 */ cFloatMenuItem PS2ModIntensityItem;
    /* 0x25C */ cFloatMenuItem PS2CopyIntensityItem;
    /* 0x290 */ cFloatMenuItem PS2FrameSrcScaleItem;
    /* 0x2C4 */ cFloatMenuItem PS2FrameDstScaleItem;
    /* 0x2F8 */ cFloatMenuItem PS2IntensityTex0Item;
    /* 0x32C */ cFloatMenuItem PS2IntensityTex1Item;
    /* 0x360 */ cFloatMenuItem PS2IntensityTex2Item;
    /* 0x394 */ cFloatMenuItem PS2IntensityTex3Item;
    /* 0x3C8 */ cFloatMenuItem PS2JitterTexItem;
    /* 0x3FC */ cIntMenuItem PS2ShowTexturesItem;
    /* 0x42C */ cFloatMenuItem SizeItem;
    /* 0x460 */ cFloatMenuItem CutoffItem;
    /* 0x494 */ cFloatMenuItem ColourPowerItem;
    /* 0x4C8 */ cFloatMenuItem ColourScaleItem;
    /* 0x4FC */ cFloatMenuItem ColourAmbientItem;
    /* 0x530 */ cFloatMenuItem SizePowerItem;
    /* 0x564 */ cFloatMenuItem SizeScaleItem;
    /* 0x598 */ cFloatMenuItem SizeAmbientItem;
    /* 0x5CC */ cFloatMenuItem FadeRateItem;
    /* 0x600 */ cIntMenuItem ClearAlphaItem;
    /* 0x630 */ cFloatMenuItem IntensityRItem;
    /* 0x664 */ cFloatMenuItem IntensityGItem;
    /* 0x698 */ cFloatMenuItem IntensityBItem;
    /* 0x6CC */ cFloatMenuItem IntensityAItem;
    /* 0x700 */ cFloatMenuItem IntensityScaleItem;
};

class cScreenTintMenu : public cMenu {
public:
    // Menu item IDs (PSP names; the PS2 items match them in order).
    enum tMenuIDs {
        ID_Enable = 0,
        ID_OverrideWP = 1,
        ID_DisplayValues = 2,
        ID_ColourR = 3,
        ID_ColourG = 4,
        ID_ColourB = 5,
        ID_FillR = 6,
        ID_FillG = 7,
        ID_FillB = 8,
        ID_XNColourR = 9,
        ID_XNColourG = 10,
        ID_XNColourB = 11,
        ID_XNLerp = 12,
        ID_LightningEnable = 13,
        ID_FrameId = 14,
        ID_LightningChance = 15,
        ID_LightningFadeIn = 16,
        ID_LightningFadeOut = 17,
        ID_LightningFadeIn2 = 18,
        ID_LightningFadeIn3 = 19,
        ID_LightningScale = 20,
        ID_LightningScale2 = 21,
        ID_LightningScale3 = 22,
        ID_LightningColourR = 23,
        ID_LightningColourG = 24,
        ID_LightningColourB = 25,
        ID_LightningColour2R = 26,
        ID_LightningColour2G = 27,
        ID_LightningColour2B = 28,
        ID_LightningColour3R = 29,
        ID_LightningColour3G = 30,
        ID_LightningColour3B = 31,
        ID_GammaEnable = 32,
        ID_GammaPower = 33,
        ID_GammaColourR = 34,
        ID_GammaColourG = 35,
        ID_GammaColourB = 36,
        ID_GammaFillR = 37,
        ID_GammaFillG = 38,
        ID_GammaFillB = 39,
    };

    cScreenTintMenu();
    virtual void onGainFocus(cMenuSys* menuSys);
    virtual void onLoseFocus();

    /* 0x130 */ cNullMenuItem TitleItem;
    /* 0x14C */ cSpaceMenuItem SpaceItem;
    /* 0x164 */ cIntMenuItem EnableItem;
    /* 0x194 */ cIntMenuItem OverrideWPItem;
    /* 0x1C4 */ cIntMenuItem DisplayValuesItem;
    /* 0x1F4 */ cFloatMenuItem ColourRItem;
    /* 0x228 */ cFloatMenuItem ColourGItem;
    /* 0x25C */ cFloatMenuItem ColourBItem;
    /* 0x290 */ cFloatMenuItem FillRItem;
    /* 0x2C4 */ cFloatMenuItem FillGItem;
    /* 0x2F8 */ cFloatMenuItem FillBItem;
    /* 0x32C */ cFloatMenuItem XNColourRItem;
    /* 0x360 */ cFloatMenuItem XNColourGItem;
    /* 0x394 */ cFloatMenuItem XNColourBItem;
    /* 0x3C8 */ cFloatMenuItem XNLerpItem;
    /* 0x3FC */ cIntMenuItem LightningEnableItem;
    /* 0x42C */ cIntMenuItem FrameIdItem;
    /* 0x45C */ cFloatMenuItem LightningChanceItem;
    /* 0x490 */ cIntMenuItem LightningFadeInItem;
    /* 0x4C0 */ cIntMenuItem LightningFadeOutItem;
    /* 0x4F0 */ cIntMenuItem LightningFadeIn2Item;
    /* 0x520 */ cIntMenuItem LightningFadeIn3Item;
    /* 0x550 */ cFloatMenuItem LightningScaleItem;
    /* 0x584 */ cFloatMenuItem LightningScale2Item;
    /* 0x5B8 */ cFloatMenuItem LightningScale3Item;
    /* 0x5EC */ cFloatMenuItem LightningColourRItem;
    /* 0x620 */ cFloatMenuItem LightningColourGItem;
    /* 0x654 */ cFloatMenuItem LightningColourBItem;
    /* 0x688 */ cFloatMenuItem LightningColour2RItem;
    /* 0x6BC */ cFloatMenuItem LightningColour2GItem;
    /* 0x6F0 */ cFloatMenuItem LightningColour2BItem;
    /* 0x724 */ cFloatMenuItem LightningColour3RItem;
    /* 0x758 */ cFloatMenuItem LightningColour3GItem;
    /* 0x78C */ cFloatMenuItem LightningColour3BItem;
    /* 0x7C0 */ cIntMenuItem GammaEnableItem;
    /* 0x7F0 */ cFloatMenuItem GammaPowerItem;
    /* 0x824 */ cFloatMenuItem GammaColourRItem;
    /* 0x858 */ cFloatMenuItem GammaColourGItem;
    /* 0x88C */ cFloatMenuItem GammaColourBItem;
    /* 0x8C0 */ cFloatMenuItem GammaFillRItem;
    /* 0x8F4 */ cFloatMenuItem GammaFillGItem;
    /* 0x928 */ cFloatMenuItem GammaFillBItem;
};

class cSplashTogglesMenu : public cMenu {
public:
    // Menu item IDs (PSP names; the PS2 items match them in order).
    enum tMenuIDs {
        ID_Enable = 0,
        ID_Render = 1,
        ID_NumDrops = 2,
        ID_NumIceCrystals = 3,
        ID_PercentageIceCrystal = 4,
        ID_PercentageIceCrystalSpawnChance = 5,
        ID_IceCrystalMinGrouping = 6,
        ID_IceCrystalMaxGrouping = 7,
        ID_MaxSpawnPerCrystal = 8,
        ID_FarthestImpactDistance = 9,
        ID_LowestImpactItensity = 10,
        ID_MinimumSnowfallForImpacts = 11,
        ID_ImpactMultiplier = 12,
        ID_LowestSnowfallAmount = 13,
        ID_SnowfallMultiplier = 14,
        ID_MinVelocityForPushoff = 15,
        ID_DropMinLifeSpan = 16,
        ID_DropMaxLifeSpan = 17,
        ID_DropMinSize = 18,
        ID_DropMaxSize = 19,
        ID_DropMaxWidthHeightDifference = 20,
        ID_DropMinVelocityJiggleX = 21,
        ID_DropMaxVelocityJiggleX = 22,
        ID_DropMinVelocityJiggleY = 23,
        ID_DropMaxVelocityJiggleY = 24,
        ID_DropMinSizeGrowth = 25,
        ID_DropMaxSizeGrowth = 26,
        ID_DropMinPushOffSpeed = 27,
        ID_DropMaxPushOffSpeed = 28,
        ID_DropMaxVelocity = 29,
        ID_DropMinVelocityUsage = 30,
        ID_DropMaxVelocityUsage = 31,
        ID_DropMaxRotationChange = 32,
        ID_DropTintMin = 33,
        ID_DropTintMax = 34,
        ID_CrystalGroupSpacingX = 35,
        ID_CrystalGroupSpacingY = 36,
        ID_CrystalMinLifeSpan = 37,
        ID_CrystalMaxLifeSpan = 38,
        ID_CrystalMinSize = 39,
        ID_CrystalMaxSize = 40,
        ID_CrystalMaxWidthHeightDifference = 41,
        ID_CrystalMinVelocityJiggleX = 42,
        ID_CrystalMaxVelocityJiggleX = 43,
        ID_CrystalMinVelocityJiggleY = 44,
        ID_CrystalMaxVelocityJiggleY = 45,
        ID_CrystalMinJiggleTime = 46,
        ID_CrystalMaxJiggleTime = 47,
        ID_CrystalMinSizeGrowth = 48,
        ID_CrystalMaxSizeGrowth = 49,
        ID_CrystalMinPushOffSpeed = 50,
        ID_CrystalMaxPushOffSpeed = 51,
        ID_CrystalMaxVelocity = 52,
        ID_CrystalMaxRotationChange = 53,
        ID_CrystalTintMin = 54,
        ID_CrystalTintMax = 55,
    };

    cSplashTogglesMenu();
    virtual void onGainFocus(cMenuSys* menuSys);
    virtual void onLoseFocus();

    /* 0x130 */ cNullMenuItem TitleItem;
    /* 0x14C */ cSpaceMenuItem SpaceItem;
    /* 0x164 */ cIntMenuItem EnableItem;
    /* 0x194 */ cIntMenuItem RenderItem;
    /* 0x1C4 */ cIntMenuItem NumDropsItem;
    /* 0x1F4 */ cIntMenuItem NumIceCrystalsItem;
    /* 0x224 */ cFloatMenuItem PercentageIceCrystalItem;
    /* 0x258 */ cFloatMenuItem PercentageIceCrystalSpawnChanceItem;
    /* 0x28C */ cIntMenuItem IceCrystalMinGroupingItem;
    /* 0x2BC */ cIntMenuItem IceCrystalMaxGroupingItem;
    /* 0x2EC */ cIntMenuItem MaxSpawnPerCrystalItem;
    /* 0x31C */ cFloatMenuItem FarthestImpactDistanceItem;
    /* 0x350 */ cFloatMenuItem LowestImpactItensityItem;
    /* 0x384 */ cFloatMenuItem MinimumSnowfallForImpactsItem;
    /* 0x3B8 */ cFloatMenuItem ImpactMultiplierItem;
    /* 0x3EC */ cFloatMenuItem LowestSnowfallAmountItem;
    /* 0x420 */ cFloatMenuItem SnowfallMultiplierItem;
    /* 0x454 */ cFloatMenuItem MinVelocityForPushoffItem;
    /* 0x488 */ cFloatMenuItem DropMinLifeSpanItem;
    /* 0x4BC */ cFloatMenuItem DropMaxLifeSpanItem;
    /* 0x4F0 */ cFloatMenuItem DropMinSizeItem;
    /* 0x524 */ cFloatMenuItem DropMaxSizeItem;
    /* 0x558 */ cFloatMenuItem DropMaxWidthHeightDifferenceItem;
    /* 0x58C */ cFloatMenuItem DropMinVelocityJiggleXItem;
    /* 0x5C0 */ cFloatMenuItem DropMaxVelocityJiggleXItem;
    /* 0x5F4 */ cFloatMenuItem DropMinVelocityJiggleYItem;
    /* 0x628 */ cFloatMenuItem DropMaxVelocityJiggleYItem;
    /* 0x65C */ cFloatMenuItem DropMinSizeGrowthItem;
    /* 0x690 */ cFloatMenuItem DropMaxSizeGrowthItem;
    /* 0x6C4 */ cFloatMenuItem DropMinPushOffSpeedItem;
    /* 0x6F8 */ cFloatMenuItem DropMaxPushOffSpeedItem;
    /* 0x72C */ cFloatMenuItem DropMaxVelocityItem;
    /* 0x760 */ cFloatMenuItem DropMinVelocityUsageItem;
    /* 0x794 */ cFloatMenuItem DropMaxVelocityUsageItem;
    /* 0x7C8 */ cFloatMenuItem DropMaxRotationChangeItem;
    /* 0x7FC */ cARGBMenuItem DropTintMinItem;
    /* 0xE58 */ cARGBMenuItem DropTintMaxItem;
    /* 0x14B4 */ cFloatMenuItem CrystalGroupSpacingXItem;
    /* 0x14E8 */ cFloatMenuItem CrystalGroupSpacingYItem;
    /* 0x151C */ cFloatMenuItem CrystalMinLifeSpanItem;
    /* 0x1550 */ cFloatMenuItem CrystalMaxLifeSpanItem;
    /* 0x1584 */ cFloatMenuItem CrystalMinSizeItem;
    /* 0x15B8 */ cFloatMenuItem CrystalMaxSizeItem;
    /* 0x15EC */ cFloatMenuItem CrystalMaxWidthHeightDifferenceItem;
    /* 0x1620 */ cFloatMenuItem CrystalMinVelocityJiggleXItem;
    /* 0x1654 */ cFloatMenuItem CrystalMaxVelocityJiggleXItem;
    /* 0x1688 */ cFloatMenuItem CrystalMinVelocityJiggleYItem;
    /* 0x16BC */ cFloatMenuItem CrystalMaxVelocityJiggleYItem;
    /* 0x16F0 */ cFloatMenuItem CrystalMinJiggleTimeItem;
    /* 0x1724 */ cFloatMenuItem CrystalMaxJiggleTimeItem;
    /* 0x1758 */ cFloatMenuItem CrystalMinSizeGrowthItem;
    /* 0x178C */ cFloatMenuItem CrystalMaxSizeGrowthItem;
    /* 0x17C0 */ cFloatMenuItem CrystalMinPushOffSpeedItem;
    /* 0x17F4 */ cFloatMenuItem CrystalMaxPushOffSpeedItem;
    /* 0x1828 */ cFloatMenuItem CrystalMaxVelocityItem;
    /* 0x185C */ cFloatMenuItem CrystalMaxRotationChangeItem;
    /* 0x1890 */ cARGBMenuItem CrystalTintMinItem;
    /* 0x1EEC */ cARGBMenuItem CrystalTintMaxItem;
};

class cPowerUpFXTogglesMenu : public cMenu {
public:
    // Menu item IDs (PSP names; the PS2 items match them in order).
    enum tMenuIDs {
        ID_EnableSpeedBoostStreamers = 0,
        ID_EnableSpeedBoostScreenBlur = 1,
        ID_SpeedBoostScreenBlurMaxPercent = 2,
        ID_SpeedBoostScreenBlurIncreaseRate = 3,
        ID_SpeedBoostScreenBlurDecreaseRate = 4,
        ID_SpeedBoostMinSpeed = 5,
        ID_SpeedBoostMaxSpeed = 6,
        ID_MinSpeedBoostTimeBeforeBlur = 7,
        ID_TestTrickBoost = 8,
        ID_EnableSpeedBoostFX = 9,
        ID_UberStateTest = 10,
        ID_SuperUberStateTest = 11,
        ID_TestSpeedBoostRibbon = 12,
        ID_TestRedRibbon = 13,
        ID_TestOrangeRibbon = 14,
    };

    cPowerUpFXTogglesMenu();
    virtual void onGainFocus(cMenuSys* menuSys);
    virtual void onLoseFocus();

    /* 0x130 */ cNullMenuItem TitleItem;
    /* 0x14C */ cSpaceMenuItem SpaceItem;
    /* 0x164 */ cIntMenuItem EnableSpeedBoostStreamersItem;
    /* 0x194 */ cIntMenuItem EnableSpeedBoostScreenBlurItem;
    /* 0x1C4 */ cFloatMenuItem SpeedBoostScreenBlurMaxPercentItem;
    /* 0x1F8 */ cFloatMenuItem SpeedBoostScreenBlurIncreaseRateItem;
    /* 0x22C */ cFloatMenuItem SpeedBoostScreenBlurDecreaseRateItem;
    /* 0x260 */ cFloatMenuItem SpeedBoostMinSpeedItem;
    /* 0x294 */ cFloatMenuItem SpeedBoostMaxSpeedItem;
    /* 0x2C8 */ cIntMenuItem MinSpeedBoostTimeBeforeBlurItem;
    /* 0x2F8 */ cIntMenuItem TestTrickBoostItem;
    /* 0x328 */ cIntMenuItem EnableSpeedBoostFXItem;
    /* 0x358 */ cIntMenuItem UberStateTestItem;
    /* 0x388 */ cIntMenuItem SuperUberStateTestItem;
    /* 0x3B8 */ cIntMenuItem TestSpeedBoostRibbonItem;
    /* 0x3E8 */ cIntMenuItem TestRedRibbonItem;
    /* 0x418 */ cIntMenuItem TestOrangeRibbonItem;
};

class cPathArrowMenu : public cMenu {
public:
    // Menu item IDs (PSP names; the PS2 items match them in order).
    enum tMenuIDs {
        ID_Enable = 0,
        ID_ScaleForwardWidth = 1,
        ID_ScaleMiddleWidth = 2,
        ID_ScaleRearWidth = 3,
        ID_ScaleFowardLength = 4,
        ID_ScaleRearLength = 5,
        ID_ScaleHeight = 6,
        ID_R = 7,
        ID_G = 8,
        ID_B = 9,
        ID_A = 10,
        ID_MoveSpeed = 11,
        ID_DrawSpeed = 12,
        ID_Distance = 13,
        ID_PathId = 14,
        ID_MaxTick = 15,
    };

    cPathArrowMenu();
    virtual void onGainFocus(cMenuSys* menuSys);
    virtual void onLoseFocus();

    /* 0x130 */ cNullMenuItem TitleItem;
    /* 0x14C */ cSpaceMenuItem SpaceItem;
    /* 0x164 */ cIntMenuItem EnableItem;
    /* 0x194 */ cFloatMenuItem ScaleForwardWidthItem;
    /* 0x1C8 */ cFloatMenuItem ScaleMiddleWidthItem;
    /* 0x1FC */ cFloatMenuItem ScaleRearWidthItem;
    /* 0x230 */ cFloatMenuItem ScaleFowardLengthItem;
    /* 0x264 */ cFloatMenuItem ScaleRearLengthItem;
    /* 0x298 */ cFloatMenuItem ScaleHeightItem;
    /* 0x2CC */ cIntMenuItem RItem;
    /* 0x2FC */ cIntMenuItem GItem;
    /* 0x32C */ cIntMenuItem BItem;
    /* 0x35C */ cIntMenuItem AItem;
    /* 0x38C */ cFloatMenuItem MoveSpeedItem;
    /* 0x3C0 */ cFloatMenuItem DrawSpeedItem;
    /* 0x3F4 */ cFloatMenuItem DistanceItem;
    /* 0x428 */ cIntMenuItem PathIdItem;
    /* 0x458 */ cIntMenuItem MaxTickItem;
};

#endif /* MAIN_VISUALEFFECTSMENU_H */
