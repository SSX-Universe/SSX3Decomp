#ifndef BE_BEINTOPTION_H
#define BE_BEINTOPTION_H

#include "common.h"

// The back end's options (controls, HUD, game and sound settings). Only what decompiled code uses is
// declared.
class cBEOptionInterface {
public:
    void revert();
    void defaultCtrl();
    void defaultHUD();
    void defaultGame();
    void defaultSound();
    unsigned int getDefaultQuickKeyMessageHashValue(int message);
};

#endif /* BE_BEINTOPTION_H */
