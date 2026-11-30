#ifndef MAIN_VISUALEFFECTSMENU_H
#define MAIN_VISUALEFFECTSMENU_H

#include "common.h"
#include "util/menu.h"

class cBoardTrailMenu : public cMenu {
public:
    cBoardTrailMenu();
    virtual ~cBoardTrailMenu();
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
    cSnowfallTogglesMenu();
    virtual void onGainFocus(cMenuSys* menuSys);
    virtual ~cSnowfallTogglesMenu();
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
    cPlantsMenu();
    virtual ~cPlantsMenu();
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
    cFlagsMenu();
    virtual ~cFlagsMenu();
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
    cHeightFogMenu();
    virtual ~cHeightFogMenu();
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
    cTubeMenu();
    virtual ~cTubeMenu();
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
    cSnowSurfaceMenu();
    virtual ~cSnowSurfaceMenu();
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
    cShadowMenu();
    virtual ~cShadowMenu();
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
    virtual ~cDetailSystemMenu();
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
    virtual ~cDepthFogMenu();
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
    cShellRendererMenu();
    virtual ~cShellRendererMenu();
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
    cRenderTogglesMenu();
    virtual ~cRenderTogglesMenu();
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
    cVisualEffectsTestMenu();
    virtual ~cVisualEffectsTestMenu();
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
    cLightGlowMenu();
    virtual ~cLightGlowMenu();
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
    cScreenTintMenu();
    virtual ~cScreenTintMenu();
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
    cSplashTogglesMenu();
    virtual ~cSplashTogglesMenu();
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
    cPowerUpFXTogglesMenu();
    virtual ~cPowerUpFXTogglesMenu();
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
    cPathArrowMenu();
    virtual ~cPathArrowMenu();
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
