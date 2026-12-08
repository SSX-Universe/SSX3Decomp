#ifndef BE_BEINTOPTION_H
#define BE_BEINTOPTION_H
#pragma interface

#include "common.h"
#include "be/beintplayer.h"

// tBEOptionDB, the saved options, is in be/belibrary.h (cBELibrary::optionDB needs the complete type).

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
    // The setters (PSP names and order; each writes the PS2 field of the same name).
    void setUseMetricUnits(bool use);
    void setUseWidescreen(unsigned char widescreen);
    void setLanguage(unsigned char language);
    void setBrightness(unsigned char brightness);
    void setReplayOption(unsigned char option);
    void setSoundMode(unsigned char mode);
    void setAudioMix(unsigned char mix);
    void setRadioBigVolume(unsigned char volume);
    void setCharacterVolume(unsigned char volume);
    void setSFXVolume(unsigned char volume);
    void setUseArcadeSFX(bool use);
    void setUseDJSpeechSFX(bool use);
    void setUseVOIP(bool use);
    void setQuickKeyMessage(int message, const char* text);
    void resetQuickKey(int message); // names by PSP order; 0x14F758 loops over the ten messages
    void resetAllQuickKeys();
    void setHUDDetail(int detail);

    cBEOptionInterface() : cBEInterface(kNoInit) {}
    static cBEOptionInterface* getThis();
    tBEOptionDB getOptions() const { return mOption; }
    void setOptions(const tBEOptionDB& options) { mOption = options; } // descriptive: no PSP copy

    static cBEOptionInterface* instance;
    static tBEOptionDB mOption;
    unsigned int getDefaultQuickKeyMessageHashValue(int message);
    char* getQuickKeyMessage(int message);
    static void purgeInterface();
    static void setOptionActive(bool value);
    bool getUseAutoLoad();
    unsigned char getLanguage();
    unsigned char getSoundMode();
    unsigned char getAudioMix();
    unsigned char getRadioBigVolume();
    unsigned char getCharacterVolume();
    unsigned char getSFXVolume();
    bool getUseArcadeSFX();
    bool getUseDJSpeechSFX();
    bool getUseVOIP();
    void setVtDelta(int delta);
    void setHzDelta(int delta);
};

// A second copy of the options, filled by submit (name unknown; see docs/unnamed_symbols.md).

#endif /* BE_BEINTOPTION_H */
