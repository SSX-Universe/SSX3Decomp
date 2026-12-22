#include "common.h"
#include "fe/festateprofileselect.h"
#include <stdio.h>
#include "bx/hashname.h"
#include "bx/memman.h"
#include "fe/felocale.h"
#include "fe/fepopup.h"
#include "fe/festateoptions.h"
#include "be/be.h"
#include "be/beintoption.h"
#include "be/beintplayer.h"
#include "input/ps2pad.h"
#include "ui/uitext.h"
#include "ui/uistatestack.h"
#include "ui/uisound.h"
#include "fe/fecustom.h"
#include "fe/fefullkeyboard.h"
#include "fe/fereal.h"
#include "ai/rideranim.h"
#include "ui/uimenu.h"

extern cUISoundInterface gUISoundNull; // the silent default sound interface
#include "fe/ovstatepause.h"
#include "ui/uiinput.h"
#include "fe/feflowstate.h"
#include "main/ssxapp.h"
#include "render/graphicsman.h"
#include "main/memcard.h"
#include "ui/uiengine.h"
#include "ui/uiscreen.h"
#include "ui/uithing.h"
#include "ui/uilistbox.h"
#include "sound/audiointerface.h"
#include "ui/uislider.h"
#include "fe/fepopupscreenpos.h"
#include "fe/fepopupvideocalibration.h"
#include "sound/ssxaudio.h"
#include "sound/musicsys.h"
#include "sound/bankmanager.h"
#include "be/belibrary.h"
#include "be/beintecon.h"
#include "be/beintreward.h"
#include "be/beintbolt.h"
#include "be/bedbbolt.h"
#include "fe/festatecharequip.h"
#include <string.h>
#include "argb.h"

// Lower-cases a string in place (src/util/bxustr; PSP name).
void strtolower(char* string);

#ifdef SKIP_ASM
const char* kGameOptionLabelWidgetNames[4] = {"tSpeedUnit", "tAutoLoad", "tLanguage", 0};
const char* kGameOptionLabelStrings[4] = {"kT_19Language", "kT_19SpeedUnits", "kT_19Widescreen", 0};
const char* kGameOptionListWidgetNames[4] = {"1lb", "2lb", "4lb", 0};
const char* kGameOptionHelpStrings[4] = {"kT_HELPLanguage", "kT_19HELPSpeedunits", "kT_19HELPWidescreen", 0};
const char* kGameOptionHelpWidgetNames[4] = {"1 help text", "2 help text", "4 help text", 0};
#else
// The asm build has the strings in its INCLUDE_RODATA constants and in small data.
extern const char D_0045DE00[];
extern const char D_0045DE10[];
extern const char D_0045DE20[];
extern const char D_0045DE30[];
extern const char D_0045DE40[];
extern const char D_0045DE50[];
extern char D_004A1568[];
extern char D_004A1570[];
extern char D_004A1578[];
extern const char D_0045DE60[];
extern const char D_0045DE70[];
extern const char D_0045DE88[];
extern const char D_0045DEA0[];
extern const char D_0045DEB0[];
extern const char D_0045DEC0[];
const char* kGameOptionLabelWidgetNames[4] = {D_0045DE00, D_0045DE10, D_0045DE20, 0};
const char* kGameOptionLabelStrings[4] = {D_0045DE30, D_0045DE40, D_0045DE50, 0};
const char* kGameOptionListWidgetNames[4] = {D_004A1568, D_004A1570, D_004A1578, 0};
const char* kGameOptionHelpStrings[4] = {D_0045DE60, D_0045DE70, D_0045DE88, 0};
const char* kGameOptionHelpWidgetNames[4] = {D_0045DEA0, D_0045DEB0, D_0045DEC0, 0};
#endif

// This unit's .sdata. Its string literals are shared by the front end's unity build, so they are
// defined here for the functions linked from asm.
#ifndef SKIP_ASM
char D_004A14C8[] = "%s-%s*";
#endif
int gGameOptionsChanged = 0;
int gSoundOptionsChanged = 0;
int gHUDOptionsChanged = 0;
int gControllerOptionsChanged = 0;
int gSavePromptUp = 0;
#ifndef SKIP_ASM
char D_004A14E8[] = "yes";
char D_004A14F0[] = "no";
char D_004A14F8[] = "1";
char D_004A1500[] = "2";
char D_004A1508[] = "3";
char D_004A1510[] = "4";
char D_004A1518[] = "5";
char D_004A1520[] = "6";
char D_004A1528[] = "7";
char D_004A1530[] = "8";
char D_004A1538[] = "barsps2";
#endif
#ifdef SKIP_ASM
const char* kCalibrationImageNames[2] = { "brightps2", "barsps2" };
#else
// The asm build has the strings in its INCLUDE_RODATA constants and the guarded block above.
extern char D_0045DD68[]; // "cFEPopupOptionReset", then "brightps2"
extern char D_004A1538[];
const char* kCalibrationImageNames[2] = { D_0045DD68 + 0x18, D_004A1538 };
#endif
#ifndef SKIP_ASM
char D_004A1548[] = "156thx";
char D_004A1550[] = "hl left";
char D_004A1558[] = "hl up";
char D_004A1560[] = "hl down";
char D_004A1568[] = "1lb";
char D_004A1570[] = "2lb";
char D_004A1578[] = "4lb";
char D_004A1580[] = "ongroup";
char D_004A1588[] = "fegroup";
char D_004A1590[] = "2sl";
char D_004A1598[] = "3sl";
char D_004A15A0[] = "4sl";
char D_004A15A8[] = "5lb";
char D_004A15B0[] = "6lb";
char D_004A15B8[] = "7lb";
#endif
#ifdef SKIP_ASM
const char* kpPadConfigDefaultPic = "CtrlPS2_default";
const char* kpPadConfigProPic = "CtrlPS2_pro";
#else
// The asm build has the strings in this unit's INCLUDE_RODATA constants.
extern char D_0045E038[]; // "t", then "CtrlPS2_default" and "CtrlPS2_pro"
const char* kpPadConfigDefaultPic = D_0045E038 + 0x10;
const char* kpPadConfigProPic = D_0045E038 + 0x20;
#endif
#ifndef SKIP_ASM
char D_004A15C8[] = "3lb";
#endif

INCLUDE_ASM("fe/festateoptions", CheatToggle__FPCc);
#ifdef SKIP_ASM
// A library item's type (1-3 are the board groups the graphicdelight code unlocks).
static inline int boltType(const tCharBolt* item)
{
    return item->StoreID;
}

// Applies the typed cheat code (case-insensitive, matched by hash); returns 1 when it is one.
// The codes are only in the source as their hashes; the text in each comment was recovered by hashing the published
// SSX 3 cheat codes. No published code matches 0x82DE683; "akwgonc" collides with it, so it unlocks the peak 2 pass too.
// The graphicdelight test reads the type through boltType() (DevvyDont's form): an inline call keeps retail's three
// compares, where a plain || folds into a range test.
int CheatToggle(const char* code)
{
    cBEEconInterface* econ = static_cast<cBEEconInterface*>(cBE::getBE()->getInterface(kInt_Economy));
    cBERewardInterface* reward =
        static_cast<cBERewardInterface*>(cBE::getBE()->getInterface(kInt_Reward));
    cBEBoltInterface* bolt = static_cast<cBEBoltInterface*>(cBE::getBE()->getInterface(kInt_Unknown9));
    char buffer[0x80];
    strcpy(buffer, code);
    strtolower(buffer);

    if (GetHashValue32(buffer) == 0x7E68D) { // "worm"
        for (int i = 0; i < 10; i++) {
            reward->buyCheatChar(0, i, 11, false);
        }
        return 1;
    }
    if (GetHashValue32(buffer) == 0x699649F) { // "bronco"
        for (int i = 0; i < 10; i++) {
            reward->buyCheatChar(0, i, 13, false);
        }
        return 1;
    }
    if (GetHashValue32(buffer) == 0x80C4F45) { // "back2future"
        for (int i = 0; i < 10; i++) {
            reward->buyCheatChar(0, i, 15, false);
        }
        return 1;
    }
    if (GetHashValue32(buffer) == 0xFA26044) { // "slicksuit"
        for (int i = 0; i < 10; i++) {
            reward->buyCheatChar(0, i, 17, false);
        }
        return 1;
    }
    if (GetHashValue32(buffer) == 0x539AB42) { // "zenmaster"
        for (int i = 0; i < 10; i++) {
            reward->buyCheatChar(0, i, 10, false);
        }
        return 1;
    }
    if (GetHashValue32(buffer) == 0x61C8197) { // "brokenleg"
        for (int i = 0; i < 10; i++) {
            reward->buyCheatChar(0, i, 18, false);
        }
        return 1;
    }
    if (GetHashValue32(buffer) == 0x64694E5) { // "notsosvelte"
        for (int i = 0; i < 10; i++) {
            reward->buyCheatChar(0, i, 19, false);
        }
        return 1;
    }
    if (GetHashValue32(buffer) == 0x3F22E2B) { // "windmilldunk"
        for (int i = 0; i < 10; i++) {
            reward->buyCheatChar(0, i, 20, false);
        }
        return 1;
    }
    if (GetHashValue32(buffer) == 0xCD28689) { // "milkemdaisy"
        for (int i = 0; i < 10; i++) {
            reward->buyCheatChar(0, i, 21, false);
        }
        return 1;
    }
    if (GetHashValue32(buffer) == 0xB582D1C) { // "wheresyourtail"
        for (int i = 0; i < 10; i++) {
            reward->buyCheatChar(0, i, 22, false);
        }
        return 1;
    }
    if (GetHashValue32(buffer) == 0x1CB90E5) { // "tankengine"
        for (int i = 0; i < 10; i++) {
            reward->buyCheatChar(0, i, 23, false);
        }
        return 1;
    }
    if (GetHashValue32(buffer) == 0x715E0E4) { // "boneyardreject"
        for (int i = 0; i < 10; i++) {
            reward->buyCheatChar(0, i, 24, false);
        }
        return 1;
    }
    if (GetHashValue32(buffer) == 0xF3223E) { // "betyouveneverseen"
        for (int i = 0; i < 10; i++) {
            reward->buyCheatChar(0, i, 25, false);
        }
        return 1;
    }
    if (GetHashValue32(buffer) == 0xEAFC69E) { // "finallymadeitin"
        for (int i = 0; i < 10; i++) {
            reward->buyCheatChar(0, i, 27, false);
        }
        return 1;
    }
    if (GetHashValue32(buffer) == 0xDD36D88) { // "greatwhitenorth"
        for (int i = 0; i < 10; i++) {
            reward->buyCheatChar(0, i, 28, false);
        }
        return 1;
    }
    if (GetHashValue32(buffer) == 0xDE3475) { // "callhimgeorge"
        for (int i = 0; i < 10; i++) {
            reward->buyCheatChar(0, i, 26, false);
        }
        return 1;
    }
    if (GetHashValue32(buffer) == 0x82DE683) { // real text not found; "akwgonc" has the same hash and works. Peak 2 pass ("UP2" in July 17's unlock list)
        for (int i = 0; i < 10; i++) {
            econ->getPeakPass(0, static_cast<eBECharacters>(i), kPEAK_2, true);
        }
        return 1;
    }
    if (GetHashValue32(buffer) == 0x4B1FF67) { // "biggerthank7"
        for (int i = 0; i < 10; i++) {
            econ->getPeakPass(0, static_cast<eBECharacters>(i), kPEAK_2, true);
            econ->getPeakPass(0, static_cast<eBECharacters>(i), kPEAK_3, true);
        }
        return 1;
    }
    if (GetHashValue32(buffer) == 0x61F9F02) { // "djsuperstar"
        int songs = reward->getTotalNumSongs();
        for (int i = 0; i < 10; i++) {
            unsigned long playList = 0;
            for (int song = 0; song < songs; song++) {
                reward->buySong(0, i, song, false);
                playList |= 1UL << song;
            }
            reward->setPlayList(0, i, playList);
        }
        return 1;
    }
    if (GetHashValue32(buffer) == 0x5B65653) { // "postnobills"
        int count = reward->getTotalNumPosters();
        for (int poster = 0; poster < count; poster++) {
            for (int i = 0; i < 10; i++) {
                reward->buyPoster(0, i, poster, false);
            }
        }
        return 1;
    }
    if (GetHashValue32(buffer) == 0xA0CF7C4) { // "gotitgotitneedit"
        int count = reward->getTotalNumTradingCards();
        for (int card = 0; card < count; card++) {
            for (int i = 0; i < 10; i++) {
                reward->buyTradingCard(0, i, card, false);
            }
        }
        return 1;
    }
    if (GetHashValue32(buffer) == 0xB5D8914) { // "naturalconcept"
        int count = reward->getTotalNumConceptArts();
        for (int art = 0; art < count; art++) {
            for (int i = 0; i < 10; i++) {
                reward->buyConceptArt(0, i, art, false);
            }
        }
        return 1;
    }
    if (GetHashValue32(buffer) == 0x717257D) { // "myeyesaredim"
        int count = reward->getTotalNumVideos();
        for (int video = 0; video < count; video++) {
            for (int i = 0; i < 10; i++) {
                reward->buyVideo(0, i, video, false);
            }
        }
        return 1;
    }
    if (GetHashValue32(buffer) == 0x74F6CF4) { // "nogluerequired"
        int count = reward->getTotalNumToys();
        for (int toy = 0; toy < count; toy++) {
            for (int i = 0; i < 10; i++) {
                reward->buyToy(0, i, toy, false);
            }
        }
        return 1;
    }
    if (GetHashValue32(buffer) == 0xBCF3974) { // "graphicdelight"
        for (int profile = 0; profile < 3; profile++) {
            for (int character = 0; character < 10; character++) {
                cBEBoltDB* db = cBEBoltInterface::getBoltDB();
                tCharBolt* item = db->getCharBolts(character);
                int count = db->getNumCharBolts(character);
                cBEProfileLib* career = bolt->getCareer(profile, character);
                for (int i = 0; i < count; i++, item++) {
                    if (boltType(item) == 1 || boltType(item) == 2 || boltType(item) == 3) {
                        if (db->hasParentBolt(item, gEquipCameraFolder)) {
                            career->setBoltOwned(item->BoltID, true);
                        }
                    }
                }
            }
        }
        return 1;
    }
    if (GetHashValue32(buffer) == 0x70694D5) { // "shoppingspree"
        for (int profile = 0; profile < 3; profile++) {
            for (int character = 0; character < 10; character++) {
                tCharBolt* item = cBEBoltInterface::getBoltDB()->getCharBolts(character);
                int count = cBEBoltInterface::getBoltDB()->getNumCharBolts(character);
                cBEProfileLib* career = bolt->getCareer(profile, character);
                for (int i = 0; i < count; i++, item++) {
                    if (item->StoreID == 1) {
                        career->setBoltOwned(item->BoltID, true);
                    }
                }
            }
        }
        return 1;
    }
    return 0;
}
#endif

INCLUDE_ASM("fe/festateoptions", __15cFEStateOptionsP9cUIEngineb);
#ifdef SKIP_ASM
cFEStateOptions::cFEStateOptions(cUIEngine* engine, bool resetSelection) : cFEState(engine)
{
    setHashName(0x18);
    if (resetSelection) {
        gFlowState.setValue(0x18, 0);
    }
}
#endif

INCLUDE_ASM("fe/festateoptions", onCreateScreen__15cFEStateOptions);
#ifdef SKIP_ASM
void cFEStateOptions::onCreateScreen()
{
    mpScreen = getEngine()->addScreenByHashName(this, GetHashValue32("18options"), 0);
    if (mpScreen != 0) {
        mpScreen->playFrame(0, cUIThread::kTHREAD_PRIMARY);
    }
    mbToSaveOptionScreen = false;
    mbLetFrameGo = true;
}
#endif

INCLUDE_ASM("fe/festateoptions", onWidgetCreate__15cFEStateOptionsP8cUIThing);
#ifdef SKIP_ASM
// Tags each menu item with the screen it opens.
void cFEStateOptions::onWidgetCreate(cUIThing* widget)
{
    if (widget->getHashName() == GetHashValue32("1")) {
        widget->setMiscData(0x1C);
    } else if (widget->getHashName() == GetHashValue32("2")) {
        widget->setMiscData(0x1D);
    } else if (widget->getHashName() == GetHashValue32("3")) {
        widget->setMiscData(0x1F);
    } else if (widget->getHashName() == GetHashValue32("4")) {
        widget->setMiscData(0x1E);
    } else if (widget->getHashName() == GetHashValue32("5")) {
        widget->setMiscData(0x20);
    } else if (widget->getHashName() == GetHashValue32("6")) {
        widget->setMiscData(0x24);
    } else if (widget->getHashName() == GetHashValue32("7")) {
        widget->setMiscData(0x24);
    } else if (widget->getHashName() == GetHashValue32("8")) {
        widget->setMiscData(0x22);
    }
}
#endif

#ifdef VERSION_EU200 // v2.00 overrides cUIState::onRender2D here (it only calls it; vtable slot 0x7C)
INCLUDE_ASM("fe/festateoptions", onRender2D__15cFEStateOptions);
#endif

INCLUDE_ASM("fe/festateoptions", onWidgetEvent__15cFEStateOptionsP8cUIThingUi);
#ifdef SKIP_ASM
// 7 opens the cheat code keyboard, 8 leaves the screen (asking to save changed options first).
void cFEStateOptions::onWidgetEvent(cUIThing* widget, unsigned int event)
{
    switch (event) {
    case cUIState::kONNEXT:
        if (widget->getHashName() == GetHashValue32("6")) {
            mpKeyboard = new ("cKeyboardPopup", 0x100, 0) cKeyboardPopup(getEngine(), this, false, mCtrlBits);
            mpKeyboard->setInputText("");
            mpKeyboard->setStatic("");
            mpKeyboard->setIncludeKey(eKeyboard_SPACE, true, eKeyStateType_Both);
            getEngine()->getStateStack()->pushPopup(mpKeyboard);
            break;
        }
        if (widget->getHashName() == GetHashValue32("8")) {
            if (gSavePromptUp == 0 && (gGameOptionsChanged || gSoundOptionsChanged || gControllerOptionsChanged || gHUDOptionsChanged)) {
                saveOptionPrompt();
                break;
            }
            gSavePromptUp = 0;
            setPendingDelete(true);
            unsigned int frame = mpScreen->getFrameByLabel(GetHashValue32("TransitionOut"));
            if (frame != 0xFFFF) {
                mpScreen->playFrame(frame, cUIThread::kTHREAD_NORMAL);
            }
            if (!mbToSaveOptionScreen) {
                break;
            }
            if (getEngine()->mpCustomInterface) {
                static_cast<cFECustom*>(getEngine()->mpCustomInterface)->mProfileLaunchScreen = 0x18;
            }
        }
        {
            cUIState* next = getEngine()->getCustomInterface()->getNextState(this, widget->getMiscData());
            if (next != 0) {
                getEngine()->getStateStack()->push(next);
            }
        }
        break;
    case cUIState::kONPREV:
        if (gSavePromptUp == 0 && (gGameOptionsChanged || gSoundOptionsChanged || gControllerOptionsChanged || gHUDOptionsChanged)) {
            saveOptionPrompt();
        } else {
            gSavePromptUp = 0;
            setPendingDelete(true);
            unsigned int frame = mpScreen->getFrameByLabel(GetHashValue32("TransitionOut"));
            if (frame != 0xFFFF) {
                mpScreen->playFrame(frame, cUIThread::kTHREAD_NORMAL);
            }
        }
        break;
    case cUIState::kONKEYBOARDEND: {
        int result = CheatToggle(mpKeyboard->mszEditString);
        cUIEngine* engine = getEngine();
        cUISoundInterface* sound = &gUISoundNull;
        if (engine->mpSound) {
            sound = engine->mpSound;
        }
        if (sound) {
            if (result == 1) {
                sound->playSound(6);
            } else {
                sound->playSound(4);
            }
        }
        mpKeyboard = 0;
        break;
    }
    }
}
#endif

INCLUDE_ASM("fe/festateoptions", onInputBegin__15cFEStateOptionsP8cUIInput);
#ifdef SKIP_ASM
bool cFEStateOptions::onInputBegin(cUIInput* input)
{
    gReplayPadNum = input->mPadNum;
    return false;
}
#endif

INCLUDE_ASM("fe/festateoptions", onWidgetMenu__15cFEStateOptionsP7cUIMenuUiUi);
#ifdef SKIP_ASM
int cFEStateOptions::onWidgetMenu(cUIMenu* menu, unsigned int message, unsigned int index)
{
    switch (message) {
    case cUIMenu::kONOPTION:
    case cUIMenu::kONMISC:
        return cUIThing::kDEFAULTFRAMEJUMP;
    }
    if ((message == cUIMenu::kONNEXT
            && static_cast<cUIThing*>(menu->mList.getByIndex(index))->getHashName() == GetHashValue32("8"))
        || message == cUIMenu::kONPREVIOUS) {
        return !mbLetFrameGo ? cUIThing::kDEFAULTSOUND : cUIThing::kDEFAULTFRAMEJUMP | cUIThing::kDEFAULTSOUND;
    }
    return defaultWidgetMenuResult();
}
#endif

INCLUDE_ASM("fe/festateoptions", onPopupEvent__15cFEStateOptionsP8cUIStateUi);
#ifdef SKIP_ASM
void cFEStateOptions::onPopupEvent(cUIState* popup, unsigned int event)
{
    switch (event) {
    case 0x15: {
        cUIScreen* screen = popup->mpScreen;
        cUIText* text = static_cast<cUIText*>(screen->getObjectByHashName(GetHashValue32("reset text")));
        if (text) {
            text->setUnicodeStringByID(GetHashValue32("kT_FESaveOptionsQuesPS2"));
        }
        break;
    }
    case 0x16:
        if (popup->getHashName() == GetHashValue32("111resetopts")) {
            cUIThing* item = mpScreen->getObjectByHashName(GetHashValue32("8"));
            if (popup->getData(0)) {
                if (item) {
                    mbToSaveOptionScreen = true;
                    mbLetFrameGo = true;
                    onWidgetEvent(item, cUIState::kONNEXT);
                }
            } else {
                if (item) {
                    mbToSaveOptionScreen = false;
                    mbLetFrameGo = true;
                    onWidgetEvent(item, cUIState::kONPREV);
                }
            }
        }
        break;
    }
}
#endif

INCLUDE_ASM("fe/festateoptions", saveOptionPrompt__15cFEStateOptions);
#ifdef SKIP_ASM
// Asks whether to save the changed options.
void cFEStateOptions::saveOptionPrompt()
{
    cFEPopupOptionReset* popup = new ("cFEPopupOptionReset", 0x100, 0) cFEPopupOptionReset(getEngine(), this);
    getEngine()->getStateStack()->pushPopup(popup);
    gGameOptionsChanged = 0;
    gSoundOptionsChanged = 0;
    gHUDOptionsChanged = 0;
    gControllerOptionsChanged = 0;
    gSavePromptUp = 1;
    mbLetFrameGo = false;
}
#endif

INCLUDE_ASM("fe/festateoptions", __19cFEStateOptionsGameP9cUIEngine);
#ifdef SKIP_ASM
cFEStateOptionsGame::cFEStateOptionsGame(cUIEngine* engine) : cFEState(engine)
{
    setHashName(0x1C);
}
#endif

INCLUDE_ASM("fe/festateoptions", onCreateScreen__19cFEStateOptionsGame);
#ifdef SKIP_ASM
void cFEStateOptionsGame::onCreateScreen()
{
    mpScreen = getEngine()->addScreenByHashName(this, GetHashValue32("19game_opt"), 0);
    if (mpScreen) {
        mpScreen->playFrame(0, cUIThread::kTHREAD_PRIMARY);
    }
    cBEOptionInterface* options = static_cast<cBEOptionInterface*>(cBE::getBE()->getInterface(kInt_Option));
    mLanguageSlot = -1;
    mSpeedSlot = 1;
    mScreenSlot = 2;
    cUIThing* first = mpScreen->getObjectByHashName(GetHashValue32("1"));
    cUIThing* second = mpScreen->getObjectByHashName(GetHashValue32("2")); // unused
    first->setVisible(false);
    first->setStatic(true);
    cUIMenu* menu = static_cast<cUIMenu*>(mpScreen->getObjectByHashName(GetHashValue32("Menu")));
    if (menu) {
        menu->setSelectedByIndex(1);
    }
    if (mLanguageSlot >= 0) {
        cUIListBox* language
            = static_cast<cUIListBox*>(mpScreen->getObjectByHashName(GetHashValue32(kGameOptionListWidgetNames[mLanguageSlot])));
        if (language) {
            language->addEntryByStringID(GetHashValue32("kT_LANGAmerican"), reinterpret_cast<void*>(0));
            language->addEntryByStringID(GetHashValue32("kT_LANGFrench"), reinterpret_cast<void*>(1));
            language->addEntryByStringID(GetHashValue32("kT_LANGGerman"), reinterpret_cast<void*>(2));
            language->addEntryByStringID(GetHashValue32("kT_LANGSpanish"), reinterpret_cast<void*>(3));
            unsigned char index;
            if (language->getEntryByData(reinterpret_cast<void*>(options->getOptions().iLanguage), &index)) {
                language->setCurrentEntryByIndex(index);
            }
        }
        cUIText* label
            = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32(kGameOptionLabelWidgetNames[mLanguageSlot])));
        if (label) {
            label->setUnicodeStringByID(GetHashValue32(kGameOptionLabelStrings[0]));
        }
        cUIText* help
            = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32(kGameOptionHelpWidgetNames[mLanguageSlot])));
        if (help) {
            help->setUnicodeStringByID(GetHashValue32(kGameOptionHelpStrings[0]));
        }
    }
    if (mSpeedSlot >= 0) {
        cUIListBox* speed
            = static_cast<cUIListBox*>(mpScreen->getObjectByHashName(GetHashValue32(kGameOptionListWidgetNames[mSpeedSlot])));
        if (speed) {
            speed->addEntryByStringID(GetHashValue32("kT_CMNMPH"), reinterpret_cast<void*>(0));
            speed->addEntryByStringID(GetHashValue32("kT_CMNKPH"), reinterpret_cast<void*>(0));
            speed->setCurrentEntryByIndex(options->getOptions().iUseMetricUnits);
        }
        cUIText* label
            = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32(kGameOptionLabelWidgetNames[mSpeedSlot])));
        if (label) {
            label->setUnicodeStringByID(GetHashValue32(kGameOptionLabelStrings[1]));
        }
        cUIText* help
            = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32(kGameOptionHelpWidgetNames[mSpeedSlot])));
        if (help) {
            help->setUnicodeStringByID(GetHashValue32(kGameOptionHelpStrings[1]));
        }
    }
    if (mScreenSlot >= 0) {
        cUIListBox* shape
            = static_cast<cUIListBox*>(mpScreen->getObjectByHashName(GetHashValue32(kGameOptionListWidgetNames[mScreenSlot])));
        if (shape) {
            shape->addEntryByStringID(GetHashValue32("kT_CMNOff"), reinterpret_cast<void*>(0));
            shape->addEntryByStringID(GetHashValue32("kT_19Widescreen169"), reinterpret_cast<void*>(0));
            shape->addEntryByStringID(GetHashValue32("kT_19WidescreenAnimorphic"), reinterpret_cast<void*>(0));
            shape->setCurrentEntryByIndex(options->getOptions().iUseWidescreen);
        }
        cUIText* label
            = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32(kGameOptionLabelWidgetNames[mScreenSlot])));
        if (label) {
            label->setUnicodeStringByID(GetHashValue32(kGameOptionLabelStrings[2]));
        }
        cUIText* help
            = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32(kGameOptionHelpWidgetNames[mScreenSlot])));
        if (help) {
            help->setUnicodeStringByID(GetHashValue32(kGameOptionHelpStrings[2]));
        }
    }
}
#endif

INCLUDE_ASM("fe/festateoptions", onGainFocus__19cFEStateOptionsGameP8cUIState);
#ifdef SKIP_ASM
void cFEStateOptionsGame::onGainFocus(cUIState* state)
{
    cUIState::onGainFocus(state);
}
#endif

INCLUDE_ASM("fe/festateoptions", onPopupEvent__19cFEStateOptionsGameP8cUIStateUi);
#ifdef SKIP_ASM
void cFEStateOptionsGame::onPopupEvent(cUIState* popup, unsigned int event)
{
    cBEOptionInterface* options = static_cast<cBEOptionInterface*>(cBE::getBE()->getInterface(kInt_Option));
    switch (event) {
    case 0x15:
        break;
    case 0x16:
        if (popup->getHashName() == GetHashValue32("111resetopts")) {
            if (popup->getData(2)) {
                options->defaultGame();
                gGameOptionsChanged = 1;
                updateWidget();
                cAudioInterface::bxAudio()->OpenSpeechLanguage(1);
            }
        } else if (popup->getHashName() == GetHashValue32("24screen_position")) {
            if (popup->getData(2)) {
                int hzDelta = reinterpret_cast<int>(popup->getData(0));
                int vtDelta = reinterpret_cast<int>(popup->getData(1));
                gGameOptionsChanged = 1;
                cBEOptionInterface::mOption.iHzDelta = hzDelta;
                cBEOptionInterface::mOption.iVtDelta = vtDelta;
            } else {
                cGraphicsMan::TheGraphicsMan->SetScreenOffset(options->getOptions().iHzDelta,
                                                              options->getOptions().iVtDelta);
            }
        } else if (popup->getHashName() == 0x1B) {
            if (popup->getData(2)) {
                options->defaultGame();
                gGameOptionsChanged = 1;
                updateWidget();
            }
        }
        options->submit();
        break;
    }
}
#endif

INCLUDE_ASM("fe/festateoptions", onWidgetMenu__19cFEStateOptionsGameP7cUIMenuUiUi);
#ifdef SKIP_ASM
int cFEStateOptionsGame::onWidgetMenu(cUIMenu* menu, unsigned int message, unsigned int index)
{
    switch (message) {
    case cUIMenu::kONMISC:
        return cUIThing::kDEFAULTFRAMEJUMP;
    default:
        return cUIThing::kDODEFAULT;
    }
}
#endif

INCLUDE_ASM("fe/festateoptions", onWidgetPair__19cFEStateOptionsGameP7cUIPairUi);
#ifdef SKIP_ASM
int cFEStateOptionsGame::onWidgetPair(cUIPair* pair, unsigned int message)
{
    return message ? cUIThing::kDEFAULTFRAMEJUMP : 0;
}
#endif

INCLUDE_ASM("fe/festateoptions", onWidgetEvent__19cFEStateOptionsGameP8cUIThingUi);
#ifdef SKIP_ASM
void cFEStateOptionsGame::onWidgetEvent(cUIThing* widget, unsigned int event)
{
    if (widget == 0) {
        return;
    }
    cBEOptionInterface* options = static_cast<cBEOptionInterface*>(cBE::getBE()->getInterface(kInt_Option));
    switch (event) {
    case cUIState::kONOPTION: {
        cFEPopupOptionReset* popup = new ("cFEPopupOptionReset", 0x100, 0) cFEPopupOptionReset(getEngine(), this);
        getEngine()->getStateStack()->pushPopup(popup);
        break;
    }
    case cUIState::kONNEXT:
        if (widget->getHashName() == GetHashValue32("6")) {
            cFEPopupScreenPos* popup = new ("cFEPopupScreenPos", 0x100, 0) cFEPopupScreenPos(getEngine(), this);
            getEngine()->getStateStack()->pushPopup(popup);
        } else if (widget->getHashName() == GetHashValue32("7")) {
            cFEPopupVideoCalibration* popup
                = new ("cFEPopupVideoCalibration", 0x100, 0) cFEPopupVideoCalibration(getEngine(), this);
            getEngine()->getStateStack()->pushPopup(popup);
        }
        break;
    case cUIState::kONPREV: {
        options->submit();
        SSXApp->activateBEOptions();
        SSXApp->getFELocale()->setLanguage(cBEOptionInterface::mOption.iLanguage);
        cUIGroup* root = &mpScreen->mRootGroup;
        root->updateLocale();
        cUIState* prev = getEngine()->getCustomInterface()->getPrevState(this, widget->getMiscData());
        if (prev != 0) {
            getEngine()->getStateStack()->push(prev);
        }
        break;
    }
    case cUIState::kONCHANGE:
        if (mLanguageSlot >= 0 && widget->getHashName() == GetHashValue32(kGameOptionListWidgetNames[mLanguageSlot])) {
            cUIListBox* list = static_cast<cUIListBox*>(widget);
            cBEOptionInterface::mOption.iLanguage = reinterpret_cast<int>(list->getCurrentEntryData());
            SSXApp->getFELocale()->setLanguage(reinterpret_cast<int>(list->getCurrentEntryData()));
            cUIGroup* root = &mpScreen->mRootGroup;
            root->updateLocale();
            cAudioInterface::bxAudio()->OpenSpeechLanguage(1);
        }
        if (mSpeedSlot >= 0 && widget->getHashName() == GetHashValue32(kGameOptionListWidgetNames[mSpeedSlot])) {
            bool metric = static_cast<cUIListBox*>(widget)->mCurrentEntry != 0;
            cBEOptionInterface::mOption.iUseMetricUnits = metric;
        }
        if (mScreenSlot >= 0 && widget->getHashName() == GetHashValue32(kGameOptionListWidgetNames[mScreenSlot])) {
            cBEOptionInterface::mOption.iUseWidescreen = static_cast<cUIListBox*>(widget)->mCurrentEntry;
        }
        SSXApp->activateBEOptions();
        gGameOptionsChanged = 1;
        break;
    }
}
#endif

INCLUDE_ASM("fe/festateoptions", updateWidget__19cFEStateOptionsGame);
#ifdef SKIP_ASM
void cFEStateOptionsGame::updateWidget()
{
    cBEOptionInterface* options = static_cast<cBEOptionInterface*>(cBE::getBE()->getInterface(kInt_Option));
    if (mLanguageSlot >= 0) {
        cUIListBox* list
            = static_cast<cUIListBox*>(mpScreen->getObjectByHashName(GetHashValue32(kGameOptionListWidgetNames[mLanguageSlot])));
        if (list) {
            list->setCurrentEntryByIndex(options->getOptions().iLanguage);
            SSXApp->getFELocale()->setLanguage(reinterpret_cast<int>(list->getCurrentEntryData()));
            cUIGroup* root = &mpScreen->mRootGroup;
            root->updateLocale();
        }
    }
    if (mSpeedSlot >= 0) {
        cUIListBox* list
            = static_cast<cUIListBox*>(mpScreen->getObjectByHashName(GetHashValue32(kGameOptionListWidgetNames[mSpeedSlot])));
        if (list) {
            list->setCurrentEntryByIndex(options->getOptions().iUseMetricUnits);
        }
    }
    if (mScreenSlot >= 0) {
        cUIListBox* list
            = static_cast<cUIListBox*>(mpScreen->getObjectByHashName(GetHashValue32(kGameOptionListWidgetNames[mScreenSlot])));
        if (list) {
            list->setCurrentEntryByIndex(options->getOptions().iUseWidescreen);
        }
    }
    cGraphicsMan::TheGraphicsMan->SetScreenOffset(options->getOptions().iHzDelta, options->getOptions().iVtDelta);
    SSXApp->activateBEOptions();
}
#endif

INCLUDE_ASM("fe/festateoptions", __20cFEStateOptionsSoundP9cUIEngine);
#ifdef SKIP_ASM
cFEStateOptionsSound::cFEStateOptionsSound(cUIEngine* engine) : cFEState(engine)
{
    setHashName(0x1D);
    gSoundOptionsChanged = 0;
}
#endif

INCLUDE_ASM("fe/festateoptions", onCreateScreen__20cFEStateOptionsSound);
#ifdef SKIP_ASM
// The in-game widgets (and item 7) are only there when gFEPath is 1; otherwise the front-end ones.
void cFEStateOptionsSound::onCreateScreen()
{
    mpScreen = getEngine()->addScreenByHashName(this, GetHashValue32("141advsettings"), 0);
    if (mpScreen) {
        mpScreen->playFrame(0, cUIThread::kTHREAD_PRIMARY);
    }
    updateWidget();

    bool inGame = gFEPath == 1;
    cUIThing* onGroup = mpScreen->getObjectByHashName(GetHashValue32("ongroup"));
    if (onGroup) {
        onGroup->setVisible(inGame);
    }
    cUIThing* feGroup = mpScreen->getObjectByHashName(GetHashValue32("fegroup"));
    if (feGroup) {
        feGroup->setVisible(!inGame);
    }
    cUIThing* item = mpScreen->getObjectByHashName(GetHashValue32("7"));
    if (item) {
        item->setVisible(inGame);
        item->setStatic(!inGame);
    }
}
#endif

INCLUDE_ASM("fe/festateoptions", onPopupEvent__20cFEStateOptionsSoundP8cUIStateUi);
#ifdef SKIP_ASM
void cFEStateOptionsSound::onPopupEvent(cUIState* popup, unsigned int event)
{
    cBEOptionInterface* options = static_cast<cBEOptionInterface*>(cBE::getBE()->getInterface(kInt_Option));
    switch (event) {
    case 0x15:
        break;
    case 0x16:
        if (popup->getHashName() == GetHashValue32("111resetopts")) {
            if (popup->getData(2)) {
                options->defaultSound();
                setSoundMode(cBEOptionInterface::mOption.iSoundMode);
                cAudioInterface::bxAudio()->SetMusicVolume(options->getOptions().iRadioBigVolume);
                cAudioInterface::bxAudio()->SetSFXVolume(options->getOptions().iSFXVolume);
                cAudioInterface::bxAudio()->SetCharacterVolume(options->getOptions().iCharVolume);
                cAudioInterface::bxAudio()->SetUseDJSpeech(options->getOptions().iUseDJSpeech);
                cAudioInterface::bxAudio()->SetArcadeSFX(options->getOptions().iUseArcadeSFX);
                updateWidget();
            }
            gSoundOptionsChanged = 1;
        }
        break;
    }
}
#endif

INCLUDE_ASM("fe/festateoptions", onGainFocus__20cFEStateOptionsSoundP8cUIState);
#ifdef SKIP_ASM
void cFEStateOptionsSound::onGainFocus(cUIState* state)
{
    cUIState::onGainFocus(state);
}
#endif

INCLUDE_ASM("fe/festateoptions", onWidgetMenu__20cFEStateOptionsSoundP7cUIMenuUiUi);
#ifdef SKIP_ASM
int cFEStateOptionsSound::onWidgetMenu(cUIMenu* menu, unsigned int message, unsigned int index)
{
    if (message != cUIMenu::kONNEXT) {
        if (message == cUIMenu::kONMISC) {
            return cUIThing::kDEFAULTFRAMEJUMP;
        }
    } else {
        return cUIThing::kDONOTHING;
    }
    return defaultWidgetMenuResult();
}
#endif

INCLUDE_ASM("fe/festateoptions", onWidgetPair__20cFEStateOptionsSoundP7cUIPairUi);
#ifdef SKIP_ASM
int cFEStateOptionsSound::onWidgetPair(cUIPair* pair, unsigned int message)
{
    return message ? cUIThing::kDEFAULTFRAMEJUMP : 0;
}
#endif

INCLUDE_ASM("fe/festateoptions", onWidgetEvent__20cFEStateOptionsSoundP8cUIThingUi);
#ifdef SKIP_ASM
void cFEStateOptionsSound::onWidgetEvent(cUIThing* widget, unsigned int event)
{
    if (widget == 0) {
        return;
    }
    cBEOptionInterface* options = static_cast<cBEOptionInterface*>(cBE::getBE()->getInterface(kInt_Option));
    switch (event) {
    case cUIState::kONNEXT: // nothing to do; retail only tests the cases above this one
        break;
    case cUIState::kONOPTION: {
        cFEPopupOptionReset* popup = new ("cFEPopupOptionReset", 0x100, 0) cFEPopupOptionReset(getEngine(), this);
        getEngine()->getStateStack()->pushPopup(popup);
        break;
    }
    case cUIState::kONPREV: {
        options->submit();
        cAudioInterface::bxAudio()->SetMusicVolume(options->getOptions().iRadioBigVolume);
        cAudioInterface::bxAudio()->SetSFXVolume(options->getOptions().iSFXVolume);
        cAudioInterface::bxAudio()->SetCharacterVolume(options->getOptions().iCharVolume);
        cAudioInterface::bxAudio()->SetUseDJSpeech(options->getOptions().iUseDJSpeech);
        cAudioInterface::bxAudio()->SetArcadeSFX(options->getOptions().iUseArcadeSFX);
        cUIState* prev = getEngine()->getCustomInterface()->getPrevState(this, widget->getMiscData());
        if (prev != 0) {
            getEngine()->getStateStack()->push(prev);
        }
        break;
    }
    case cUIState::kONCHANGE:
        if (widget->getHashName() == GetHashValue32("1lb")) {
            cUIListBox* list = static_cast<cUIListBox*>(widget);
            cBEOptionInterface::mOption.iSoundMode = reinterpret_cast<int>(list->getCurrentEntryData());
            setSoundMode(reinterpret_cast<unsigned int>(list->getCurrentEntryData()));
        } else if (widget->getHashName() == GetHashValue32("2sl")) {
            unsigned char value = static_cast<cUISlider*>(widget)->getValue();
            cBEOptionInterface::mOption.iRadioBigVolume = value;
            cAudioInterface::bxAudio()->SetMusicVolume(options->getOptions().iRadioBigVolume);
        } else if (widget->getHashName() == GetHashValue32("3sl")) {
            unsigned char value = static_cast<cUISlider*>(widget)->getValue();
            cBEOptionInterface::mOption.iSFXVolume = value;
            cAudioInterface::bxAudio()->SetSFXVolume(options->getOptions().iSFXVolume);
        } else if (widget->getHashName() == GetHashValue32("4sl")) {
            unsigned char value = static_cast<cUISlider*>(widget)->getValue();
            cBEOptionInterface::mOption.iCharVolume = value;
            cAudioInterface::bxAudio()->SetCharacterVolume(options->getOptions().iCharVolume);
        } else if (widget->getHashName() == GetHashValue32("5lb")) {
            cBEOptionInterface::mOption.iUseDJSpeech
                = static_cast<cUIListBox*>(widget)->getCurrentEntryData() != 0;
            cAudioInterface::bxAudio()->SetUseDJSpeech(options->getOptions().iUseDJSpeech);
        } else if (widget->getHashName() == GetHashValue32("6lb")) {
            cBEOptionInterface::mOption.iUseArcadeSFX
                = static_cast<cUIListBox*>(widget)->getCurrentEntryData() != 0;
            cAudioInterface::bxAudio()->SetArcadeSFX(options->getOptions().iUseArcadeSFX);
        }
        bool inGame = gFEPath == 1;
        if (inGame && widget->getHashName() == GetHashValue32("7lb")) {
            cBEOptionInterface::mOption.iUseVOIP = static_cast<cUIListBox*>(widget)->getCurrentEntryData() != 0;
        }
        gSoundOptionsChanged = 1;
        break;
    }
}
#endif

INCLUDE_ASM("fe/festateoptions", updateWidget__20cFEStateOptionsSound);
#ifdef SKIP_ASM
void cFEStateOptionsSound::updateWidget()
{
    cBEOptionInterface* options = static_cast<cBEOptionInterface*>(cBE::getBE()->getInterface(kInt_Option));
    cUIListBox* speaker = static_cast<cUIListBox*>(mpScreen->getObjectByHashName(GetHashValue32("1lb")));
    if (speaker) {
        speaker->deleteAllEntries();
        speaker->addEntryByStringID(GetHashValue32("kT_20SpeakerStereo"), reinterpret_cast<void*>(0));
        speaker->addEntryByStringID(GetHashValue32("kT_20SpeakerSurround"), reinterpret_cast<void*>(1));
        speaker->addEntryByStringID(GetHashValue32("kT_20SpeakerMono"), reinterpret_cast<void*>(2));
        speaker->addEntryByStringID(GetHashValue32("kT_20SpeakerDTS"), reinterpret_cast<void*>(3));
        unsigned char index;
        if (speaker->getEntryByData(reinterpret_cast<void*>(cAudioInterface::bxAudio()->GetCurrentSoundMode()), &index)) {
            speaker->setCurrentEntryByIndex(index);
        }
    }
    cUISlider* radio = static_cast<cUISlider*>(mpScreen->getObjectByHashName(GetHashValue32("2sl")));
    if (radio) {
        radio->setNumValues(12);
        radio->setValue(options->getOptions().iRadioBigVolume);
        cAudioInterface::bxAudio()->SetMusicVolume(options->getOptions().iRadioBigVolume);
    }
    cUISlider* sfx = static_cast<cUISlider*>(mpScreen->getObjectByHashName(GetHashValue32("3sl")));
    if (sfx) {
        sfx->setNumValues(12);
        sfx->setValue(options->getOptions().iSFXVolume);
        cAudioInterface::bxAudio()->SetSFXVolume(options->getOptions().iSFXVolume);
    }
    cUISlider* character = static_cast<cUISlider*>(mpScreen->getObjectByHashName(GetHashValue32("4sl")));
    if (character) {
        character->setNumValues(12);
        character->setValue(options->getOptions().iCharVolume);
        cAudioInterface::bxAudio()->SetCharacterVolume(options->getOptions().iCharVolume);
    }
    cUIListBox* djSpeech = static_cast<cUIListBox*>(mpScreen->getObjectByHashName(GetHashValue32("5lb")));
    if (djSpeech) {
        djSpeech->deleteAllEntries();
        djSpeech->addEntryByStringID(GetHashValue32("kT_CMNOff"), reinterpret_cast<void*>(0));
        djSpeech->addEntryByStringID(GetHashValue32("kT_CMNOn"), reinterpret_cast<void*>(1));
        unsigned char index;
        if (djSpeech->getEntryByData(reinterpret_cast<void*>(options->getOptions().iUseDJSpeech), &index)) {
            djSpeech->setCurrentEntryByIndex(index);
        }
        cAudioInterface::bxAudio()->SetUseDJSpeech(options->getOptions().iUseDJSpeech);
    }
    cUIListBox* arcade = static_cast<cUIListBox*>(mpScreen->getObjectByHashName(GetHashValue32("6lb")));
    if (arcade) {
        arcade->deleteAllEntries();
        arcade->addEntryByStringID(GetHashValue32("kT_CMNOff"), reinterpret_cast<void*>(0));
        arcade->addEntryByStringID(GetHashValue32("kT_CMNOn"), reinterpret_cast<void*>(1));
        unsigned char index;
        if (arcade->getEntryByData(reinterpret_cast<void*>(options->getOptions().iUseArcadeSFX), &index)) {
            arcade->setCurrentEntryByIndex(index);
        }
        cAudioInterface::bxAudio()->SetArcadeSFX(options->getOptions().iUseArcadeSFX);
    }
    bool inGame = gFEPath == 1;
    if (inGame) {
        cUIListBox* voip = static_cast<cUIListBox*>(mpScreen->getObjectByHashName(GetHashValue32("7lb")));
        if (voip) {
            voip->deleteAllEntries();
            voip->addEntryByStringID(GetHashValue32("kT_CMNOff"), reinterpret_cast<void*>(0));
            voip->addEntryByStringID(GetHashValue32("kT_CMNOn"), reinterpret_cast<void*>(1));
            unsigned char index;
            if (voip->getEntryByData(reinterpret_cast<void*>(options->getOptions().iUseVOIP), &index)) {
                voip->setCurrentEntryByIndex(index);
            }
        }
    }
}
#endif

INCLUDE_ASM("fe/festateoptions", setSoundMode__20cFEStateOptionsSoundUi);
#ifdef SKIP_ASM
// Switches the speaker mode. When the sound system has to restart for it, the front-end audio is reloaded and
// the volume settings put back.
void cFEStateOptionsSound::setSoundMode(unsigned int mode)
{
    int audioMode;
    switch (mode) {
    case 1:
        audioMode = 2;
        break;
    case 2:
        audioMode = 0;
        break;
    case 3:
        audioMode = 3;
        break;
    case 0:
    default:
        audioMode = 1;
        break;
    }
    if (cAudioInterface::bxAudio()->GetStreamSys()->SetMode(static_cast<eSOUNDDEF_MODE>(audioMode))
        == keSOUNDMANAGER_SETMODE_RESTART) {
        float music = cAudioInterface::bxAudio()->GetMusicVolume();
        float sfx = cAudioInterface::bxAudio()->GetSFXVolume();
        float character = cAudioInterface::bxAudio()->GetCharacterVolume();
        bool useDJSpeech = cAudioInterface::bxAudio()->mUseDJSpeech;
        bool arcade = cAudioInterface::bxAudio()->mArcadeSFX;
        int unknown = cAudioInterface::bxAudio()->GetMusicSys()->mLastEvent;
        cAudioInterface::bxAudio()->FrontEndPurge();
        SSXAUDIO_DeInit();
        SSXAUDIO_Init(audioMode);
        cAudioInterface::bxAudio()->SetMusicVolume(static_cast<int>(music));
        cAudioInterface::bxAudio()->SetSFXVolume(static_cast<int>(sfx));
        cAudioInterface::bxAudio()->SetCharacterVolume(static_cast<int>(character));
        cAudioInterface::bxAudio()->SetUseDJSpeech(useDJSpeech);
        cAudioInterface::bxAudio()->SetArcadeSFX(arcade);
        cAudioInterface::bxAudio()->FrontEndLoad();
        cAudioInterface::bxAudio()->GetMusicSys()->MUSIC_EventIfChanged(unknown);
    }
}
#endif

INCLUDE_ASM("fe/festateoptions", __18cFEStateOptionsHUDP9cUIEngine);
#ifdef SKIP_ASM
cFEStateOptionsHUD::cFEStateOptionsHUD(cUIEngine* engine) : cFEState(engine)
{
    setHashName(0x1E);
    gHUDOptionsChanged = 0;
}
#endif

INCLUDE_ASM("fe/festateoptions", onCreateScreen__18cFEStateOptionsHUD);
#ifdef SKIP_ASM
void cFEStateOptionsHUD::onCreateScreen()
{
    mpScreen = getEngine()->addScreenByHashName(this, GetHashValue32("21hud_opt"), 0);
    if (mpScreen) {
        mpScreen->playFrame(0, cUIThread::kTHREAD_PRIMARY);
    }
    updateWidget();
}
#endif

INCLUDE_ASM("fe/festateoptions", onGainFocus__18cFEStateOptionsHUDP8cUIState);
#ifdef SKIP_ASM
void cFEStateOptionsHUD::onGainFocus(cUIState* state)
{
    cUIState::onGainFocus(state);
}
#endif

INCLUDE_ASM("fe/festateoptions", onPopupEvent__18cFEStateOptionsHUDP8cUIStateUi);
#ifdef SKIP_ASM
void cFEStateOptionsHUD::onPopupEvent(cUIState* popup, unsigned int event)
{
    cBEOptionInterface* options = static_cast<cBEOptionInterface*>(cBE::getBE()->getInterface(kInt_Option));
    switch (event) {
    case 0x15:
        break;
    case 0x16:
        if (popup->getHashName() == GetHashValue32("111resetopts") && popup->getData(2)) {
            options->defaultHUD();
            updateWidget();
            gHUDOptionsChanged = 1;
        }
        break;
    }
}
#endif

INCLUDE_ASM("fe/festateoptions", onWidgetMenu__18cFEStateOptionsHUDP7cUIMenuUiUi);
#ifdef SKIP_ASM
int cFEStateOptionsHUD::onWidgetMenu(cUIMenu* menu, unsigned int message, unsigned int index)
{
    if (message != cUIMenu::kONNEXT) {
        if (message == cUIMenu::kONMISC) {
            return cUIThing::kDEFAULTFRAMEJUMP;
        }
    } else {
        return cUIThing::kDONOTHING;
    }
    return defaultWidgetMenuResult();
}
#endif

INCLUDE_ASM("fe/festateoptions", onWidgetEvent__18cFEStateOptionsHUDP8cUIThingUi);
#ifdef SKIP_ASM
void cFEStateOptionsHUD::onWidgetEvent(cUIThing* widget, unsigned int event)
{
    if (widget == 0) {
        return;
    }
    cBEOptionInterface* options = static_cast<cBEOptionInterface*>(cBE::getBE()->getInterface(kInt_Option));
    switch (event) {
    case cUIState::kONOPTION: {
        cFEPopupOptionReset* popup = new ("cFEPopupOptionReset", 0x100, 0) cFEPopupOptionReset(getEngine(), this);
        getEngine()->getStateStack()->pushPopup(popup);
        break;
    }
    case cUIState::kONPREV: {
        options->submit();
        cUIState* prev = getEngine()->getCustomInterface()->getPrevState(this, widget->getMiscData());
        if (prev != 0) {
            getEngine()->getStateStack()->push(prev);
        }
        break;
    }
    case cUIState::kONGAINFOCUS:
        widget->setVisible(true);
        gHUDOptionsChanged = 1;
        cBEOptionInterface::mOption.iHUDDetail = static_cast<unsigned char>(widget->getMiscData());
        break;
    case cUIState::kONLOSEFOCUS:
        if (widget->getHashName() == GetHashValue32("1") || widget->getHashName() == GetHashValue32("2")
            || widget->getHashName() == GetHashValue32("3")) {
            widget->setVisible(false);
        }
        break;
    }
}
#endif

INCLUDE_ASM("fe/festateoptions", updateWidget__18cFEStateOptionsHUD);
#ifdef SKIP_ASM
// Selects the current HUD detail in the menu.
void cFEStateOptionsHUD::updateWidget()
{
    cBEOptionInterface* options = static_cast<cBEOptionInterface*>(cBE::getBE()->getInterface(kInt_Option));
    char name[2] = "1";
    cUIMenu* menu = static_cast<cUIMenu*>(mpScreen->getObjectByHashName(GetHashValue32("Menu")));
    if (menu) {
        for (int i = 0; i < kHUDDETAIL_NUM; i++) {
            name[0] = i + '1';
            cUIThing* item = menu->getObjectByHashName(GetHashValue32(name));
            if (item) {
                item->setMiscData(i);
                if (i == options->getOptions().iHUDDetail) {
                    item->setVisible(true);
                    menu->setSelectedByIndex(i);
                } else {
                    item->setVisible(false);
                }
            }
        }
        menu->mAttr.mOrientation = 0;
    }
}
#endif

INCLUDE_ASM("fe/festateoptions", __25cFEStateOptionsControllerP9cUIEngine);
#ifdef SKIP_ASM
cFEStateOptionsController::cFEStateOptionsController(cUIEngine* engine) : cFEState(engine)
{
    setHashName(0x1F);
    mVibrateOn = 0;
    gControllerOptionsChanged = 0;
}
#endif

INCLUDE_ASM("fe/festateoptions", onCreateScreen__25cFEStateOptionsController);
#ifdef SKIP_ASM
// Fills the two off/on lists and the two preset lists.
void cFEStateOptionsController::onCreateScreen()
{
    mpScreen = getEngine()->addScreenByHashName(this, GetHashValue32("22control"), 0);
    if (mpScreen) {
        mpScreen->playFrame(0, cUIThread::kTHREAD_PRIMARY);
    }
    mTimer[1] = 0;
    mTimer[0] = 0;
    cUIListBox* list = static_cast<cUIListBox*>(mpScreen->getObjectByHashName(GetHashValue32("1lb")));
    if (list) {
        list->addEntryByStringID(GetHashValue32("kT_CMNOff"), 0);
        list->addEntryByStringID(GetHashValue32("kT_CMNOn"), reinterpret_cast<void*>(1));
    }
    list = static_cast<cUIListBox*>(mpScreen->getObjectByHashName(GetHashValue32("2lb")));
    if (list) {
        list->addEntryByStringID(GetHashValue32("kT_CMNOff"), 0);
        list->addEntryByStringID(GetHashValue32("kT_CMNOn"), reinterpret_cast<void*>(1));
    }
    list = static_cast<cUIListBox*>(mpScreen->getObjectByHashName(GetHashValue32("3lb")));
    if (list) {
        list->addEntryByStringID(GetHashValue32("kT_20PresetDefault"), 0);
        list->addEntryByStringID(GetHashValue32("kT_OVRCMNPro"), reinterpret_cast<void*>(1));
    }
    list = static_cast<cUIListBox*>(mpScreen->getObjectByHashName(GetHashValue32("4lb")));
    if (list) {
        list->addEntryByStringID(GetHashValue32("kT_20PresetDefault"), 0);
        list->addEntryByStringID(GetHashValue32("kT_OVRCMNPro"), reinterpret_cast<void*>(1));
    }
    vibratePad(0, 0.0f, 0.0f);
    vibratePad(1, 0.0f, 0.0f);
    updateWidget();
}
#endif

INCLUDE_ASM("fe/festateoptions", onDestroyScreen__25cFEStateOptionsController);
#ifdef SKIP_ASM
void cFEStateOptionsController::onDestroyScreen()
{
    vibratePad(0, 0.0f, 0.0f);
    vibratePad(1, 0.0f, 0.0f);
    cUIState::onDestroyScreen();
}
#endif

INCLUDE_ASM("fe/festateoptions", onPopupEvent__25cFEStateOptionsControllerP8cUIStateUi);
#ifdef SKIP_ASM
void cFEStateOptionsController::onPopupEvent(cUIState* popup, unsigned int event)
{
    cBENewPlayerInterface* players = static_cast<cBENewPlayerInterface*>(cBE::getBE()->getInterface(kInt_Newplayer));
    switch (event) {
    case 0x15:
        vibratePad(0, 0.0f, 0.0f);
        vibratePad(1, 0.0f, 0.0f);
        break;
    case 0x16:
        if (popup->getHashName() == GetHashValue32("111resetopts") && popup->getData(2)) {
            players->defaultCtrl();
            updateWidget();
            gControllerOptionsChanged = 1;
        }
        break;
    }
}
#endif

INCLUDE_ASM("fe/festateoptions", onWidgetEvent__25cFEStateOptionsControllerP8cUIThingUi);
#ifdef SKIP_ASM
// 9 is a changed list: the vibration lists buzz the pad, the control lists update the layout picture.
void cFEStateOptionsController::onWidgetEvent(cUIThing* widget, unsigned int event)
{
    if (widget == 0) {
        return;
    }
    cBENewPlayerInterface* players = static_cast<cBENewPlayerInterface*>(cBE::getBE()->getInterface(kInt_Newplayer));
    switch (event) {
    case cUIState::kONOPTION: {
        cFEPopupOptionReset* popup = new ("cFEPopupOptionReset", 0x100, 0) cFEPopupOptionReset(getEngine(), this);
        getEngine()->getStateStack()->pushPopup(popup);
        break;
    }
    case cUIState::kONPREV: {
        players->submit();
        cUIState* prev = getEngine()->getCustomInterface()->getPrevState(this, widget->getMiscData());
        if (prev != 0) {
            getEngine()->getStateStack()->push(prev);
        }
        break;
    }
    case cUIState::kONCHANGE: {
        cUIListBox* list = static_cast<cUIListBox*>(widget);
        if (widget->getHashName() == GetHashValue32("1lb")) {
            players->setUseDualShock(0, list->getCurrentEntryData() != 0);
            if (players->getUseDualShock(0)) {
                vibratePad(0, 10.0f, 10.0f);
                mTimer[0] = 60;
                mVibrateOn |= 1;
            } else {
                vibratePad(0, 0.0f, 0.0f);
            }
        } else if (widget->getHashName() == GetHashValue32("2lb")) {
            players->setUseDualShock(1, list->getCurrentEntryData() != 0);
            if (players->getUseDualShock(1)) {
                vibratePad(1, 10.0f, 10.0f);
                mTimer[1] = 60;
                mVibrateOn |= 2;
            } else {
                vibratePad(1, 0.0f, 0.0f);
            }
        } else if (widget->getHashName() == GetHashValue32("3lb")) {
            players->setControllerMapping(0, reinterpret_cast<int>(list->getCurrentEntryData()));
            displayPadConfig(list->getCurrentEntryData() == 0);
        } else if (widget->getHashName() == GetHashValue32("4lb")) {
            players->setControllerMapping(1, reinterpret_cast<int>(list->getCurrentEntryData()));
            displayPadConfig(list->getCurrentEntryData() == 0);
        }
        gControllerOptionsChanged = 1;
        break;
    }
    }
}
#endif

INCLUDE_ASM("fe/festateoptions", onWidgetMenu__25cFEStateOptionsControllerP7cUIMenuUiUi);
#ifdef SKIP_ASM
int cFEStateOptionsController::onWidgetMenu(cUIMenu* menu, unsigned int message, unsigned int index)
{
    cBENewPlayerInterface* players = static_cast<cBENewPlayerInterface*>(cBE::getBE()->getInterface(kInt_Newplayer));
    switch (message) {
    case cUIMenu::kONMISC:
        return cUIThing::kDEFAULTFRAMEJUMP;
    case cUIMenu::kSCROLLCHANGE: {
        int rider;
        switch (menu->mScrollItemCurrent) {
        case 2:
            rider = 0;
            break;
        case 3:
            rider = 1;
            break;
        default:
            return defaultWidgetMenuResult();
        }
        displayPadConfig(players->getControllerMapping(rider) == 0);
        break;
    }
    case cUIMenu::kONNEXT:
        return cUIThing::kDONOTHING;
    }
    return defaultWidgetMenuResult();
}
#endif

INCLUDE_ASM("fe/festateoptions", onWidgetPair__25cFEStateOptionsControllerP7cUIPairUi);
#ifdef SKIP_ASM
int cFEStateOptionsController::onWidgetPair(cUIPair* pair, unsigned int message)
{
    return message ? cUIThing::kDEFAULTFRAMEJUMP : 0;
}
#endif

INCLUDE_ASM("fe/festateoptions", updateWidget__25cFEStateOptionsController);
#ifdef SKIP_ASM
// Shows the saved vibration and control settings in the four lists.
void cFEStateOptionsController::updateWidget()
{
    cBENewPlayerInterface* players = static_cast<cBENewPlayerInterface*>(cBE::getBE()->getInterface(kInt_Newplayer));
    unsigned char index[4];
    cUIListBox* list = static_cast<cUIListBox*>(mpScreen->getObjectByHashName(GetHashValue32("1lb")));
    if (list) {
        list->getEntryByData(reinterpret_cast<void*>(players->getUseDualShock(0)), &index[0]);
        list->setCurrentEntryByIndex(index[0]);
    }
    list = static_cast<cUIListBox*>(mpScreen->getObjectByHashName(GetHashValue32("2lb")));
    if (list) {
        list->getEntryByData(reinterpret_cast<void*>(players->getUseDualShock(1)), &index[1]);
        list->setCurrentEntryByIndex(index[1]);
    }
    list = static_cast<cUIListBox*>(mpScreen->getObjectByHashName(GetHashValue32("3lb")));
    if (list) {
        list->getEntryByData(reinterpret_cast<void*>(players->getControllerMapping(0)), &index[2]);
        list->setCurrentEntryByIndex(index[2]);
        displayPadConfig(players->getControllerMapping(0) == 0);
    }
    list = static_cast<cUIListBox*>(mpScreen->getObjectByHashName(GetHashValue32("4lb")));
    if (list) {
        list->getEntryByData(reinterpret_cast<void*>(players->getControllerMapping(1)), &index[3]);
        list->setCurrentEntryByIndex(index[3]);
    }
}
#endif

INCLUDE_ASM("fe/festateoptions", displayPadConfig__25cFEStateOptionsControllerb);
#ifdef SKIP_ASM
// Shows the button layout picture and text for the default or the pro controls.
void cFEStateOptionsController::displayPadConfig(bool isDefault)
{
    cUIThing* thing = mpScreen->getObjectByHashName(GetHashValue32(kpPadConfigDefaultPic));
    if (thing) {
        thing->setVisible(isDefault);
    }
    thing = mpScreen->getObjectByHashName(GetHashValue32(kpPadConfigProPic));
    if (thing) {
        thing->setVisible(!isDefault);
    }
    thing = mpScreen->getObjectByHashName(GetHashValue32("default text"));
    if (thing) {
        thing->setVisible(isDefault);
    }
    thing = mpScreen->getObjectByHashName(GetHashValue32("pro text"));
    if (thing) {
        thing->setVisible(!isDefault);
    }
}
#endif

INCLUDE_ASM("fe/festateoptions", onUpdate__25cFEStateOptionsController);
#ifdef SKIP_ASM
// Stops each pad's vibration when its timer runs out.
void cFEStateOptionsController::onUpdate()
{
    cUIState::onUpdate();
    if (mVibrateOn & 1) {
        if (mTimer[0] > 0) {
            mTimer[0]--;
        } else {
            mTimer[0] = 0;
            mVibrateOn &= ~1;
            vibratePad(0, 0.0f, 0.0f);
        }
    }
    if (mVibrateOn & 2) {
        if (mTimer[1] > 0) {
            mTimer[1]--;
        } else {
            mTimer[1] = 0;
            mVibrateOn &= ~2;
            vibratePad(1, 0.0f, 0.0f);
        }
    }
}
#endif

INCLUDE_ASM("fe/festateoptions", vibratePad__25cFEStateOptionsControllercff);
#ifdef SKIP_ASM
// Sets both vibration motors of a pad from the two test strengths.
void cFEStateOptionsController::vibratePad(char player, float strength1, float strength2)
{
    float scaled1 = strength1 * 0.91333336f - 18.518518f;
    float clamped1 = 0.0f;
    if (scaled1 >= 0.0f) {
        clamped1 = scaled1;
    }
    strength2 *= 0.99166667f;
    cPadDevice* device = 0;
    if (PadCache != 0) {
        device = PadCache->PadDevices[player];
    }
    if (device->numActuators() == 2) {
        // g++ max operator; fMax doesn't give this register order.
        device->setActuator(0, ((strength2 - 0.5f) * 0.01f >? (clamped1 - 2.0f) / 972.2222f) >? 0.0f);
        device->setActuator(1, ((strength2 - 70.0f) * 0.00625f >? (clamped1 - 100.0f) / 5000.0f) >? 0.0f);
    }
}
#endif

INCLUDE_RODATA("fe/festateoptions", D_0045DD20);

INCLUDE_RODATA("fe/festateoptions", D_0045DD30);

INCLUDE_RODATA("fe/festateoptions", D_0045DD40);

INCLUDE_RODATA("fe/festateoptions", D_0045DD50);

INCLUDE_RODATA("fe/festateoptions", D_0045DD68);

INCLUDE_RODATA("fe/festateoptions", D_0045DD90);

INCLUDE_RODATA("fe/festateoptions", D_0045DDA0);

INCLUDE_RODATA("fe/festateoptions", D_0045DDB8);

INCLUDE_RODATA("fe/festateoptions", D_0045DDC8);

INCLUDE_RODATA("fe/festateoptions", D_0045DDD8);

INCLUDE_RODATA("fe/festateoptions", D_0045DDF0);

INCLUDE_RODATA("fe/festateoptions", D_0045DE00);

INCLUDE_RODATA("fe/festateoptions", D_0045DE10);

INCLUDE_RODATA("fe/festateoptions", D_0045DE20);

INCLUDE_RODATA("fe/festateoptions", D_0045DE30);

INCLUDE_RODATA("fe/festateoptions", D_0045DE40);

INCLUDE_RODATA("fe/festateoptions", D_0045DE50);

INCLUDE_RODATA("fe/festateoptions", D_0045DE60);

INCLUDE_RODATA("fe/festateoptions", D_0045DE70);

INCLUDE_RODATA("fe/festateoptions", D_0045DE88);

INCLUDE_RODATA("fe/festateoptions", D_0045DEA0);

INCLUDE_RODATA("fe/festateoptions", D_0045DEB0);

INCLUDE_RODATA("fe/festateoptions", D_0045DEC0);

INCLUDE_RODATA("fe/festateoptions", D_0045DED0);

INCLUDE_RODATA("fe/festateoptions", D_0045DEE0);

INCLUDE_RODATA("fe/festateoptions", D_0045DEF0);

INCLUDE_RODATA("fe/festateoptions", D_0045DF00);

INCLUDE_RODATA("fe/festateoptions", D_0045DF10);

INCLUDE_RODATA("fe/festateoptions", D_0045DF20);

INCLUDE_RODATA("fe/festateoptions", D_0045DF30);

INCLUDE_RODATA("fe/festateoptions", D_0045DF40);

INCLUDE_RODATA("fe/festateoptions", D_0045DF50);

INCLUDE_RODATA("fe/festateoptions", D_0045DF68);

INCLUDE_RODATA("fe/festateoptions", D_0045DF88);

INCLUDE_RODATA("fe/festateoptions", D_0045DFA0);

INCLUDE_RODATA("fe/festateoptions", D_0045DFC0);

INCLUDE_RODATA("fe/festateoptions", D_0045DFD0);

INCLUDE_RODATA("fe/festateoptions", D_0045DFE8);

INCLUDE_RODATA("fe/festateoptions", D_0045E000);

INCLUDE_RODATA("fe/festateoptions", D_0045E018);

INCLUDE_RODATA("fe/festateoptions", D_0045E028);

INCLUDE_RODATA("fe/festateoptions", D_0045E038);

INCLUDE_RODATA("fe/festateoptions", D_0045E068);

INCLUDE_RODATA("fe/festateoptions", D_0045E078);

INCLUDE_RODATA("fe/festateoptions", D_0045E090);

INCLUDE_RODATA("fe/festateoptions", D_0045E0A0);

INCLUDE_RODATA("fe/festateoptions", D_0045E0B0);

INCLUDE_ASM("fe/festateoptions", __23cFEStateOptionsSaveLoadP9cUIEngine);
#ifdef SKIP_ASM
cFEStateOptionsSaveLoad::cFEStateOptionsSaveLoad(cUIEngine* engine) : cFEState(engine)
{
    setHashName(0x20);
    mCurrentCtrl = 0;
}
#endif

INCLUDE_ASM("fe/festateoptions", onCreateScreen__23cFEStateOptionsSaveLoad);
#ifdef SKIP_ASM
void cFEStateOptionsSaveLoad::onCreateScreen()
{
    mpScreen = getEngine()->addScreenByHashName(this, GetHashValue32("25saveload"), 0);
    if (mpScreen) {
        mpScreen->playFrame(0, cUIThread::kTHREAD_PRIMARY);
    }
}
#endif

INCLUDE_ASM("fe/festateoptions", onWidgetCreate__23cFEStateOptionsSaveLoadP8cUIThing);
#ifdef SKIP_ASM
// Tags each menu item with what it does.
void cFEStateOptionsSaveLoad::onWidgetCreate(cUIThing* widget)
{
    if (widget->getHashName() == GetHashValue32("1saveoptions")) {
        widget->setMiscData(0);
    } else if (widget->getHashName() == GetHashValue32("2loadoptions")) {
        widget->setMiscData(2);
    } else if (widget->getHashName() == GetHashValue32("3loadreplay")) {
        widget->setMiscData(1);
    } else if (widget->getHashName() == GetHashValue32("4new game")) {
        widget->setMiscData(3);
    } else if (widget->getHashName() == GetHashValue32("3")) {
        widget->setMiscData(0x300);
    } else if (widget->getHashName() == GetHashValue32("2")) {
        widget->setMiscData(0x200);
    }
}
#endif

INCLUDE_ASM("fe/festateoptions", onPreRender2D__23cFEStateOptionsSaveLoad);
#ifdef SKIP_ASM
void cFEStateOptionsSaveLoad::onPreRender2D()
{
    if (gInLodge) {
        cUIThing* widget = mpScreen->getObjectByHashName(GetHashValue32("3loadreplay"));
        if (widget) {
            DisableTextWidget(widget);
        }
        widget = mpScreen->getObjectByHashName(GetHashValue32("4new game"));
        if (widget) {
            DisableTextWidget(widget);
        }
    }
}
#endif

INCLUDE_ASM("fe/festateoptions", onWidgetMenu__23cFEStateOptionsSaveLoadP7cUIMenuUiUi);
#ifdef SKIP_ASM
int cFEStateOptionsSaveLoad::onWidgetMenu(cUIMenu* menu, unsigned int message, unsigned int index)
{
    switch (message) {
    case cUIMenu::kONOPTION:
    case cUIMenu::kONMISC:
        return cUIThing::kDEFAULTFRAMEJUMP;
    }
    return defaultWidgetMenuResult();
}
#endif

INCLUDE_ASM("fe/festateoptions", onPopupEvent__23cFEStateOptionsSaveLoadP8cUIStateUi);
#ifdef SKIP_ASM
// 0x16 starts a new game profile: the player's name, rider and both menu riders are reset.
void cFEStateOptionsSaveLoad::onPopupEvent(cUIState* popup, unsigned int event)
{
    switch (event) {
    case 0xF:
        popup->miMiscData = 1;
        getEngine()->getStateStack()->pop(1);
        break;
    case 0x10:
        popup->miMiscData = 0;
        getEngine()->getStateStack()->pop(1);
        break;
    case 0x15:
        break;
    case 0x16:
        if (popup->miMiscData) {
            int user = mUserNum;
            if (user < 0) {
                user = 0;
            }
            cBENewPlayerInterface* players =
                static_cast<cBENewPlayerInterface*>(cBE::getBE()->getInterface(kInt_Newplayer));
            players->setPlayerName(user, "");
            players->submit();
            cBE::getBE()->newProfile(user);
            cFERider* rider = SSXApp->m_pAptFE->mRiders.getHuman(0);
            rider->purge();
            rider->init(0, 4, false);
            rider = SSXApp->m_pAptFE->mRiders.getHuman(1);
            rider->purge();
            rider->init(1, 0, false);
            cUIState* next = getEngine()->getCustomInterface()->getNextState(this, (1 << mCurrentCtrl) | 0x100);
            if (next != 0) {
                getEngine()->getStateStack()->push(next);
            }
            unsigned int frame = mpScreen->getFrameByLabel(GetHashValue32("TransitionOut"));
            if (frame != 0xFFFF) {
                mpScreen->playFrame(frame, cUIThread::kTHREAD_NORMAL);
            }
        }
        break;
    }
}
#endif

INCLUDE_ASM("fe/festateoptions", onWidgetEvent__23cFEStateOptionsSaveLoadP8cUIThingUi);
#ifdef SKIP_ASM
// Choosing "new game" asks for confirmation; anything else moves to the state the front end gives.
void cFEStateOptionsSaveLoad::onWidgetEvent(cUIThing* widget, unsigned int event)
{
    if (widget == 0) {
        return;
    }
    switch (event) {
    case cUIState::kONNEXT: {
        unsigned int action = widget->getMiscData();
        widget->setMiscData(3);
        if (action == 3) {
            mCurrentCtrl = cUIState::mCurrentCtrl;
            unsigned short* message = SSXApp->getFELocale()->getString("kT_HELPCreateNewFilePrompt");
            cFEPopupConfirm* popup = new ("cFEPopupConfirm", 0x100, 0)
                cFEPopupConfirm(getEngine(), this, message, false, false, 0, false, false);
            popup->setDefaultButton(1);
            popup->miMiscData = 0;
            getEngine()->getStateStack()->pushPopup(popup);
        } else {
            if (action > 3) {
                action |= 1 << cUIState::mCurrentCtrl;
            }
            cUIState* next = getEngine()->getCustomInterface()->getNextState(this, action);
            if (next != 0) {
                getEngine()->getStateStack()->push(next);
            }
        }
        break;
    }
    case cUIState::kONPREV: {
        cUIState* prev = getEngine()->getCustomInterface()->getPrevState(this, widget->getMiscData());
        if (prev != 0) {
            getEngine()->getStateStack()->push(prev);
        }
        break;
    }
    }
}
#endif

INCLUDE_ASM("fe/festateoptions", __27cFEStateOptionsDeviceSelectP9cUIEngineibT3);
#ifdef SKIP_ASM
cFEStateOptionsDeviceSelect::cFEStateOptionsDeviceSelect(cUIEngine* engine, int type, bool isSaveScreen, bool online)
    : cFEMemCard(engine, type)
{
    mIsSaveScreen = isSaveScreen;
    mbOnline = online;
    mIsHidden = false;
    mbChoseToSave = false;
    setHashName(0x21);
    if (!isSaveScreen) {
        SSXApp->getMCManager()->PollForFullCard(false);
    }
}
#endif

INCLUDE_ASM("fe/festateoptions", onCreateScreen__27cFEStateOptionsDeviceSelect);
#ifdef SKIP_ASM
// Titles the screen for loading a replay, saving or loading the options, then sets up one row per memory card
// device (only the first is shown outside replays).
void cFEStateOptionsDeviceSelect::onCreateScreen()
{
    mpScreen = getEngine()->addScreenByHashName(this, GetHashValue32("120MCselect"), 0);
    if (mpScreen) {
        mpScreen->playFrame(0, cUIThread::kTHREAD_PRIMARY);
        cUIThing* thing;
        thing = mpScreen->getObjectByHashName(GetHashValue32("btext3"));
        thing->setVisible(false);
        thing = mpScreen->getObjectByHashName(GetHashValue32("btext3a"));
        thing->setVisible(false);
        const unsigned short* title;
        if (mType == 1) {
            title = SSXApp->getFELocale()->getString("kT_TITLELoadReplay");
            thing = mpScreen->getObjectByHashName(GetHashValue32("btext3a"));
            thing->setVisible(true);
            thing = mpScreen->getObjectByHashName(GetHashValue32("helprelay ps2"));
            mpScreen->getObjectByHashName(GetHashValue32("ps2sq"))->setVisible(false);
            thing->setVisible(true);
            thing = mpScreen->getObjectByHashName(GetHashValue32("btext5"));
            thing->setVisible(false);
        } else if (mIsSaveScreen) {
            title = SSXApp->getFELocale()->getString("kT_TITLESaveOptions");
            thing = mpScreen->getObjectByHashName(GetHashValue32("btext3"));
            thing->setVisible(true);
            thing = mpScreen->getObjectByHashName(GetHashValue32("helpsave ps2"));
            thing->setVisible(true);
        } else {
            title = SSXApp->getFELocale()->getString("kT_TITLELoadOptions");
            thing = mpScreen->getObjectByHashName(GetHashValue32("btext3a"));
            thing->setVisible(true);
            thing = mpScreen->getObjectByHashName(GetHashValue32("helpload ps2"));
            mpScreen->getObjectByHashName(GetHashValue32("ps2sq"))->setVisible(false);
            thing->setVisible(true);
            thing = mpScreen->getObjectByHashName(GetHashValue32("btext5"));
            thing->setVisible(false);
        }
        static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("title_Save Load")))
            ->setUnicodeString(title);
        static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("1percentage")))->setAsciiString("");
        static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("Memory card text")))->setAsciiString("");
        const unsigned short* empty = SSXApp->getFELocale()->getString("kT_MEMEmpty");
        char name[32];
        for (int i = 1; i < 5; i++) {
            sprintf(name, "%dmemory card", i);
            cUIText* item = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32(name)));
            item->setMiscData(i - 1);
            item->setUnicodeString(empty);
            item->mStaticColour = gStaticColour;
            item->setUseStaticColour(true);
            if (mType != 1 && i > 1) {
                item->setStatic(true);
                item->setVisible(false);
                sprintf(name, "%d", i);
                cUIText* number = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32(name)));
                number->setVisible(false);
                number->setAsciiString(name);
            }
        }
    }
}
#endif

INCLUDE_ASM("fe/festateoptions", onWidgetMenu__27cFEStateOptionsDeviceSelectP7cUIMenuUiUi);
#ifdef SKIP_ASM
int cFEStateOptionsDeviceSelect::onWidgetMenu(cUIMenu* menu, unsigned int message, unsigned int index)
{
    cMCOverlayManager* manager = SSXApp->getMCManager();
    switch (message) {
    case cUIMenu::kONOPTION:
        if (mIsSaveScreen && manager->mpMemCard->IsUsable(manager->mSelectedDevice)) {
            break;
        }
    case cUIMenu::kONNEXT:
        if (manager->mpMemCard->IsUsable(manager->mSelectedDevice)) {
            break;
        }
    case cUIMenu::kONMISC:
        return cUIThing::kDEFAULTFRAMEJUMP;
    }
    return defaultWidgetMenuResult();
}
#endif

INCLUDE_ASM("fe/festateoptions", onWidgetEvent__27cFEStateOptionsDeviceSelectP8cUIThingUi);
#ifdef SKIP_ASM
// 5 chooses a file, 6 cancels and 7 deletes the highlighted one.
void cFEStateOptionsDeviceSelect::onWidgetEvent(cUIThing* widget, unsigned int event)
{
    cMCOverlayManager* manager = SSXApp->getMCManager();
    switch (event) {
    case cUIState::kONNEXT:
        if (widget != 0 && !mIsProcessing) {
            mbChoseToSave = true;
            if (mScreenStatus == 3 && mMainButtonActive) {
                mSlot = widget->getMiscData();
                manager->mFileCursor = mSlot;
                if (mType == 2 && mIsSaveScreen) {
                    manager->writeSetFileType(kMCFileType_Settings, -1);
                    mIsSavePressed = true;
                    mIsProcessing = true;
                    mState = 3;
                } else if (mType == 1) {
                    if (manager->mpMemCard->HasFileName(mSlot)) {
                        manager->readSetFileType(kMCFileType_Replay);
                        confirmLoad();
                        break;
                    }
                } else {
                    if (manager->mpMemCard->HasFileName(mSlot)) {
                        manager->readSetFileType(kMCFileType_Settings);
                        confirmLoad();
                        break;
                    }
                }
                displayStatusPopup();
            }
        }
        break;
    case cUIState::kONPREV: {
        mbChoseToSave = false;
        cMCOverlayManager* cancelManager = SSXApp->getMCManager();
        if (mIsProcessing != true && mState != 6) {
            mIsCancelPressed = true;
            if (mState == 0 || mState == 2 || mState == 1) {
                cancelManager->SetState(kMCOverlay_Idle);
            }
            mState = 6;
        }
        break;
    }
    case cUIState::kONOPTION:
        if (mIsProcessing != true && mState != 6 && mIsSaveScreen) {
            cMCOverlayManager* deleteManager = SSXApp->getMCManager();
            if (deleteManager->mpMemCard->IsUsable(deleteManager->mSelectedDevice)) {
                mSlot = widget->getMiscData();
                deleteManager->mFileCursor = mSlot;
                if (mState == 1 && deleteManager->mpMemCard->HasFileName(mSlot)) {
                    mIsProcessing = true;
                    mState = 4;
                    deleteManager->SetAction(kMCOVAction_LoadSave);
                    deleteManager->SetState(kMCOverlay_DeleteConfirm);
                }
            }
        }
        break;
    }
}
#endif

INCLUDE_ASM("fe/festateoptions", hideActionButtons__27cFEStateOptionsDeviceSelectb);
#ifdef SKIP_ASM
void cFEStateOptionsDeviceSelect::hideActionButtons(bool hide)
{
    if (mIsHidden != hide) {
        bool show = !hide;
        mpScreen->getObjectByHashName(GetHashValue32("ps2x"))->setVisible(show);
        if (mIsSaveScreen) {
            mpScreen->getObjectByHashName(GetHashValue32("btext3"))->setVisible(show);
            mpScreen->getObjectByHashName(GetHashValue32("btext5"))->setVisible(show);
            mpScreen->getObjectByHashName(GetHashValue32("ps2sq"))->setVisible(show);
        } else {
            mpScreen->getObjectByHashName(GetHashValue32("btext3a"))->setVisible(show);
        }
        mIsHidden = hide;
    }
}
#endif

INCLUDE_ASM("fe/festateoptions", hideDeleteButton__27cFEStateOptionsDeviceSelectb);
#ifdef SKIP_ASM
void cFEStateOptionsDeviceSelect::hideDeleteButton(bool hide)
{
    if (mIsSaveScreen) {
        bool show = !hide;
        mpScreen->getObjectByHashName(GetHashValue32("btext5"))->setVisible(show);
        mpScreen->getObjectByHashName(GetHashValue32("ps2sq"))->setVisible(show);
    }
    mDeleteButtonActive = !hide;
}
#endif

INCLUDE_ASM("fe/festateoptions", hideMainButton__27cFEStateOptionsDeviceSelectbT1);
#ifdef SKIP_ASM
// hide is used on the load screen, hideSave on the save screen.
void cFEStateOptionsDeviceSelect::hideMainButton(bool hide, bool hideSave)
{
    cUIThing* button = mpScreen->getObjectByHashName(GetHashValue32("ps2x"));
    if (mIsSaveScreen) {
        bool show = !hideSave;
        mpScreen->getObjectByHashName(GetHashValue32("btext3"))->setVisible(show);
        mMainButtonActive = show;
        button->setVisible(show);
    } else {
        bool show = !hide;
        mpScreen->getObjectByHashName(GetHashValue32("btext3a"))->setVisible(show);
        mMainButtonActive = show;
        button->setVisible(show);
    }
}
#endif

INCLUDE_ASM("fe/festateoptions", updateDone__27cFEStateOptionsDeviceSelect);
#ifdef SKIP_ASM
// Pushes the screen that follows once the card work is over.
void cFEStateOptionsDeviceSelect::updateDone()
{
    if (!mIsDone) {
        cUICustomInterface* custom = getEngine()->getCustomInterface();
        int id = mType == 1;
        if (mIsCancelPressed == true) {
            id = 0;
        }
        if (!mIsLoadDoneOK) {
            id = 0;
        }
        if (mbOnline) {
            id = 2;
        }
        cUIState* next = custom->getPrevState(this, id);
        if (next != 0) {
            getEngine()->getStateStack()->pushCheck(next);
        }
    }
    mIsDone = true;
}
#endif

INCLUDE_ASM("fe/festateoptions", displayStatus__27cFEStateOptionsDeviceSelect);
#ifdef SKIP_ASM
void cFEStateOptionsDeviceSelect::displayStatus()
{
    cMCOverlayManager* manager = SSXApp->getMCManager();
    unsigned short display[800];
    if (displayFileOK()) {
        if (!manager->mpMemCard->IsAvailable()) {
            callbackDisplayNoCards();
        } else if (mScreenStatus != 3) {
            triggerDisplayState(3);
        }
    }
    if (displayFileOK()) {
        bool newSet = false;
        setMenuHighlight();
        manager->GetDeviceDisplayString(manager->mSelectedDevice, display, 800);
        static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("Memory card text")))
            ->setUnicodeStringWrap(display);
        mLastSelectedDevice = manager->mSelectedDevice;
        cUIText* text = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("1percentage")));
        text->setVisible(false);
        for (int i = 1; i < 5 && (mType == 1 || i < 2); i++) {
            unsigned short title[40];
            char name[64];
            sprintf(name, "%dmemory card", i);
            text = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32(name)));
            manager->mpMemCard->GetTitleString(i - 1, title);
            text->setUnicodeString(title);
            if (!manager->mpMemCard->HasFileName(i - 1) && !manager->mpMemCard->IsFileSlotDisabled(i - 1)
                && manager->mpMemCard->IsFormatted()) {
                if (mType == 1) {
                    text->setUseStaticColour(true);
                    text->setStatic(true);
                } else if (!newSet && mIsSaveScreen) {
                    newSet = true;
                    text->setStatic(false);
                    text->setUseStaticColour(false);
                } else {
                    text->setUseStaticColour(true);
                    text->setStatic(true);
                }
            } else if (manager->mpMemCard->IsUsable(manager->mSelectedDevice)) {
                if (manager->mpMemCard->IsFileSlotDisabled(i - 1)) {
                    text->setStatic(true);
                    text->setUseStaticColour(true);
                } else {
                    text->setStatic(false);
                    text->setUseStaticColour(false);
                }
            } else {
                text->setUseStaticColour(true);
                text->setStatic(true);
            }
        }
        if (checkNextAvailableDevice(manager, manager->mSelectedDevice, true) == -1) {
            mpScreen->getObjectByHashName(GetHashValue32("arrow left"))->setVisible(false);
        } else {
            mpScreen->getObjectByHashName(GetHashValue32("arrow left"))->setVisible(true);
        }
        if (checkNextAvailableDevice(manager, manager->mSelectedDevice, false) == -1) {
            mpScreen->getObjectByHashName(GetHashValue32("arrow right"))->setVisible(false);
        } else {
            mpScreen->getObjectByHashName(GetHashValue32("arrow right"))->setVisible(true);
        }
    }
    if (mScreenStatus != 3) {
        for (int i = 1; i < 5 && (mType == 1 || i < 2);) {
            char name[80];
            sprintf(name, "%dmemory card", i);
            i++;
            cUIText* text = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32(name)));
            text->setUseStaticColour(false);
            text->setStatic(true);
        }
    }
}
#endif

INCLUDE_ASM("fe/festateoptions", __21cFEStateProfileSelectP9cUIEngine);
#ifdef SKIP_ASM
cFEStateProfileSelect::cFEStateProfileSelect(cUIEngine* engine) : cFEState(engine)
{
    setHashName(8);
}
#endif

INCLUDE_ASM("fe/festateoptions", onCreateScreen__21cFEStateProfileSelect);
#ifdef SKIP_ASM
void cFEStateProfileSelect::onCreateScreen()
{
    mpScreen = getEngine()->addScreenByHashName(this, GetHashValue32("05sel_prof"), 0);
    if (mpScreen != 0) {
        mpScreen->playFrame(0, cUIThread::kTHREAD_PRIMARY);
    }
}
#endif

INCLUDE_RODATA("fe/festateoptions", D_0045E0C0);

INCLUDE_RODATA("fe/festateoptions", D_0045E0D0);

INCLUDE_RODATA("fe/festateoptions", D_0045E0E0);

INCLUDE_RODATA("fe/festateoptions", D_0045E0F0);

INCLUDE_RODATA("fe/festateoptions", D_0045E100);

INCLUDE_RODATA("fe/festateoptions", D_0045E110);

INCLUDE_RODATA("fe/festateoptions", D_0045E130);

INCLUDE_RODATA("fe/festateoptions", D_0045E140);

INCLUDE_RODATA("fe/festateoptions", D_0045E150);

INCLUDE_RODATA("fe/festateoptions", D_0045E168);

INCLUDE_RODATA("fe/festateoptions", D_0045E178);

INCLUDE_RODATA("fe/festateoptions", D_0045E190);

INCLUDE_RODATA("fe/festateoptions", D_0045E1A0);

INCLUDE_RODATA("fe/festateoptions", D_0045E1B8);

INCLUDE_RODATA("fe/festateoptions", D_0045E1C8);

INCLUDE_RODATA("fe/festateoptions", D_0045E1D8);

INCLUDE_RODATA("fe/festateoptions", D_0045E1E8);

INCLUDE_RODATA("fe/festateoptions", D_0045E200);

INCLUDE_RODATA("fe/festateoptions", D_0045E210);

INCLUDE_RODATA("fe/festateoptions", D_0045E220);

INCLUDE_RODATA("fe/festateoptions", D_0045E230);

INCLUDE_RODATA("fe/festateoptions", D_0045E240);

INCLUDE_ASM("fe/festateoptions", onWidgetEvent__21cFEStateProfileSelectP8cUIThingUi);
#ifdef SKIP_ASM
// Events 1 and 2 tint the widget (green, then white again); accepting tints it red and moves on.
void cFEStateProfileSelect::onWidgetEvent(cUIThing* widget, unsigned int event)
{
    if (widget == 0) {
        return;
    }
    switch (event) {
    case cUIState::kONNEXT: {
        widget->setColour(tARGB(1.0f, 1.0f, 0.0f, 0.0f));
        cUIState* next = getEngine()->getCustomInterface()->getNextState(this, widget->getMiscData());
        if (next != 0) {
            getEngine()->getStateStack()->push(next);
        }
        break;
    }
    case cUIState::kONPREV: {
        cUIState* prev = getEngine()->getCustomInterface()->getPrevState(this, widget->getMiscData());
        if (prev != 0) {
            getEngine()->getStateStack()->push(prev);
        }
        break;
    }
    case cUIState::kONGAINFOCUS:
        widget->setColour(tARGB(1.0f, 0.0f, 1.0f, 0.0f));
        break;
    case cUIState::kONLOSEFOCUS:
        widget->setColour(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
        break;
    }
}
#endif
