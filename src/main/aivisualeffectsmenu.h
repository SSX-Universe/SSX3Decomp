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

#endif /* MAIN_AIVISUALEFFECTSMENU_H */
