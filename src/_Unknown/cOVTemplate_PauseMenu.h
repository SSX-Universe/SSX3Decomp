#ifndef COVTEMPLATE_PAUSEMENU_H
#define COVTEMPLATE_PAUSEMENU_H

#include "common.h"

class cUIState;
class cUIInput;

class cOVTemplate_PauseMenu {
public:
    void onLoseFocus(cUIState *);
    bool onInputBegin(cUIInput* pInput);
};

#endif /* COVTEMPLATE_PAUSEMENU_H */
