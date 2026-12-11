#ifndef MAIN_PRESTARTSCREEN_H
#define MAIN_PRESTARTSCREEN_H

#pragma interface

#include "common.h"
#include "bx/appmodule.h"

class cInitLoadScreen;

// The first screen shown at boot. Size 0xC.
class cPreStartScreen : public cAppModule {
public:
    cPreStartScreen();
    virtual ~cPreStartScreen();
    bool render();
    bool loseFocus();
    void load();
    void update();

    /* 0x4 */ float progressivetimer;
    /* 0x8 */ cInitLoadScreen* nextscreen;
};


// Out-of-line copies in inline/cPreStartScreen_243A80 (#pragma implementation).

inline cPreStartScreen::~cPreStartScreen() {}

inline void cPreStartScreen::load() {}

#endif /* MAIN_PRESTARTSCREEN_H */
