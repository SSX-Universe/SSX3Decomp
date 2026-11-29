#ifndef MAIN_VISUALEFFECTSMENU_H
#define MAIN_VISUALEFFECTSMENU_H

#include "common.h"
#include "util/menu.h"

class cBoardTrailMenu : public cMenu {
public:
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

#endif /* MAIN_VISUALEFFECTSMENU_H */
