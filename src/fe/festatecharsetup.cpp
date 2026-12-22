#include "common.h"
#include "fe/festatecharsetup.h"
#include "fe/festatecharselect.h"
#include "fe/festateprofile.h"
#include <stdio.h>
#include "be/beintstat.h"
#include "ui/uiprogress.h"
#include "ui/uithing.h"
#include "fe/ovstatepause.h"
#include "fe/fecustom.h"
#include "ui/uiengine.h"
#include "bx/hashname.h"
#include "ui/uimenu.h"
#include "ui/uitext.h"
#include "ui/uiicon.h"
#include "ui/uisound.h"
#include "ui/uiscreen.h"
#include "ui/uistatestack.h"
#include "main/ssxapp.h"
#include "fe/fereal.h"
#include "ai/rideranim.h"
#include "be/be.h"
#include "be/beintplayer.h"
#include "be/beintreward.h"
#include "be/bedbreward.h"
#include "be/beintnewrace.h"
#include "be/beintcharacter.h"
#include "be/beintecon.h"
#include "be/beintbagt.h"
#include "fe/fepopup.h"
#include "fe/festatecharequip.h"
#include "sound/audiointerface.h"
#include "sound/ssxaudio.h"
#include "fe/fefullkeyboard.h"
#include "fe/festateoptions.h"
#include "bx/memman.h"
#include "eamath.h"
#include "animation/animmodel.h"

// A trick name's display string (a lookup in the gStrTrickNameGrab table; see docs/unnamed_symbols.md).
const char* getGrabTrickName(int name);
extern cUISoundInterface gUISoundNull; // the silent default sound interface

// The character at each place in the names menu (see docs/unnamed_symbols.md).
extern char kCharSelectOrder[10];
#ifndef SKIP_ASM
// This unit's .sdata string literals, for its functions linked from asm.
char D_004A13A8[] = "0pb";
#endif
// The stat format: retail reads it gp-relative, so it was a small global array, not a literal.
char D_004A13B0[] = "%.1f";
#ifndef SKIP_ASM
// This unit's .sdata string literals, for its functions linked from asm.
char D_004A13B8[] = "overall";
char D_004A13C0[] = "macface";
char D_004A13C8[] = "zoeface";
char D_004A13D0[] = "pic1";
char D_004A13D8[] = "pic2";
char D_004A13E0[] = "pic3";
char D_004A13E8[] = "pic4";
char D_004A13F0[] = "pic5";
char D_004A13F8[] = "pic6";
char D_004A1400[] = "6pics";
char D_004A1408[] = "";
char D_004A1410[] = "title";
char D_004A1418[] = "ck%02d";
char D_004A1420[] = "bsl2";
char D_004A1428[] = "bsl1";
char D_004A1430[] = "bsr1";
char D_004A1438[] = "bsr2";
char D_004A1440[] = "inst0";
char D_004A1448[] = "inst1";
char D_004A1450[] = "inst2";
char D_004A1458[] = "btext5";
char D_004A1460[] = "ps2sq";
char D_004A1468[] = "mute";
char D_004A1470[] = "Mute";
char D_004A1478[] = "indy";
char D_004A1480[] = "Indy";
char D_004A1488[] = "method";
char D_004A1490[] = "Method";
char D_004A1498[] = "nose";
char D_004A14A0[] = "tail";
char D_004A14A8[] = "done";
#endif

#ifdef SKIP_ASM
const char* kCharSetupElementNames[10] = {
    "mobyface", "kaoriface", "allegraface", "macface", "zoeface", "griffface", "eliseface", "nateface", "psymonface",
    "viggoface",
};
const char* kCheatCharPicNames[6] = {"pic1", "pic2", "pic3", "pic4", "pic5", "pic6"};
#else
// The asm build has the strings in its INCLUDE_RODATA constants and in the guarded small data block above.
extern char D_0045D700[];
extern char D_0045D710[];
extern char D_0045D720[];
extern char D_004A13C0[];
extern char D_004A13C8[];
extern char D_0045D730[];
extern char D_0045D740[];
extern char D_0045D750[];
extern char D_0045D760[];
extern char D_0045D770[];
extern char D_004A13D0[];
extern char D_004A13D8[];
extern char D_004A13E0[];
extern char D_004A13E8[];
extern char D_004A13F0[];
extern char D_004A13F8[];
const char* kCharSetupElementNames[10] = {D_0045D700, D_0045D710, D_0045D720, D_004A13C0, D_004A13C8, D_0045D730, D_0045D740, D_0045D750, D_0045D760, D_0045D770};
const char* kCheatCharPicNames[6] = {D_004A13D0, D_004A13D8, D_004A13E0, D_004A13E8, D_004A13F0, D_004A13F8};
#endif

INCLUDE_RODATA("fe/festatecharsetup", D_0045D698);

INCLUDE_RODATA("fe/festatecharsetup", D_0045D6A8);

INCLUDE_ASM("fe/festatecharsetup", onWidgetEvent__18cFEStateCharSelectP8cUIThingUi);
#ifdef SKIP_ASM
void cFEStateCharSelect::onWidgetEvent(cUIThing* widget, unsigned int event)
{
    if (!widget) {
        return;
    }
    switch (event) {
    case cUIState::kONNEXT: {
        cFERider* rider = SSXApp->m_pAptFE->mRiders.getHuman(mUserNum);
        rider->mSelected = true;
        rider->mCustomized = false;
        char userNum = mUserNum;
        char ctrl = mCurrentCtrl;
        char charID = kCharSelectOrder[widget->getMiscData()];
        int cheatCharID = mCheatCharID;
        cBENewPlayerInterface* players =
            static_cast<cBENewPlayerInterface*>(cBE::getBE()->getInterface(kInt_Newplayer));
        players->setPlayerCtrlID(userNum, ctrl);
        players->setPlayerCharID(userNum, charID);
        players->setPlayerCheatCharID(userNum, cheatCharID);
        players->submit();
        unsigned char mask = 1 << mCurrentCtrl;
        static_cast<cFECustom*>(getEngine()->getCustomInterface())->setPlayerCtrlMask(mUserNum, mask);
        cUIState* next = getEngine()->getCustomInterface()->getNextState(this, widget->getMiscData());
        if (next) {
            getEngine()->getStateStack()->push(next);
        }
        SSXApp->m_pAptFE->mRiders.getHuman(mUserNum)->setVisible(false);
        mbDraw3D = false;
        break;
    }
    case cUIState::kONPREV: {
        cUIState* previous = getEngine()->getCustomInterface()->getPrevState(this, widget->getMiscData());
        if (!previous) {
            return;
        }
        getEngine()->getStateStack()->push(previous);
        SSXApp->m_pAptFE->mRiders.getHuman(mUserNum)->setVisible(false);
        mbDraw3D = false;
        break;
    }
    case cUIState::kONGAINFOCUS: {
        widget->setVisible(true);
        updateWidget(mUserNum, kCharSelectOrder[widget->getMiscData()]);
        char userNum = mUserNum;
        char charID = kCharSelectOrder[widget->getMiscData()];
        char ctrl = mCurrentCtrl;
        int cheatCharID = mCheatCharID;
        cBENewPlayerInterface* players =
            static_cast<cBENewPlayerInterface*>(cBE::getBE()->getInterface(kInt_Newplayer));
        players->setPlayerCtrlID(userNum, ctrl);
        players->setPlayerCharID(userNum, charID);
        players->setPlayerCheatCharID(userNum, cheatCharID);
        players->submit();
        return;
    }
    case cUIState::kONLOSEFOCUS:
        widget->setVisible(false);
        return;
    case cUIState::kONOPTION: {
        cBENewPlayerInterface* players =
            static_cast<cBENewPlayerInterface*>(cBE::getBE()->getInterface(kInt_Newplayer));
        players->setPlayerCtrlID(mUserNum, mCurrentCtrl);
        players->submit();
        cFEStateOptions* options = new ("FEOptions", 0x100, 0) cFEStateOptions(getEngine(), true);
        options->setMode(cUIState::kPENDINGNEXT);
        getEngine()->getStateStack()->pushSpecial(options, false, false);
        SSXApp->m_pAptFE->mRiders.getHuman(mUserNum)->setVisible(false);
        mbDraw3D = false;
        break;
    }
    case cUIState::kONMISC: {
        cBENewPlayerInterface* players =
            static_cast<cBENewPlayerInterface*>(cBE::getBE()->getInterface(kInt_Newplayer));
        players->setPlayerCtrlID(mUserNum, mCurrentCtrl);
        players->submit();
        cFEStateProfileLoad* load =
            new ("cFEStateProfileLoad", 0x100, 0) cFEStateProfileLoad(getEngine(), 2, 1 << mCurrentCtrl);
        getEngine()->getStateStack()->push(load);
        cFECustom* custom = static_cast<cFECustom*>(getEngine()->getCustomInterface());
        if (custom) {
            custom->mProfileLaunchScreen = 9;
        }
        SSXApp->m_pAptFE->mRiders.getHuman(mUserNum)->setVisible(false);
        mbDraw3D = false;
        break;
    }
    }
}
#endif


INCLUDE_ASM("fe/festatecharsetup", updateWidget__18cFEStateCharSelectcc);
#ifdef SKIP_ASM
// Shows the character's seven stats (as text and bars, five steps to a point) and their overall rating, then
// loads the character.
void cFEStateCharSelect::updateWidget(char userNum, char charID)
{
    char textName[9] = "NumAttr0";
    char barName[8] = "0pb";
    char text[0x70];
    int stats[7];
    int total = 0;
    float scale = 0.2f;
    cBEStatInterface* statInterface = static_cast<cBEStatInterface*>(cBE::getBE()->getInterface(kInt_Stat));
    stats[0] = statInterface->getHumanAccel(userNum, charID);
    stats[1] = statInterface->getHumanEdging(userNum, charID);
    stats[2] = statInterface->getHumanSpeed(userNum, charID);
    stats[3] = statInterface->getHumanSpin(userNum, charID);
    stats[4] = statInterface->getHumanStability(userNum, charID);
    stats[5] = statInterface->getHumanToughness(userNum, charID);
    stats[6] = statInterface->getHumanTrick(userNum, charID);
    for (int i = 0; i < 7; i++) {
        textName[7] = '0' + i;
        cUIText* value = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32(textName)));
        barName[0] = '0' + i;
        cUIProgress* bar = static_cast<cUIProgress*>(mpScreen->getObjectByHashName(GetHashValue32(barName)));
        if (value && bar) {
            int stat = stats[i];
            int shown = stat > -1 ? stat : 0;
            total += stat;
            sprintf(text, D_004A13B0, stat * scale);
            value->setVisible(true);
            value->setAsciiString(text);
            bar->mNumValues = 55;
            bar->setValue(shown);
        }
    }
    const char* overallBar = "overall";
    total -= total % 5;
    cUIText* overall = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("NumAttrOver")));
    sprintf(text, D_004A13B0, total * (0.2f / 7.0f));
    overall->setAsciiString(text);
    cUIProgress* bar = static_cast<cUIProgress*>(mpScreen->getObjectByHashName(GetHashValue32(overallBar)));
    bar->mNumValues = 55;
    bar->setValue(total / 7);
    SSXApp->m_pAptFE->mRiders.setHumanCharacter(userNum, charID, 0);
}
#endif

INCLUDE_ASM("fe/festatecharsetup", updateCharacter3DPos__18cFEStateCharSelect);
#ifdef SKIP_ASM
void cFEStateCharSelect::updateCharacter3DPos()
{
    cFERider* rider = SSXApp->m_pAptFE->mRiders.getHuman(mUserNum);
    if (rider->isLoaded() && mbDraw3D) {
        const t4Vector& xAxis = t4Vector::XAxis;
        const t4Vector& yAxis = t4Vector::YAxis;
        const t4Vector& zAxis = t4Vector::ZAxis;
        t4Vector pos;
        tPose pose;
        pos = t4Vector(136.0f, -250.0f, -82.0f, 1.0f);
        pose.P = pos;
        pose.Q.Vector.W = 1.0f;
        pose.Q.Vector.X = 0.0f;
        pose.Q.Vector.Y = 0.0f;
        pose.Q.Vector.Z = 0.0f;
        float angle = mPlayerRotation;
        static_cast<tquat&>(pose.Q).rotate(xAxis, 0.0f);
        static_cast<tquat&>(pose.Q).rotate(yAxis, 0.0f);
        static_cast<tquat&>(pose.Q).rotate(zAxis, deg2rad(angle + 100.0f));
        rider->setPose(pose);
        if (mbIsFirst) {
            cRiderAnim* anim = rider->mpRiderAnim;
            if (anim) {
                anim->reset();
                anim->play(static_cast<tAIAnimID>(0x1B2), false, -1.0f);
            }
            rider->mAnimateBoard = false;
            mbIsFirst = false;
        }
        pose.P = t4Vector(0.0f, 10000.0f, 0.0f, 1.0f);
        rider->setBoardPose(pose);
        rider->setVisible(true);
    }
}
#endif

// The face picture of each of the ten characters (see docs/unnamed_symbols.md).

INCLUDE_ASM("fe/festatecharsetup", __23cFEStateCheatCharSelectP9cUIEngineP8cUIStateci);
#ifdef SKIP_ASM
// Lists the base character first, then every cheat character the profile owns for it.
cFEStateCheatCharSelect::cFEStateCheatCharSelect(cUIEngine* engine, cUIState* parentState, char userNum,
                                                 int character)
    : cFEState(engine, parentState)
{
    setHashName(0xA);
    mUserNum = userNum;
    mNumCharacters = 1;
    mCheatCharID = 0;
    mCharIDs[0] = 0;
    mpCharElem[0] = getEngine()->getElement(GetHashValue32(kCharSetupElementNames[character]));
    cBERewardInterface* rewards = static_cast<cBERewardInterface*>(cBE::getBE()->getInterface(kInt_Reward));
    cBERewardDB* db = cBERewardInterface::getDB();
    int count = db->mNumCheatChars;
    for (int i = 0; i < count; i++) {
        tCheatCharInfo* cheat = &db->mpCheatChars[i];
        if (rewards->isCheatCharOwned(mUserNum, character, cheat->mCheatCharID)) {
            const char* icon = cheat->mpIconName;
            mCharIDs[mNumCharacters] = cheat->mCheatCharID;
            mpCharElem[mNumCharacters] = getEngine()->getElement(GetHashValue32(icon));
            mpCharNames[mNumCharacters] = cheat->mNameStringID;
            mNumCharacters++;
        }
    }
    mpCharNames[0] = const_cast<char*>(
        static_cast<cBECharacterInterface*>(cBE::getBE()->getInterface(kInt_Character))->getShortNameByCharacter(character, 0));
    for (int i = 0; i < 6; i++) {
        mpCharWidget[i] = 0;
    }
    mDone = false;
    mCtrlBits = static_cast<cFECustom*>(getEngine()->getCustomInterface())->getPlayerCtrlMask(mUserNum);
}
#endif

INCLUDE_ASM("fe/festatecharsetup", onCreateScreen__23cFEStateCheatCharSelect);
#ifdef SKIP_ASM
void cFEStateCheatCharSelect::onCreateScreen()
{
    mpScreen = getEngine()->addScreenByHashName(this, GetHashValue32("131cheat_char"), 0);
    if (mpScreen) {
        mpScreen->playFrame(0, cUIThread::kTHREAD_PRIMARY);
    }
}
#endif

INCLUDE_ASM("fe/festatecharsetup", onWidgetCreate__23cFEStateCheatCharSelectP8cUIThing);
#ifdef SKIP_ASM
// The names of the six character picture widgets and the first picture's size (see docs/unnamed_symbols.md).

extern t3Vector gSmallSize;
extern t3Vector gBigSize;

// Collects the screen's widgets. Pictures beyond the number of characters are hidden, and the arrows only
// show with more than six characters.
void cFEStateCheatCharSelect::onWidgetCreate(cUIThing* widget)
{
    unsigned int hashName = widget->getHashName();
    if (hashName == GetHashValue32("6pics")) {
        mpMenu = static_cast<cUIMenu*>(widget);
        widget->setMiscData(0);
        mpMenu->setOrientation(cUIThing::kORIENTATION_HORIZONTAL);
        if (mNumCharacters >= 6) {
            mpMenu->setScrollableMenu(mNumCharacters);
        }
    } else if (hashName == GetHashValue32("arrowleft")) {
        mpArrowPrev = widget;
        widget->setVisible(mNumCharacters > 6);
    } else if (hashName == GetHashValue32("arrowright")) {
        mpArrowNext = widget;
        widget->setVisible(mNumCharacters > 6);
    } else if (hashName == GetHashValue32("nametext")) {
        mpNameWidget = static_cast<cUIText*>(widget);
        mpNameWidget->setAsciiString("");
    } else {
        for (int i = 0; i < 6; i++) {
            if (hashName == GetHashValue32(kCheatCharPicNames[i])) {
                mpCharWidget[i] = static_cast<cUIIcon*>(widget);
                widget->setMiscData(i);
                if (i == 0) {
                    mpCharWidget[0]->setSize(gBigSize);
                }
                if (i >= mNumCharacters) {
                    mpCharWidget[i]->setVisible(false);
                    mpCharWidget[i]->setStatic(true);
                } else {
                    mpCharWidget[i]->setElement(mpCharElem[i]);
                }
            }
        }
    }
}
#endif

INCLUDE_ASM("fe/festatecharsetup", onWidgetEvent__23cFEStateCheatCharSelectP8cUIThingUi);
#ifdef SKIP_ASM
void cFEStateCheatCharSelect::onWidgetEvent(cUIThing* widget, unsigned int event)
{
    if (!widget) {
        return;
    }
    switch (event) {
    case cUIState::kONLOSEFOCUS:
        widget->setSize(gSmallSize);
        break;
    case cUIState::kONGAINFOCUS: {
        int focused = widget->getMiscData() + mpMenu->mScrollItemOffset;
        widget->setSize(gBigSize);
        mpNameWidget->setAsciiString(mpCharNames[focused]);
        break;
    }
    case cUIState::kONPREV:
        mCheatCharID = 0;
        getEngine()->getStateStack()->pop(1);
        break;
    case cUIState::kONNEXT: {
        int index = widget->getMiscData() + mpMenu->mScrollItemOffset;
        if (index == 0) {
            mCheatCharID = 0;
        } else {
            mCheatCharID = mCharIDs[index];
        }
        cBENewPlayerInterface* players =
            static_cast<cBENewPlayerInterface*>(cBE::getBE()->getInterface(kInt_Newplayer));
        players->setPlayerCheatCharID(mUserNum, mCheatCharID);
        players->submit();
        mDone = true;
        getEngine()->getStateStack()->pop(1);
        break;
    }
    }
}
#endif

INCLUDE_ASM("fe/festatecharsetup", onWidgetMenu__23cFEStateCheatCharSelectP7cUIMenuUiUi);
#ifdef SKIP_ASM
int cFEStateCheatCharSelect::onWidgetMenu(cUIMenu* menu, unsigned int event, unsigned int value)
{
    switch (event) {
    case cUIMenu::kONPREVIOUS:
    case cUIMenu::kONOPTION:
    case cUIMenu::kONMISC:
        return cUIThing::kDEFAULTFRAMEJUMP;
    case cUIMenu::kISHIGHLIGHTABLE:
        return static_cast<int>(value) < mNumCharacters;
    case cUIMenu::kSCROLLCHANGE:
        updateCharWidgets();
        break;
    }
    return cUIThing::kDODEFAULT;
}
#endif

INCLUDE_ASM("fe/festatecharsetup", updateCharWidgets__23cFEStateCheatCharSelect);
#ifdef SKIP_ASM
void cFEStateCheatCharSelect::updateCharWidgets()
{
    int offset = mpMenu->mScrollItemOffset;
    for (int i = 0; i < 6; i++) {
        if (mpCharWidget[i]) {
            mpCharWidget[i]->setElement(mpCharElem[offset + i]);
        }
    }
}
#endif

INCLUDE_ASM("fe/festatecharsetup", __17cFEStateCharSetupP9cUIEnginec);
#ifdef SKIP_ASM
cFEStateCharSetup::cFEStateCharSetup(cUIEngine* engine, char userNum) : cFEState(engine)
{
    setHashName(0xC);
    mUserNum = userNum;
    mCtrlBits = static_cast<cFECustom*>(getEngine()->getCustomInterface())->getPlayerCtrlMask(userNum);
    mbDraw3D = 0;
}
#endif

INCLUDE_ASM("fe/festatecharsetup", onCreateScreen__17cFEStateCharSetup);
#ifdef SKIP_ASM
void cFEStateCharSetup::onCreateScreen()
{
    mpScreen = getEngine()->addScreenByHashName(this, GetHashValue32("09set_char"), 0);
    if (mpScreen) {
        mpScreen->playFrame(0, cUIThread::kTHREAD_PRIMARY);
    }
    updateWidget();
    cBENewPlayerInterface* players = static_cast<cBENewPlayerInterface*>(cBE::getBE()->getInterface(kInt_Newplayer));
    int charID = players->getPlayerCharID(mUserNum);
    players->discard();
    SSXApp->m_pAptFE->mRiders.setHumanVisible(mUserNum, 0);
    SSXApp->m_pAptFE->mRiders.setHumanCharacter(mUserNum, charID, 0);
    cAudioInterface::bxAudio()->SetFrontEndMusicState(1);

    cUIThing* widget = mpScreen->getObjectByHashName(GetHashValue32("title"));
    if (widget) {
        cBE::getBE()->getInterface(kInt_Newrace);
        if (cBENewRaceInterface::newRace.cGamePath == kGAMEPATH_MULTIPLAYER) {
            switch (mUserNum) {
            case 0:
                static_cast<cUIText*>(widget)->setUnicodeStringByID(GetHashValue32("kT_TITLEPlayer1SetupCharacter"));
                break;
            case 1:
                static_cast<cUIText*>(widget)->setUnicodeStringByID(GetHashValue32("kT_TITLEPlayer2SetupCharacter"));
                break;
            }
        }
    }
    widget = mpScreen->getObjectByHashName(GetHashValue32("Option_Continue"));
    if (widget) {
        widget->setVisible(true);
        widget->setMiscData(0);
    }
    widget = mpScreen->getObjectByHashName(GetHashValue32("Option_Equip"));
    if (widget) {
        widget->setVisible(true);
        widget->setMiscData(1);
    }
    widget = mpScreen->getObjectByHashName(GetHashValue32("Option_Rider"));
    if (widget) {
        widget->setVisible(true);
        widget->setMiscData(2);
    }
    widget = mpScreen->getObjectByHashName(GetHashValue32("Option_Radio"));
    if (widget) {
        widget->setVisible(true);
        widget->setMiscData(3);
    }
    widget = mpScreen->getObjectByHashName(GetHashValue32("Option_GBA"));
    if (widget) {
        widget->setVisible(false);
        widget->setStatic(true);
    }
}
#endif

INCLUDE_ASM("fe/festatecharsetup", onDestroyScreen__17cFEStateCharSetup);
#ifdef SKIP_ASM
void cFEStateCharSetup::onDestroyScreen()
{
    show3DCharacter(0);
    cUIState::onDestroyScreen();
}
#endif

INCLUDE_ASM("fe/festatecharsetup", onUpdate__17cFEStateCharSetup);
#ifdef SKIP_ASM
void cFEStateCharSetup::onUpdate()
{
    cUIState::onUpdate();
    updateCharacter3DPos();
}
#endif

INCLUDE_ASM("fe/festatecharsetup", onWidgetMenu__17cFEStateCharSetupP7cUIMenuUiUi);
#ifdef SKIP_ASM
int cFEStateCharSetup::onWidgetMenu(cUIMenu* menu, unsigned int event, unsigned int value)
{
    switch (event) {
    case cUIMenu::kONMISC:
        return cUIThing::kDEFAULTFRAMEJUMP;
    default:
        return cUIThing::kDODEFAULT;
    }
}
#endif

INCLUDE_ASM("fe/festatecharsetup", onWidgetEvent__17cFEStateCharSetupP8cUIThingUi);
#ifdef SKIP_ASM
void cFEStateCharSetup::onWidgetEvent(cUIThing* widget, unsigned int event)
{
    if (!widget) {
        return;
    }
    switch (event) {
    case cUIState::kONNEXT: {
        cUIState* next = getEngine()->getCustomInterface()->getNextState(this, widget->getMiscData());
        if (next) {
            getEngine()->getStateStack()->push(next);
        }
        show3DCharacter(0);
        break;
    }
    case cUIState::kONPREV: {
        cUIState* previous = getEngine()->getCustomInterface()->getPrevState(this, widget->getMiscData());
        if (previous) {
            getEngine()->getStateStack()->push(previous);
            show3DCharacter(0);
        }
        break;
    }
    case cUIState::kONOPTION: {
        cFEStateOptions* options = new ("FEOptions", 0x100, 0) cFEStateOptions(getEngine(), true);
        options->setMode(cUIState::kPENDINGNEXT);
        getEngine()->getStateStack()->pushSpecial(options, false, false);
        break;
    }
    }
}
#endif

INCLUDE_ASM("fe/festatecharsetup", updateWidget__17cFEStateCharSetup);
#ifdef SKIP_ASM
void cFEStateCharSetup::updateWidget()
{
    cUIText* name = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("rider name")));
    char charID =
        static_cast<cBENewPlayerInterface*>(cBE::getBE()->getInterface(kInt_Newplayer))->getPlayerCharID(mUserNum);
    cBECharacterInterface* characters =
        static_cast<cBECharacterInterface*>(cBE::getBE()->getInterface(kInt_Character));
    name->setAsciiString(characters->getShortNameByCharacter(charID, 0));
    cRealFE* apt = SSXApp->m_pAptFE;
    t4Vector eye(0.0f, 200.0f, 0.0f, 1.0f);
    t4Vector target(0.0f, 0.0f, 0.0f, 1.0f);
    apt->mCamera.lookAt(eye, target);
    apt->mCamera.View = deg2rad(25.0f);
    show3DCharacter(1);
    mbIsFirst = 1;
    updateCharacter3DPos();
}
#endif

INCLUDE_ASM("fe/festatecharsetup", updateCharacter3DPos__17cFEStateCharSetup);
#ifdef SKIP_ASM
void cFEStateCharSetup::updateCharacter3DPos()
{
    cFERider* rider = SSXApp->m_pAptFE->mRiders.getHuman(mUserNum);
    if (rider->isLoaded() && mbDraw3D) {
        const t4Vector& xAxis = t4Vector::XAxis;
        const t4Vector& yAxis = t4Vector::YAxis;
        const t4Vector& zAxis = t4Vector::ZAxis;
        t4Vector pos;
        tPose pose;
        pos = t4Vector(136.0f, -250.0f, -82.0f, 1.0f);
        pose.P = pos;
        pose.Q.Vector.W = 1.0f;
        pose.Q.Vector.X = 0.0f;
        pose.Q.Vector.Y = 0.0f;
        pose.Q.Vector.Z = 0.0f;
        static_cast<tquat&>(pose.Q).rotate(xAxis, 0.0f);
        static_cast<tquat&>(pose.Q).rotate(yAxis, 0.0f);
        static_cast<tquat&>(pose.Q).rotate(zAxis, deg2rad(100.0f));
        rider->setPose(pose);
        pose.P = t4Vector(0.0f, 10000.0f, 0.0f, 1.0f);
        rider->setBoardPose(pose);
        if (mbIsFirst) {
            cRiderAnim* anim = rider->mpRiderAnim;
            if (anim) {
                anim->reset();
                anim->play(static_cast<tAIAnimID>(0x1B3), false, -1.0f);
            }
            rider->mAnimateBoard = false;
            mbIsFirst = 0;
            rider->speak();
        }
        rider->setVisible(true);
    }
}
#endif

INCLUDE_ASM("fe/festatecharsetup", show3DCharacter__17cFEStateCharSetupi);
#ifdef SKIP_ASM
void cFEStateCharSetup::show3DCharacter(int state)
{
    if (SSXApp->m_pAptFE) {
        cFERider* rider = SSXApp->m_pAptFE->mRiders.getHuman(mUserNum);
        if (!state) {
            rider->setVisible(false);
        }
        mbDraw3D = state;
        if (!state) {
            mbIsFirst = 1;
        }
    }
}
#endif

INCLUDE_ASM("fe/festatecharsetup", __19cFEStateRiderDetailP9cUIEnginec);
#ifdef SKIP_ASM
cFEStateRiderDetail::cFEStateRiderDetail(cUIEngine* engine, char userNum) : cFEStateCharSetup(engine, userNum)
{
    setHashName(0xD);
    mUserNum = userNum;
    mCtrlBits = static_cast<cFECustom*>(getEngine()->getCustomInterface())->getPlayerCtrlMask(userNum);
    mbDraw3D = 0;
}
#endif

INCLUDE_ASM("fe/festatecharsetup", onCreateScreen__19cFEStateRiderDetail);
#ifdef SKIP_ASM
void cFEStateRiderDetail::onCreateScreen()
{
    mpScreen = getEngine()->addScreenByHashName(this, GetHashValue32("154rider_details"), 0);
    if (mpScreen) {
        mpScreen->playFrame(0, cUIThread::kTHREAD_PRIMARY);
    }
    updateWidget();
    cBENewPlayerInterface* players = static_cast<cBENewPlayerInterface*>(cBE::getBE()->getInterface(kInt_Newplayer));
    int charID = players->getPlayerCharID(mUserNum);
    players->discard();
    SSXApp->m_pAptFE->mRiders.setHumanVisible(mUserNum, 0);
    SSXApp->m_pAptFE->mRiders.setHumanCharacter(mUserNum, charID, 0);
    cAudioInterface::bxAudio()->SetFrontEndMusicState(1);
    mbCheatCharEnable = true;
    if (static_cast<cBERewardInterface*>(cBE::getBE()->getInterface(kInt_Reward))
            ->getNumOwnedCheatChars(mUserNum, charID) == 0) {
        mbCheatCharEnable = false;
    }
}
#endif

INCLUDE_ASM("fe/festatecharsetup", onGainFocus__19cFEStateRiderDetailP8cUIState);
#ifdef SKIP_ASM
void cFEStateRiderDetail::onGainFocus(cUIState* state)
{
    cUIThing* widget = mpScreen->getObjectByHashName(GetHashValue32("Option_1"));
    if (widget) {
        widget->setVisible(true);
        widget->setMiscData(5);
    }
    widget = mpScreen->getObjectByHashName(GetHashValue32("Option_2"));
    if (widget) {
        widget->setVisible(true);
        widget->setMiscData(6);
    }
    widget = mpScreen->getObjectByHashName(GetHashValue32("Option_3"));
    if (widget) {
        widget->setVisible(true);
        widget->setMiscData(7);
    }
    widget = mpScreen->getObjectByHashName(GetHashValue32("Option_4"));
    if (widget) {
        widget->setVisible(true);
        widget->setMiscData(8);
    }
    widget = mpScreen->getObjectByHashName(GetHashValue32("Option_5"));
    if (widget) {
        widget->setVisible(true);
        widget->setMiscData(9);
    }
    cFEState::onGainFocus(state);
}
#endif

INCLUDE_ASM("fe/festatecharsetup", onPreRender2D__19cFEStateRiderDetail);
#ifdef SKIP_ASM
void cFEStateRiderDetail::onPreRender2D()
{
    if (!mbCheatCharEnable) {
        cUIThing* widget = mpScreen->getObjectByHashName(GetHashValue32("Option_2"));
        if (widget) {
            DisableTextWidget(widget);
        }
    }
}
#endif

INCLUDE_ASM("fe/festatecharsetup", onRender2D__19cFEStateRiderDetail);
#ifdef SKIP_ASM
void cFEStateRiderDetail::onRender2D()
{
    cUIState::onRender2D();
}
#endif

INCLUDE_ASM("fe/festatecharsetup", onUpdate__19cFEStateRiderDetail);
#ifdef SKIP_ASM
void cFEStateRiderDetail::onUpdate()
{
    cUIState::onUpdate();
    updateCharacter3DPos();
}
#endif

INCLUDE_ASM("fe/festatecharsetup", onPopupEvent__19cFEStateRiderDetailP8cUIStateUi);
#ifdef SKIP_ASM
void cFEStateRiderDetail::onPopupEvent(cUIState* popup, unsigned int event)
{
    cBENewPlayerInterface* players = static_cast<cBENewPlayerInterface*>(cBE::getBE()->getInterface(kInt_Newplayer));
    if (event == 0x16) {
        if (popup->getHashName() == GetHashValue32("131cheat_char")) {
            cFEStateCheatCharSelect* select = static_cast<cFEStateCheatCharSelect*>(popup);
            bool done = select->mDone;
            int cheatCharID = select->mCheatCharID;
            if (done) {
                cBENewPlayerInterface* current =
                    static_cast<cBENewPlayerInterface*>(cBE::getBE()->getInterface(kInt_Newplayer));
                current->setPlayerCheatCharID(mUserNum, cheatCharID);
                current->submit();
            }
        } else if (popup->getHashName() == 0) {
            cKeyboardPopup* keyboard = static_cast<cKeyboardPopup*>(popup);
            if (keyboard->mbAcceptText) {
                char* name = keyboard->mszEditString;
                if (strlen(name)) {
                    players->setPlayerName(mUserNum, name);
                    players->submit();
                }
            }
        }
        show3DCharacter(1);
    }
}
#endif

INCLUDE_ASM("fe/festatecharsetup", onWidgetEvent__19cFEStateRiderDetailP8cUIThingUi);
#ifdef SKIP_ASM
// Option 8 renames the rider on a keyboard (eight characters, no space or punctuation), option 6 opens the cheat
// character select when the profile owns any for this character.
void cFEStateRiderDetail::onWidgetEvent(cUIThing* widget, unsigned int event)
{
    if (!widget) {
        return;
    }
    switch (event) {
    case cUIState::kONNEXT: {
        int option = widget->getMiscData();
        if (option == 8) {
            cKeyboardPopup* keyboard = new ("cKeyboardPopup", 0x100, 0) cKeyboardPopup(getEngine(), this, false, 0xF);
            keyboard->miCurrentKey = 0x37;
            keyboard->setMaxCharacters(8);
            keyboard->setIncludeKey(eKeyboard_SPACE, true, eKeyStateType_Both);
            keyboard->mbDisableForFirst = true;
            keyboard->setDisableShiftNumbers(true);
            keyboard->setIncludeKey(eKeyboard_TILDA, false, eKeyStateType_Both);
            keyboard->setIncludeKey(eKeyboard_OPEN, false, eKeyStateType_Both);
            keyboard->setIncludeKey(eKeyboard_CLOSE, false, eKeyStateType_Both);
            keyboard->setIncludeKey(eKeyboard_SEMI, false, eKeyStateType_Both);
            keyboard->setIncludeKey(eKeyboard_EQUALS, false, eKeyStateType_Both);
            keyboard->setIncludeKey(eKeyboard_MINUS, false, eKeyStateType_Both);
            keyboard->setIncludeKey(eKeyboard_APOS, false, eKeyStateType_Both);
            keyboard->setIncludeKey(eKeyboard_COMA, false, eKeyStateType_Both);
            keyboard->setIncludeKey(eKeyboard_PERIOD, false, eKeyStateType_Both);
            keyboard->setIncludeKey(eKeyboard_FORWARDSLASH, false, eKeyStateType_Both);
            getEngine()->getStateStack()->pushPopup(keyboard);
            keyboard->setInputText(static_cast<cBENewPlayerInterface*>(cBE::getBE()->getInterface(kInt_Newplayer))
                                       ->getPlayerName(mUserNum));
            show3DCharacter(0);
        } else if (option == 6) {
            int charID = static_cast<cBENewPlayerInterface*>(cBE::getBE()->getInterface(kInt_Newplayer))
                             ->getPlayerCharID(mUserNum);
            if (static_cast<cBERewardInterface*>(cBE::getBE()->getInterface(kInt_Reward))
                    ->getNumOwnedCheatChars(mUserNum, charID) > 0) {
                cFEStateCheatCharSelect* cheats = new ("cFEStateCheatCharSelect", 0, 0)
                    cFEStateCheatCharSelect(getEngine(), this, mUserNum, charID);
                cheats->mCtrlBits =
                    static_cast<cFECustom*>(getEngine()->getCustomInterface())->getPlayerCtrlMask(mUserNum);
                getEngine()->getStateStack()->pushPopup(cheats);
                show3DCharacter(0);
            }
        } else {
            cUIState* next = getEngine()->getCustomInterface()->getNextState(this, option);
            if (next) {
                getEngine()->getStateStack()->push(next);
            }
        }
        show3DCharacter(0);
        break;
    }
    case cUIState::kONPREV: {
        cUIState* previous = getEngine()->getCustomInterface()->getPrevState(this, widget->getMiscData());
        if (previous) {
            getEngine()->getStateStack()->push(previous);
            show3DCharacter(0);
        }
        break;
    }
    case cUIState::kONOPTION: {
        cFEStateOptions* options = new ("FEOptions", 0x100, 0) cFEStateOptions(getEngine(), true);
        options->setMode(cUIState::kPENDINGNEXT);
        getEngine()->getStateStack()->pushSpecial(options, false, false);
        break;
    }
    }
}
#endif

INCLUDE_ASM("fe/festatecharsetup", __17cFEStateUberTrickP9cUIEnginec);
#ifdef SKIP_ASM
cFEStateUberTrick::cFEStateUberTrick(cUIEngine* engine, char userNum) : cFEState(engine)
{
    setHashName(0x12);
    mUserNum = userNum;
    mCtrlBits = static_cast<cFECustom*>(getEngine()->getCustomInterface())->getPlayerCtrlMask(userNum);
    mpMainMenu = 0;
    mpTrickMenu = 0;
    mbModelVisible = 0;
}
#endif

INCLUDE_ASM("fe/festatecharsetup", showChooseHelp__17cFEStateUberTrick);
#ifdef SKIP_ASM
void cFEStateUberTrick::showChooseHelp()
{
    cUIThing* thing;

    thing = mpScreen->getObjectByHashName(GetHashValue32("hilite right"));
    if (thing) {
        thing->setVisible(false);
    }

    thing = mpScreen->getObjectByHashName(GetHashValue32("hilite left"));
    if (thing) {
        thing->setVisible(true);
    }

    thing = mpScreen->getObjectByHashName(GetHashValue32("helptext_choose"));
    if (thing) {
        thing->setVisible(true);
    }

    thing = mpScreen->getObjectByHashName(GetHashValue32("helptext_custom"));
    if (thing) {
        thing->setVisible(false);
    }
}
#endif

INCLUDE_ASM("fe/festatecharsetup", showCustomHelp__17cFEStateUberTrick);
#ifdef SKIP_ASM
void cFEStateUberTrick::showCustomHelp()
{
    cUIThing* thing;

    thing = mpScreen->getObjectByHashName(GetHashValue32("hilite right"));
    if (thing) {
        thing->setVisible(true);
    }

    thing = mpScreen->getObjectByHashName(GetHashValue32("hilite left"));
    if (thing) {
        thing->setVisible(false);
    }

    thing = mpScreen->getObjectByHashName(GetHashValue32("helptext_choose"));
    if (thing) {
        thing->setVisible(false);
    }

    thing = mpScreen->getObjectByHashName(GetHashValue32("helptext_custom"));
    if (thing) {
        thing->setVisible(true);
    }
}
#endif

INCLUDE_RODATA("fe/festatecharsetup", D_0045D6E0);

INCLUDE_RODATA("fe/festatecharsetup", D_0045D6F0);

INCLUDE_RODATA("fe/festatecharsetup", D_0045D700);

INCLUDE_RODATA("fe/festatecharsetup", D_0045D710);

INCLUDE_RODATA("fe/festatecharsetup", D_0045D720);

INCLUDE_RODATA("fe/festatecharsetup", D_0045D730);

INCLUDE_RODATA("fe/festatecharsetup", D_0045D740);

INCLUDE_RODATA("fe/festatecharsetup", D_0045D750);

INCLUDE_RODATA("fe/festatecharsetup", D_0045D760);

INCLUDE_RODATA("fe/festatecharsetup", D_0045D770);

INCLUDE_RODATA("fe/festatecharsetup", D_0045D780);

INCLUDE_RODATA("fe/festatecharsetup", D_0045D790);

INCLUDE_RODATA("fe/festatecharsetup", D_0045D7A0);

INCLUDE_RODATA("fe/festatecharsetup", D_0045D7B0);

INCLUDE_RODATA("fe/festatecharsetup", D_0045D7C0);

INCLUDE_RODATA("fe/festatecharsetup", D_0045D7D0);

INCLUDE_RODATA("fe/festatecharsetup", D_0045D7F0);

INCLUDE_RODATA("fe/festatecharsetup", D_0045D810);

INCLUDE_RODATA("fe/festatecharsetup", D_0045D820);

INCLUDE_RODATA("fe/festatecharsetup", D_0045D830);

INCLUDE_RODATA("fe/festatecharsetup", D_0045D840);

INCLUDE_RODATA("fe/festatecharsetup", D_0045D850);

INCLUDE_RODATA("fe/festatecharsetup", D_0045D860);

INCLUDE_RODATA("fe/festatecharsetup", D_0045D870);

INCLUDE_RODATA("fe/festatecharsetup", D_0045D888);

INCLUDE_RODATA("fe/festatecharsetup", D_0045D898);

INCLUDE_RODATA("fe/festatecharsetup", D_0045D8A8);

INCLUDE_RODATA("fe/festatecharsetup", D_0045D8B8);

INCLUDE_RODATA("fe/festatecharsetup", D_0045D8C8);

INCLUDE_RODATA("fe/festatecharsetup", D_0045D8D8);

INCLUDE_RODATA("fe/festatecharsetup", D_0045D8E8);

INCLUDE_RODATA("fe/festatecharsetup", D_0045D900);

INCLUDE_RODATA("fe/festatecharsetup", D_0045D910);

INCLUDE_ASM("fe/festatecharsetup", SetButtonSize__FP8cUIThingPC15cTextureElementf);
#ifdef SKIP_ASM
void SetButtonSize(cUIThing* thing, const cTextureElement* element, float scale)
{
    if (element) {
        t3Vector size;
        thing->getSize(size);
        size.Vector.X = (element->mRight - element->mLeft) * (scale * 256.0f);
        size.Vector.Y = (element->mBottom - element->mTop) * (scale * 256.0f);
        thing->setSize(size);
        thing->setVisible(true);
    } else {
        thing->setVisible(false);
    }
}
#endif

INCLUDE_RODATA("fe/festatecharsetup", D_0045D920);

INCLUDE_RODATA("fe/festatecharsetup", D_0045D930);

INCLUDE_RODATA("fe/festatecharsetup", D_0045D940);

INCLUDE_RODATA("fe/festatecharsetup", D_0045D950);

INCLUDE_RODATA("fe/festatecharsetup", D_0045D960);

INCLUDE_RODATA("fe/festatecharsetup", D_0045D970);

INCLUDE_RODATA("fe/festatecharsetup", D_0045D980);

INCLUDE_ASM("fe/festatecharsetup", sizeButtonIcons__17cFEStateUberTrick);
#ifdef SKIP_ASM
// Sizes a button instruction icon to its texture. Retail reloads the 0.8 for each button, as an inline does.
static inline void setInstButton(cUIIcon* button, const cTextureElement* element)
{
    SetButtonSize(button, element, 0.8f);
    button->setElement(element);
}

// Fills the trick list with the selected grab's uber variants and lays out the button instructions.
void cFEStateUberTrick::sizeButtonIcons()
{
    cUIText* trickTexts[9];
    cUIIcon* checkIcons[9];
    cUIScreen* screen = static_cast<cUIScreen*>(mScreens.first());

    for (int i = 0; i < 9; i++) {
        char name[16];
        sprintf(name, "Trick%02d", i);
        cUIText* text = static_cast<cUIText*>(screen->getObjectByHashName(GetHashValue32(name)));
        if (text) {
            trickTexts[i] = text;
            text->setStatic(true);
            text->setVisible(false);
            text->setMiscData(-1);
        } else {
            trickTexts[i] = 0;
        }
        sprintf(name, "ck%02d", i);
        cUIIcon* icon = static_cast<cUIIcon*>(screen->getObjectByHashName(GetHashValue32(name)));
        if (icon) {
            checkIcons[i] = icon;
            icon->setVisible(false);
            icon->setMiscData(-1);
        } else {
            checkIcons[i] = 0;
        }
    }

    char grab = 1;
    cUIThing* selected = mpMainMenu->getSelected();
    if (selected) {
        grab = selected->getMiscData();
    }

    cBEBAGTInterface* bagt = static_cast<cBEBAGTInterface*>(cBE::getBE()->getInterface(kInt_BAGT));
    int count;
    tBEUber* vars = bagt->getUberVariants(mUserNum, grab, &count);
    int chosen = bagt->chooseUberVar(mUserNum, grab, true);
    int shown = 0;
    for (int i = 0; i < count; i++) {
        if (bagt->isUberVariantAvailable(mUserNum, grab, i)) {
            cUIText* text = trickTexts[shown];
            if (text) {
                text->setAsciiString(getGrabTrickName(vars[i].Name));
                text->setVisible(true);
                text->setStatic(false);
                text->setMiscData(i);
            }
            cUIIcon* icon = checkIcons[shown];
            if (icon) {
                icon->setVisible(true);
                if (bagt->isUberVariantNew(mUserNum, grab, i)) {
                    icon->setElement(mpDollarElem);
                } else if (chosen == i) {
                    icon->setElement(mpCheckboxElem);
                } else {
                    icon->setElement(mpEmptyBoxElem);
                }
            }
            shown++;
        }
    }

    const cTextureElement* elem0 = 0;
    const cTextureElement* elem1 = 0;
    const cTextureElement* bsl2 = getEngine()->getElement(GetHashValue32("bsl2"));
    const cTextureElement* bsl1 = getEngine()->getElement(GetHashValue32("bsl1"));
    const cTextureElement* bsr1 = getEngine()->getElement(GetHashValue32("bsr1"));
    const cTextureElement* bsr2 = getEngine()->getElement(GetHashValue32("bsr2"));
    const cTextureElement* square = getEngine()->getElement(GetHashValue32("square NML"));
    switch (grab) {
    case 1:
        elem0 = bsl1;
        break;
    case 3:
        elem0 = bsr2;
        break;
    case 0:
        elem0 = bsl2;
        break;
    case 4:
        elem0 = bsl2;
        elem1 = bsl1;
        break;
    case 9:
        elem1 = bsr2;
        elem0 = bsr1;
        break;
    case 2:
        elem0 = bsr1;
        break;
    }

    cUIIcon* btn0 = static_cast<cUIIcon*>(screen->getObjectByHashName(GetHashValue32("InstBtn0")));
    setInstButton(btn0, elem0);
    cUIIcon* btn1 = static_cast<cUIIcon*>(screen->getObjectByHashName(GetHashValue32("InstBtn1")));
    setInstButton(btn1, elem1);
    cUIIcon* btn2 = static_cast<cUIIcon*>(screen->getObjectByHashName(GetHashValue32("InstBtn2")));
    setInstButton(btn2, square);

    cUIText* inst0 = static_cast<cUIText*>(screen->getObjectByHashName(GetHashValue32("inst0")));
    cUIText* inst1 = static_cast<cUIText*>(screen->getObjectByHashName(GetHashValue32("inst1")));
    cUIText* inst2 = static_cast<cUIText*>(screen->getObjectByHashName(GetHashValue32("inst2")));
    t3Vector textSize0;
    t3Vector textSize1;
    t3Vector textSize2;
    t3Vector textPos1; // unused; retail leaves its stack slot
    t3Vector textPos0;
    t3Vector pos;
    t3Vector textPos2;
    t3Vector btnPos0;
    t3Vector btnPos1;
    t3Vector btnPos2;
    t3Vector btnSize0;
    t3Vector btnSize1;
    t3Vector btnSize2;
    inst0->getTextExtent(textSize0);
    textSize0.Vector.X += 10.0f;
    inst1->getTextExtent(textSize1);
    inst2->getTextExtent(textSize2);
    textSize2.Vector.X += 10.0f;
    inst0->getAbsPosition(textPos0);
    inst2->getAbsPosition(textPos2);

    btn0->getPosition(btnPos0);
    btn1->getPosition(btnPos1);
    btn2->getPosition(btnPos2);
    btn0->getSize(btnSize0);
    btn1->getSize(btnSize1);
    btn2->getSize(btnSize2);
    btnPos0.Vector.X = textPos0.Vector.X + textSize0.Vector.X;
    btnPos1.Vector.X = btnPos0.Vector.X;
    if (btn1->mpTextureElem) {
        btnSize1.Vector.X += 10.0f;
        btnPos1.Vector.X += btnSize0.Vector.X + 10.0f;
    } else {
        btnSize1 = t3Vector::Zero;
    }
    btnPos2.Vector.X = textPos2.Vector.X + textSize2.Vector.X;
    btn0->setPosition(btnPos0);
    btn1->setPosition(btnPos1);
    btn2->setPosition(btnPos2);

    inst0->getPosition(textPos0);
    inst1->getPosition(pos);
    pos.Vector.X = textPos0.Vector.X + textSize0.Vector.X + 10.0f + btnSize0.Vector.X + btnSize1.Vector.X;
    inst1->setPosition(pos);
}
#endif

INCLUDE_ASM("fe/festatecharsetup", updateTrickMenu__17cFEStateUberTrick);
#ifdef SKIP_ASM
// Shows the selected uber trick's cost and the rider's money.
void cFEStateUberTrick::updateTrickMenu()
{
    char grab = mpMainMenu->getSelected()->getMiscData();
    char trick = mpTrickMenu->getSelected()->getMiscData();
    int count;
    tBEUber* vars =
        static_cast<cBEBAGTInterface*>(cBE::getBE()->getInterface(kInt_BAGT))->getUberVariants(mUserNum, grab, &count);
    cUIScreen* screen = static_cast<cUIScreen*>(mScreens.first());
    cUIText* cost = static_cast<cUIText*>(screen->getObjectByHashName(GetHashValue32("cost_num")));
    if (cost) {
        cost->setAsciiString(getDollarString(vars[trick].Cost));
    }
    cUIText* have = static_cast<cUIText*>(screen->getObjectByHashName(GetHashValue32("have_num")));
    if (have) {
        char charID =
            static_cast<cBENewPlayerInterface*>(cBE::getBE()->getInterface(kInt_Newplayer))->getPlayerCharID(mUserNum);
        cBEEconInterface* economy = static_cast<cBEEconInterface*>(cBE::getBE()->getInterface(kInt_Economy));
        have->setAsciiString(getDollarString(economy->getMoney(mUserNum, static_cast<eBECharacters>(charID))));
    }
}
#endif

INCLUDE_ASM("fe/festatecharsetup", costVisible__17cFEStateUberTrickb);
#ifdef SKIP_ASM
void cFEStateUberTrick::costVisible(bool visible)
{
    cUIScreen* screen = static_cast<cUIScreen*>(mScreens.first());
    cUIThing* thing;

    thing = screen->getObjectByHashName(GetHashValue32("cost_num"));
    if (thing) {
        thing->setVisible(visible);
    }

    thing = screen->getObjectByHashName(GetHashValue32("cost_text"));
    if (thing) {
        thing->setVisible(visible);
    }

    thing = screen->getObjectByHashName(GetHashValue32("have_num"));
    if (thing) {
        thing->setVisible(visible);
    }

    thing = screen->getObjectByHashName(GetHashValue32("have_text"));
    if (thing) {
        thing->setVisible(visible);
    }
}
#endif

INCLUDE_ASM("fe/festatecharsetup", previewVisible__17cFEStateUberTrickb);
#ifdef SKIP_ASM
void cFEStateUberTrick::previewVisible(bool visible)
{
    cUIScreen* screen = static_cast<cUIScreen*>(mScreens.first());
    cUIThing* thing;

    thing = screen->getObjectByHashName(GetHashValue32("btext5"));
    if (thing) {
        thing->setVisible(visible);
    }

    thing = screen->getObjectByHashName(GetHashValue32("ps2sq"));
    if (thing) {
        thing->setVisible(visible);
    }
}
#endif

INCLUDE_ASM("fe/festatecharsetup", trickVisible__17cFEStateUberTrickb);
#ifdef SKIP_ASM
// Shows or hides the trick list and its button instructions.
void cFEStateUberTrick::trickVisible(bool visible)
{
    cUIScreen* screen = static_cast<cUIScreen*>(mScreens.first());
    cUIThing* thing;

    thing = screen->getObjectByHashName(GetHashValue32("To Execute info"));
    if (thing) {
        thing->setVisible(visible);
    }

    thing = screen->getObjectByHashName(GetHashValue32("Checkboxes"));
    if (thing) {
        thing->setVisible(visible);
    }

    thing = screen->getObjectByHashName(GetHashValue32("MenuTrick"));
    if (thing) {
        thing->setVisible(visible);
    }

    thing = screen->getObjectByHashName(GetHashValue32("InstBtn0"));
    if (thing) {
        thing->setVisible(visible);
    }

    thing = screen->getObjectByHashName(GetHashValue32("InstBtn1"));
    if (thing) {
        thing->setVisible(visible);
    }

    thing = screen->getObjectByHashName(GetHashValue32("InstBtn2"));
    if (thing) {
        thing->setVisible(visible);
    }
}
#endif

INCLUDE_ASM("fe/festatecharsetup", onCreateScreen__17cFEStateUberTrick);
#ifdef SKIP_ASM
void cFEStateUberTrick::onCreateScreen()
{
    mpScreen = getEngine()->addScreenByHashName(this, GetHashValue32("66ut_btnmap"), 0);
    if (mpScreen) {
        mpScreen->playFrame(0, cUIThread::kTHREAD_PRIMARY);
    }
    cBENewPlayerInterface* players = static_cast<cBENewPlayerInterface*>(cBE::getBE()->getInterface(kInt_Newplayer));
    char charID = players->getPlayerCharID(mUserNum);
    players->discard();
    SSXApp->m_pAptFE->mRiders.setHumanCharacter(mUserNum, charID, 0);
    SSXApp->m_pAptFE->mRiders.setHumanVisible(mUserNum, 0);
    cRealFE* apt = SSXApp->m_pAptFE;
    t4Vector eye(0.0f, 660.0f, 80.0f, 1.0f);
    t4Vector target(0.0f, 0.0f, 80.0f, 1.0f);
    apt->mCamera.lookAt(eye, target);
    apt->mCamera.View = deg2rad(25.0f);
    mpEmptyBoxElem = getEngine()->getElement(GetHashValue32("empty box"));
    mpCheckboxElem = getEngine()->getElement(GetHashValue32("checkbox"));
    mpDollarElem = getEngine()->getElement(GetHashValue32("yell_dollar sign"));
    cAudioInterface::bxAudio()->SetFrontEndMusicState(5);
    costVisible(false);
    previewVisible(false);
}
#endif

INCLUDE_ASM("fe/festatecharsetup", onDestroyScreen__17cFEStateUberTrick);
#ifdef SKIP_ASM
void cFEStateUberTrick::onDestroyScreen()
{
    if (SSXApp->m_pAptFE) {
        SSXApp->m_pAptFE->mRiders.setHumanVisible(mUserNum, 0);
    }
    cUIState::onDestroyScreen();
}
#endif

INCLUDE_ASM("fe/festatecharsetup", onGainTransition__17cFEStateUberTrickb);
#ifdef SKIP_ASM
bool cFEStateUberTrick::onGainTransition(bool first)
{
    if (first) {
        sizeButtonIcons();
    }
    return false;
}
#endif

INCLUDE_ASM("fe/festatecharsetup", onGainFocus__17cFEStateUberTrickP8cUIState);
#ifdef SKIP_ASM
void cFEStateUberTrick::onGainFocus(cUIState* state)
{
    showChooseHelp();
    if (mpMainMenu) {
        mpMainMenu->setFocus(true);
    }
    if (mpTrickMenu) {
        mpTrickMenu->setFocus(false);
    }
    cUIState::onGainFocus(state);
}
#endif

INCLUDE_ASM("fe/festatecharsetup", onUpdate__17cFEStateUberTrick);
#ifdef SKIP_ASM
void cFEStateUberTrick::onUpdate()
{
    if (!mbModelVisible) {
        cFERider* rider = SSXApp->m_pAptFE->mRiders.getHuman(mUserNum);
        if (rider->isLoaded()) {
            rider->mAnimateBoard = true;
            cRiderAnim* anim = rider->mpRiderAnim;
            if (anim) {
                anim->reset();
                anim->play(static_cast<tAIAnimID>(0x1B4), false, -1.0f);
            }
            const t4Vector& xAxis = t4Vector::XAxis;
            const t4Vector& yAxis = t4Vector::YAxis;
            const t4Vector& zAxis = t4Vector::ZAxis;
            t4Vector pos;
            tPose pose;
            pos = t4Vector(-228.0f, -205.0f, 63.0f, 1.0f);
            pose.P = pos;
            mbModelVisible = 1;
            pose.Q.Vector.W = 1.0f;
            pose.Q.Vector.X = 0.0f;
            pose.Q.Vector.Y = 0.0f;
            pose.Q.Vector.Z = 0.0f;
            static_cast<tquat&>(pose.Q).rotate(xAxis, 0.0f);
            static_cast<tquat&>(pose.Q).rotate(yAxis, 0.0f);
            static_cast<tquat&>(pose.Q).rotate(zAxis, deg2rad(62.0f));
            rider->setPose(pose);
            SSXApp->m_pAptFE->mRiders.setHumanVisible(mUserNum, 1);
        }
    }
    cUIState::onUpdate();
}
#endif

INCLUDE_ASM("fe/festatecharsetup", onPopupEvent__17cFEStateUberTrickP8cUIStateUi);
#ifdef SKIP_ASM
void cFEStateUberTrick::onPopupEvent(cUIState* popup, unsigned int event)
{
    switch (event) {
    case 0x15:
        break;
    case 0x16:
        if (static_cast<cUIStateBuyPopup*>(popup)->mAccept) {
            int charID = static_cast<cBENewPlayerInterface*>(cBE::getBE()->getInterface(kInt_Newplayer))
                             ->getPlayerCharID(mUserNum);
            static_cast<cBEEconInterface*>(cBE::getBE()->getInterface(kInt_Economy))
                ->reduceMoney(mUserNum, static_cast<eBECharacters>(charID),
                              static_cast<cUIStateBuyPopup*>(popup)->mInfo.mCost);
            char grab = mpMainMenu->getSelected()->getMiscData();
            char trick = mpTrickMenu->getSelected()->getMiscData();
            cBEBAGTInterface* bagt = static_cast<cBEBAGTInterface*>(cBE::getBE()->getInterface(kInt_BAGT));
            bagt->clearUberVariantNew(mUserNum, grab, trick);
            bagt->submit();
            cUIText* help = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("helptext_custom")));
            if (help) {
                help->setUnicodeStringByID(GetHashValue32("kT_66HELPCustomUber"));
            }
            updateTrickMenu();
        }
        sizeButtonIcons();
        break;
    }
}
#endif

INCLUDE_ASM("fe/festatecharsetup", onWidgetCreate__17cFEStateUberTrickP8cUIThing);
#ifdef SKIP_ASM
// Labels the six grab tutorial texts, gives each its grab's number, and keeps the two menus.
void cFEStateUberTrick::onWidgetCreate(cUIThing* widget)
{
    cUIText* text = static_cast<cUIText*>(widget);
    for (int i = 0; i < 6; i++) {
        if (widget->getHashName() == GetHashValue32("mute")) {
            text->setAsciiString("Mute");
            widget->setMiscData(1);
            return;
        }
        if (widget->getHashName() == GetHashValue32("indy")) {
            text->setAsciiString("Indy");
            widget->setMiscData(3);
            return;
        }
        if (widget->getHashName() == GetHashValue32("stalefish")) {
            text->setAsciiString("Stalefish");
            widget->setMiscData(2);
            return;
        }
        if (widget->getHashName() == GetHashValue32("method")) {
            text->setAsciiString("Method");
            widget->setMiscData(0);
            return;
        }
        if (widget->getHashName() == GetHashValue32("nose")) {
            text->setAsciiString("Nose Grab");
            widget->setMiscData(4);
            return;
        }
        if (widget->getHashName() == GetHashValue32("tail")) {
            text->setAsciiString("Tail Grab");
            widget->setMiscData(9);
            return;
        }
    }
    if (widget->getHashName() == GetHashValue32("done")) {
        widget->setMiscData(-1);
    } else if (widget->getHashName() == GetHashValue32("MenuMain")) {
        mpMainMenu = static_cast<cUIMenu*>(widget);
    } else if (widget->getHashName() == GetHashValue32("MenuTrick")) {
        mpTrickMenu = static_cast<cUIMenu*>(widget);
    }
}
#endif

INCLUDE_RODATA("fe/festatecharsetup", D_0045D9B8);

INCLUDE_RODATA("fe/festatecharsetup", D_0045D9C8);

INCLUDE_RODATA("fe/festatecharsetup", D_0045D9D8);

INCLUDE_RODATA("fe/festatecharsetup", D_0045D9E8);

INCLUDE_RODATA("fe/festatecharsetup", D_0045D9F8);

INCLUDE_RODATA("fe/festatecharsetup", D_0045DA08);

INCLUDE_RODATA("fe/festatecharsetup", D_0045DA18);

INCLUDE_RODATA("fe/festatecharsetup", D_0045DA28);

INCLUDE_RODATA("fe/festatecharsetup", D_0045DA38);

INCLUDE_RODATA("fe/festatecharsetup", D_0045DA48);

INCLUDE_RODATA("fe/festatecharsetup", D_0045DA58);

INCLUDE_RODATA("fe/festatecharsetup", D_0045DA70);

INCLUDE_RODATA("fe/festatecharsetup", D_0045DA88);

INCLUDE_RODATA("fe/festatecharsetup", D_0045DA98);

INCLUDE_RODATA("fe/festatecharsetup", D_0045DAA8);

INCLUDE_RODATA("fe/festatecharsetup", D_0045DAB8);

INCLUDE_RODATA("fe/festatecharsetup", D_0045DAC8);

INCLUDE_RODATA("fe/festatecharsetup", D_0045DAD8);

INCLUDE_RODATA("fe/festatecharsetup", D_0045DAE8);

INCLUDE_RODATA("fe/festatecharsetup", D_0045DB00);

INCLUDE_RODATA("fe/festatecharsetup", D_0045DB18);

INCLUDE_RODATA("fe/festatecharsetup", D_0045DB30);

INCLUDE_RODATA("fe/festatecharsetup", D_0045DB48);

INCLUDE_ASM("fe/festatecharsetup", onWidgetEvent__17cFEStateUberTrickP8cUIThingUi);
#ifdef SKIP_ASM
void cFEStateUberTrick::onWidgetEvent(cUIThing* widget, unsigned int event)
{
    switch (event) {
    case cUIState::kONNEXT:
        if (widget->mpParent == mpMainMenu) {
            if (widget->getHashName() == GetHashValue32("done")) {
                cUIState* previous = getEngine()->getCustomInterface()->getPrevState(this, 0);
                if (previous) {
                    getEngine()->getStateStack()->push(previous);
                }
                break;
            }
            mpMainMenu->setFocus(false);
            mpTrickMenu->setSelectedByIndex(0);
            mpTrickMenu->setFocus(true);
            showCustomHelp();
            costVisible(true);
            previewVisible(true);
        } else if (widget->mpParent == mpTrickMenu) {
            cUIThing* grabItem = mpMainMenu->getSelected();
            cUIThing* trickItem = mpTrickMenu->getSelected();
            if (!grabItem || !trickItem) {
                break;
            }
            char grab = grabItem->getMiscData();
            char trick = trickItem->getMiscData();
            cBEBAGTInterface* bagt = static_cast<cBEBAGTInterface*>(cBE::getBE()->getInterface(kInt_BAGT));
            cBENewRaceInterface* race = static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
            if (bagt->isUberVariantAvailable(mUserNum, grab, trick) && !bagt->isUberVariantNew(mUserNum, grab, trick)) {
                bagt->setSecondUber(mUserNum, grab, trick);
                bagt->submit();
                sizeButtonIcons();
            } else if (!race->newRace.cGamePath) {
                if (bagt->isUberVariantNew(mUserNum, grab, trick)) {
                    cBENewPlayerInterface* players =
                        static_cast<cBENewPlayerInterface*>(cBE::getBE()->getInterface(kInt_Newplayer));
                    char charID = players->getPlayerCharID(mUserNum);
                    players->discard();
                    cBEEconInterface* economy = static_cast<cBEEconInterface*>(cBE::getBE()->getInterface(kInt_Economy));
                    int cash = economy->getMoney(mUserNum, static_cast<eBECharacters>(charID));
                    int count;
                    tBEUber* vars = bagt->getUberVariants(mUserNum, grab, &count);
                    const char* name = getGrabTrickName(vars[trick].Name);
                    if (cash >= vars[trick].Cost) {
                        cUIStateBuyPopup* popup =
                            new ("UITRICKBUY", 0x100, 0) cUIStateBuyPopup(getEngine(), this, mUserNum);
                        popup->initBuyTrick(name, vars[trick].Cost, cash);
                        getEngine()->getStateStack()->pushPopup(popup);
                    } else {
                        cUISoundInterface* sound = &gUISoundNull;
                        cUISoundInterface* engineSound = getEngine()->mpSound;
                        if (engineSound) {
                            sound = engineSound;
                        }
                        if (sound) {
                            sound->playSound(4);
                        }
                    }
                }
            } else {
                cUISoundInterface* sound = &gUISoundNull;
                cUISoundInterface* engineSound = getEngine()->mpSound;
                if (engineSound) {
                    sound = engineSound;
                }
                if (sound) {
                    sound->playSound(4);
                }
            }
        }
        break;
    case cUIState::kONPREV:
        if (widget->mpParent == mpTrickMenu) {
            mpMainMenu->setFocus(true);
            mpTrickMenu->setFocus(false);
            cUIThing* selected = mpTrickMenu->getSelected();
            if (selected) {
                selected->setColour(tARGB(1.0f, 0, 0, 0));
            }
            mpTrickMenu->setSelectedByIndex(0xFF);
            showChooseHelp();
            costVisible(false);
            previewVisible(false);
        } else {
            cUIState* previous = getEngine()->getCustomInterface()->getPrevState(this, 0);
            if (previous) {
                getEngine()->getStateStack()->push(previous);
            }
        }
        break;
    case cUIState::kONOPTION:
        if (widget->mpParent == mpTrickMenu) {
            cUIThing* grabItem = mpMainMenu->getSelected();
            cUIThing* trickItem = static_cast<cUIMenu*>(widget->mpParent)->getSelected();
            if (!grabItem || !trickItem) {
                break;
            }
            cBEBAGTInterface* bagt = static_cast<cBEBAGTInterface*>(cBE::getBE()->getInterface(kInt_BAGT));
            char trick = trickItem->getMiscData();
            char grab = grabItem->getMiscData();
            int count = 0;
            tBEUber* vars = bagt->getUberVariants(mUserNum, grab, &count);
            if (mbModelVisible) {
                SSXApp->m_pAptFE->mRiders.getHuman(mUserNum)->mpRiderAnim->play(
                    static_cast<tAIAnimID>(vars[trick].Anim), false, -1.0f);
            }
        }
        break;
    case cUIState::kONGAINFOCUS: {
        SSXApp->m_pAptFE->mRiders.getHuman(mUserNum)->mUberIrradiance = true;
        if (widget->mpParent == mpMainMenu) {
            if (mpTrickMenu && widget->getMiscData() != -1) {
                trickVisible(true);
                sizeButtonIcons();
                cUIText* help = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("helptext_choose")));
                if (help) {
                    help->setUnicodeStringByID(GetHashValue32("kT_66HELPChooseCat"));
                }
            } else {
                trickVisible(false);
                cUIText* help = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("helptext_choose")));
                if (help) {
                    help->setUnicodeStringByID(GetHashValue32("kT_FEHELPAcceptTrick"));
                }
            }
        } else if (mpTrickMenu && widget->mpParent == mpTrickMenu) {
            cUIText* help = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("helptext_custom")));
            cUIThing* grabItem = mpMainMenu->getSelected();
            cUIThing* trickItem = mpTrickMenu->getSelected();
            if (!grabItem || !trickItem || !help) {
                break;
            }
            char grab = grabItem->getMiscData();
            char trick = trickItem->getMiscData();
            cBEBAGTInterface* bagt = static_cast<cBEBAGTInterface*>(cBE::getBE()->getInterface(kInt_BAGT));
            cBENewRaceInterface* race = static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
            if (bagt->isUberVariantAvailable(mUserNum, grab, trick) && !bagt->isUberVariantNew(mUserNum, grab, trick)) {
                help->setUnicodeStringByID(GetHashValue32("kT_66HELPCustomUber"));
            } else if (!race->newRace.cGamePath) {
                if (bagt->isUberVariantNew(mUserNum, grab, trick)) {
                    cBENewPlayerInterface* players =
                        static_cast<cBENewPlayerInterface*>(cBE::getBE()->getInterface(kInt_Newplayer));
                    char charID = players->getPlayerCharID(mUserNum);
                    players->discard();
                    cBEEconInterface* economy = static_cast<cBEEconInterface*>(cBE::getBE()->getInterface(kInt_Economy));
                    int cash = economy->getMoney(mUserNum, static_cast<eBECharacters>(charID));
                    int count;
                    tBEUber* vars = bagt->getUberVariants(mUserNum, grab, &count);
                    if (cash >= vars[trick].Cost) {
                        help->setUnicodeStringByID(GetHashValue32("kT_FEHELPTrickAvailBuy"));
                    } else {
                        help->setUnicodeStringByID(GetHashValue32("kT_OVRCMNSaveCashUber"));
                    }
                }
            } else {
                help->setUnicodeStringByID(GetHashValue32("kT_FEHELPTrickBuyCTM"));
            }
            updateTrickMenu();
        }
        break;
    }
    case cUIState::kONLOSEFOCUS:
        SSXApp->m_pAptFE->mRiders.getHuman(mUserNum)->mUberIrradiance = false;
        break;
    }
}
#endif

INCLUDE_ASM("fe/festatecharsetup", onWidgetMenu__17cFEStateUberTrickP7cUIMenuUiUi);
#ifdef SKIP_ASM
// The trick menu only takes event 9; elsewhere events 8 and 9 give 0x100.
int cFEStateUberTrick::onWidgetMenu(cUIMenu* menu, unsigned int event, unsigned int item)
{
    if (menu == mpTrickMenu) {
        switch (event) {
        case cUIMenu::kONMISC:
            return cUIThing::kDEFAULTFRAMEJUMP;
        }
    } else {
        switch (event) {
        case cUIMenu::kONOPTION:
        case cUIMenu::kONMISC:
            return cUIThing::kDEFAULTFRAMEJUMP;
        }
    }
    return cUIThing::kDODEFAULT;
}
#endif

