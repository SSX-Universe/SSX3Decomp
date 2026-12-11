#include "common.h"
#include "fe/feinput.h"
#include "input/input.h"
#include "main/ssxapp.h"
#include "online/usbkeyboard.h"
#include "ui/uitext.h"
#include "ui/uistate.h"
#include "bx/hashname.h"
#include <string.h>

#ifndef SKIP_ASM
// This unit's .sdata string literals, for its functions linked from asm.
char D_004A1350[] = "arrLeft";
char D_004A1358[] = "spc";
char D_004A1360[] = "end";
char D_004A1368[] = "cursor_";
char D_004A1370[] = "<-";
char D_004A1378[] = "->";
char D_004A1380[] = "END";
char D_004A1388[] = "mypro1";
#endif

INCLUDE_ASM("fe/feinput", getState__C8cFEInputc);
#ifdef SKIP_ASM
// Keys 0-3 are the D-pad's directions, 4-7 the right stick's.
bool cFEInput::getState(char key) const
{
    eInputStates state = kIS_CruiseTurn;
    switch (key) {
    case 0:
        state = kIS_UIUp;
        break;
    case 1:
        state = kIS_UIDown;
        break;
    case 2:
        state = kIS_UILeft;
        break;
    case 3:
        state = kIS_UIRight;
        break;
    case 4:
        state = kIS_UIUp2;
        break;
    case 5:
        state = kIS_UIDown2;
        break;
    case 6:
        state = kIS_UILeft2;
        break;
    case 7:
        state = kIS_UIRight2;
        break;
    }
    return mpInput->getState(state);
}
#endif

INCLUDE_ASM("fe/feinput", isStart__C8cFEInput);
#ifdef SKIP_ASM
bool cFEInput::isStart() const
{
    return mpInput->getState(kIS_UIStart);
}
#endif

INCLUDE_ASM("fe/feinput", isSelect__C8cFEInput);
#ifdef SKIP_ASM
bool cFEInput::isSelect() const
{
    return mpInput->getState(kIS_UISelect);
}
#endif

INCLUDE_ASM("fe/feinput", isNext__C8cFEInput);
#ifdef SKIP_ASM
bool cFEInput::isNext() const
{
    return mpInput->getState(kIS_UINext);
}
#endif

INCLUDE_ASM("fe/feinput", isPrevious__C8cFEInput);
#ifdef SKIP_ASM
bool cFEInput::isPrevious() const
{
    return mpInput->getState(kIS_UIPrevious);
}
#endif

INCLUDE_ASM("fe/feinput", isOption__C8cFEInput);
#ifdef SKIP_ASM
bool cFEInput::isOption() const
{
    return mpInput->getState(kIS_UIOption);
}
#endif

INCLUDE_ASM("fe/feinput", isMisc__C8cFEInput);
#ifdef SKIP_ASM
bool cFEInput::isMisc() const
{
    return mpInput->getState(kIS_UIMisc);
}
#endif

INCLUDE_ASM("fe/feinput", isNextHeld__C8cFEInput);
#ifdef SKIP_ASM
bool cFEInput::isNextHeld() const
{
    return mpInput->getState(kIS_UINextHeld);
}
#endif

INCLUDE_ASM("fe/feinput", isPreviousHeld__C8cFEInput);
#ifdef SKIP_ASM
bool cFEInput::isPreviousHeld() const
{
    return mpInput->getState(kIS_UIPreviousHeld);
}
#endif

INCLUDE_ASM("fe/feinput", isOptionHeld__C8cFEInput);
#ifdef SKIP_ASM
bool cFEInput::isOptionHeld() const
{
    return mpInput->getState(kIS_UIOptionHeld);
}
#endif

INCLUDE_ASM("fe/feinput", isMiscHeld__C8cFEInput);
#ifdef SKIP_ASM
bool cFEInput::isMiscHeld() const
{
    return mpInput->getState(kIS_UIMiscHeld);
}
#endif

INCLUDE_ASM("fe/feinput", isNextReleased__C8cFEInput);
#ifdef SKIP_ASM
bool cFEInput::isNextReleased() const
{
    return mpInput->getState(kIS_UINextReleased);
}
#endif

INCLUDE_ASM("fe/feinput", isPreviousReleased__C8cFEInput);
#ifdef SKIP_ASM
bool cFEInput::isPreviousReleased() const
{
    return mpInput->getState(kIS_UIPreviousReleased);
}
#endif

INCLUDE_ASM("fe/feinput", isOptionReleased__C8cFEInput);
#ifdef SKIP_ASM
bool cFEInput::isOptionReleased() const
{
    return mpInput->getState(kIS_UIOptionReleased);
}
#endif

INCLUDE_ASM("fe/feinput", isMiscReleased__C8cFEInput);
#ifdef SKIP_ASM
bool cFEInput::isMiscReleased() const
{
    return mpInput->getState(kIS_UIMiscReleased);
}
#endif

INCLUDE_ASM("fe/feinput", isUp__C8cFEInput);
#ifdef SKIP_ASM
bool cFEInput::isUp() const
{
    return mpInput->getState(kIS_UIUp);
}
#endif

INCLUDE_ASM("fe/feinput", isDown__C8cFEInput);
#ifdef SKIP_ASM
bool cFEInput::isDown() const
{
    return mpInput->getState(kIS_UIDown);
}
#endif

INCLUDE_ASM("fe/feinput", isLeft__C8cFEInput);
#ifdef SKIP_ASM
bool cFEInput::isLeft() const
{
    return mpInput->getState(kIS_UILeft);
}
#endif

INCLUDE_ASM("fe/feinput", isRight__C8cFEInput);
#ifdef SKIP_ASM
bool cFEInput::isRight() const
{
    return mpInput->getState(kIS_UIRight);
}
#endif

INCLUDE_ASM("fe/feinput", isUpHeld__C8cFEInput);
#ifdef SKIP_ASM
bool cFEInput::isUpHeld() const
{
    return mpInput->getState(kIS_UIUpHeld);
}
#endif

INCLUDE_ASM("fe/feinput", isDownHeld__C8cFEInput);
#ifdef SKIP_ASM
bool cFEInput::isDownHeld() const
{
    return mpInput->getState(kIS_UIDownHeld);
}
#endif

INCLUDE_ASM("fe/feinput", isLeftHeld__C8cFEInput);
#ifdef SKIP_ASM
bool cFEInput::isLeftHeld() const
{
    return mpInput->getState(kIS_UILeftHeld);
}
#endif

INCLUDE_ASM("fe/feinput", isRightHeld__C8cFEInput);
#ifdef SKIP_ASM
bool cFEInput::isRightHeld() const
{
    return mpInput->getState(kIS_UIRightHeld);
}
#endif

INCLUDE_ASM("fe/feinput", isRShift1__C8cFEInput);
#ifdef SKIP_ASM
bool cFEInput::isRShift1() const
{
    return mpInput->getState(kIS_UIRShift1);
}
#endif

INCLUDE_ASM("fe/feinput", isRShift2__C8cFEInput);
#ifdef SKIP_ASM
bool cFEInput::isRShift2() const
{
    return mpInput->getState(kIS_UIRShift2);
}
#endif

INCLUDE_ASM("fe/feinput", isLShift1__C8cFEInput);
#ifdef SKIP_ASM
bool cFEInput::isLShift1() const
{
    return mpInput->getState(kIS_UILShift1);
}
#endif

INCLUDE_ASM("fe/feinput", isLShift2__C8cFEInput);
#ifdef SKIP_ASM
bool cFEInput::isLShift2() const
{
    return mpInput->getState(kIS_UILShift2);
}
#endif

INCLUDE_ASM("fe/feinput", isRShift1Held__C8cFEInput);
#ifdef SKIP_ASM
bool cFEInput::isRShift1Held() const
{
    return mpInput->getState(kIS_UIRShift1Held);
}
#endif

INCLUDE_ASM("fe/feinput", isRShift2Held__C8cFEInput);
#ifdef SKIP_ASM
bool cFEInput::isRShift2Held() const
{
    return mpInput->getState(kIS_UIRShift2Held);
}
#endif

INCLUDE_ASM("fe/feinput", isLShift1Held__C8cFEInput);
#ifdef SKIP_ASM
bool cFEInput::isLShift1Held() const
{
    return mpInput->getState(kIS_UILShift1Held);
}
#endif

INCLUDE_ASM("fe/feinput", isLShift2Held__C8cFEInput);
#ifdef SKIP_ASM
bool cFEInput::isLShift2Held() const
{
    return mpInput->getState(kIS_UILShift2Held);
}
#endif

INCLUDE_ASM("fe/feinput", isCamZoom__C8cFEInput);
#ifdef SKIP_ASM
bool cFEInput::isCamZoom() const
{
    return mpInput->getState(kIS_UICamZoom);
}
#endif

INCLUDE_ASM("fe/feinput", isCamPan__C8cFEInput);
#ifdef SKIP_ASM
bool cFEInput::isCamPan() const
{
    return mpInput->getState(kIS_UICamPan);
}
#endif

INCLUDE_ASM("fe/feinput", isCamRotate__C8cFEInput);
#ifdef SKIP_ASM
bool cFEInput::isCamRotate() const
{
    return mpInput->getState(kIS_UICamRotate);
}
#endif

INCLUDE_ASM("fe/feinput", getCamZoom__C8cFEInput);
#ifdef SKIP_ASM
float cFEInput::getCamZoom() const
{
    return mpInput->getValue(kIS_UICamZoom);
}
#endif

INCLUDE_ASM("fe/feinput", getCamPan__C8cFEInput);
#ifdef SKIP_ASM
float cFEInput::getCamPan() const
{
    return mpInput->getValue(kIS_UICamPan);
}
#endif

INCLUDE_ASM("fe/feinput", getCamRotate__C8cFEInput);
#ifdef SKIP_ASM
float cFEInput::getCamRotate() const
{
    return mpInput->getValue(kIS_UICamRotate);
}
#endif

INCLUDE_ASM("fe/feinput", keyPressed__C8cFEInput);
#ifdef SKIP_ASM
bool cFEInput::keyPressed() const
{
    bool pressed = false;
    if (mpInput->getState(kIS_UIUp) || mpInput->getState(kIS_UIDown) || mpInput->getState(kIS_UILeft)
        || mpInput->getState(kIS_UIRight) || mpInput->getState(kIS_UIUp2) || mpInput->getState(kIS_UIDown2)
        || mpInput->getState(kIS_UILeft2) || mpInput->getState(kIS_UIRight2) || mpInput->getState(kIS_UINext)
        || mpInput->getState(kIS_UIPrevious) || mpInput->getState(kIS_UIMisc) || mpInput->getState(kIS_UIOption)
        || mpInput->getState(kIS_UICamZoom) || mpInput->getState(kIS_UICamPan) || mpInput->getState(kIS_UICamRotate)
        || mpInput->getState(kIS_UISelect)) {
        pressed = true;
    }
    return pressed;
}
#endif

INCLUDE_ASM("fe/feinput", setPadNum__8cFEInputUc);
#ifdef SKIP_ASM
void cFEInput::setPadNum(unsigned char padNum)
{
    cInput* input = SSXApp->Inputs[padNum];
    mPadNum = padNum;
    mpInput = input;
}
#endif

INCLUDE_ASM("fe/feinput", isActive__8cFEInput);
#ifdef SKIP_ASM
bool cFEInput::isActive()
{
    if (mpInput) {
        return mpInput->Pad->getNumButtons() != 0;
    }
    return false;
}
#endif

INCLUDE_ASM("fe/feinput", update__8cFEInput);
#ifdef SKIP_ASM
// Reads a key from the USB keyboard, when there is one.
void cFEInput::update()
{
    mbKeyReady = false;
    if (gpUsbKeyboard) {
        miAsciiKey = 0;
        miVKey = 0;
        if (readKey(gpUsbKeyboard, 0, &miVKey, &miAsciiKey)) {
            mbKeyReady = true;
        }
    }
}
#endif

// The on-screen keyboard. Keys 0-9 are the digits and 10-35 the letters, in rows of ten; 36 is "<-", 37 "->",
// 38 the space and 39 "END".

INCLUDE_ASM("fe/feinput", __15cScreenKeyboardP8cUIState);
#ifdef SKIP_ASM
cScreenKeyboard::cScreenKeyboard(cUIState* state) : cUIScreen(state)
{
    mIncludeNumbers = 0;
    mIncludeShift = 0;
    mIncludeSpace = 0;
    mShiftOn = 1;
    mHiScoreName[0] = '\0';
    mCursorPos = 0;
    mFirstKey = 1;
    mCurrentKey = 10;
    mMaxChars = 45;
}
#endif

INCLUDE_ASM("fe/feinput", setInputText__15cScreenKeyboardPCc);
#ifdef SKIP_ASM
// Sets the text and puts the cursor at its end.
void cScreenKeyboard::setInputText(const char* text)
{
    strcpy(mHiScoreName, text);
    mCursorPos = strlen(mHiScoreName);
}
#endif

INCLUDE_ASM("fe/feinput", kbMoveLeft__15cScreenKeyboard);
#ifdef SKIP_ASM
// Moves the selected key left, wrapping within its row; without the space key, "END" steps over it.
void cScreenKeyboard::kbMoveLeft()
{
    int key = mCurrentKey;
    if (key == 0 || key == 10 || key == 20 || key == 30) {
        mCurrentKey += 9;
    } else if (key == 39 && !mIncludeSpace) {
        mCurrentKey = 37;
    } else {
        mCurrentKey--;
    }
}
#endif

INCLUDE_ASM("fe/feinput", kbMoveRight__15cScreenKeyboard);
#ifdef SKIP_ASM
// Moves the selected key right, wrapping within its row; without the space key, "->" steps over it.
void cScreenKeyboard::kbMoveRight()
{
    int key = mCurrentKey;
    if (key == 9 || key == 19 || key == 29 || key == 39) {
        mCurrentKey -= 9;
    } else if (key == 37 && !mIncludeSpace) {
        mCurrentKey = 39;
    } else {
        mCurrentKey++;
    }
}
#endif

INCLUDE_ASM("fe/feinput", kbMoveUp__15cScreenKeyboard);
#ifdef SKIP_ASM
// Moves the selected key up a row, wrapping to the bottom; the digit row is skipped when numbers are off.
void cScreenKeyboard::kbMoveUp()
{
    int key = mCurrentKey;
    if (key >= 0 && key <= 9) {
        if (key == 8 && !mIncludeSpace) {
            mCurrentKey = 39;
        } else {
            mCurrentKey += 30;
        }
    } else if (key >= 10 && key <= 19 && !mIncludeNumbers) {
        if (key == 18 && !mIncludeSpace) {
            mCurrentKey = 39;
        } else {
            mCurrentKey += 20;
        }
    } else {
        mCurrentKey -= 10;
    }
}
#endif

INCLUDE_ASM("fe/feinput", kbMoveDown__15cScreenKeyboard);
#ifdef SKIP_ASM
// Moves the selected key down a row, wrapping to the top (the digits, or the first letters when numbers are off).
void cScreenKeyboard::kbMoveDown()
{
    int key = mCurrentKey;
    if (key >= 30 && key <= 39) {
        if (mIncludeNumbers) {
            mCurrentKey = key - 30;
        } else {
            mCurrentKey = key - 20;
        }
    } else if (key == 28 && !mIncludeSpace) {
        mCurrentKey = 39;
    } else {
        mCurrentKey += 10;
    }
}
#endif

INCLUDE_ASM("fe/feinput", toggleShift__15cScreenKeyboard);
#ifdef SKIP_ASM
// Toggles shift.
void cScreenKeyboard::toggleShift()
{
    mShiftOn ^= 1;
}
#endif

INCLUDE_ASM("fe/feinput", getPasswordText__15cScreenKeyboard);
#ifdef SKIP_ASM
// The text masked with '*' (for passwords).
char* cScreenKeyboard::getPasswordText()
{
    int length = strlen(mHiScoreName);
    for (int i = 0; i < length; i++) {
        mPasswordText[i] = '*';
    }
    mPasswordText[length] = '\0';
    return mPasswordText;
}
#endif

INCLUDE_ASM("fe/feinput", pressKey__15cScreenKeyboard);
#ifdef SKIP_ASM
// Presses the selected key, then tells the state: event 0xD for "END", 0xC for the others.
void cScreenKeyboard::pressKey()
{
    int key = mCurrentKey;
    if (key >= 0 && key <= 9) {
        mHiScoreName[mCursorPos] = mCurrentKey + '0';
        cursorRight();
    } else if (key >= 10 && key <= 35) {
        int base = !mShiftOn ? 'a' : 'A';
        mHiScoreName[mCursorPos] = base + (mCurrentKey - 10);
        cursorRight();
        mHiScoreName[mCursorPos] = '\0';
    } else if (key == 36) {
        cursorLeft();
        mHiScoreName[mCursorPos] = '\0';
    } else if (key == 37) {
        cursorRight();
        mHiScoreName[mCursorPos] = '\0';
    } else if (key == 38) {
        mHiScoreName[mCursorPos] = ' ';
        cursorRight();
    }
    if (mCurrentKey == 39) {
        mpState->onWidgetEvent(0, cUIState::kONKEYBOARDEND);
    } else {
        mpState->onWidgetEvent(0, cUIState::kONKEYBOARDKEY);
    }
}
#endif

INCLUDE_ASM("fe/feinput", getKeyObjName__15cScreenKeyboardiPc);
#ifdef SKIP_ASM
// A key's text widget name: "keyboard_" and the key's character, or arrLeft, arrRight, spc or end.
void cScreenKeyboard::getKeyObjName(int key, char* name)
{
    char letter[2];
    strcpy(name, "keyboard_");
    if (key < 10) {
        letter[0] = key + '0';
        letter[1] = '\0';
        strcat(name, letter);
    } else if (key < 36) {
        letter[0] = key + ('A' - 10);
        letter[1] = '\0';
        strcat(name, letter);
    } else if (key == 36) {
        strcat(name, "arrLeft");
    } else if (key == 37) {
        strcat(name, "arrRight");
    } else if (key == 38) {
        strcat(name, "spc");
    } else if (key == 39) {
        strcat(name, "end");
    }
}
#endif

INCLUDE_ASM("fe/feinput", getCursorObjName__15cScreenKeyboardiPc);
#ifdef SKIP_ASM
// A key's cursor widget name: "cursor_" and the same suffix as getKeyObjName.
void cScreenKeyboard::getCursorObjName(int key, char* name)
{
    char letter[2];
    strcpy(name, "cursor_");
    if (key < 10) {
        letter[0] = key + '0';
        letter[1] = '\0';
        strcat(name, letter);
    } else if (key < 36) {
        letter[0] = key + ('A' - 10);
        letter[1] = '\0';
        strcat(name, letter);
    } else if (key == 36) {
        strcat(name, "arrLeft");
    } else if (key == 37) {
        strcat(name, "arrRight");
    } else if (key == 38) {
        strcat(name, "spc");
    } else if (key == 39) {
        strcat(name, "end");
    }
}
#endif

INCLUDE_ASM("fe/feinput", initScreenKeyboard__15cScreenKeyboardP9cUIScreen);
#ifdef SKIP_ASM
// Labels the arrow and end keys, the 26 letters (keys 10 to 35) and the 10 digits, hides the cursors and shows
// the profile name.
void cScreenKeyboard::initScreenKeyboard(cUIScreen* screen)
{
    cUIThing* thing;

    thing = screen->getObjectByHashName(GetHashValue32("keyboard_arrLeft"));
    if (thing) {
        thing->setVisible(true);
        static_cast<cUIText*>(thing)->setAsciiString("<-");
    }
    thing = screen->getObjectByHashName(GetHashValue32("keyboard_arrRight"));
    if (thing) {
        thing->setVisible(true);
        static_cast<cUIText*>(thing)->setAsciiString("->");
    }
    thing = screen->getObjectByHashName(GetHashValue32("keyboard_end"));
    if (thing) {
        thing->setVisible(true);
        static_cast<cUIText*>(thing)->setAsciiString("END");
    }
    thing = screen->getObjectByHashName(GetHashValue32("cursor_arrLeft"));
    if (thing) {
        thing->setVisible(false);
    }
    thing = screen->getObjectByHashName(GetHashValue32("cursor_arrRight"));
    if (thing) {
        thing->setVisible(false);
    }
    thing = screen->getObjectByHashName(GetHashValue32("cursor_end"));
    if (thing) {
        thing->setVisible(false);
    }

    char name[32];
    char label[2];

    label[0] = 'A';
    label[1] = '\0';
    for (int i = 0; i < 26; i++) {
        getKeyObjName(i + 10, name);
        thing = screen->getObjectByHashName(GetHashValue32(name));
        if (thing) {
            static_cast<cUIText*>(thing)->setAsciiString(label);
        }
        getCursorObjName(i + 10, name);
        thing = screen->getObjectByHashName(GetHashValue32(name));
        if (thing) {
            thing->setVisible(false);
        }
        label[0]++;
    }
    label[0] = '0';
    for (int i = 0; i < 10; i++) {
        getKeyObjName(i, name);
        thing = screen->getObjectByHashName(GetHashValue32(name));
        if (thing) {
            static_cast<cUIText*>(thing)->setAsciiString(label);
        }
        getCursorObjName(i, name);
        thing = screen->getObjectByHashName(GetHashValue32(name));
        if (thing) {
            thing->setVisible(false);
        }
        label[0]++;
    }
    thing = screen->getObjectByHashName(GetHashValue32("cursor_A"));
    if (thing) {
        thing->setVisible(true);
    }
    setInputText("mypro1");
    thing = screen->getObjectByHashName(GetHashValue32("profilename"));
    if (thing) {
        static_cast<cUIText*>(thing)->setAsciiString(mHiScoreName);
    }
}
#endif

INCLUDE_ASM("fe/feinput", onInput__15cScreenKeyboardPC8cUIInput);
#ifdef SKIP_ASM
// Moves the cursor highlight with the pad, presses keys with next and toggles shift with R2. Always handled.
bool cScreenKeyboard::onInput(const cUIInput* input)
{
    char name[32];
    getCursorObjName(mCurrentKey, name);
    cUIThing* thing = getObjectByHashName(GetHashValue32(name));
    if (thing) {
        thing->setVisible(false);
    }
    if (input->isLeft()) {
        kbMoveLeft();
    } else if (input->isRight()) {
        kbMoveRight();
    } else if (input->isUp()) {
        kbMoveUp();
    } else if (input->isDown()) {
        kbMoveDown();
    } else if (input->isNext()) {
        pressKey();
    } else if (input->isRShift2()) {
        toggleShift();
    }
    getCursorObjName(mCurrentKey, name);
    thing = getObjectByHashName(GetHashValue32(name));
    if (thing) {
        thing->setVisible(true);
    }
    return true;
}
#endif

INCLUDE_RODATA("fe/feinput", D_0045D550);

INCLUDE_RODATA("fe/feinput", D_0045D560);

INCLUDE_RODATA("fe/feinput", D_0045D570);

INCLUDE_RODATA("fe/feinput", D_0045D588);

INCLUDE_RODATA("fe/feinput", D_0045D5A0);

INCLUDE_RODATA("fe/feinput", D_0045D5B0);

INCLUDE_RODATA("fe/feinput", D_0045D5C0);

INCLUDE_RODATA("fe/feinput", D_0045D5D0);

INCLUDE_RODATA("fe/feinput", D_0045D5E0);

INCLUDE_RODATA("fe/feinput", D_0045D5F0);

