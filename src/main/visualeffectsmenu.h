#ifndef MAIN_VISUALEFFECTSMENU_H
#define MAIN_VISUALEFFECTSMENU_H

#include "common.h"
#include "util/menu.h"

class cBoardTrailMenu : public cMenu {
public:
    virtual void onGainFocus(cMenuSys* menuSys);
    virtual ~cBoardTrailMenu();
    virtual void onLoseFocus();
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

// Debug menu pages whose members are not declared yet.
class cVisualEffectsMainMenu : public cMenu {
public:
    virtual ~cVisualEffectsMainMenu();
    virtual void onGainFocus(cMenuSys* menuSys);
    virtual void onLoseFocus();
};

class cRenderTogglesMenu : public cMenu {
public:
    virtual ~cRenderTogglesMenu();
    virtual void onGainFocus(cMenuSys* menuSys);
    virtual void onLoseFocus();
};

class cVisualEffectsTestMenu : public cMenu {
public:
    virtual ~cVisualEffectsTestMenu();
    virtual void onGainFocus(cMenuSys* menuSys);
    virtual void onLoseFocus();
};

class cLightGlowMenu : public cMenu {
public:
    virtual ~cLightGlowMenu();
    virtual void onGainFocus(cMenuSys* menuSys);
    virtual void onLoseFocus();
};

class cScreenTintMenu : public cMenu {
public:
    virtual ~cScreenTintMenu();
    virtual void onGainFocus(cMenuSys* menuSys);
    virtual void onLoseFocus();
};

class cSplashTogglesMenu : public cMenu {
public:
    virtual ~cSplashTogglesMenu();
    virtual void onGainFocus(cMenuSys* menuSys);
    virtual void onLoseFocus();
};

class cPowerUpFXTogglesMenu : public cMenu {
public:
    virtual ~cPowerUpFXTogglesMenu();
    virtual void onGainFocus(cMenuSys* menuSys);
    virtual void onLoseFocus();
};

class cPathArrowMenu : public cMenu {
public:
    virtual ~cPathArrowMenu();
    virtual void onGainFocus(cMenuSys* menuSys);
    virtual void onLoseFocus();
};

#endif /* MAIN_VISUALEFFECTSMENU_H */
