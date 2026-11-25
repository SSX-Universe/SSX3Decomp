#ifndef FE_FEFULLKEYBOARD_H
#define FE_FEFULLKEYBOARD_H

#include "common.h"

// The on-screen full keyboard. Only the members used by decompiled code are declared.
class cKeyboardPopup {
public:
    void setMaxCharacters(int iMaxCharacters);

    /* 0x00 */ char Unknown00[0x60];
    /* 0x60 */ int miMaxCharacters;
};

#endif /* FE_FEFULLKEYBOARD_H */
