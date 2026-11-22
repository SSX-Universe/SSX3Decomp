#ifndef MAIN_GAMESTATE_H
#define MAIN_GAMESTATE_H

#include "common.h"

class cUIThing;

class cGameState {
public:
    bool isPreloadComplete();
    void loseFocus();
    void onWidgetEvent(cUIThing *, unsigned int);
    void preloadCancel();
    void preloadInit();
    void preloadUpdate();
};

#endif /* MAIN_GAMESTATE_H */
