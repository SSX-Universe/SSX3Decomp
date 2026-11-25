#ifndef FE_FEFULLKEYBOARD_H
#define FE_FEFULLKEYBOARD_H

#include "common.h"

class cUIThing;
class cUIEngine;

// The on-screen full keyboard. Only the members used by decompiled code are declared.
class cKeyboardPopup {
public:
    void setMaxCharacters(int iMaxCharacters);
    bool allowSelection(int iKey, bool* bOtherState);
    void kbMoveDown(bool wrap);
    void checkAndFixConflict();
    void moveUpRows();
    void moveDownRows();
    void skipRowToTop();
    void setPasswordText(char* szText);
    void onWidgetEvent(cUIThing* pWidget, unsigned int event);

    /* 0x00 */ char Unknown00[0x10];
    /* 0x10 */ cUIEngine* mpEngine; // cUIState base
    /* 0x14 */ char Unknown14[0x4C];
    /* 0x60 */ int miMaxCharacters;
    /* 0x64 */ char Unknown64[0x90];
    /* 0xF4 */ char mszPasswordString[64];
    /* 0x134 */ char Unknown134[0xC];
    /* 0x140 */ int miCurrentKey;
};

#endif /* FE_FEFULLKEYBOARD_H */
