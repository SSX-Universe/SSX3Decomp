#include "common.h"
#include "bx/hashname.h"
#include "bx/memman.h"
#include "ui/uiengine.h"
#include "ui/uiscreen.h"
#include "ui/uistatestack.h"
#include "ui/uitext.h"
#include "ui/uitextscroll.h"
#include "ui/uithing.h"
#include "argb.h"
#include "fe/ovstates.h"
#include "fe/fefullkeyboard.h"
#include "network/gamecomm.h"
#include "be/be.h"
#include "be/beintnetwork.h"
#include "main/ssxapp.h"
#include "bx/bxstring.h"
#include "ui/uimenu.h"
#include "fe/festatenetaccount.h"
#include <string.h>

// The read-a-private-message overlay (state 0x28): the in-game counterpart of cFEStateReadMessagePopup. It
// shows the chat window and lets the player answer through the on-screen keyboard.

// The chat window's selected-line colour (unnamed .bss global).
extern tARGB D_004C8D08;

#ifdef SKIP_ASM
// Sets a colour and passes it on (as in festatenetmessenger.cpp).
static inline const tARGB& unknownSetColour(tARGB& colour, float a, float r, float g, float b)
{
    colour.set(a, r, g, b);
    return colour;
}
#endif

INCLUDE_ASM("_Unknown/cUnknownOVState473248", onCreateScreen__21cUnknownOVState473248);
#ifdef SKIP_ASM
void cUnknownOVState473248::onCreateScreen()
{
    cUIEngine* engine = mpEngine;
    mpScreen = engine->addScreenByHashName(this, GetHashValue32("282ReadPrivateMessage"), 0);
    if (!mpScreen) {
        return;
    }
    mpScreen->playFrame(0, static_cast<cUIThread::tType>(0));
    cUIText* from = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("TextFromX")));
    if (from) {
        from->setVisible(true);
        cBENetworkInterface* network = static_cast<cBENetworkInterface*>(SSXApp->BE->getInterface(static_cast<eBE_Interface>(7)));
        from->setAsciiString(network->networkOpt.Unknown498);
    }
    cUIScrollBar* slider = static_cast<cUIScrollBar*>(
        mpScreen->getObjectByHashName(GetHashValue32("AgreementSlider")));
    slider->setOrientation(cUIThing::kORIENTATION_VERTICAL);
    cUIThing* up = mpScreen->getObjectByHashName(GetHashValue32("ChatUpArrow"));
    cUIThing* down = mpScreen->getObjectByHashName(GetHashValue32("ChatDownArrow"));
    cUIThing* outline = mpScreen->getObjectByHashName(GetHashValue32("slideroutline2"));
    slider->mpDownArrow = down;
    slider->mpUpArrow = up;
    slider->mUnknown88 = 2;
    slider->mpHideOnEmpty = outline;
    cUITextScroll* chat = static_cast<cUITextScroll*>(
        mpScreen->getObjectByHashName(GetHashValue32("textScrollChat")));
    if (chat) {
        chat->mAttrTextScroll.mMode = 1;
        chat->setInputMap(1);
        chat->setVisible(true);
        chat->setWrap(true);
        tARGB colour;
        chat->setColour(unknownSetColour(colour, 1.0f, 0.0f, 0.0f, 0.0f));
        chat->mSelectedColour = D_004C8D08;
        chat->mpScrollBar = slider;
    }
    cOVState::onCreateScreen();
}
#endif

INCLUDE_ASM("_Unknown/cUnknownOVState473248", onGainTransition__21cUnknownOVState473248b);
#ifdef SKIP_ASM
// On the first transition, shows a waiting chat line or opens the keyboard.
bool cUnknownOVState473248::onGainTransition(bool firstTime)
{
    if (firstTime) {
        if (cGameComm::mGameComm->func_00258160(mszChatText, 0x41)) {
            func_00210BD8(mszChatText, false);
        } else {
            func_00210F40(0, "", "", false, 0, 0x3D);
        }
    }
    return true;
}
#endif

INCLUDE_ASM("_Unknown/cUnknownOVState473248", func_00210BD8__21cUnknownOVState473248PCcb);
#ifdef SKIP_ASM
// Adds a chat line, prefixed with this player's name (local) or the other player's.
void cUnknownOVState473248::func_00210BD8(const char* text, bool local)
{
    cUITextScroll* chat = static_cast<cUITextScroll*>(
        mpScreen->getObjectByHashName(GetHashValue32("textScrollChat")));
    if (chat) {
        unsigned short lineSize = chat->mLineSize;
        unsigned short selected = chat->mSelectedIndex;
        unsigned short linesOffset = chat->mLinesOffset;
        cBENetworkInterface* network = static_cast<cBENetworkInterface*>(SSXApp->BE->getInterface(static_cast<eBE_Interface>(7)));
        if (local) {
            cBXString line(network->networkOpt.Unknown488);
            line += ": ";
            line += text;
            chat->addAsciiString(line);
        } else {
            cBXString line(network->networkOpt.Unknown498);
            line += ": ";
            line += text;
            chat->addAsciiString(line);
        }
        func_001A83D8(chat, 0x1E, 8, lineSize, selected, linesOffset, false, true);
    }
}
#endif

INCLUDE_ASM("_Unknown/cUnknownOVState473248", onUpdate__21cUnknownOVState473248);
#ifdef SKIP_ASM
// Closes when the link drops; otherwise shows chat lines as they arrive.
void cUnknownOVState473248::onUpdate()
{
    cOVState::onUpdate();
    cGameComm* comm = cGameComm::mGameComm;
    if (comm) {
        bool closed = comm->mPauseTimeout == 0 || comm->mOverlayTimeout == 0;
        if (closed) {
            getEngine()->getStateStack()->func_0039F698();
            setMode(cUIState::kLOSEFOCUS);
            setPendingDelete(true);
        }
    }
    if (mpScreen && cGameComm::mGameComm->func_00258160(mszChatText, 0x41)) {
        func_00210BD8(mszChatText, false);
    }
}
#endif

INCLUDE_ASM("_Unknown/cUnknownOVState473248", onPopupEvent__21cUnknownOVState473248P8cUIStateUi);
#ifdef SKIP_ASM
// Forgets the keyboard when it closes (event 0x16).
void cUnknownOVState473248::onPopupEvent(cUIState* state, unsigned int event)
{
    if (event == 0x16 && state == mpKeyboard) {
        mpKeyboard = 0;
    }
}
#endif

INCLUDE_ASM("_Unknown/cUnknownOVState473248", onWidgetEvent__21cUnknownOVState473248P8cUIThingUi);
#ifdef SKIP_ASM
// Event 6 closes the overlay, 5 opens the keyboard, 0xD sends the typed line.
void cUnknownOVState473248::onWidgetEvent(cUIThing* widget, unsigned int event)
{
    if (!mpScreen) {
        return;
    }
    switch (event) {
    case cUIState::kONPREV:
        if (!mpKeyboard) {
            getEngine()->getStateStack()->pop(1);
            setMode(cUIState::kLOSEFOCUS);
            setPendingDelete(true);
        }
        break;
    case cUIState::kONNEXT:
        if (!mpKeyboard) {
            func_00210F40(0, "", "", false, 0, 0x3D);
            mpKeyboard->setIncludeKey(static_cast<eScreenFullKeyboard>(0x4B), true,
                                                                   static_cast<eKeyStateType>(2));
        }
        break;
    case cUIState::kONKEYBOARDEND: {
        if (cGameComm::mGameComm->func_00258160(mszChatText, 0x41)) {
            func_00210BD8(mszChatText, false);
        }
        const char* text = mpKeyboard->mszEditString;
        if (strlen(text)) {
            cGameComm::mGameComm->sendChat(text);
            func_00210BD8(text, true);
        }
        break;
    }
    default:
        cOVState::onWidgetEvent(widget, event);
        break;
    }
}
#endif

INCLUDE_ASM("_Unknown/cUnknownOVState473248", func_00210F40__21cUnknownOVState473248iPCcT2bii);
#ifdef SKIP_ASM
// Opens the keyboard with a title and starting text.
void cUnknownOVState473248::func_00210F40(int unknown, const char* title, const char* input, bool password,
                                          int miscData, int maxChars)
{
    func_00210FA0(unknown, password, miscData, maxChars);
    mpKeyboard->setStatic(title);
    mpKeyboard->setInputText(input);
}
#endif

INCLUDE_ASM("_Unknown/cUnknownOVState473248", func_00210FA0__21cUnknownOVState473248ibii);
#ifdef SKIP_ASM
// Pushes the on-screen keyboard.
void cUnknownOVState473248::func_00210FA0(int unknown, bool password, int miscData, int maxChars)
{
    mpKeyboard = new ("cKeyboardPopup", 0x100, 0) cKeyboardPopup(mpEngine, this, password, 0xF);
    mpScreen->getEngine()->getStateStack()->pushPopup(mpKeyboard);
    mpKeyboard->miMiscData = miscData;
    mpKeyboard->setMaxCharacters(maxChars);
    mpKeyboard->meType = 0;
    mpKeyboard->setIncludeKey(static_cast<eScreenFullKeyboard>(0x4B), true,
                                                           static_cast<eKeyStateType>(2));
    mpKeyboard->setIncludeQuickKeyRow(true);
    mpKeyboard->mbCallParentsUpdate = true;
    Unknown0DC = unknown;
}
#endif
