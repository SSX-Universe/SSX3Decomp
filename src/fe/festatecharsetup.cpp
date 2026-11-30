#include "common.h"
#include "fe/festatecharsetup.h"
#include "ui/uithing.h"
#include "fe/ovstatepause.h"
#include "fe/fecustom.h"
#include "ui/uiengine.h"
#include "bx/hashname.h"
#include "ui/uimenu.h"
#include "ui/uitext.h"
#include "ui/uiscreen.h"
#include "ui/uistatestack.h"
#include "main/ssxapp.h"
#include "fe/fereal.h"
#include "ai/rideranim.h"
#include "be/be.h"
#include "be/beintplayer.h"
#include "be/beintreward.h"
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

INCLUDE_ASM("fe/festatecharsetup", onWidgetEvent__18cFEStateCharSelectP8cUIThingUi);

INCLUDE_ASM("fe/festatecharsetup", func_00181BD0__18cFEStateCharSelectcc);

INCLUDE_ASM("fe/festatecharsetup", func_00181EF0__18cFEStateCharSelect);

INCLUDE_ASM("fe/festatecharsetup", func_00182220);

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
extern const char* D_00440FA0[6];
extern t3Vector D_004C66A8;
extern t3Vector D_004C66B8;

// Collects the screen's widgets. Pictures beyond the number of characters are hidden, and the arrows only
// show with more than six characters.
void cFEStateCheatCharSelect::onWidgetCreate(cUIThing* widget)
{
    unsigned int hashName = widget->getHashName();
    if (hashName == GetHashValue32("6pics")) {
        mpMenu = static_cast<cUIMenu*>(widget);
        widget->setMiscData(0);
        mpMenu->setOrientation(0);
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
            if (hashName == GetHashValue32(D_00440FA0[i])) {
                mpCharWidget[i] = static_cast<cUIIcon*>(widget);
                widget->setMiscData(i);
                if (i == 0) {
                    mpCharWidget[0]->setSize(D_004C66B8);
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
    case 2:
        widget->setSize(D_004C66A8);
        break;
    case 1: {
        int focused = widget->getMiscData() + mpMenu->mScrollItemOffset;
        widget->setSize(D_004C66B8);
        mpNameWidget->setAsciiString(mpCharNames[focused]);
        break;
    }
    case 6:
        mCheatCharID = 0;
        getEngine()->getStateStack()->pop(1);
        break;
    case 5: {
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
    case 7:
    case 8:
    case 9:
        return 0x100;
    case 1:
        return static_cast<int>(value) < mNumCharacters;
    case 5:
        updateCharWidgets();
        break;
    }
    return 0x101;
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
    Unknown04C = 0;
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
    SSXApp->m_pAptFE->mRiders.func_001A0570(mUserNum, 0);
    SSXApp->m_pAptFE->mRiders.func_001A0508(mUserNum, charID, 0);
    cAudioInterface::bxAudio()->func_0028F140(1);

    cUIThing* widget = mpScreen->getObjectByHashName(GetHashValue32("title"));
    if (widget) {
        cBE::getBE()->getInterface(kInt_Newrace);
        if (cBENewRaceInterface::newRace.cGamePath == 2) {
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
    case 9:
        return 0x100;
    default:
        return 0x101;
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
    case 5: {
        cUIState* next = getEngine()->getCustomInterface()->getNextState(this, widget->getMiscData());
        if (next) {
            getEngine()->getStateStack()->push(next);
        }
        show3DCharacter(0);
        break;
    }
    case 6: {
        cUIState* previous = getEngine()->getCustomInterface()->getPrevState(this, widget->getMiscData());
        if (previous) {
            getEngine()->getStateStack()->push(previous);
            show3DCharacter(0);
        }
        break;
    }
    case 7: {
        cFEStateOptions* options = new ("FEOptions", 0x100, 0) cFEStateOptions(getEngine(), true);
        options->setMode(1);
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
    name->setAsciiString(characters->func_0014EEC8(charID, 0));
    cRealFE* apt = SSXApp->m_pAptFE;
    t4Vector eye(0.0f, 200.0f, 0.0f, 1.0f);
    t4Vector target(0.0f, 0.0f, 0.0f, 1.0f);
    apt->mCamera.func_0015E050(eye, target);
    apt->mCamera.mFOV = deg2rad(25.0f);
    show3DCharacter(1);
    Unknown048 = 1;
    updateCharacter3DPos();
}
#endif

INCLUDE_ASM("fe/festatecharsetup", updateCharacter3DPos__17cFEStateCharSetup);
#ifdef SKIP_ASM
void cFEStateCharSetup::updateCharacter3DPos()
{
    cFERider* rider = SSXApp->m_pAptFE->mRiders.func_001A0548(mUserNum);
    if (rider->isLoaded() && Unknown04C) {
        const t4Vector& xAxis = t4Vector::XAxis;
        const t4Vector& yAxis = t4Vector::YAxis;
        const t4Vector& zAxis = t4Vector::ZAxis;
        tQuaternion rotation(1.0f, 0.0f, 0.0f, 0.0f);
        tPose pose;
        pose.P = t4Vector(136.0f, -250.0f, -82.0f, 1.0f);
        rotation.rotate(xAxis, 0.0f);
        rotation.rotate(yAxis, 0.0f);
        rotation.rotate(zAxis, deg2rad(100.0f));
        pose.Q = rotation;
        rider->setPose(pose);
        pose.P = t4Vector(0.0f, 10000.0f, 0.0f, 1.0f);
        rider->setBoardPose(pose);
        if (Unknown048) {
            cRiderAnim* anim = rider->mpRiderAnim;
            if (anim) {
                anim->reset();
                anim->play(static_cast<tAIAnimID>(0x1B3), false, -1.0f);
            }
            rider->mAnimateBoard = false;
            rider->func_001A0358();
            Unknown048 = 0;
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
        cFERider* rider = SSXApp->m_pAptFE->mRiders.func_001A0548(mUserNum);
        if (!state) {
            rider->setVisible(false);
        }
        Unknown04C = state;
        if (!state) {
            Unknown048 = 1;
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
    Unknown04C = 0;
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
    SSXApp->m_pAptFE->mRiders.func_001A0570(mUserNum, 0);
    SSXApp->m_pAptFE->mRiders.func_001A0508(mUserNum, charID, 0);
    cAudioInterface::bxAudio()->func_0028F140(1);
    Unknown050 = true;
    if (static_cast<cBERewardInterface*>(cBE::getBE()->getInterface(kInt_Reward))
            ->getNumOwnedCheatChars(mUserNum, charID) == 0) {
        Unknown050 = false;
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
    if (!Unknown050) {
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

INCLUDE_ASM("fe/festatecharsetup", __17cFEStateUberTrickP9cUIEnginec);
#ifdef SKIP_ASM
cFEStateUberTrick::cFEStateUberTrick(cUIEngine* engine, char userNum) : cFEState(engine)
{
    setHashName(0x12);
    mUserNum = userNum;
    mCtrlBits = static_cast<cFECustom*>(getEngine()->getCustomInterface())->getPlayerCtrlMask(userNum);
    mpMainMenu = 0;
    mpTrickMenu = 0;
    Unknown048 = 0;
}
#endif

INCLUDE_ASM("fe/festatecharsetup", func_00183B08__17cFEStateUberTrick);
#ifdef SKIP_ASM
void cFEStateUberTrick::func_00183B08()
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

INCLUDE_ASM("fe/festatecharsetup", func_00183C08__17cFEStateUberTrick);
#ifdef SKIP_ASM
void cFEStateUberTrick::func_00183C08()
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

INCLUDE_ASM("fe/festatecharsetup", func_00183D08__FP8cUIThingPC15cTextureElementf);
#ifdef SKIP_ASM
void func_00183D08(cUIThing* thing, const cTextureElement* element, float scale)
{
    if (element) {
        t3Vector size;
        thing->getSize(size);
        size.x = (element->mRight - element->mLeft) * (scale * 256.0f);
        size.y = (element->mBottom - element->mTop) * (scale * 256.0f);
        thing->setSize(size);
        thing->setVisible(true);
    } else {
        thing->setVisible(false);
    }
}
#endif

INCLUDE_ASM("fe/festatecharsetup", func_00183DE0__17cFEStateUberTrick);

INCLUDE_ASM("fe/festatecharsetup", func_00184520__17cFEStateUberTrick);
#ifdef SKIP_ASM
// Shows the selected uber trick's cost and the rider's money.
void cFEStateUberTrick::func_00184520()
{
    char grab = mpMainMenu->getSelected()->getMiscData();
    char trick = mpTrickMenu->getSelected()->getMiscData();
    int count;
    tUnknownUberVar* vars =
        static_cast<cBEBAGTInterface*>(cBE::getBE()->getInterface(kInt_BAGT))->func_0014FF90(mUserNum, grab, &count);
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

INCLUDE_ASM("fe/festatecharsetup", func_00184780__17cFEStateUberTrickb);
#ifdef SKIP_ASM
void cFEStateUberTrick::func_00184780(bool visible)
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
        mpScreen->playFrame(0, static_cast<cUIThread::tType>(0));
    }
    cBENewPlayerInterface* players = static_cast<cBENewPlayerInterface*>(cBE::getBE()->getInterface(kInt_Newplayer));
    char charID = players->getPlayerCharID(mUserNum);
    players->discard();
    SSXApp->m_pAptFE->mRiders.func_001A0508(mUserNum, charID, 0);
    SSXApp->m_pAptFE->mRiders.func_001A0570(mUserNum, 0);
    cRealFE* apt = SSXApp->m_pAptFE;
    t4Vector eye(0.0f, 660.0f, 80.0f, 1.0f);
    t4Vector target(0.0f, 0.0f, 80.0f, 1.0f);
    apt->mCamera.func_0015E050(eye, target);
    apt->mCamera.mFOV = deg2rad(25.0f);
    mpEmptyBoxElem = getEngine()->getElement(GetHashValue32("empty box"));
    mpCheckboxElem = getEngine()->getElement(GetHashValue32("checkbox"));
    mpDollarElem = getEngine()->getElement(GetHashValue32("yell_dollar sign"));
    cAudioInterface::bxAudio()->func_0028F140(5);
    costVisible(false);
    func_00184780(false);
}
#endif

INCLUDE_ASM("fe/festatecharsetup", onDestroyScreen__17cFEStateUberTrick);
#ifdef SKIP_ASM
void cFEStateUberTrick::onDestroyScreen()
{
    if (SSXApp->m_pAptFE) {
        SSXApp->m_pAptFE->mRiders.func_001A0570(mUserNum, 0);
    }
    cUIState::onDestroyScreen();
}
#endif

INCLUDE_ASM("fe/festatecharsetup", onGainTransition__17cFEStateUberTrickb);
#ifdef SKIP_ASM
bool cFEStateUberTrick::onGainTransition(bool first)
{
    if (first) {
        func_00183DE0();
    }
    return false;
}
#endif

INCLUDE_ASM("fe/festatecharsetup", onGainFocus__17cFEStateUberTrickP8cUIState);
#ifdef SKIP_ASM
void cFEStateUberTrick::onGainFocus(cUIState* state)
{
    func_00183B08();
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
    if (!Unknown048) {
        cFERider* rider = SSXApp->m_pAptFE->mRiders.func_001A0548(mUserNum);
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
            tPose start;
            tQuaternion rotation(1.0f, 0.0f, 0.0f, 0.0f);
            tPose pose;
            pose.P = t4Vector(-228.0f, -205.0f, 63.0f, 1.0f);
            Unknown048 = 1;
            rotation.rotate(xAxis, 0.0f);
            rotation.rotate(yAxis, 0.0f);
            rotation.rotate(zAxis, deg2rad(62.0f));
            pose.Q = rotation;
            rider->setPose(pose);
            SSXApp->m_pAptFE->mRiders.func_001A0570(mUserNum, 1);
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
            bagt->func_0014FE08(mUserNum, grab, trick);
            bagt->submit();
            cUIText* help = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("helptext_custom")));
            if (help) {
                help->setUnicodeStringByID(GetHashValue32("kT_66HELPCustomUber"));
            }
            func_00184520();
        }
        func_00183DE0();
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

INCLUDE_ASM("fe/festatecharsetup", onWidgetEvent__17cFEStateUberTrickP8cUIThingUi);

