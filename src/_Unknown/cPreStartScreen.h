#ifndef CPRESTARTSCREEN_H
#define CPRESTARTSCREEN_H

#pragma interface

#include "common.h"
#include "_Unknown/cAppModule.h"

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

#endif /* CPRESTARTSCREEN_H */
