#include "common.h"
#include "bx/memman.h"
#include "be/beintoption.h"
#include "be/berules.h"
#include "main/ssxapp.h"
#include "util/consoleconfig.h"
#include "bx/hashname.h"
#include "ustr.h"
#include "fe/felocale.h"
#include <stdio.h>
#include <string.h>

INCLUDE_ASM("be/beintoption", getThis__18cBEOptionInterface);
#ifdef SKIP_ASM
// The options interface singleton, created on first use.
cBEOptionInterface* cBEOptionInterface::getThis()
{
    if (instance == 0) {
        cBEOptionInterface* option = new ("BEOptionInt", 0, 0) cBEOptionInterface;
        instance = option;
        option->bIsActive = false;
        option->revert();
    }
    return instance;
}
#endif

INCLUDE_ASM("be/beintoption", submit__18cBEOptionInterface);
#ifdef SKIP_ASM
void cBEOptionInterface::submit()
{
    cBELibrary::optionDB = mOption;
}
#endif

INCLUDE_ASM("be/beintoption", discard__18cBEOptionInterface);
#ifdef SKIP_ASM
void cBEOptionInterface::discard()
{
    mOption = cBELibrary::optionDB;
}
#endif

INCLUDE_ASM("be/beintoption", revert__18cBEOptionInterface);
#ifdef SKIP_ASM
// Puts every option back to its default.
void cBEOptionInterface::revert()
{
    defaultCtrl();
    defaultHUD();
    defaultGame();
    defaultSound();
}
#endif

INCLUDE_ASM("be/beintoption", defaultSound__18cBEOptionInterface);
#ifdef SKIP_ASM
void cBEOptionInterface::defaultSound()
{
    mOption.iRadioBigVolume = 10;
    mOption.iCharVolume = 10;
    mOption.iSFXVolume = 10;
    mOption.iSoundMode = 0;
    mOption.iAudioMix = 0;
    mOption.iUseArcadeSFX = 1;
    mOption.iUseDJSpeech = 1;
    mOption.iUseVOIP = 1;
    mOption.Unknown04 = 1;
    instance->submit();
}
#endif

#ifndef VERSION_US
// PAL's defaultGame has a jump table, which comes out with its asm. Its string D_0045A6B0 comes first in
// retail .rodata, so it has to be included before the function.
INCLUDE_RODATA("be/beintoption", D_0045A6B0);
#endif
INCLUDE_ASM("be/beintoption", defaultGame__18cBEOptionInterface);
#ifdef SKIP_ASM
void cBEOptionInterface::defaultGame()
{
    switch (SSXApp->getConsoleConfig()->mTVAspect) {
    case kCTV_Aspect43:
        mOption.iUseWidescreen = 0;
        break;
    case kCTV_AspectAnimorphic:
        mOption.iUseWidescreen = 2;
        break;
    case kCTV_Aspect169:
        mOption.iUseWidescreen = 1;
        break;
    default:
        mOption.iUseWidescreen = 0;
        break;
    }
    mOption.iLanguage = 0;
    mOption.iUseMetricUnits = 0;
    mOption.iReplayOption = 0;
    mOption.iBrightness = 9;
    mOption.iVtDelta = 0;
    mOption.iHzDelta = 0;
    instance->submit();
}
#endif

INCLUDE_ASM("be/beintoption", defaultHUD__18cBEOptionInterface);
#ifdef SKIP_ASM
void cBEOptionInterface::defaultHUD()
{
    mOption.iHUDDetail = kHUDDETAIL_MAX;
    instance->submit();
}
#endif

INCLUDE_ASM("be/beintoption", defaultCtrl__18cBEOptionInterface);
#ifdef SKIP_ASM
// The PS2 build has no controller options to reset here; it only submits, like the other default*() calls.
void cBEOptionInterface::defaultCtrl()
{
    instance->submit();
}
#endif

INCLUDE_ASM("be/beintoption", getDefaultQuickKeyMessageHashValue__18cBEOptionInterfacei);
#ifdef SKIP_ASM
// Returns the hash of the text key of a quick message's default text ("kT_206QuickMessage<n>").
unsigned int cBEOptionInterface::getDefaultQuickKeyMessageHashValue(int iEntryNum)
{
    char key[24];

    sprintf(key, "kT_206QuickMessage%d", iEntryNum);
    return GetHashValue32(key);
}
#endif

INCLUDE_ASM("be/beintoption", getQuickKeyMessage__18cBEOptionInterfacei);
#ifdef SKIP_ASM
// The quick chat text for a message slot, or 0 when it is empty.
char* cBEOptionInterface::getQuickKeyMessage(int iEntryNum)
{
    char* text = mOption.QuickKeyMessage[iEntryNum];
    return strlen(text) != 0 ? text : 0;
}
#endif

INCLUDE_ASM("be/beintoption", resetQuickKey__18cBEOptionInterfacei);
#ifdef SKIP_ASM
// Puts a quick message back to its default text in the current language.
void cBEOptionInterface::resetQuickKey(int message)
{
    unsigned short* text = SSXApp->getFELocale()->getStringByHash(getDefaultQuickKeyMessageHashValue(message));
    USTR_strcpyW(mOption.QuickKeyMessage[message], text);
}
#endif

INCLUDE_ASM("be/beintoption", resetAllQuickKeys__18cBEOptionInterface);
#ifdef SKIP_ASM
void cBEOptionInterface::resetAllQuickKeys()
{
    for (int i = 0; i < 10; i++) {
        resetQuickKey(i);
    }
}
#endif

INCLUDE_ASM("be/beintoption", getPlayerStartDelaySecs__8cBERulesi);
#ifdef SKIP_ASM
// The player's start delay: the longest head start minus this player's.
int cBERules::getPlayerStartDelaySecs(int player)
{
    int headStart = mRules.Bragging[player].HeadStartSecs;
    return getMaxDelaySecs() - headStart;
}
#endif

INCLUDE_ASM("be/beintoption", getAIStartDelaySecs__8cBERules);
#ifdef SKIP_ASM
int cBERules::getAIStartDelaySecs()
{
    return getMaxDelaySecs() - mRules.MyRules.AIHeadStartSecs;
}
#endif

INCLUDE_ASM("be/beintoption", hasModifiedRules__8cBERulesi);
#ifdef SKIP_ASM
// Each record's flag bits are tested as one word.
bool cBERules::hasModifiedRules(int player)
{
    if (reinterpret_cast<const int&>(mRules.Bragging[player]) || mRules.Bragging[player].StartingPoints
        || mRules.Bragging[player].HeadStartSecs || reinterpret_cast<const int&>(mRules.MyRules)
        || mRules.MyRules.AIHeadStartSecs) {
        return true;
    }
    return false;
}
#endif

INCLUDE_ASM("be/beintoption", getMaxDelaySecs__8cBERules);
#ifdef SKIP_ASM
// The longest head start: the AI's or either bragging-rights record's.
int cBERules::getMaxDelaySecs()
{
    int delay = mRules.MyRules.AIHeadStartSecs;
    if (delay < mRules.Bragging[0].HeadStartSecs) {
        delay = mRules.Bragging[0].HeadStartSecs;
    }
    if (delay < mRules.Bragging[1].HeadStartSecs) {
        delay = mRules.Bragging[1].HeadStartSecs;
    }
    return delay;
}
#endif

#ifdef VERSION_US
INCLUDE_RODATA("be/beintoption", D_0045A6B0);
#endif

INCLUDE_RODATA("be/beintoption", D_0045A6C0);

INCLUDE_ASM("be/beintoption", swapBraggingRights__8cBERules);
#ifdef SKIP_ASM
// Swaps the two players' bragging rights.
void cBERules::swapBraggingRights()
{
    tBEBraggingRights temp = mRules.Bragging[0];
    mRules.Bragging[0] = mRules.Bragging[1];
    mRules.Bragging[1] = temp;
}
#endif

