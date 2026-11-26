#ifndef BE_BEINTOPTION_H
#define BE_BEINTOPTION_H

#include "common.h"
#include "be/beintplayer.h"

// The saved options. The PS2 record differs from the PSP build's (tBEOptionDB): its HUD detail is in the top
// two bits of the first word, behind 30 bits of other settings. Only what decompiled code uses is declared.
struct tBEOptionDB {
    /* 0x00 */ unsigned int OtherSettings : 30;
    /* 0x00 */ unsigned int iHUDDetail : 2;
    /* 0x04 */ char Unknown04[0x3];
    /* 0x07 */ char QuickKeyMessage[10][64];
    /* 0x287 */ char Unknown287[0x1];
};

// The back end's options (controls, HUD, game and sound settings). Only what decompiled code uses is
// declared.
class cBEOptionInterface : public cBEInterface {
public:
    virtual void submit();
    virtual void discard();
    void revert();
    void defaultCtrl();
    void defaultHUD();
    void defaultGame();
    void defaultSound();

    static cBEOptionInterface* getThis();

    static cBEOptionInterface* instance;
    static tBEOptionDB mOption;
    unsigned int getDefaultQuickKeyMessageHashValue(int message);
    char* getQuickKeyMessage(int message);
};

#endif /* BE_BEINTOPTION_H */
