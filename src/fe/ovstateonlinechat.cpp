// Descriptive file name (marked): cOVState_ONLINE_CHAT, between fe/hudradar and fe/ovstateprofile. No PSP or
// July 17 name exists for its file.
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
extern tARGB kChatSelectedColour;

#ifdef SKIP_ASM
// Sets a colour and passes it on (as in festatenetmessenger.cpp).
static inline const tARGB& unknownSetColour(tARGB& colour, float a, float r, float g, float b)
{
    colour.set(a, r, g, b);
    return colour;
}
#endif

INCLUDE_ASM("fe/ovstateonlinechat", onCreateScreen__20cOVState_ONLINE_CHAT);
#ifdef SKIP_ASM
void cOVState_ONLINE_CHAT::onCreateScreen()
{
    cUIEngine* engine = mpEngine;
    mpScreen = engine->addScreenByHashName(this, GetHashValue32("282ReadPrivateMessage"), 0);
    if (!mpScreen) {
        return;
    }
    mpScreen->playFrame(0, cUIThread::kTHREAD_PRIMARY);
    cUIText* from = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("TextFromX")));
    if (from) {
        from->setVisible(true);
        cBENetworkInterface* network = static_cast<cBENetworkInterface*>(SSXApp->BE->getInterface(kInt_Network));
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
        chat->mSelectedColour = kChatSelectedColour;
        chat->mpScrollBar = slider;
    }
    cOVState::onCreateScreen();
}
#endif

INCLUDE_ASM("fe/ovstateonlinechat", onGainTransition__20cOVState_ONLINE_CHATb);
#ifdef SKIP_ASM
// On the first transition, shows a waiting chat line or opens the keyboard.
bool cOVState_ONLINE_CHAT::onGainTransition(bool firstTime)
{
    if (firstTime) {
        if (cGameComm::mGameComm->getQueuedChat(mszChatText, 0x41)) {
            addChatLine(mszChatText, false);
        } else {
            openKeyboard(0, "", "", false, 0, 0x3D);
        }
    }
    return true;
}
#endif

INCLUDE_ASM("fe/ovstateonlinechat", addChatLine__20cOVState_ONLINE_CHATPCcb);
#ifdef SKIP_ASM
// Adds a chat line, prefixed with this player's name (local) or the other player's.
void cOVState_ONLINE_CHAT::addChatLine(const char* text, bool local)
{
    cUITextScroll* chat = static_cast<cUITextScroll*>(
        mpScreen->getObjectByHashName(GetHashValue32("textScrollChat")));
    if (chat) {
        unsigned short lineSize = chat->mLineSize;
        unsigned short selected = chat->mSelectedIndex;
        unsigned short linesOffset = chat->mLinesOffset;
        cBENetworkInterface* network = static_cast<cBENetworkInterface*>(SSXApp->BE->getInterface(kInt_Network));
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
        keepScrollPosition(chat, 0x1E, 8, lineSize, selected, linesOffset, false, true);
    }
}
#endif

INCLUDE_ASM("fe/ovstateonlinechat", onUpdate__20cOVState_ONLINE_CHAT);
#ifdef SKIP_ASM
// Closes when the link drops; otherwise shows chat lines as they arrive.
void cOVState_ONLINE_CHAT::onUpdate()
{
    cOVState::onUpdate();
    cGameComm* comm = cGameComm::mGameComm;
    if (comm) {
        bool closed = comm->mPauseTimeout == 0 || comm->mOverlayTimeout == 0;
        if (closed) {
            getEngine()->getStateStack()->popToState();
            setMode(cUIState::kLOSEFOCUS);
            setPendingDelete(true);
        }
    }
    if (mpScreen && cGameComm::mGameComm->getQueuedChat(mszChatText, 0x41)) {
        addChatLine(mszChatText, false);
    }
}
#endif

INCLUDE_ASM("fe/ovstateonlinechat", onPopupEvent__20cOVState_ONLINE_CHATP8cUIStateUi);
#ifdef SKIP_ASM
// Forgets the keyboard when it closes (event 0x16).
void cOVState_ONLINE_CHAT::onPopupEvent(cUIState* state, unsigned int event)
{
    if (event == 0x16 && state == mpKeyboard) {
        mpKeyboard = 0;
    }
}
#endif

INCLUDE_ASM("fe/ovstateonlinechat", onWidgetEvent__20cOVState_ONLINE_CHATP8cUIThingUi);
#ifdef SKIP_ASM
// Event 6 closes the overlay, 5 opens the keyboard, 0xD sends the typed line.
void cOVState_ONLINE_CHAT::onWidgetEvent(cUIThing* widget, unsigned int event)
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
            openKeyboard(0, "", "", false, 0, 0x3D);
            mpKeyboard->setIncludeKey(eKeyboard_SPACE, true,
                                                                   eKeyStateType_Both);
        }
        break;
    case cUIState::kONKEYBOARDEND: {
        if (cGameComm::mGameComm->getQueuedChat(mszChatText, 0x41)) {
            addChatLine(mszChatText, false);
        }
        const char* text = mpKeyboard->mszEditString;
        if (strlen(text)) {
            cGameComm::mGameComm->sendChat(text);
            addChatLine(text, true);
        }
        break;
    }
    default:
        cOVState::onWidgetEvent(widget, event);
        break;
    }
}
#endif

INCLUDE_ASM("fe/ovstateonlinechat", openKeyboard__20cOVState_ONLINE_CHATiPCcT2bii);
#ifdef SKIP_ASM
// Opens the keyboard with a title and starting text.
void cOVState_ONLINE_CHAT::openKeyboard(int unknown, const char* title, const char* input, bool password,
                                          int miscData, int maxChars)
{
    pushKeyboard(unknown, password, miscData, maxChars);
    mpKeyboard->setStatic(title);
    mpKeyboard->setInputText(input);
}
#endif

INCLUDE_ASM("fe/ovstateonlinechat", pushKeyboard__20cOVState_ONLINE_CHATibii);
#ifdef SKIP_ASM
// Pushes the on-screen keyboard.
void cOVState_ONLINE_CHAT::pushKeyboard(int unknown, bool password, int miscData, int maxChars)
{
    mpKeyboard = new ("cKeyboardPopup", 0x100, 0) cKeyboardPopup(mpEngine, this, password, 0xF);
    mpScreen->getEngine()->getStateStack()->pushPopup(mpKeyboard);
    mpKeyboard->miMiscData = miscData;
    mpKeyboard->setMaxCharacters(maxChars);
    mpKeyboard->meType = 0;
    mpKeyboard->setIncludeKey(eKeyboard_SPACE, true,
                                                           eKeyStateType_Both);
    mpKeyboard->setIncludeQuickKeyRow(true);
    mpKeyboard->mbCallParentsUpdate = true;
    Unknown0DC = unknown;
}
#endif

INCLUDE_RODATA("fe/ovstateonlinechat", D_00471CE8);

INCLUDE_RODATA("fe/ovstateonlinechat", D_00471D00);

INCLUDE_RODATA("fe/ovstateonlinechat", D_00471D10);

INCLUDE_RODATA("fe/ovstateonlinechat", D_00471D20);

INCLUDE_RODATA("fe/ovstateonlinechat", D_00471D30);

INCLUDE_RODATA("fe/ovstateonlinechat", D_00471D40);

