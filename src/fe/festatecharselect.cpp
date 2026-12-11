#include "common.h"
#include "fe/festatecharselect.h"
#include "be/be.h"
#include "be/beintcharacter.h"
#include "be/beintnewrace.h"
#include "bx/hashname.h"
#include "ui/uitext.h"
#include "ui/uiengine.h"
#include "ui/uiscreen.h"
#include "ui/uimenu.h"
#include "ui/uiinput.h"
#include "main/ssxapp.h"
#include "fe/fereal.h"
#include "ai/rideranim.h"
#include "be/beintplayer.h"
#include "eamath.h"
#include "fe/fecustom.h"

// The character IDs in the order the character select screens list them. This unit's .data (the front end was
// one unity unit: fe/festatecharsetup, fe/festatenetconfig and fe/festatenetchallenge read it too).
char kCharSelectOrder[10] = { 4, 0, 8, 5, 9, 6, 7, 3, 2, 1 };

INCLUDE_ASM("fe/festatecharselect", __18cFEStateCharSelectP9cUIEnginec);
#ifdef SKIP_ASM
// Listens to every controller except those of the players before this one.
cFEStateCharSelect::cFEStateCharSelect(cUIEngine* engine, char userNum) : cFEState(engine)
{
    setHashName(9);
    mbIsFirst = true;
    mUserNum = userNum;
    mpSelectedCharWidget = 0;
    mCheatCharID = 0;
    cFECustom* custom = static_cast<cFECustom*>(getEngine()->getCustomInterface());
    unsigned char mask = 0xFF;
    for (int i = 0; i < userNum; i++) {
        mask &= ~custom->getPlayerCtrlMask(i);
    }
    mCtrlBits = mask;
}
#endif

// The character at each place in the names menu (see docs/unnamed_symbols.md).
extern char kCharSelectOrder[10];

INCLUDE_ASM("fe/festatecharselect", onCreateScreen__18cFEStateCharSelect);
#ifdef SKIP_ASM
void cFEStateCharSelect::onCreateScreen()
{
    mpScreen = getEngine()->addScreenByHashName(this, GetHashValue32("08sel_char"), 0);
    if (mpScreen) {
        mpScreen->playFrame(0, cUIThread::kTHREAD_PRIMARY);
    }
    cRealFE* apt = SSXApp->m_pAptFE;
    t4Vector eye(0.0f, 200.0f, 0.0f, 1.0f);
    t4Vector target(0.0f, 0.0f, 0.0f, 1.0f);
    apt->mCamera.lookAt(eye, target);
    apt->mCamera.View = deg2rad(25.0f);
    SSXApp->m_pAptFE->mRiders.getHuman(mUserNum)->setVisible(false);
    mbDraw3D = true;
    mPan = -1.0f;
    mZoom = 0.0f;
    mPlayerRotation = 0.0f;
}
#endif

INCLUDE_ASM("fe/festatecharselect", onDestroyScreen__18cFEStateCharSelect);
#ifdef SKIP_ASM
void cFEStateCharSelect::onDestroyScreen()
{
    cBENewRaceInterface* race = static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
    if (SSXApp->m_pAptFE && race->getGamePath() != kGAMEPATH_WORLDCIRCUIT) {
        SSXApp->m_pAptFE->mRiders.getHuman(mUserNum)->setVisible(false);
    }
    cUIState::onDestroyScreen();
}
#endif

INCLUDE_ASM("fe/festatecharselect", onGainTransition__18cFEStateCharSelectb);
#ifdef SKIP_ASM
bool cFEStateCharSelect::onGainTransition(bool gaining)
{
    if (gaining) {
        cBENewPlayerInterface* player =
            static_cast<cBENewPlayerInterface*>(cBE::getBE()->getInterface(kInt_Newplayer));
        char charID = player->getPlayerCharID(mUserNum);
        updateWidget(mUserNum, charID);
    }
    return false;
}
#endif

INCLUDE_ASM("fe/festatecharselect", onGainFocus__18cFEStateCharSelectP8cUIState);
#ifdef SKIP_ASM
void cFEStateCharSelect::onGainFocus(cUIState* state)
{
    cBENewPlayerInterface* player =
        static_cast<cBENewPlayerInterface*>(cBE::getBE()->getInterface(kInt_Newplayer));
    int charID = player->getPlayerCharID(mUserNum);
    for (int i = 0; i < 10; i++) {
        if (kCharSelectOrder[i] == charID) {
            cUIMenu* menu = static_cast<cUIMenu*>(mpScreen->getObjectByHashName(GetHashValue32("Menu")));
            if (menu) {
                menu->setSelectedByIndex(i);
            }
            break;
        }
    }
    SSXApp->m_pAptFE->mRiders.setHumanCharacter(mUserNum, kCharSelectOrder[0], 0);
    SSXApp->m_pAptFE->mRiders.getHuman(mUserNum)->mAnimateBoard = false;
    updateCharacter3DPos();
    cUIState::onGainFocus(state);
}
#endif

INCLUDE_ASM("fe/festatecharselect", onRender2D__18cFEStateCharSelect);
#ifdef SKIP_ASM
void cFEStateCharSelect::onRender2D()
{
    cUIState::onRender2D();
}
#endif

INCLUDE_ASM("fe/festatecharselect", onUpdate__18cFEStateCharSelect);
#ifdef SKIP_ASM
void cFEStateCharSelect::onUpdate()
{
    updateCharacter3DPos();
    cUIState::onUpdate();
}
#endif

INCLUDE_ASM("fe/festatecharselect", onInputBegin__18cFEStateCharSelectP8cUIInput);
#ifdef SKIP_ASM
bool cFEStateCharSelect::onInputBegin(cUIInput* input)
{
    bool handled = false;
    if (input->isCamRotate()) {
        mPlayerRotation += input->getCamRotate() * 3.0f;
        while (mPlayerRotation >= 360.0f) {
            mPlayerRotation -= 360.0f;
        }
        while (mPlayerRotation < 0.0f) {
            mPlayerRotation += 360.0f;
        }
        handled = true;
    }
    if (input->isCamZoom()) {
        mZoom = bracket(0.0f, mZoom + input->getCamZoom() * -0.1f, 1.0f);
        handled = true;
    }
    if (input->isCamPan()) {
        mPan = bracket(-1.0f, mPan + input->getCamPan() * -0.1f, 1.0f);
        handled = true;
    }
    return handled;
}
#endif

INCLUDE_ASM("fe/festatecharselect", onWidgetCreate__18cFEStateCharSelectP8cUIThing);
#ifdef SKIP_ASM
// Sets up the names menu, the title (hidden on the multiplayer path; the multiplayer title is worded per player) and the
// ten character name entries "0" to "9".
void cFEStateCharSelect::onWidgetCreate(cUIThing* widget)
{
    unsigned int hashName = widget->getHashName();
    if (hashName == GetHashValue32("names menu")) {
        widget->setOrientation(cUIThing::kORIENTATION_HORIZONTAL);
        widget->setWrap(true);
        return;
    }
    cBENewRaceInterface* race = static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
    if (hashName == GetHashValue32("titlesel_character") && race->getGamePath() == kGAMEPATH_MULTIPLAYER) {
        widget->setVisible(false);
    } else if (hashName == GetHashValue32("titlesel_character_multi")) {
        if (race->getGamePath() == kGAMEPATH_MULTIPLAYER) {
            switch (mUserNum) {
            case 0:
                static_cast<cUIText*>(widget)->setUnicodeStringByID(
                    GetHashValue32("kT_TITLEPlayer1SelectCharacter"));
                break;
            case 1:
                static_cast<cUIText*>(widget)->setUnicodeStringByID(
                    GetHashValue32("kT_TITLEPlayer2SelectCharacter"));
                break;
            }
        } else {
            widget->setVisible(false);
        }
    } else {
        char name[2] = "0";
        for (int i = 0; i < 10; i++) {
            name[0] = '0' + i;
            if (hashName == GetHashValue32(name)) {
                cBECharacterInterface* character =
                    static_cast<cBECharacterInterface*>(cBE::getBE()->getInterface(kInt_Character));
                static_cast<cUIText*>(widget)->setAsciiString(character->getShortNameByCharacter(kCharSelectOrder[i], 0));
                widget->setMiscData(i);
                widget->setVisible(false);
                break;
            }
        }
    }
}
#endif

INCLUDE_RODATA("fe/festatecharselect", D_0045D600);

INCLUDE_RODATA("fe/festatecharselect", D_0045D610);

INCLUDE_RODATA("fe/festatecharselect", D_0045D620);

INCLUDE_RODATA("fe/festatecharselect", D_0045D638);

INCLUDE_RODATA("fe/festatecharselect", D_0045D658);

INCLUDE_RODATA("fe/festatecharselect", D_0045D678);

