#ifndef FE_FEPOPUPMULTIPLAYERMODE_H
#define FE_FEPOPUPMULTIPLAYERMODE_H

#include "ui/uistate.h"

// The popup that picks the multiplayer mode. Only the parts used by decompiled code are declared.
class cFEPopupSelectMultiplayerMode : public cUIState {
public:
    cFEPopupSelectMultiplayerMode(cUIEngine* engine, cUIState* parent) : cUIState(engine, parent) { mMultiMode = 0; }
    virtual ~cFEPopupSelectMultiplayerMode();
    virtual void onCreateScreen();
    virtual bool onGainTransition(bool gained);
    virtual void onWidgetCreate(cUIThing* widget);
    virtual void* getData(int);
    virtual bool onLoseTransition();
    virtual void onWidgetEvent(cUIThing* widget, unsigned int event);
    virtual int onWidgetMenu(cUIMenu* menu, unsigned int message, unsigned int index);

    /* 0x48 */ char mMultiMode;
};

#endif /* FE_FEPOPUPMULTIPLAYERMODE_H */
