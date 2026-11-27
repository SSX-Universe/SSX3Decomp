#ifndef BE_BEINTOPTION_H
#define BE_BEINTOPTION_H

#include "common.h"
#include "be/beintplayer.h"

// The saved options. The PS2 record differs from the PSP build's (tBEOptionDB): its HUD detail is in the top
// two bits of the first word, behind 30 bits of other settings. Only what decompiled code uses is declared.
struct tBEOptionDB {
    // PSP names for the sound settings, which the PS2 keeps in the same order.
    /* 0x00 */ unsigned int iRadioBigVolume : 4;
    /* 0x00 */ unsigned int iCharVolume : 4;
    /* 0x00 */ unsigned int iSFXVolume : 4;
    /* 0x00 */ unsigned int iSoundMode : 2;
    /* 0x00 */ unsigned int iAudioMix : 2;
    /* 0x00 */ unsigned int iUseArcadeSFX : 1;
    /* 0x00 */ unsigned int iUseDJSpeech : 1;
    /* 0x00 */ unsigned int iUseVOIP : 1;
    /* 0x00 */ unsigned int iUseMetricUnits : 1;
    /* 0x00 */ unsigned int iUseWidescreen : 2;
    /* 0x00 */ unsigned int iLanguage : 3;
    /* 0x00 */ unsigned int iBrightness : 4;
    /* 0x00 */ unsigned int iReplayOption : 1;
    /* 0x00 */ unsigned int iHUDDetail : 2;
    /* 0x04 */ unsigned int Unknown04 : 2; // reset with the sound settings
    /* 0x05 */ signed char iVtDelta;
    /* 0x06 */ signed char iHzDelta;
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
    tBEOptionDB getOptions() const { return mOption; }

    static cBEOptionInterface* instance;
    static tBEOptionDB mOption;
    unsigned int getDefaultQuickKeyMessageHashValue(int message);
    char* getQuickKeyMessage(int message);
};

// A second copy of the options, filled by submit (name unknown; see docs/unnamed_symbols.md).
extern tBEOptionDB D_00535898;

#endif /* BE_BEINTOPTION_H */
