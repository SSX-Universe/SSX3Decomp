#ifndef MAIN_AIVISUALEFFECTSMENU_H
#define MAIN_AIVISUALEFFECTSMENU_H

#include "common.h"
#include "util/menu.h"

// The avalanche page of the AI visual effects debug menu: an item for each of cAvalanche's tuning values. Size 0x7B0.
class cAvalancheMenu : public cMenu {
public:
    // Menu item IDs (PSP names; the PS2 items match them in order).
    enum tMenuIDs {
        ID_Enable = 0,
        ID_Recalc = 1,
        ID_Brightness = 2,
        ID_UseLightMapColour = 3,
        ID_UseEndColour = 4,
        ID_SquareLerp = 5,
        ID_Save = 6,
        ID_Load = 7,
        ID_MinImpactVelocity = 8,
        ID_RenderEmitters = 9,
        ID_RenderLines = 10,
        ID_Trigger = 11,
        ID_Update = 12,
        ID_UpdateTimeStep = 13,
        ID_RotationalVelocityScale = 14,
        ID_RandomBounceChance = 15,
        ID_RandomBounceVelocityScaleXY = 16,
        ID_RandomBounceVelocityScaleZ = 17,
        ID_RandomBounceVelocityScale = 18,
        ID_AvalancheId = 19,
        ID_Gravity = 20,
        ID_VelocityDamping = 21,
        ID_NormalVelocityScale = 22,
        ID_ForwardVelocityScale = 23,
        ID_NormalToForwardScale = 24,
        ID_MaxVelocity = 25,
        ID_Damping = 26,
        ID_NumParticles = 27,
        ID_DefaultSize = 28,
        ID_PatchColourScale = 29,
        ID_PatchColourScale2 = 30,
        ID_Seed = 31,
    };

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
    // Menu item IDs (PSP names; the PS2 items match them in order).
    enum tMenuIDs {
        ID_Avalanche = 0,
    };

    cAIVisualEffectsMainMenu();
    virtual void onGainFocus(cMenuSys* menuSys);
    virtual void onLoseFocus();

    /* 0x130 */ cNullMenuItem TitleItem;
    /* 0x14C */ cSpaceMenuItem SpaceItem;
    /* 0x164 */ cSubMenuItem AvalancheItem;
};

#endif /* MAIN_AIVISUALEFFECTSMENU_H */
