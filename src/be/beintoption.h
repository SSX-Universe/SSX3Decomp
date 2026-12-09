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


// Out-of-line copies in inline/beintoption_15BD30 (#pragma implementation).

inline void cBEOptionInterface::purgeInterface()
{
    operator delete(instance);
    instance = 0;
}

inline void cBEOptionInterface::setUseMetricUnits(bool use)
{
    mOption.iUseMetricUnits = use != 0;
}

inline void cBEOptionInterface::setUseWidescreen(unsigned char widescreen)
{
    mOption.iUseWidescreen = widescreen;
}

inline void cBEOptionInterface::setLanguage(unsigned char language)
{
    mOption.iLanguage = language;
}

inline void cBEOptionInterface::setBrightness(unsigned char brightness)
{
    mOption.iBrightness = brightness;
}

inline void cBEOptionInterface::setReplayOption(unsigned char option)
{
    mOption.iReplayOption = option;
}

inline bool cBEOptionInterface::getUseAutoLoad()
{
    return false;
}

inline unsigned char cBEOptionInterface::getLanguage()
{
    return mOption.iLanguage;
}

inline void cBEOptionInterface::setSoundMode(unsigned char mode)
{
    mOption.iSoundMode = mode;
}

inline void cBEOptionInterface::setAudioMix(unsigned char mix)
{
    mOption.iAudioMix = mix;
}

inline void cBEOptionInterface::setRadioBigVolume(unsigned char volume)
{
    mOption.iRadioBigVolume = volume;
}

inline void cBEOptionInterface::setCharacterVolume(unsigned char volume)
{
    mOption.iCharVolume = volume;
}

inline void cBEOptionInterface::setSFXVolume(unsigned char volume)
{
    mOption.iSFXVolume = volume;
}

inline void cBEOptionInterface::setUseArcadeSFX(bool use)
{
    mOption.iUseArcadeSFX = use != 0;
}

inline void cBEOptionInterface::setUseDJSpeechSFX(bool use)
{
    mOption.iUseDJSpeech = use != 0;
}

inline void cBEOptionInterface::setUseVOIP(bool use)
{
    mOption.iUseVOIP = use != 0;
}

inline unsigned char cBEOptionInterface::getSoundMode()
{
    return mOption.iSoundMode;
}

inline unsigned char cBEOptionInterface::getAudioMix()
{
    return mOption.iAudioMix;
}

inline unsigned char cBEOptionInterface::getRadioBigVolume()
{
    return mOption.iRadioBigVolume;
}

inline unsigned char cBEOptionInterface::getCharacterVolume()
{
    return mOption.iCharVolume;
}

inline unsigned char cBEOptionInterface::getSFXVolume()
{
    return mOption.iSFXVolume;
}

inline bool cBEOptionInterface::getUseArcadeSFX()
{
    return mOption.iUseArcadeSFX;
}

inline bool cBEOptionInterface::getUseDJSpeechSFX()
{
    return mOption.iUseDJSpeech;
}

inline bool cBEOptionInterface::getUseVOIP()
{
    return mOption.iUseVOIP;
}

inline void cBEOptionInterface::setQuickKeyMessage(int message, const char* text)
{
    strcpy(mOption.QuickKeyMessage[message], text);
}

inline void cBEOptionInterface::setHUDDetail(int detail)
{
    mOption.iHUDDetail = detail;
}

inline void cBEOptionInterface::setVtDelta(int delta)
{
    mOption.iVtDelta = delta;
}

inline void cBEOptionInterface::setHzDelta(int delta)
{
    mOption.iHzDelta = delta;
}

inline void cBEOptionInterface::setOptionActive(bool value)
{
    instance->bIsActive = value;
}

#endif /* BE_BEINTOPTION_H */
