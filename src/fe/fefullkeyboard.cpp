#include "common.h"
#include "fe/festateoptions.h"
#include "ui/uivector.h"
#include "ui/uithing.h"
#include "bx/hashname.h"
#include "ui/uiscreen.h"
#include "ui/uistate.h"
#include <string.h>
#include <stdio.h>
#include "bx/memman.h"
#include "ustr.h"
#include "fe/fefullkeyboard.h"
#include "fe/festatenethelppopup.h"
#include "ui/uiinput.h"
#include "ui/uisound.h"
#include "ui/uipair.h"
#include "ui/uiengine.h"
#include "ui/uitext.h"
#include "render/font.h"
#include "util/menu.h" // tRect
#include "network/gamecomm.h"
#include "main/ssxapp.h"
#include "online/usbkeyboard.h"
#include "be/be.h"
#include "be/beintoption.h"
#include "fe/felocale.h"

// The character of each key, and with shift held. '*' is a key with no character, '@' a function key.
char cKeyboardPopup::m_KeyValues[eKeyboard_Count + 1] = "@***@@@@@@@@@@~1234567890-=@@QWERTYUIOP[]\\@ASDFGHJKL;'*@@ZXCVBNM,./**@@**** @**@***@";
char cKeyboardPopup::m_AltValues[eKeyboard_Count + 1] = "@***@@@@@@@@@@~!@#$%^&*()_+@@qwertyuiop{}|@asdfghjkl:\"*@@zxcvbnm<>?**@@**** @**@***@";

#ifndef SKIP_ASM
// This unit's .sdata string literals, for its functions linked from asm.
char D_004A1C80[] = "caps";
char D_004A1C88[] = "Lshift";
char D_004A1C90[] = "clear";
char D_004A1C98[] = "tab";
char D_004A1CA0[] = "enter";
char D_004A1CA8[] = "arrUp";
char D_004A1CB0[] = "arrDown";
char D_004A1CB8[] = "space";
char D_004A1CC0[] = "ESC";
char D_004A1CC8[] = "Q%d";
char D_004A1CD0[] = "regular";
char D_004A1CD8[] = "compact";
#endif

#ifndef SKIP_ASM
// Icon and background widget names that nothing in retail refers to. The July 17 prototype has these strings
// next to the keyboard's and a .data table of 64 pointers to them (0x0044CF00 there); retail dropped the table
// but kept its strings. At the final cleanup they must stay defined (no C++ body emits them).
char D_004A1CE0[] = "ic_0_0";
char D_004A1CE8[] = "ic_0_1";
char D_004A1CF0[] = "ic_0_2";
char D_004A1CF8[] = "ic_0_3";
char D_004A1D00[] = "ic_0_4";
char D_004A1D08[] = "ic_0_5";
char D_004A1D10[] = "ic_0_6";
char D_004A1D18[] = "ic_0_7";
char D_004A1D20[] = "ic_1_0";
char D_004A1D28[] = "ic_1_1";
char D_004A1D30[] = "ic_1_2";
char D_004A1D38[] = "ic_1_3";
char D_004A1D40[] = "ic_1_4";
char D_004A1D48[] = "ic_1_5";
char D_004A1D50[] = "ic_1_6";
char D_004A1D58[] = "ic_1_7";
char D_004A1D60[] = "ic_2_0";
char D_004A1D68[] = "ic_2_1";
char D_004A1D70[] = "ic_2_2";
char D_004A1D78[] = "ic_2_3";
char D_004A1D80[] = "ic_2_4";
char D_004A1D88[] = "ic_2_5";
char D_004A1D90[] = "ic_2_6";
char D_004A1D98[] = "ic_2_7";
char D_004A1DA0[] = "ic_3_0";
char D_004A1DA8[] = "ic_3_1";
char D_004A1DB0[] = "ic_3_2";
char D_004A1DB8[] = "ic_3_3";
char D_004A1DC0[] = "ic_3_4";
char D_004A1DC8[] = "ic_3_5";
char D_004A1DD0[] = "ic_3_6";
char D_004A1DD8[] = "ic_3_7";
char D_004A1DE0[] = "bg_0_0";
char D_004A1DE8[] = "bg_0_1";
char D_004A1DF0[] = "bg_0_2";
char D_004A1DF8[] = "bg_0_3";
char D_004A1E00[] = "bg_0_4";
char D_004A1E08[] = "bg_0_5";
char D_004A1E10[] = "bg_0_6";
char D_004A1E18[] = "bg_0_7";
char D_004A1E20[] = "bg_1_0";
char D_004A1E28[] = "bg_1_1";
char D_004A1E30[] = "bg_1_2";
char D_004A1E38[] = "bg_1_3";
char D_004A1E40[] = "bg_1_4";
char D_004A1E48[] = "bg_1_5";
char D_004A1E50[] = "bg_1_6";
char D_004A1E58[] = "bg_1_7";
char D_004A1E60[] = "bg_2_0";
char D_004A1E68[] = "bg_2_1";
char D_004A1E70[] = "bg_2_2";
char D_004A1E78[] = "bg_2_3";
char D_004A1E80[] = "bg_2_4";
char D_004A1E88[] = "bg_2_5";
char D_004A1E90[] = "bg_2_6";
char D_004A1E98[] = "bg_2_7";
char D_004A1EA0[] = "bg_3_0";
char D_004A1EA8[] = "bg_3_1";
char D_004A1EB0[] = "bg_3_2";
char D_004A1EB8[] = "bg_3_3";
char D_004A1EC0[] = "bg_3_4";
char D_004A1EC8[] = "bg_3_5";
char D_004A1ED0[] = "bg_3_6";
char D_004A1ED8[] = "bg_3_7";
#endif

INCLUDE_ASM("fe/fefullkeyboard", __14cKeyboardPopupP9cUIEngineP8cUIStatebUc);
#ifdef SKIP_ASM

cKeyboardPopup::cKeyboardPopup(cUIEngine* pEngine, cUIState* pParentState, bool Password, unsigned char CtrlBits)
    : cUIState(pEngine, pParentState)
{
    mCtrlBits = CtrlBits;
    mbSetInputText = false;
    mbTransistionDone = false;
    mbPopOnEnd = true;
    miMaxCharacters = 63;
    miMinCharacters = 0;
    mbShiftOn = false;
    mbCapsOn = true;
    mszEditString[0] = 0;
    miCursorPos = 0;
    miViewableStartIndex = 0;
    miViewableEndIndex = 0;
    miCurrentKey = eKeyboard_Q;
    mbClearOnFirst = false;
    mbDisableForFirst = false;
    mbPassword = Password;
    mszStatic.release();
    mpustrStatic = 0;
    muiStatic = 0;
    meSkipState = eKeyStateType_Both;
    meLastDirection = eMovementDirection_Up;
    miLastKey = eKeyboard_A;
    meType = 1;
    mbReferEventsToParent = false;
    mpBackCompact = 0;
    mpBackRegular = 0;
    mpBackExpand = 0;
    if (gpUsbKeyboard) {
        mbCapsOn = (gpUsbKeyboard->mKeyboards[0].Flags >> 1) & 1;
    }
    fillSelectableKeys();
    mbCallParentsUpdate = false;
    mbAcceptText = false;
}
#endif

INCLUDE_ASM("fe/fefullkeyboard", _$_14cKeyboardPopup);
#ifdef SKIP_ASM
cKeyboardPopup::~cKeyboardPopup()
{
    if (mpustrStatic) {
        delete[] mpustrStatic;
        mpustrStatic = 0;
    }
}
#endif

INCLUDE_ASM("fe/fefullkeyboard", onCreateScreen__14cKeyboardPopup);
#ifdef SKIP_ASM
void cKeyboardPopup::onCreateScreen()
{
    mpScreen = getEngine()->addScreenByHashName(this, GetHashValue32("Fullkeyboard"), 0);
    if (mpScreen) {
        mpScreen->playFrame(0, cUIThread::kTHREAD_PRIMARY);
    }
}
#endif

INCLUDE_ASM("fe/fefullkeyboard", onUpdate__14cKeyboardPopup);
#ifdef SKIP_ASM
// Closes the popup when the network overlay has timed out during a game.
void cKeyboardPopup::onUpdate()
{
    cUIState::onUpdate();
    if (cGameComm::mGameComm && cGameComm::mGameComm->isOverlayTimeout() && SSXApp->getGame()) {
        getEngine()->getStateStack()->pop(1);
    }
    if (mbCallParentsUpdate && mpParentState) {
        mpParentState->onUpdate();
    }
}
#endif

INCLUDE_ASM("fe/fefullkeyboard", onWidgetEvent__14cKeyboardPopupP8cUIThingUi);
#ifdef SKIP_ASM
void cKeyboardPopup::onWidgetEvent(cUIThing* pWidget, unsigned int Event)
{
    switch (Event) {
    case cUIState::kONNEXT:
    case cUIState::kONPREV:
        mpEngine->mStateStack.pop(1);
        break;
    }
}
#endif

INCLUDE_ASM("fe/fefullkeyboard", onWidgetCreate__14cKeyboardPopupP8cUIThing);
#ifdef SKIP_ASM
// The help only shows when gFEPath is 1 and no game is running; the three backgrounds are kept.
void cKeyboardPopup::onWidgetCreate(cUIThing* pWidget)
{
    if (pWidget->getHashName() == GetHashValue32("HelpGroup")) {
        pWidget->setVisible(false);
        bool showHelp = gFEPath == 1;
        if (showHelp) {
            pWidget->setVisible(true);
        }
        if (SSXApp->InGame()) {
            pWidget->setVisible(false);
        }
    } else if (pWidget->getHashName() == GetHashValue32("back_com")) {
        mpBackCompact = static_cast<cUIVector*>(pWidget);
    } else if (pWidget->getHashName() == GetHashValue32("back_exp")) {
        mpBackExpand = static_cast<cUIVector*>(pWidget);
    } else if (pWidget->getHashName() == GetHashValue32("back_reg")) {
        mpBackRegular = static_cast<cUIVector*>(pWidget);
    }
}
#endif

INCLUDE_ASM("fe/fefullkeyboard", handleEvent__14cKeyboardPopupiPv);
#ifdef SKIP_ASM
// Hands the event to the parent state when the keyboard refers its events to it.
int cKeyboardPopup::handleEvent(int msg, void* pParam)
{
    if (mbReferEventsToParent) {
        if (mpParentState != 0) {
            return mpParentState->handleEvent(msg, pParam);
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("fe/fefullkeyboard", setInputText__14cKeyboardPopupPCc);
#ifdef SKIP_ASM
// Fills the edit field, leaving the cursor at the end with the whole text in view.
void cKeyboardPopup::setInputText(const char* szText)
{
    mbSetInputText = true;
    strcpy(mszEditString, szText);
    miCursorPos = strlen(mszEditString);
    miViewableStartIndex = 0;
    miViewableEndIndex = strlen(mszEditString);
    if (mbDisableForFirst) {
        bool hasText = false;
        if (strlen(mszEditString)) {
            hasText = true;
        }
        setIncludeKey(eKeyboard_SPACE, hasText, eKeyStateType_Both);
    }
    if (static_cast<int>(strlen(mszEditString)) < miMinCharacters) {
        setIncludeKey(eKeyboard_ENTER, false, eKeyStateType_Both);
    } else {
        setIncludeKey(eKeyboard_ENTER, true, eKeyStateType_Both);
    }
    redrawScreen();
    if (mbTransistionDone) {
        updateEdit(false);
    }
}
#endif

INCLUDE_ASM("fe/fefullkeyboard", kbMoveLeft__14cKeyboardPopupb);
#ifdef SKIP_ASM
// Moves to the key on the left, wrapping within the row and skipping keys that can't be selected. Pressing
// left straight after the opposite move goes back to the key it came from.
void cKeyboardPopup::kbMoveLeft(bool bControllerInput)
{
    bool upper = (mbCapsOn != false) ^ (mbShiftOn != false);
    if (miCurrentKey >= eKeyboard_1 && miCurrentKey <= eKeyboard_EQUALS) {
        upper = !mbShiftOn;
    }

    int lastKey = miLastKey;
    int lastDirection = meLastDirection;
    if (bControllerInput) {
        miLastKey = miCurrentKey;
        meLastDirection = eMovementDirection_Left;
        if (lastDirection == 3) {
            miCurrentKey = lastKey;
            return;
        }
    }

    if (miCurrentKey == eKeyboard_ESC || miCurrentKey == eKeyboard_TILDA || miCurrentKey == eKeyboard_TAB
        || miCurrentKey == eKeyboard_CAPS || miCurrentKey == eKeyboard_LSHIFT
        || miCurrentKey == eKeyboard_CLEAR) {
        miCurrentKey += 13;
    } else {
        miCurrentKey--;
    }
    while (m_KeyValues[miCurrentKey] == '*') {
        miCurrentKey--;
    }

    bool otherState;
    if (allowSelection(miCurrentKey, &otherState)) {
        meSkipState = eKeyStateType_Both;
    } else {
        kbMoveLeft(false);
        if (otherState) {
            meSkipState = upper ? eKeyStateType_Reg : eKeyStateType_Alt;
        }
    }
}
#endif

INCLUDE_ASM("fe/fefullkeyboard", kbMoveRight__14cKeyboardPopupb);
#ifdef SKIP_ASM
// kbMoveLeft to the right. Going back to the key a left move came from also needs the skip state to allow it.
void cKeyboardPopup::kbMoveRight(bool bControllerInput)
{
    bool upper = (mbCapsOn != false) ^ (mbShiftOn != false);
    if (miCurrentKey >= eKeyboard_1 && miCurrentKey <= eKeyboard_EQUALS) {
        upper = !mbShiftOn;
    }

    int lastKey = miLastKey;
    int lastDirection = meLastDirection;
    if (bControllerInput) {
        miLastKey = miCurrentKey;
        meLastDirection = eMovementDirection_Right;
        // Both sides of the upper test check for eKeyStateType_Reg, as retail does.
        if (lastDirection == 2
            && (meSkipState == eKeyStateType_Both || (upper && meSkipState == eKeyStateType_Reg)
                || (!upper && meSkipState == eKeyStateType_Reg))
            && allowSelection(lastKey, 0)) {
            miCurrentKey = lastKey;
            return;
        }
    }

    if (miCurrentKey == eKeyboard_Q10 || miCurrentKey == eKeyboard_BACKSPACE || miCurrentKey == eKeyboard_BACKSLASH
        || miCurrentKey == eKeyboard_ENTER || miCurrentKey == eKeyboard_UARROW
        || miCurrentKey == eKeyboard_RARROW) {
        miCurrentKey -= 13;
    } else {
        miCurrentKey++;
    }
    while (m_KeyValues[miCurrentKey] == '*') {
        miCurrentKey++;
    }

    bool otherState;
    if (allowSelection(miCurrentKey, &otherState)) {
        meSkipState = eKeyStateType_Both;
    } else {
        kbMoveRight(false);
        if (otherState) {
            meSkipState = upper ? eKeyStateType_Reg : eKeyStateType_Alt;
        }
    }
}
#endif

INCLUDE_ASM("fe/fefullkeyboard", kbMoveUp__14cKeyboardPopupb);
#ifdef SKIP_ASM
// kbMoveLeft upwards: the rows at the bottom and the number row have their own moves.
void cKeyboardPopup::kbMoveUp(bool bControllerInput)
{
    bool upper;
    int caps = mbCapsOn != false;
    if (mbShiftOn) {
        upper = caps ^ 1;
    } else {
        upper = caps != 0;
    }
    if (miCurrentKey >= eKeyboard_1 && miCurrentKey <= eKeyboard_EQUALS) {
        upper = !mbShiftOn;
    }

    int lastKey = miLastKey;
    int lastDirection = meLastDirection;
    if (bControllerInput) {
        miLastKey = miCurrentKey;
        meLastDirection = eMovementDirection_Up;
        // Both sides of the upper test check for eKeyStateType_Reg, as retail does.
        if (lastDirection == 1
            && (meSkipState == eKeyStateType_Both || (upper && meSkipState == eKeyStateType_Reg)
                || (!upper && meSkipState == eKeyStateType_Reg))
            && allowSelection(lastKey, 0)) {
            miCurrentKey = lastKey;
            return;
        }
    }

    if (miCurrentKey >= eKeyboard_CLEAR && miCurrentKey <= eKeyboard_RARROW) {
        if (handleMovementUpFromLast(upper)) {
            return;
        }
    } else if (miCurrentKey >= eKeyboard_TILDA && miCurrentKey <= eKeyboard_BACKSPACE) {
        if (handleMovementUpFromNumberRow(upper)) {
            return;
        }
    } else if (miCurrentKey >= eKeyboard_ESC && miCurrentKey <= eKeyboard_Q10) {
        if (handleMovementUpFromQuickKeyRow(upper)) {
            return;
        }
    }

    if (miCurrentKey >= eKeyboard_ESC && miCurrentKey <= eKeyboard_Q10) {
        miCurrentKey += 70;
    } else {
        miCurrentKey -= 14;
    }
    while (m_KeyValues[miCurrentKey] == '*') {
        miCurrentKey--;
    }

    bool otherState;
    if (allowSelection(miCurrentKey, &otherState)) {
        meSkipState = eKeyStateType_Both;
    } else {
        kbMoveUp(false);
        if (otherState) {
            meSkipState = upper ? eKeyStateType_Reg : eKeyStateType_Alt;
        }
    }
}
#endif

INCLUDE_ASM("fe/fefullkeyboard", kbMoveDown__14cKeyboardPopupb);
#ifdef SKIP_ASM
// kbMoveLeft downwards. The quick key row and the two bottom rows have their own rules.
void cKeyboardPopup::kbMoveDown(bool bControllerInput)
{
    bool upper = (mbCapsOn != false) ^ (mbShiftOn != false);
    if (miCurrentKey >= eKeyboard_1 && miCurrentKey <= eKeyboard_EQUALS) {
        upper = !mbShiftOn;
    }

    int lastKey = miLastKey;
    int lastDirection = meLastDirection;
    if (bControllerInput) {
        miLastKey = miCurrentKey;
        meLastDirection = eMovementDirection_Down;
        if (lastDirection == 0
            && (meSkipState == eKeyStateType_Both || (upper && meSkipState == eKeyStateType_Reg)
                || (!upper && meSkipState == eKeyStateType_Reg))
            && allowSelection(lastKey, 0)) {
            miCurrentKey = lastKey;
            return;
        }
    }

    if (miCurrentKey >= eKeyboard_LSHIFT && miCurrentKey <= eKeyboard_UARROW) {
        if (handleMovementDownToLast(upper)) {
            return;
        }
    } else if (miCurrentKey >= eKeyboard_CLEAR && miCurrentKey <= eKeyboard_RARROW) {
        if (handleMovementDownFromLast(upper)) {
            return;
        }
    } else if (miCurrentKey >= eKeyboard_ESC && miCurrentKey <= eKeyboard_Q10) {
        if (handleMovementDownFromQuickKeyRow(upper)) {
            return;
        }
    }

    if (miCurrentKey >= eKeyboard_CLEAR && miCurrentKey <= eKeyboard_RARROW) {
        miCurrentKey -= eKeyboard_CLEAR;
    } else {
        miCurrentKey += 14;
    }
    while (m_KeyValues[miCurrentKey] == '*') {
        miCurrentKey++;
    }

    bool otherState;
    if (allowSelection(miCurrentKey, &otherState)) {
        meSkipState = eKeyStateType_Both;
    } else {
        kbMoveDown(false);
        if (otherState) {
            meSkipState = upper ? eKeyStateType_Reg : eKeyStateType_Alt;
        }
    }
}
#endif

INCLUDE_ASM("fe/fefullkeyboard", handleMovementUpFromQuickKeyRow__14cKeyboardPopupb);
#ifdef SKIP_ASM
// Up from a quick key goes to one of the bottom row's wide keys.
bool cKeyboardPopup::handleMovementUpFromQuickKeyRow(bool bUseReg)
{
    bool bCheckOther;
    if (miCurrentKey >= eKeyboard_Q2 && miCurrentKey <= eKeyboard_Q5) {
        if (allowSelection(eKeyboard_SPACE, &bCheckOther)) {
            miCurrentKey = eKeyboard_SPACE;
        } else {
            if (bCheckOther) {
                meSkipState = bUseReg ? eKeyStateType_Reg : eKeyStateType_Alt;
            }
            skipRowToBottom(-1);
        }
        return true;
    }
    if (miCurrentKey >= eKeyboard_Q6 && miCurrentKey <= eKeyboard_Q7) {
        if (allowSelection(eKeyboard_LARROW, &bCheckOther)) {
            miCurrentKey = eKeyboard_LARROW;
        } else {
            if (bCheckOther) {
                meSkipState = bUseReg ? eKeyStateType_Reg : eKeyStateType_Alt;
            }
            skipRowToBottom(-1);
        }
        return true;
    }
    if (miCurrentKey >= eKeyboard_Q8 && miCurrentKey <= eKeyboard_Q9) {
        if (allowSelection(eKeyboard_DARROW, &bCheckOther)) {
            miCurrentKey = eKeyboard_DARROW;
        } else {
            if (bCheckOther) {
                meSkipState = bUseReg ? eKeyStateType_Reg : eKeyStateType_Alt;
            }
            skipRowToBottom(-1);
        }
        return true;
    }
    return false;
}
#endif

INCLUDE_ASM("fe/fefullkeyboard", handleMovementDownFromQuickKeyRow__14cKeyboardPopupb);
#ifdef SKIP_ASM
// Down from a quick key goes to a fixed key on the number row.
bool cKeyboardPopup::handleMovementDownFromQuickKeyRow(bool bUseReg)
{
    bool bCheckOther;
    if (miCurrentKey == eKeyboard_Q1) {
        if (allowSelection(eKeyboard_2, &bCheckOther)) {
            miCurrentKey = eKeyboard_2;
        } else {
            if (bCheckOther) {
                meSkipState = bUseReg ? eKeyStateType_Reg : eKeyStateType_Alt;
            }
            moveDownRows();
        }
        return true;
    }
    if (miCurrentKey == eKeyboard_Q2) {
        if (allowSelection(eKeyboard_4, &bCheckOther)) {
            miCurrentKey = eKeyboard_4;
        } else {
            if (bCheckOther) {
                meSkipState = bUseReg ? eKeyStateType_Reg : eKeyStateType_Alt;
            }
            moveDownRows();
        }
        return true;
    }
    return false;
}
#endif

INCLUDE_ASM("fe/fefullkeyboard", handleMovementDownFromLast__14cKeyboardPopupb);
#ifdef SKIP_ASM
// Down from the bottom row wraps to the top.
bool cKeyboardPopup::handleMovementDownFromLast(bool bUseReg)
{
    if (miCurrentKey == eKeyboard_LARROW) {
        bool otherState;
        if (allowSelection(eKeyboard_ESC, &otherState)) {
            miCurrentKey = eKeyboard_Q6;
        } else if (allowSelection(eKeyboard_9, &otherState)) {
            miCurrentKey = eKeyboard_9;
        } else {
            if (otherState) {
                meSkipState = bUseReg ? eKeyStateType_Reg : eKeyStateType_Alt;
            }
            skipRowToTop();
        }
        return true;
    }
    if (miCurrentKey == eKeyboard_SPACE) {
        bool otherState;
        if (allowSelection(eKeyboard_5, &otherState)) {
            miCurrentKey = eKeyboard_5;
        } else {
            if (otherState) {
                meSkipState = bUseReg ? eKeyStateType_Reg : eKeyStateType_Alt;
            }
            skipRowToTop();
        }
        return true;
    }
    return false;
}
#endif

INCLUDE_ASM("fe/fefullkeyboard", handleMovementUpFromNumberRow__14cKeyboardPopupb);
#ifdef SKIP_ASM
// Up from the number row: to the quick keys when ESC can be selected, otherwise to the bottom row.
bool cKeyboardPopup::handleMovementUpFromNumberRow(bool bUseReg)
{
    bool otherState;
    bool escAllowed = allowSelection(eKeyboard_ESC, 0);
    if (escAllowed) {
        if (miCurrentKey >= eKeyboard_2 && miCurrentKey <= eKeyboard_3) {
            miCurrentKey = eKeyboard_Q1;
            return true;
        } else if (miCurrentKey == eKeyboard_4) {
            miCurrentKey = eKeyboard_Q2;
            return true;
        }
        return false;
    }
    if (miCurrentKey >= eKeyboard_1 && miCurrentKey <= eKeyboard_8) {
        if (allowSelection(eKeyboard_SPACE, &otherState)) {
            miCurrentKey = eKeyboard_SPACE;
        } else {
            if (otherState) {
                meSkipState = bUseReg ? eKeyStateType_Reg : eKeyStateType_Alt;
            }
            if (miCurrentKey == eKeyboard_6) {
                skipRowToBottom(eKeyboard_N);
            } else {
                skipRowToBottom(-1);
            }
        }
        return true;
    } else if (miCurrentKey == eKeyboard_9) {
        if (allowSelection(eKeyboard_LARROW, &otherState)) {
            miCurrentKey = eKeyboard_LARROW;
        } else {
            if (otherState) {
                meSkipState = bUseReg ? eKeyStateType_Reg : eKeyStateType_Alt;
            }
            skipRowToBottom(-1);
        }
        return true;
    } else if (miCurrentKey == eKeyboard_EQUALS) {
        if (allowSelection(eKeyboard_RARROW, &otherState)) {
            miCurrentKey = eKeyboard_RARROW;
        } else {
            if (otherState) {
                meSkipState = bUseReg ? eKeyStateType_Reg : eKeyStateType_Alt;
            }
            skipRowToBottom(-1);
        }
        return true;
    } else if (miCurrentKey >= eKeyboard_0 && miCurrentKey <= eKeyboard_MINUS) {
        if (allowSelection(eKeyboard_DARROW, &otherState)) {
            miCurrentKey = eKeyboard_DARROW;
        } else {
            if (otherState) {
                meSkipState = bUseReg ? eKeyStateType_Reg : eKeyStateType_Alt;
            }
            skipRowToBottom(-1);
        }
        return true;
    }
    return false;
}
#endif

INCLUDE_ASM("fe/fefullkeyboard", handleMovementUpFromLast__14cKeyboardPopupb);
#ifdef SKIP_ASM
bool cKeyboardPopup::handleMovementUpFromLast(bool bUseReg)
{
    bool bCheckOther;
    if (miCurrentKey == eKeyboard_LARROW) {
        if (allowSelection(eKeyboard_FORWARDSLASH, &bCheckOther)) {
            miCurrentKey = eKeyboard_FORWARDSLASH;
        } else {
            if (bCheckOther) {
                meSkipState = bUseReg ? eKeyStateType_Reg : eKeyStateType_Alt;
            }
            moveUpRows();
        }
        return true;
    }
    if (miCurrentKey == eKeyboard_DARROW) {
        if (allowSelection(eKeyboard_FORWARDSLASH, &bCheckOther)) {
            miCurrentKey = eKeyboard_FORWARDSLASH;
        } else {
            if (bCheckOther) {
                meSkipState = bUseReg ? eKeyStateType_Reg : eKeyStateType_Alt;
            }
            moveUpRows();
        }
        return true;
    }
    return false;
}
#endif

INCLUDE_ASM("fe/fefullkeyboard", handleMovementDownToLast__14cKeyboardPopupb);
#ifdef SKIP_ASM
// Down into the bottom row goes to the space bar or the left arrow.
bool cKeyboardPopup::handleMovementDownToLast(bool bUseReg)
{
    bool bCheckOther;
    if (miCurrentKey == eKeyboard_Z) {
        if (allowSelection(eKeyboard_SPACE, &bCheckOther)) {
            miCurrentKey = eKeyboard_SPACE;
        } else {
            if (bCheckOther) {
                meSkipState = bUseReg ? eKeyStateType_Reg : eKeyStateType_Alt;
            }
            skipRowToTop();
        }
        return true;
    }
    if (miCurrentKey >= eKeyboard_X && miCurrentKey <= eKeyboard_PERIOD) {
        if (allowSelection(eKeyboard_SPACE, &bCheckOther)) {
            miCurrentKey = eKeyboard_SPACE;
        } else {
            if (bCheckOther) {
                meSkipState = bUseReg ? eKeyStateType_Reg : eKeyStateType_Alt;
            }
            skipRowToTop();
        }
        return true;
    }
    if (miCurrentKey == eKeyboard_FORWARDSLASH) {
        if (allowSelection(eKeyboard_LARROW, &bCheckOther)) {
            miCurrentKey = eKeyboard_LARROW;
        } else {
            if (bCheckOther) {
                meSkipState = bUseReg ? eKeyStateType_Reg : eKeyStateType_Alt;
            }
            skipRowToTop();
        }
        return true;
    }
    return false;
}
#endif

INCLUDE_ASM("fe/fefullkeyboard", skipRowToTop__14cKeyboardPopup);
#ifdef SKIP_ASM
void cKeyboardPopup::skipRowToTop()
{
    int key = miCurrentKey - 56;
    while (!allowSelection(key, 0)) {
        key += 14;
    }
    miCurrentKey = key;
}
#endif

INCLUDE_ASM("fe/fefullkeyboard", skipRowToBottom__14cKeyboardPopupi);
#ifdef SKIP_ASM
// Goes to the given key, or (with -1) to the bottom row, moving up until a key can be selected.
void cKeyboardPopup::skipRowToBottom(int iStartingLook)
{
    int i;
    if (iStartingLook == -1) {
        i = miCurrentKey + 56;
    } else {
        i = iStartingLook;
    }
    while (!allowSelection(i, 0)) {
        i -= 14;
    }
    miCurrentKey = i;
}
#endif

INCLUDE_ASM("fe/fefullkeyboard", moveUpRows__14cKeyboardPopup);
#ifdef SKIP_ASM
void cKeyboardPopup::moveUpRows()
{
    int key = miCurrentKey - 14;
    while (!allowSelection(key, 0)) {
        key -= 14;
    }
    miCurrentKey = key;
}
#endif

INCLUDE_ASM("fe/fefullkeyboard", moveDownRows__14cKeyboardPopup);
#ifdef SKIP_ASM
void cKeyboardPopup::moveDownRows()
{
    int key = miCurrentKey + 14;
    while (!allowSelection(key, 0)) {
        key += 14;
    }
    miCurrentKey = key;
}
#endif

INCLUDE_RODATA("fe/fefullkeyboard", D_00466388);

INCLUDE_RODATA("fe/fefullkeyboard", D_00466398);

INCLUDE_RODATA("fe/fefullkeyboard", D_004663A8);

INCLUDE_RODATA("fe/fefullkeyboard", D_004663B8);

INCLUDE_RODATA("fe/fefullkeyboard", D_004663C8);

INCLUDE_ASM("fe/fefullkeyboard", pressKey__14cKeyboardPopupb);
#ifdef SKIP_ASM
// Applies the selected key to the text: typing, backspace, clear, cursor moves, caps and shift, enter and escape.
// The first key press after a preset text clears it, as if clear had been pressed. fromScan skips the key itself.
void cKeyboardPopup::pressKey(bool bScreenUpdateOnly)
{
    bool clearedFirst = false;
    bool changed;
    if (mbClearOnFirst) {
        int savedKey = miCurrentKey;
        if (savedKey != eKeyboard_ENTER && savedKey != eKeyboard_CLEAR) {
            mbClearOnFirst = false;
            miCurrentKey = eKeyboard_CLEAR;
            pressKey(false);
            clearedFirst = true;
            miCurrentKey = savedKey;
        }
    }
    changed = false;
    if (!bScreenUpdateOnly) {
        if (allowSelection(miCurrentKey, 0)) {
            switch (miCurrentKey) {
            case eKeyboard_BACKSPACE:
                if (miCursorPos != strlen(mszEditString)) {
                    if (miCursorPos != 0) {
                        if (miCursorPos > 0) {
                            miCursorPos--;
                        }
                        strcpy(&mszEditString[miCursorPos], &mszEditString[miCursorPos + 1]);
                        if (miViewableStartIndex == miCursorPos + 1) {
                            miViewableStartIndex = miCursorPos;
                            changed = true;
                        }
                        if (strlen(mszEditString) < miViewableEndIndex) {
                            miViewableEndIndex = strlen(mszEditString);
                        }
                    }
                } else if (miViewableStartIndex == miCursorPos) {
                    miViewableStartIndex = 0;
                } else {
                    if (miCursorPos > 0) {
                        miCursorPos--;
                    }
                    mszEditString[miCursorPos] = 0;
                    miViewableEndIndex = miCursorPos;
                }
                break;
            case eKeyboard_CAPS:
                mbCapsOn = !mbCapsOn;
                redrawScreen();
                break;
            case eKeyboard_LSHIFT:
                mbShiftOn = !mbShiftOn;
                redrawScreen();
                break;
            case eKeyboard_CLEAR:
                memset(mszEditString, 0, sizeof(mszEditString));
                mszEditString[0] = 0;
                miCursorPos = 0;
                miViewableEndIndex = 0;
                miViewableStartIndex = 0;
                break;
            case eKeyboard_LARROW:
                if (miCursorPos == miViewableStartIndex) {
                    if (miCursorPos != 0) {
                        miViewableStartIndex = miCursorPos - 1;
                    }
                    changed = true;
                }
                if (miCursorPos > 0) {
                    miCursorPos--;
                }
                break;
            case eKeyboard_RARROW:
                if (miCursorPos != strlen(mszEditString)) {
                    if (miCursorPos < miMaxCharacters - 1) {
                        miCursorPos++;
                    }
                    if (miViewableEndIndex == miCursorPos) {
                        miViewableEndIndex++;
                    }
                }
                break;
            case eKeyboard_ENTER:
                if (mbPopOnEnd) {
                    mpEngine->mStateStack.pop(1);
                }
                mbAcceptText = true;
                mpParentState->onWidgetEvent(0, cUIState::kONKEYBOARDEND);
                break;
            case eKeyboard_SPACE:
                if (allowSelection(eKeyboard_SPACE, 0)) {
                    AddCharacterEdit();
                }
                break;
            case eKeyboard_ESC:
                mpEngine->mStateStack.pop(1);
                mpParentState->onWidgetEvent(0, cUIState::kONKEYBOARDCANCEL);
                break;
            case eKeyboard_Q1:
            case eKeyboard_Q2:
            case eKeyboard_Q3:
            case eKeyboard_Q4:
            case eKeyboard_Q5:
            case eKeyboard_Q6:
            case eKeyboard_Q7:
            case eKeyboard_Q8:
            case eKeyboard_Q9:
            case eKeyboard_Q10:
                handleQuickKeyPress(miCurrentKey - 4);
                break;
            case eKeyboard_TAB:
            case eKeyboard_UARROW:
            case eKeyboard_DARROW:
                break;
            default:
                AddCharacterEdit();
                break;
            }
        }
    }
    if (miCurrentKey != eKeyboard_LSHIFT && mbShiftOn) {
        mbShiftOn = !mbShiftOn;
        redrawScreen();
    }
    updateEdit(changed);
    if (mbDisableForFirst) {
        setIncludeKey(eKeyboard_SPACE, strlen(mszEditString) != 0, eKeyStateType_Both);
    }
    if (static_cast<int>(strlen(mszEditString)) < miMinCharacters) {
        setIncludeKey(eKeyboard_ENTER, false, eKeyStateType_Both);
    } else {
        setIncludeKey(eKeyboard_ENTER, true, eKeyStateType_Both);
    }
    redrawScreen();
    if (clearedFirst) {
        char name[32];
        getObjName(eKeyboard_CLEAR, name, true);
        cUIThing* key = mpScreen->getObjectByHashName(GetHashValue32(name));
        if (key) {
            key->setColour(tARGB(0.3f, 0.0f, 0.0f, 0.0f));
        }
    }
}
#endif

INCLUDE_ASM("fe/fefullkeyboard", AddAsciiEdit__14cKeyboardPopupc);
#ifdef SKIP_ASM
// Writes a character at the cursor and moves on. Typing at the end of the string also terminates it there.
void cKeyboardPopup::AddAsciiEdit(char c)
{
    bool atEnd = miCursorPos == strlen(mszEditString);
    mszEditString[miCursorPos] = c;
    if (atEnd) {
        if (miCursorPos == miMaxCharacters - 1) {
            mszEditString[miCursorPos + 1] = 0;
            miViewableEndIndex = miCursorPos + 1;
        } else {
            cursorRight();
            mszEditString[miCursorPos] = 0;
            miViewableEndIndex++;
        }
    } else {
        cursorRight();
    }
}
#endif

INCLUDE_ASM("fe/fefullkeyboard", updateToAscii__14cKeyboardPopupc);
#ifdef SKIP_ASM
bool cKeyboardPopup::updateToAscii(char ch)
{
    if (ch == '`') {
        miCurrentKey = eKeyboard_TILDA;
        return true;
    }
    for (int i = 0; i < eKeyboard_Count; i++) {
        if (m_KeyValues[i] == ch || m_AltValues[i] == ch) {
            // '*' and the "@" key that has no other character are never selected.
            if (m_KeyValues[i] == '*' || (m_KeyValues[i] == '@' && m_AltValues[i] == '@')) {
                continue;
            }
            // The first usable key decides.
            if (allowSelection(i, 0)) {
                miCurrentKey = i;
                return true;
            }
            return false;
        }
    }
    return false;
}
#endif

INCLUDE_ASM("fe/fefullkeyboard", AddCharacterEdit__14cKeyboardPopup);
#ifdef SKIP_ASM
// Types the current key. Caps and shift cancel each other, except on the number row, which only shift moves
// to the symbols.
void cKeyboardPopup::AddCharacterEdit()
{
    bool bUseReg = (mbCapsOn != 0) ^ (mbShiftOn != 0);
    if (miCurrentKey >= eKeyboard_1 && miCurrentKey <= eKeyboard_EQUALS) {
        bUseReg = !mbShiftOn;
    }
    if (bUseReg) {
        AddAsciiEdit(m_KeyValues[miCurrentKey]);
    } else {
        AddAsciiEdit(m_AltValues[miCurrentKey]);
    }
}
#endif

INCLUDE_ASM("fe/fefullkeyboard", updateEdit__14cKeyboardPopupb);
#ifdef SKIP_ASM
// Redraws the entered text (as stars for a password) and the cursor.
void cKeyboardPopup::updateEdit(bool bDropFromRight)
{
    updateViewable(bDropFromRight);
    cUIText* text = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("EnterValue")));
    if (text) {
        if (mbPassword) {
            setPasswordText(mszViewableString);
            text->setAsciiString(mszPasswordString);
        } else {
            text->setAsciiString(mszViewableString);
        }
    }
    updateCursor();
}
#endif

INCLUDE_ASM("fe/fefullkeyboard", updateViewable__14cKeyboardPopupb);
#ifdef SKIP_ASM
// Picks the part of the string that fits the entry box, scrolling from the start (or, with flag, from the
// end), and shows the arrows for the text left out.
void cKeyboardPopup::updateViewable(bool bDropFromRight)
{
    if (strlen(mszEditString)) {
        cUIText* text = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("EnterValue")));
        int length = miViewableEndIndex - miViewableStartIndex;
        strncpy(mszViewableString, &mszEditString[miViewableStartIndex], length);
        mszViewableString[length] = 0;
        tRect rect;
        setScale(text);
        text->getFont()->textExtent(mszViewableString, &rect, false);

        float width = mvSizeEnter.Vector.X;
        if (miCursorPos == strlen(mszEditString)) {
            width -= mvSizeCursor.Vector.X;
            if (width < rect.W) {
                if (bDropFromRight) {
                    width += mvSizeCursor.Vector.X;
                }
            }
        }
        while (width < rect.W) {
            if (bDropFromRight) {
                miViewableEndIndex--;
            } else {
                miViewableStartIndex++;
            }
            length = miViewableEndIndex - miViewableStartIndex;
            strncpy(mszViewableString, &mszEditString[miViewableStartIndex], length);
            mszViewableString[length] = 0;
            setScale(text);
            text->getFont()->textExtent(mszViewableString, &rect, false);
        }
        while (rect.W < mvSizeEnter.Vector.X - mvSizeCursor.Vector.X) {
            if (miViewableEndIndex >= miMaxCharacters) {
                break;
            }
            miViewableEndIndex++;
            length = miViewableEndIndex - miViewableStartIndex;
            strncpy(mszViewableString, &mszEditString[miViewableStartIndex], length);
            mszViewableString[length] = 0;
            setScale(text);
            text->getFont()->textExtent(mszViewableString, &rect, false);
        }
    } else {
        mszViewableString[0] = 0;
    }
    cUIThing* arrow = mpScreen->getObjectByHashName(GetHashValue32("ExtendCursorLeft"));
    arrow->setVisible(miViewableStartIndex != 0);
    arrow = mpScreen->getObjectByHashName(GetHashValue32("ExtendCursorRight"));
    if (strlen(mszEditString)) {
        arrow->setVisible(miViewableEndIndex < strlen(mszEditString));
    } else {
        arrow->setVisible(false);
    }
}
#endif

INCLUDE_ASM("fe/fefullkeyboard", updateCursor__14cKeyboardPopup);
#ifdef SKIP_ASM
// Sizes the cursor to the character under it and puts it after the text in front of it.
void cKeyboardPopup::updateCursor()
{
    cUIText* text = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("EnterValue")));
    cUIThing* enter = mpScreen->getObjectByHashName(GetHashValue32("EnterValue"));
    if (enter) {
        enter->getSize(mvSizeEnter);
        enter->getPosition(mvPosEnter);
    }
    mvPosCursor.Vector.Y = mvSizeEnter.Vector.Y + mvPosEnter.Vector.Y - mvSizeCursor.Vector.Y - 2.0f;

    t3Vector size = mvSizeCursor;
    tRect rect;
    if (mszEditString[miCursorPos]) {
        char character[2];
        character[1] = 0;
        if (mbPassword) {
            character[0] = '*';
        } else {
            character[0] = mszEditString[miCursorPos];
        }
        setScale(text);
        text->getFont()->textExtent(character, &rect, character[0] == ' ');
        size.Vector.X = rect.W;
    }
    cUIThing* cursor = mpScreen->getObjectByHashName(GetHashValue32("CharacterCursor"));
    cursor->setSize(size);

    char beforeCursor[64];
    if (mbPassword) {
        setPasswordText(mszViewableString);
        strncpy(beforeCursor, mszPasswordString, miCursorPos - miViewableStartIndex);
    } else {
        strncpy(beforeCursor, mszViewableString, miCursorPos - miViewableStartIndex);
    }
    beforeCursor[miCursorPos - miViewableStartIndex] = 0;
    setScale(text);
    text->getFont()->textExtent(beforeCursor, &rect, true);
    t3Vector position = mvPosCursor;
    position.Vector.X = rect.W + mvPosEnter.Vector.X;
    cursor->setPosition(position);
}
#endif

INCLUDE_ASM("fe/fefullkeyboard", setPasswordText__14cKeyboardPopupPc);
#ifdef SKIP_ASM
// Shows a password as one '*' per character.
void cKeyboardPopup::setPasswordText(char* szText)
{
    int length = strlen(szText);
    for (int i = 0; i < length; i++) {
        mszPasswordString[i] = '*';
    }
    mszPasswordString[length] = 0;
}
#endif

INCLUDE_ASM("fe/fefullkeyboard", setStatic__14cKeyboardPopupPCc);
#ifdef SKIP_ASM
// Shows a string above the keyboard; before the screen exists, a copy is kept for later.
void cKeyboardPopup::setStatic(const char* szStatic)
{
    if (!mpScreen) {
        mszStatic = szStatic;
        return;
    }
    cUIText* text = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("StaticValue")));
    if (text) {
        text->setAsciiString(szStatic);
    }
}
#endif

INCLUDE_ASM("fe/fefullkeyboard", setStatic__14cKeyboardPopupPCUs);
#ifdef SKIP_ASM
// Shows a string above the keyboard; before the screen exists, a copy is kept for later.
void cKeyboardPopup::setStatic(const unsigned short* ustrStatic)
{
    if (!mpScreen) {
        if (mpustrStatic) {
            delete[] mpustrStatic;
            mpustrStatic = 0;
        }
        mpustrStatic = new ("cKeyboardPopup_setStatic", 0x100, 0) unsigned short[USTR_length(ustrStatic) + 1];
        USTR_copy(mpustrStatic, ustrStatic);
        return;
    }
    cUIText* text = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("StaticValue")));
    if (text) {
        text->setUnicodeString(ustrStatic);
    }
}
#endif

INCLUDE_ASM("fe/fefullkeyboard", setStatic__14cKeyboardPopupUi);
#ifdef SKIP_ASM
// Shows a string above the keyboard; before the screen exists, the ID is kept for later.
void cKeyboardPopup::setStatic(unsigned int iStatic)
{
    if (!mpScreen) {
        muiStatic = iStatic;
        return;
    }
    cUIText* text = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("StaticValue")));
    if (text) {
        text->setUnicodeStringByID(iStatic);
    }
}
#endif

INCLUDE_ASM("fe/fefullkeyboard", setMaxCharacters__14cKeyboardPopupi);
#ifdef SKIP_ASM
void cKeyboardPopup::setMaxCharacters(int iMaxCharacters)
{
    if (iMaxCharacters < 0) {
        miMaxCharacters = 0;
    } else if (iMaxCharacters >= 64) {
        miMaxCharacters = 63;
    } else {
        miMaxCharacters = iMaxCharacters;
    }
}
#endif

INCLUDE_ASM("fe/fefullkeyboard", setMinCharacters__14cKeyboardPopupi);
#ifdef SKIP_ASM
void cKeyboardPopup::setMinCharacters(int iMinCharacters)
{
    if (iMinCharacters < 0) {
        miMinCharacters = 0;
    } else if (iMinCharacters >= 64) {
        miMinCharacters = 63;
    } else {
        miMinCharacters = iMinCharacters;
    }
}
#endif

INCLUDE_RODATA("fe/fefullkeyboard", D_00466530);

INCLUDE_RODATA("fe/fefullkeyboard", D_00466540);

INCLUDE_RODATA("fe/fefullkeyboard", D_00466558);

INCLUDE_RODATA("fe/fefullkeyboard", D_00466570);

INCLUDE_RODATA("fe/fefullkeyboard", D_00466580);

INCLUDE_RODATA("fe/fefullkeyboard", D_00466590);

INCLUDE_ASM("fe/fefullkeyboard", getObjName__14cKeyboardPopupiPcb);
#ifdef SKIP_ASM
bool cKeyboardPopup::getObjName(int iCursorPos, char* objName, bool bCursor)
{
    char number[16];
    char character[2];
    if (bCursor) {
        strcpy(objName, "cursor_");
    } else {
        strcpy(objName, "keyboard_");
    }
    switch (iCursorPos) {
    case eKeyboard_BACKSPACE:
        strcat(objName, "back");
        break;
    case eKeyboard_CAPS:
        strcat(objName, "caps");
        break;
    case eKeyboard_LSHIFT:
        strcat(objName, "Lshift");
        break;
    case eKeyboard_CLEAR:
        strcat(objName, "clear");
        break;
    case eKeyboard_LARROW:
        strcat(objName, "arrLeft");
        break;
    case eKeyboard_RARROW:
        strcat(objName, "arrRight");
        break;
    case eKeyboard_TAB:
        strcat(objName, "tab");
        break;
    case eKeyboard_ENTER:
        strcat(objName, "enter");
        break;
    case eKeyboard_UARROW:
        strcat(objName, "arrUp");
        break;
    case eKeyboard_DARROW:
        strcat(objName, "arrDown");
        break;
    case eKeyboard_SPACE:
        strcat(objName, "space");
        break;
    case eKeyboard_ESC:
        strcat(objName, "ESC");
        break;
    case eKeyboard_Q1:
    case eKeyboard_Q2:
    case eKeyboard_Q3:
    case eKeyboard_Q4:
    case eKeyboard_Q5:
    case eKeyboard_Q6:
    case eKeyboard_Q7:
    case eKeyboard_Q8:
    case eKeyboard_Q9:
    case eKeyboard_Q10:
        sprintf(number, "Q%d", iCursorPos - 3);
        strcat(objName, number);
        break;
    default:
        if (m_KeyValues[iCursorPos] == '*') {
            return false;
        }
        character[0] = m_KeyValues[iCursorPos];
        character[1] = 0;
        strcat(objName, character);
        break;
    }
    return true;
}
#endif

INCLUDE_ASM("fe/fefullkeyboard", onGainFocus__14cKeyboardPopupP8cUIState);
#ifdef SKIP_ASM
void cKeyboardPopup::onGainFocus(cUIState* pPrevState)
{
    // Keep the cursor on the last character of a full string.
    if (miCursorPos == miMaxCharacters) {
        miCursorPos--;
    }
    updateCursor();
    cUIState::onGainFocus(pPrevState);
}
#endif

INCLUDE_ASM("fe/fefullkeyboard", onGainTransition__14cKeyboardPopupb);
#ifdef SKIP_ASM
// Resets the typing state, picks the compact/regular/expanded layout of the keyboard, measures the cursor and
// the input box from the screen, and shows the text that was waiting for the screen.
bool cKeyboardPopup::onGainTransition(bool bFirstTime)
{
    if (bFirstTime) {
        char frameName[16];
        mbTransistionDone = true;
        mbCapsOn = true;
        if (gpUsbKeyboard) {
            mbCapsOn = (gpUsbKeyboard->mKeyboards[0].Flags >> 1) & 1;
        }
        mbShiftOn = false;
        if (!mbSetInputText) {
            mszEditString[0] = 0;
        }
        miViewableStartIndex = 0;
        miViewableEndIndex = 0;
        miCursorPos = 0;
        bool compact = false;
        bool regular = false;
        bool expanded = false;
        redrawScreen();
        switch (meType) {
        case 0:
            regular = true;
            sprintf(frameName, "regular");
            break;
        case 2:
            expanded = true;
            sprintf(frameName, "expanded");
            break;
        case 1:
        default:
            compact = true;
            sprintf(frameName, "compact");
            break;
        }
        if (mpBackCompact) {
            mpBackCompact->setVisible(compact);
        }
        if (mpBackExpand) {
            mpBackExpand->setVisible(expanded);
        }
        if (mpBackRegular) {
            mpBackRegular->setVisible(regular);
        }
        int frame = mpScreen->getFrameByLabel(GetHashValue32(frameName));
        if (frame != 0xFFFF) {
            mpScreen->playFrame(frame, cUIThread::kTHREAD_NORMAL);
        }
        cUIThing* cursor = mpScreen->getObjectByHashName(GetHashValue32("CharacterCursor"));
        if (cursor) {
            cursor->getSize(mvSizeCursor);
            mvPosCursor = cursor->mPosition;
        }
        cUIThing* enter = mpScreen->getObjectByHashName(GetHashValue32("EnterValue"));
        if (enter) {
            enter->getSize(mvSizeEnter);
            mvPosEnter = enter->mPosition;
            mvPosCursor.Vector.Y = mvSizeEnter.Vector.Y + mvPosEnter.Vector.Y;
        }
        cUIThing* nameBar = mpScreen->getObjectByHashName(GetHashValue32("Name bar"));
        if (nameBar) {
            t3Vector offset = nameBar->mPosition;
            mvPosEnter.Vector.X += offset.Vector.X;
            mvPosEnter.Vector.Y += offset.Vector.Y;
            mvPosEnter.Vector.Z += offset.Vector.Z;
        }
        cUIThing* extendLeft = mpScreen->getObjectByHashName(GetHashValue32("ExtendCursorLeft"));
        if (extendLeft) {
            extendLeft->setVisible(false);
        }
        cUIThing* extendRight = mpScreen->getObjectByHashName(GetHashValue32("ExtendCursorRight"));
        if (extendRight) {
            extendRight->setVisible(false);
        }
        if (mbSetInputText) {
            setInputText(mszEditString);
        }
        if (muiStatic) {
            setStatic(muiStatic);
            muiStatic = 0;
        } else if (mpustrStatic) {
            setStatic(mpustrStatic);
            delete[] mpustrStatic;
            mpustrStatic = 0;
        } else if (mszStatic.length()) {
            setStatic(static_cast<const char*>(mszStatic));
            mszStatic.release();
        } else {
            setStatic("");
        }
        updateCursor();
    }
    return true;
}
#endif

INCLUDE_ASM("fe/fefullkeyboard", redrawScreen__14cKeyboardPopup);
#ifdef SKIP_ASM
// Key text and background colours (the text ones are declared again with SetNameForKey).
extern tARGB gtStaticColor;
extern tARGB gtNotStatic;
extern tARGB gtSelectedKey;
extern tARGB gtNonSelectedKey;

// Relabels every key for the shift and caps state and highlights the current one.
void cKeyboardPopup::redrawScreen()
{
    if (!mpScreen) {
        return;
    }
    char name[32];
    char character[2];
    character[1] = 0;
    for (int i = 0; i < eKeyboard_Count; i++) {
        if (!getObjName(i, name, false)) {
            continue;
        }
        cUIText* text = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32(name)));
        if (m_KeyValues[i] == '@' || m_KeyValues[i] == ' ') {
            SetNameForKey(text, i);
        } else {
            bool upper = (mbCapsOn != false) ^ (mbShiftOn != false);
            if (i >= eKeyboard_1 && i <= eKeyboard_EQUALS) {
                upper = !mbShiftOn;
            }
            checkAndFixConflict();
            if (upper) {
                character[0] = m_KeyValues[i];
            } else {
                character[0] = m_AltValues[i];
            }
            if (text) {
                text->setAsciiString(character);
                if (!allowSelection(i, 0)) {
                    text->setColour(gtStaticColor);
                } else {
                    text->setColour(gtNotStatic);
                }
            }
        }
        getObjName(i, name, true);
        cUIThing* background = mpScreen->getObjectByHashName(GetHashValue32(name));
        if (background) {
            if (meType == 1) {
                if (i < static_cast<unsigned int>(eKeyboard_TILDA)) {
                    background->setVisible(false);
                } else {
                    background->setVisible(true);
                }
            } else {
                background->setColour(gtNonSelectedKey);
                background->setVisible(true);
            }
        }
    }
    getObjName(miCurrentKey, name, true);
    cUIThing* current = mpScreen->getObjectByHashName(GetHashValue32(name));
    if (current) {
        current->setColour(gtSelectedKey);
    }
}
#endif

INCLUDE_RODATA("fe/fefullkeyboard", D_00466700);

INCLUDE_RODATA("fe/fefullkeyboard", D_00466710);

INCLUDE_RODATA("fe/fefullkeyboard", D_00466720);

INCLUDE_RODATA("fe/fefullkeyboard", D_00466740);

INCLUDE_RODATA("fe/fefullkeyboard", D_00466760);

INCLUDE_RODATA("fe/fefullkeyboard", D_00466778);

INCLUDE_RODATA("fe/fefullkeyboard", D_00466790);

INCLUDE_RODATA("fe/fefullkeyboard", D_004667A8);

INCLUDE_RODATA("fe/fefullkeyboard", D_004667C0);

INCLUDE_RODATA("fe/fefullkeyboard", D_004667D8);

INCLUDE_ASM("fe/fefullkeyboard", SetNameForKey__14cKeyboardPopupP7cUITexti);
#ifdef SKIP_ASM
// Greyed-out and normal key text colours.
extern tARGB gtStaticColor;
extern tARGB gtNotStatic;

// Labels a key's text widget: grey when it can't be picked, with the named keys and the digit row.
void cKeyboardPopup::SetNameForKey(cUIText* pText, int iValue)
{
    if (!pText) {
        return;
    }
    if (!allowSelection(iValue, 0)) {
        pText->setColour(gtStaticColor);
    } else {
        pText->setColour(gtNotStatic);
    }
    switch (iValue) {
    case eKeyboard_BACKSPACE:
        pText->setUnicodeStringByID(GetHashValue32("kT_POPUPKeyboardBackspace"));
        break;
    case eKeyboard_CAPS:
        pText->setUnicodeStringByID(GetHashValue32("kT_POPUPKeyboardCapsLock"));
        pText->setColour(gtNotStatic);
        break;
    case eKeyboard_LSHIFT:
        pText->setUnicodeStringByID(GetHashValue32("kT_POPUPKeyboardShift"));
        pText->setColour(gtNotStatic);
        break;
    case eKeyboard_CLEAR:
        pText->setUnicodeStringByID(GetHashValue32("kT_POPUPKeyboardClear"));
        break;
    case eKeyboard_TAB:
        pText->setUnicodeStringByID(GetHashValue32("kT_POPUPKeyboardTab"));
        break;
    case eKeyboard_ENTER:
        pText->setUnicodeStringByID(GetHashValue32("kT_POPUPKeyboardEnter"));
        break;
    case eKeyboard_SPACE:
        pText->setUnicodeStringByID(GetHashValue32("kT_POPUPKeyboardSpace"));
        break;
    case eKeyboard_ESC:
        if (meType == 1) {
            pText->setVisible(false);
        } else {
            pText->setVisible(true);
        }
        pText->setUnicodeStringByID(GetHashValue32("kT_POPUPKeyboardESC"));
        break;
    case eKeyboard_Q1:
    case eKeyboard_Q2:
    case eKeyboard_Q3:
    case eKeyboard_Q4:
    case eKeyboard_Q5:
    case eKeyboard_Q6:
    case eKeyboard_Q7:
    case eKeyboard_Q8:
    case eKeyboard_Q9:
    case eKeyboard_Q10: {
        if (meType == 1) {
            pText->setVisible(false);
        } else {
            pText->setVisible(true);
        }
        char name[16];
        sprintf(name, "Q%d", iValue - 3);
        pText->setAsciiString(name);
        break;
    }
    // The arrow keys keep their labels; listing the last one sizes the jump table as in retail.
    case eKeyboard_RARROW:
        break;
    }
}
#endif

INCLUDE_RODATA("fe/fefullkeyboard", D_00466940);

INCLUDE_RODATA("fe/fefullkeyboard", D_00466950);

INCLUDE_RODATA("fe/fefullkeyboard", D_00466968);

INCLUDE_RODATA("fe/fefullkeyboard", D_00466988);

INCLUDE_RODATA("fe/fefullkeyboard", D_004669A0);

INCLUDE_RODATA("fe/fefullkeyboard", D_004669B8);

INCLUDE_RODATA("fe/fefullkeyboard", D_004669D8);

INCLUDE_ASM("fe/fefullkeyboard", onInputBegin__14cKeyboardPopupP8cUIInput);
#ifdef SKIP_ASM
// Moves the cursor with the pad, presses the selected key with Select, opens the keyboard help with Option,
// cancels with Previous, flips caps and shift with the shoulder buttons, and types what a USB keyboard sends.
// The key under the cursor is dimmed while the input is handled and restored after.
bool cKeyboardPopup::onInputBegin(cUIInput* pInput)
{
    if (pInput->isMisc()) {
        return true;
    }
    char name[32];
    int play = 0;
    int sound = 1;
    getObjName(miCurrentKey, name, true);
    cUIThing* key = mpScreen->getObjectByHashName(GetHashValue32(name));
    if (key) {
        key->setColour(tARGB(0.3f, 0.0f, 0.0f, 0.0f));
    }
    if (pInput->isLeft()) {
        play = 1;
        kbMoveLeft(true);
    } else if (pInput->isRight()) {
        play = 1;
        kbMoveRight(true);
    } else if (pInput->isUp()) {
        play = 1;
        kbMoveUp(true);
    } else if (pInput->isDown()) {
        play = 1;
        kbMoveDown(true);
    } else if (pInput->isNext()) {
        play = 1;
        pressKey(false);
    } else if (pInput->isOption()) {
        bool showHelp = gFEPath == 1;
        if (showHelp) {
            if (!SSXApp->InGame()) {
                play = 1;
                cFEStateNetHelpPopup* help = new ("cFEStateNetHelpPopup", 0x100, 0) cFEStateNetHelpPopup(mpEngine, this);
                help->setNumHelpOptions(6);
                help->muiScreenName = GetHashValue32("kT_HELPKeyboard");
                help->setDescription(0, GetHashValue32("kT_HELPKeyboardMessage"));
                const char* navigate = "kT_HELPKeyboardNavigateKeyboard";
                help->setOption(0, GetHashValue32(navigate), cFEStateNetHelpPopup::eHelpObjectType_HArrows);
                help->setOption(1, GetHashValue32(navigate), cFEStateNetHelpPopup::eHelpObjectType_VArrows);
                help->setOption(2, GetHashValue32("kT_HELPKeyboardCapsLock"), cFEStateNetHelpPopup::eHelpObjectType_R1);
                help->setOption(3, GetHashValue32("kT_HELPKeyboardShift"), cFEStateNetHelpPopup::eHelpObjectType_L1);
                help->setOption(4, GetHashValue32("kT_HELPKeyboardSelectCharacter"),
                                cFEStateNetHelpPopup::eHelpObjectType_X);
                help->setOption(5, GetHashValue32("kT_HELPKeyboardCancel"), cFEStateNetHelpPopup::eHelpObjectType_Tri);
                mpEngine->mStateStack.pushPopup(help);
            }
            sound = 5;
        }
    } else if (pInput->isPrevious()) {
        play = 1;
        sound = 6;
        mpEngine->mStateStack.pop(1);
        mpParentState->onWidgetEvent(0, cUIState::kONKEYBOARDCANCEL);
    } else if (pInput->isRShift1()) {
        play = 1;
        mbCapsOn = !mbCapsOn;
        redrawScreen();
    } else if (pInput->isLShift1()) {
        play = 1;
        mbShiftOn = !mbShiftOn;
        redrawScreen();
    } else {
        int failed = 0;
        if (pInput->getKeyReady()) {
            int typed = 0;
            switch (pInput->getVKey()) {
            case 8:
                if (allowSelection(eKeyboard_BACKSPACE, 0)) {
                    miCurrentKey = eKeyboard_BACKSPACE;
                } else {
                    failed = 1;
                }
                break;
            case 13:
                miCurrentKey = eKeyboard_ENTER;
                break;
            case 16:
                if (allowSelection(eKeyboard_LSHIFT, 0)) {
                    miCurrentKey = eKeyboard_LSHIFT;
                } else {
                    failed = 1;
                }
                break;
            case 20:
                if (allowSelection(eKeyboard_CAPS, 0)) {
                    miCurrentKey = eKeyboard_CAPS;
                } else {
                    failed = 1;
                }
                break;
            case 27:
                if (allowSelection(eKeyboard_ESC, 0)) {
                    miCurrentKey = eKeyboard_ESC;
                } else {
                    failed = 1;
                }
                break;
            case 37:
                if (allowSelection(eKeyboard_LARROW, 0)) {
                    miCurrentKey = eKeyboard_LARROW;
                } else {
                    failed = 1;
                }
                break;
            case 39:
                if (allowSelection(eKeyboard_RARROW, 0)) {
                    miCurrentKey = eKeyboard_RARROW;
                } else {
                    failed = 1;
                }
                break;
            case 38:
                if (allowSelection(eKeyboard_UARROW, 0)) {
                    miCurrentKey = eKeyboard_UARROW;
                } else {
                    failed = 1;
                }
                break;
            case 40:
                if (allowSelection(eKeyboard_DARROW, 0)) {
                    miCurrentKey = eKeyboard_DARROW;
                } else {
                    failed = 1;
                }
                break;
            case 9:
                if (allowSelection(eKeyboard_TAB, 0)) {
                    miCurrentKey = eKeyboard_TAB;
                } else {
                    failed = 1;
                }
                break;
            case 112:
            case 113:
            case 114:
            case 115:
            case 116:
            case 117:
            case 118:
            case 119:
            case 120:
            case 121: {
                // F1 to F10 are the ten quick-message keys.
                int quickKey = pInput->getVKey() - 0x6C;
                if (allowSelection(quickKey, 0)) {
                    miCurrentKey = quickKey;
                } else {
                    failed = 1;
                }
                break;
            }
            default:
                if (pInput->getAsciiKey() >= 0x20) {
                    char ch = pInput->getAsciiKey();
                    failed = !updateToAscii(ch);
                    if (!failed) {
                        if (allowSelection(miCurrentKey, 0)) {
                            if (ch == 0x60) {
                                AddAsciiEdit('~');
                            } else {
                                AddAsciiEdit(ch);
                            }
                        } else {
                            failed = 1;
                        }
                    }
                }
                typed = 1;
                break;
            }
            if (!failed) {
                play = 1;
                pressKey(typed);
            }
        }
    }
    getObjName(miCurrentKey, name, true);
    key = mpScreen->getObjectByHashName(GetHashValue32(name));
    if (key) {
        key->setColour(tARGB(1.0f, 0.0f, 0.0f, 0.0f));
    }
    cUISoundInterface* snd = mpEngine->mpSound;
    if (!snd) {
        snd = &gUISoundNull;
    }
    if (play && snd) {
        snd->playSound(sound);
    }
    return true;
}
#endif

INCLUDE_ASM("fe/fefullkeyboard", fillSelectableKeys__14cKeyboardPopup);
#ifdef SKIP_ASM
// Allows every key except the unused ones, tab, backslash and the up and down arrows; space only once there
// is text, if it is disabled for the first character.
void cKeyboardPopup::fillSelectableKeys()
{
    for (int i = 0; i < eKeyboard_Count; i++) {
        if (m_KeyValues[i] == '*') {
            setIncludeKey(static_cast<eScreenFullKeyboard>(i), false, eKeyStateType_Both);
        } else if (i == eKeyboard_TAB || i == eKeyboard_UARROW || i == eKeyboard_DARROW
                   || i == eKeyboard_BACKSLASH) {
            setIncludeKey(static_cast<eScreenFullKeyboard>(i), false, eKeyStateType_Both);
        } else if (i == eKeyboard_SPACE) {
            if (strlen(mszEditString) && mbDisableForFirst) {
                setIncludeKey(eKeyboard_SPACE, true, eKeyStateType_Both);
            } else {
                setIncludeKey(static_cast<eScreenFullKeyboard>(i), false, eKeyStateType_Both);
            }
        } else {
            setIncludeKey(static_cast<eScreenFullKeyboard>(i), true, eKeyStateType_Both);
        }
    }
    setIncludeQuickKeyRow(false);
}
#endif

INCLUDE_ASM("fe/fefullkeyboard", setIncludeKey__14cKeyboardPopup19eScreenFullKeyboardb13eKeyStateType);
#ifdef SKIP_ASM
void cKeyboardPopup::setIncludeKey(eScreenFullKeyboard eCharacter, bool bIncludeKey, eKeyStateType eType)
{
    if (eType == eKeyStateType_Reg || eType == eKeyStateType_Both) {
        mbRegular[eCharacter] = bIncludeKey;
    }
    if (eType == eKeyStateType_Alt || eType == eKeyStateType_Both) {
        mbAlternate[eCharacter] = bIncludeKey;
    }
}
#endif

INCLUDE_ASM("fe/fefullkeyboard", setDisableShiftNumbers__14cKeyboardPopupb);
#ifdef SKIP_ASM
// Takes the number row out of the shifted layout, or puts it back.
void cKeyboardPopup::setDisableShiftNumbers(bool bDisable)
{
    for (int key = eKeyboard_1; key <= eKeyboard_0; key++) {
        setIncludeKey((eScreenFullKeyboard)key, !bDisable, eKeyStateType_Alt);
    }
}
#endif

INCLUDE_ASM("fe/fefullkeyboard", setIncludeQuickKeyRow__14cKeyboardPopupb);
#ifdef SKIP_ASM
// Puts the top row (ESC and Q1-Q10) into both layouts, or takes it out.
void cKeyboardPopup::setIncludeQuickKeyRow(bool bIncludeQuickKeyRow)
{
    for (int key = eKeyboard_ESC; key <= eKeyboard_Q10; key++) {
        setIncludeKey((eScreenFullKeyboard)key, bIncludeQuickKeyRow, eKeyStateType_Both);
    }
}
#endif

INCLUDE_ASM("fe/fefullkeyboard", setScale__14cKeyboardPopupP7cUIText);
#ifdef SKIP_ASM
// Scales the text's font by the text's own scale.
void cKeyboardPopup::setScale(cUIText* pText)
{
    t3Vector vScale;
    pText->getScale(vScale);
    pText->getFont()->setScale(vScale.Vector.X, vScale.Vector.Y);
}
#endif

INCLUDE_ASM("fe/fefullkeyboard", checkAndFixConflict__14cKeyboardPopup);
#ifdef SKIP_ASM
void cKeyboardPopup::checkAndFixConflict()
{
    if (!allowSelection(miCurrentKey, 0)) {
        kbMoveDown(false);
    }
}
#endif

INCLUDE_ASM("fe/fefullkeyboard", allowSelection__14cKeyboardPopupiPb);
#ifdef SKIP_ASM
// Caps lock and shift swap the two key sets; the number row only follows shift.
bool cKeyboardPopup::allowSelection(int iKey, bool* bOtherSet)
{
    bool bUseReg = mbCapsOn ^ mbShiftOn;
    if (iKey >= eKeyboard_1 && iKey <= eKeyboard_EQUALS) {
        bUseReg = !mbShiftOn;
    }
    if (bUseReg) {
        if (bOtherSet) {
            *bOtherSet = mbAlternate[iKey];
        }
        return mbRegular[iKey];
    }
    if (bOtherSet) {
        *bOtherSet = mbRegular[iKey];
    }
    return mbAlternate[iKey];
}
#endif

INCLUDE_ASM("fe/fefullkeyboard", handleQuickKeyPress__14cKeyboardPopupi);
#ifdef SKIP_ASM
void cKeyboardPopup::handleQuickKeyPress(int iKeyIndex)
{
    int room = miMaxCharacters - strlen(mszEditString);
    cBEOptionInterface* option = static_cast<cBEOptionInterface*>(cBE::getBE()->getInterface(kInt_Option));
    char buffer[64];
    char* message = option->getQuickKeyMessage(iKeyIndex);
    if (message == 0) {
        unsigned short* text =
            SSXApp->getFELocale()->getStringByHash(option->getDefaultQuickKeyMessageHashValue(iKeyIndex));
        if (text) {
            USTR_strcpyW(buffer, text);
        } else {
            buffer[0] = 0;
        }
    } else {
        strcpy(buffer, message);
    }
    buffer[room] = 0;
    strcat(mszEditString, buffer);
    int length = strlen(mszEditString);
    miCursorPos = length - 1;
    if (length - 1 < miMaxCharacters - 1) {
        miCursorPos = length;
    }
}
#endif

