#ifndef MAIN_AIVISUALEFFECTSMENU_H
#define MAIN_AIVISUALEFFECTSMENU_H

#include "common.h"
#include "util/menu.h"

// The avalanche page of the AI visual effects debug menu. Only the members used by decompiled code are declared.
class cAvalancheMenu : public cMenu {
public:
    virtual ~cAvalancheMenu();
    virtual void onGainFocus(cMenuSys* menuSys);
    virtual void onLoseFocus();
};

// The AI visual effects debug menu (PSP member names). Size 0x180.
class cAIVisualEffectsMainMenu : public cMenu {
public:
    cAIVisualEffectsMainMenu();
    virtual ~cAIVisualEffectsMainMenu();
    virtual void onGainFocus(cMenuSys* menuSys);
    virtual void onLoseFocus();

    /* 0x130 */ cNullMenuItem TitleItem;
    /* 0x14C */ cSpaceMenuItem SpaceItem;
    /* 0x164 */ cSubMenuItem AvalancheItem;
};

#endif /* MAIN_AIVISUALEFFECTSMENU_H */
