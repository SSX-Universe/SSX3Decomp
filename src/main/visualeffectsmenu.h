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
    virtual void onGainFocus(cMenuSys* menuSys);
    virtual ~cSnowfallTogglesMenu();
    virtual void onLoseFocus();
};

// The plants page of the visual effects debug menu. Only the members used by decompiled code are declared.
class cPlantsMenu : public cMenu {
public:
    virtual ~cPlantsMenu();
    virtual void onGainFocus(cMenuSys* menuSys);
};

// The cloth flags page.
class cFlagsMenu : public cMenu {
public:
    cFlagsMenu();
    virtual ~cFlagsMenu();

    /* 0x130 */ cNullMenuItem TitleItem;
    /* 0x14C */ cSpaceMenuItem SpaceItem;
    /* 0x164 */ cIntMenuItem EnableUpdateItem;
    /* 0x194 */ cIntMenuItem EnableRenderItem;
};

#endif /* MAIN_VISUALEFFECTSMENU_H */
