#include "common.h"
#include "fe/feinput.h"
#include "ui/uitext.h"
#include "ui/uistate.h"
#include "bx/hashname.h"
#include <string.h>

// The on-screen keyboard. Keys 0-9 are the digits and 10-35 the letters, in rows of ten; 36 is "<-", 37 "->",
// 38 the space and 39 "END".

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

INCLUDE_ASM("_Unknown/cScreenKeyboard", __15cScreenKeyboardP8cUIState);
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

INCLUDE_ASM("_Unknown/cScreenKeyboard", func_001805D8__15cScreenKeyboardPCc);
#ifdef SKIP_ASM
// Sets the text and puts the cursor at its end.
void cScreenKeyboard::func_001805D8(const char* text)
{
    strcpy(mHiScoreName, text);
    mCursorPos = strlen(mHiScoreName);
}
#endif

INCLUDE_ASM("_Unknown/cScreenKeyboard", func_00180618__15cScreenKeyboard);
#ifdef SKIP_ASM
// Moves the selected key left, wrapping within its row; without the space key, "END" steps over it.
void cScreenKeyboard::func_00180618()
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

INCLUDE_ASM("_Unknown/cScreenKeyboard", func_00180678__15cScreenKeyboard);
#ifdef SKIP_ASM
// Moves the selected key right, wrapping within its row; without the space key, "->" steps over it.
void cScreenKeyboard::func_00180678()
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

INCLUDE_ASM("_Unknown/cScreenKeyboard", func_001806D8__15cScreenKeyboard);
#ifdef SKIP_ASM
// Moves the selected key up a row, wrapping to the bottom; the digit row is skipped when numbers are off.
void cScreenKeyboard::func_001806D8()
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

INCLUDE_ASM("_Unknown/cScreenKeyboard", func_00180768__15cScreenKeyboard);
#ifdef SKIP_ASM
// Moves the selected key down a row, wrapping to the top (the digits, or the first letters when numbers are off).
void cScreenKeyboard::func_00180768()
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

INCLUDE_ASM("_Unknown/cScreenKeyboard", func_001807C8__15cScreenKeyboard);
#ifdef SKIP_ASM
// Toggles shift.
void cScreenKeyboard::func_001807C8()
{
    mShiftOn ^= 1;
}
#endif

INCLUDE_ASM("_Unknown/cScreenKeyboard", func_001807D8__15cScreenKeyboard);
#ifdef SKIP_ASM
// The text masked with '*' (for passwords).
char* cScreenKeyboard::func_001807D8()
{
    int length = strlen(mHiScoreName);
    for (int i = 0; i < length; i++) {
        mPasswordText[i] = '*';
    }
    mPasswordText[length] = '\0';
    return mPasswordText;
}
#endif

INCLUDE_ASM("_Unknown/cScreenKeyboard", func_00180840__15cScreenKeyboard);
#ifdef SKIP_ASM
// 95.98%, equivalent: see docs/problematic_functions.md (cScreenKeyboard::func_00180840).
// Presses the selected key, then tells the state: event 0xD for "END", 0xC for the others.
void cScreenKeyboard::func_00180840()
{
    int key = mCurrentKey;
    if (key >= 0 && key <= 9) {
        mHiScoreName[mCursorPos] = mCurrentKey + '0';
        cursorRight();
    } else if (key >= 10 && key <= 35) {
        char base = 'A';
        if (!mShiftOn) {
            base = 'a';
        }
        mHiScoreName[mCursorPos] = base + (char)(mCurrentKey - 10);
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

INCLUDE_ASM("_Unknown/cScreenKeyboard", func_001809B0__15cScreenKeyboardiPc);
#ifdef SKIP_ASM
// A key's text widget name: "keyboard_" and the key's character, or arrLeft, arrRight, spc or end.
void cScreenKeyboard::func_001809B0(int key, char* name)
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

INCLUDE_ASM("_Unknown/cScreenKeyboard", func_00180A90__15cScreenKeyboardiPc);
#ifdef SKIP_ASM
// A key's cursor widget name: "cursor_" and the same suffix as func_001809B0.
void cScreenKeyboard::func_00180A90(int key, char* name)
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

INCLUDE_ASM("_Unknown/cScreenKeyboard", initScreenKeyboard__15cScreenKeyboardP9cUIScreen);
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
        func_001809B0(i + 10, name);
        thing = screen->getObjectByHashName(GetHashValue32(name));
        if (thing) {
            static_cast<cUIText*>(thing)->setAsciiString(label);
        }
        func_00180A90(i + 10, name);
        thing = screen->getObjectByHashName(GetHashValue32(name));
        if (thing) {
            thing->setVisible(false);
        }
        label[0]++;
    }
    label[0] = '0';
    for (int i = 0; i < 10; i++) {
        func_001809B0(i, name);
        thing = screen->getObjectByHashName(GetHashValue32(name));
        if (thing) {
            static_cast<cUIText*>(thing)->setAsciiString(label);
        }
        func_00180A90(i, name);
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
    func_001805D8("mypro1");
    thing = screen->getObjectByHashName(GetHashValue32("profilename"));
    if (thing) {
        static_cast<cUIText*>(thing)->setAsciiString(mHiScoreName);
    }
}
#endif

INCLUDE_ASM("_Unknown/cScreenKeyboard", onInput__15cScreenKeyboardPC8cUIInput);
#ifdef SKIP_ASM
// Moves the cursor highlight with the pad, presses keys with next and toggles shift with R2. Always handled.
bool cScreenKeyboard::onInput(const cUIInput* input)
{
    char name[32];
    func_00180A90(mCurrentKey, name);
    cUIThing* thing = getObjectByHashName(GetHashValue32(name));
    if (thing) {
        thing->setVisible(false);
    }
    if (input->isLeft()) {
        func_00180618();
    } else if (input->isRight()) {
        func_00180678();
    } else if (input->isUp()) {
        func_001806D8();
    } else if (input->isDown()) {
        func_00180768();
    } else if (input->isNext()) {
        func_00180840();
    } else if (input->isRShift2()) {
        func_001807C8();
    }
    func_00180A90(mCurrentKey, name);
    thing = getObjectByHashName(GetHashValue32(name));
    if (thing) {
        thing->setVisible(true);
    }
    return true;
}
#endif
