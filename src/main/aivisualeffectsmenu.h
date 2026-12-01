#ifndef MAIN_AIVISUALEFFECTSMENU_H
#define MAIN_AIVISUALEFFECTSMENU_H

#include "common.h"
#include "util/menu.h"

// The avalanche page of the AI visual effects debug menu: an item for each of cAvalanche's tuning values. Size 0x7B0.
class cAvalancheMenu : public cMenu {
public:
    cAvalancheMenu();
    virtual void onGainFocus(cMenuSys* menuSys);
    virtual void onLoseFocus();

    /* 0x130 */ cNullMenuItem TitleItem;
    /* 0x14C */ cSpaceMenuItem SpaceItem;
    /* 0x164 */ cIntMenuItem EnableItem;
    /* 0x194 */ cIntMenuItem RecalcItem;
    /* 0x1C4 */ cFloatMenuItem BrightnessItem;
    /* 0x1F8 */ cIntMenuItem UseLightMapColourItem;
    /* 0x228 */ cIntMenuItem UseEndColourItem;
    /* 0x258 */ cIntMenuItem SquareLerpItem;
    /* 0x288 */ cIntMenuItem SaveItem;
    /* 0x2B8 */ cIntMenuItem LoadItem;
    /* 0x2E8 */ cFloatMenuItem MinImpactVelocityItem;
    /* 0x31C */ cIntMenuItem RenderEmittersItem;
    /* 0x34C */ cIntMenuItem RenderLinesItem;
    /* 0x37C */ cIntMenuItem TriggerItem;
    /* 0x3AC */ cIntMenuItem UpdateItem;
    /* 0x3DC */ cFloatMenuItem UpdateTimeStepItem;
    /* 0x410 */ cFloatMenuItem RotationalVelocityScaleItem;
    /* 0x444 */ cFloatMenuItem RandomBounceChanceItem;
    /* 0x478 */ cFloatMenuItem RandomBounceVelocityScaleXYItem;
    /* 0x4AC */ cFloatMenuItem RandomBounceVelocityScaleZItem;
    /* 0x4E0 */ cFloatMenuItem RandomBounceVelocityScaleItem;
    /* 0x514 */ cIntMenuItem AvalancheIdItem;
    /* 0x544 */ cFloatMenuItem GravityItem;
    /* 0x578 */ cFloatMenuItem VelocityDampingItem;
    /* 0x5AC */ cFloatMenuItem NormalVelocityScaleItem;
    /* 0x5E0 */ cFloatMenuItem ForwardVelocityScaleItem;
    /* 0x614 */ cFloatMenuItem NormalToForwardScaleItem;
    /* 0x648 */ cFloatMenuItem MaxVelocityItem;
    /* 0x67C */ cFloatMenuItem DampingItem;
    /* 0x6B0 */ cIntMenuItem NumParticlesItem;
    /* 0x6E0 */ cFloatMenuItem DefaultSizeItem;
    /* 0x714 */ cFloatMenuItem PatchColourScaleItem;
    /* 0x748 */ cFloatMenuItem PatchColourScale2Item;
    /* 0x77C */ cFloatMenuItem SeedItem;
};

// The AI visual effects debug menu (PSP member names). Size 0x180.
class cAIVisualEffectsMainMenu : public cMenu {
public:
    cAIVisualEffectsMainMenu();
    virtual void onGainFocus(cMenuSys* menuSys);
    virtual void onLoseFocus();

    /* 0x130 */ cNullMenuItem TitleItem;
    /* 0x14C */ cSpaceMenuItem SpaceItem;
    /* 0x164 */ cSubMenuItem AvalancheItem;
};

#endif /* MAIN_AIVISUALEFFECTSMENU_H */
