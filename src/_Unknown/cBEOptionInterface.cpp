#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "beintoption.h"
#endif
#include "be/beintoption.h"
#include <string.h>

INCLUDE_ASM("_Unknown/cBEOptionInterface", purgeInterface__18cBEOptionInterface);
#ifdef SKIP_ASM
void cBEOptionInterface::purgeInterface()
{
    operator delete(instance);
    instance = 0;
}
#endif

// The two inlines below are out-of-line copies (#pragma implementation).
INCLUDE_ASM("_Unknown/cBEOptionInterface", getOptions__C18cBEOptionInterface);

INCLUDE_ASM("_Unknown/cBEOptionInterface", setOptions__18cBEOptionInterfaceRC11tBEOptionDB);

INCLUDE_ASM("_Unknown/cBEOptionInterface", setUseMetricUnits__18cBEOptionInterfaceb);
#ifdef SKIP_ASM
void cBEOptionInterface::setUseMetricUnits(bool use)
{
    mOption.iUseMetricUnits = use != 0;
}
#endif

INCLUDE_ASM("_Unknown/cBEOptionInterface", setUseWidescreen__18cBEOptionInterfaceUc);
#ifdef SKIP_ASM
void cBEOptionInterface::setUseWidescreen(unsigned char widescreen)
{
    mOption.iUseWidescreen = widescreen;
}
#endif

INCLUDE_ASM("_Unknown/cBEOptionInterface", setLanguage__18cBEOptionInterfaceUc);
#ifdef SKIP_ASM
void cBEOptionInterface::setLanguage(unsigned char language)
{
    mOption.iLanguage = language;
}
#endif

INCLUDE_ASM("_Unknown/cBEOptionInterface", setBrightness__18cBEOptionInterfaceUc);
#ifdef SKIP_ASM
void cBEOptionInterface::setBrightness(unsigned char brightness)
{
    mOption.iBrightness = brightness;
}
#endif

INCLUDE_ASM("_Unknown/cBEOptionInterface", setReplayOption__18cBEOptionInterfaceUc);
#ifdef SKIP_ASM
void cBEOptionInterface::setReplayOption(unsigned char option)
{
    mOption.iReplayOption = option;
}
#endif

INCLUDE_ASM("_Unknown/cBEOptionInterface", getUseAutoLoad__18cBEOptionInterface);
#ifdef SKIP_ASM
bool cBEOptionInterface::getUseAutoLoad()
{
    return false;
}
#endif

INCLUDE_ASM("_Unknown/cBEOptionInterface", getLanguage__18cBEOptionInterface);
#ifdef SKIP_ASM
unsigned char cBEOptionInterface::getLanguage()
{
    return mOption.iLanguage;
}
#endif

INCLUDE_ASM("_Unknown/cBEOptionInterface", setSoundMode__18cBEOptionInterfaceUc);
#ifdef SKIP_ASM
void cBEOptionInterface::setSoundMode(unsigned char mode)
{
    mOption.iSoundMode = mode;
}
#endif

INCLUDE_ASM("_Unknown/cBEOptionInterface", setAudioMix__18cBEOptionInterfaceUc);
#ifdef SKIP_ASM
void cBEOptionInterface::setAudioMix(unsigned char mix)
{
    mOption.iAudioMix = mix;
}
#endif

INCLUDE_ASM("_Unknown/cBEOptionInterface", setRadioBigVolume__18cBEOptionInterfaceUc);
#ifdef SKIP_ASM
void cBEOptionInterface::setRadioBigVolume(unsigned char volume)
{
    mOption.iRadioBigVolume = volume;
}
#endif

INCLUDE_ASM("_Unknown/cBEOptionInterface", setCharacterVolume__18cBEOptionInterfaceUc);
#ifdef SKIP_ASM
void cBEOptionInterface::setCharacterVolume(unsigned char volume)
{
    mOption.iCharVolume = volume;
}
#endif

INCLUDE_ASM("_Unknown/cBEOptionInterface", setSFXVolume__18cBEOptionInterfaceUc);
#ifdef SKIP_ASM
void cBEOptionInterface::setSFXVolume(unsigned char volume)
{
    mOption.iSFXVolume = volume;
}
#endif

INCLUDE_ASM("_Unknown/cBEOptionInterface", setUseArcadeSFX__18cBEOptionInterfaceb);
#ifdef SKIP_ASM
void cBEOptionInterface::setUseArcadeSFX(bool use)
{
    mOption.iUseArcadeSFX = use != 0;
}
#endif

INCLUDE_ASM("_Unknown/cBEOptionInterface", setUseDJSpeechSFX__18cBEOptionInterfaceb);
#ifdef SKIP_ASM
void cBEOptionInterface::setUseDJSpeechSFX(bool use)
{
    mOption.iUseDJSpeech = use != 0;
}
#endif

INCLUDE_ASM("_Unknown/cBEOptionInterface", setUseVOIP__18cBEOptionInterfaceb);
#ifdef SKIP_ASM
void cBEOptionInterface::setUseVOIP(bool use)
{
    mOption.iUseVOIP = use != 0;
}
#endif

INCLUDE_ASM("_Unknown/cBEOptionInterface", getSoundMode__18cBEOptionInterface);
#ifdef SKIP_ASM
unsigned char cBEOptionInterface::getSoundMode()
{
    return mOption.iSoundMode;
}
#endif

INCLUDE_ASM("_Unknown/cBEOptionInterface", getAudioMix__18cBEOptionInterface);
#ifdef SKIP_ASM
unsigned char cBEOptionInterface::getAudioMix()
{
    return mOption.iAudioMix;
}
#endif

INCLUDE_ASM("_Unknown/cBEOptionInterface", getRadioBigVolume__18cBEOptionInterface);
#ifdef SKIP_ASM
unsigned char cBEOptionInterface::getRadioBigVolume()
{
    return mOption.iRadioBigVolume;
}
#endif

INCLUDE_ASM("_Unknown/cBEOptionInterface", getCharacterVolume__18cBEOptionInterface);
#ifdef SKIP_ASM
unsigned char cBEOptionInterface::getCharacterVolume()
{
    return mOption.iCharVolume;
}
#endif

INCLUDE_ASM("_Unknown/cBEOptionInterface", getSFXVolume__18cBEOptionInterface);
#ifdef SKIP_ASM
unsigned char cBEOptionInterface::getSFXVolume()
{
    return mOption.iSFXVolume;
}
#endif

INCLUDE_ASM("_Unknown/cBEOptionInterface", getUseArcadeSFX__18cBEOptionInterface);
#ifdef SKIP_ASM
bool cBEOptionInterface::getUseArcadeSFX()
{
    return mOption.iUseArcadeSFX;
}
#endif

INCLUDE_ASM("_Unknown/cBEOptionInterface", getUseDJSpeechSFX__18cBEOptionInterface);
#ifdef SKIP_ASM
bool cBEOptionInterface::getUseDJSpeechSFX()
{
    return mOption.iUseDJSpeech;
}
#endif

INCLUDE_ASM("_Unknown/cBEOptionInterface", getUseVOIP__18cBEOptionInterface);
#ifdef SKIP_ASM
bool cBEOptionInterface::getUseVOIP()
{
    return mOption.iUseVOIP;
}
#endif

INCLUDE_ASM("_Unknown/cBEOptionInterface", setQuickKeyMessage__18cBEOptionInterfaceiPCc);
#ifdef SKIP_ASM
void cBEOptionInterface::setQuickKeyMessage(int message, const char* text)
{
    strcpy(mOption.QuickKeyMessage[message], text);
}
#endif

INCLUDE_ASM("_Unknown/cBEOptionInterface", setHUDDetail__18cBEOptionInterfacei);
#ifdef SKIP_ASM
void cBEOptionInterface::setHUDDetail(int detail)
{
    mOption.iHUDDetail = detail;
}
#endif

INCLUDE_ASM("_Unknown/cBEOptionInterface", setVtDelta__18cBEOptionInterfacei);
#ifdef SKIP_ASM
void cBEOptionInterface::setVtDelta(int delta)
{
    mOption.iVtDelta = delta;
}
#endif

INCLUDE_ASM("_Unknown/cBEOptionInterface", setHzDelta__18cBEOptionInterfacei);
#ifdef SKIP_ASM
void cBEOptionInterface::setHzDelta(int delta)
{
    mOption.iHzDelta = delta;
}
#endif

INCLUDE_ASM("_Unknown/cBEOptionInterface", setOptionActive__18cBEOptionInterfaceb);
#ifdef SKIP_ASM
void cBEOptionInterface::setOptionActive(bool value)
{
    instance->bIsActive = value;
}
#endif

// The default constructor, an out-of-line copy (#pragma implementation).
INCLUDE_ASM("_Unknown/cBEOptionInterface", __18cBEOptionInterface);
