#ifndef FE_FEFULLKEYBOARD_H
#define FE_FEFULLKEYBOARD_H

#pragma interface
#include "common.h"
#include <string.h>
#include "ui/uistate.h"
#include "vector.h"
#include "bx/bxstring.h"

class cUIThing;
class cUIText;
class cUIVector;
class cUIEngine;

enum eKeyStateType {
    eKeyStateType_Reg = 0,
    eKeyStateType_Alt = 1,
    eKeyStateType_Both = 2,
};

enum eScreenFullKeyboard {
    eKeyboard_ESC = 0,
    eKeyboard_DUMMY00 = 1,
    eKeyboard_DUMMY01 = 2,
    eKeyboard_DUMMY02 = 3,
    eKeyboard_Q1 = 4,
    eKeyboard_Q2 = 5,
    eKeyboard_Q3 = 6,
    eKeyboard_Q4 = 7,
    eKeyboard_Q5 = 8,
    eKeyboard_Q6 = 9,
    eKeyboard_Q7 = 10,
    eKeyboard_Q8 = 11,
    eKeyboard_Q9 = 12,
    eKeyboard_Q10 = 13,
    eKeyboard_TILDA = 14,
    eKeyboard_1 = 15,
    eKeyboard_2 = 16,
    eKeyboard_3 = 17,
    eKeyboard_4 = 18,
    eKeyboard_5 = 19,
    eKeyboard_6 = 20,
    eKeyboard_7 = 21,
    eKeyboard_8 = 22,
    eKeyboard_9 = 23,
    eKeyboard_0 = 24,
    eKeyboard_MINUS = 25,
    eKeyboard_EQUALS = 26,
    eKeyboard_BACKSPACE = 27,
    eKeyboard_TAB = 28,
    eKeyboard_Q = 29,
    eKeyboard_W = 30,
    eKeyboard_E = 31,
    eKeyboard_R = 32,
    eKeyboard_T = 33,
    eKeyboard_Y = 34,
    eKeyboard_U = 35,
    eKeyboard_I = 36,
    eKeyboard_O = 37,
    eKeyboard_P = 38,
    eKeyboard_OPEN = 39,
    eKeyboard_CLOSE = 40,
    eKeyboard_BACKSLASH = 41,
    eKeyboard_CAPS = 42,
    eKeyboard_A = 43,
    eKeyboard_S = 44,
    eKeyboard_D = 45,
    eKeyboard_F = 46,
    eKeyboard_G = 47,
    eKeyboard_H = 48,
    eKeyboard_J = 49,
    eKeyboard_K = 50,
    eKeyboard_L = 51,
    eKeyboard_SEMI = 52,
    eKeyboard_APOS = 53,
    eKeyboard_DUMMY30 = 54,
    eKeyboard_ENTER = 55,
    eKeyboard_LSHIFT = 56,
    eKeyboard_Z = 57,
    eKeyboard_X = 58,
    eKeyboard_C = 59,
    eKeyboard_V = 60,
    eKeyboard_B = 61,
    eKeyboard_N = 62,
    eKeyboard_M = 63,
    eKeyboard_COMA = 64,
    eKeyboard_PERIOD = 65,
    eKeyboard_FORWARDSLASH = 66,
    eKeyboard_DUMMY40 = 67,
    eKeyboard_DUMMY41 = 68,
    eKeyboard_UARROW = 69,
    eKeyboard_CLEAR = 70,
    eKeyboard_DUMMY50 = 71,
    eKeyboard_DUMMY51 = 72,
    eKeyboard_DUMMY52 = 73,
    eKeyboard_DUMMY53 = 74,
    eKeyboard_SPACE = 75,
    eKeyboard_LARROW = 76,
    eKeyboard_DUMMY54 = 77,
    eKeyboard_DUMMY55 = 78,
    eKeyboard_DARROW = 79,
    eKeyboard_DUMMY56 = 80,
    eKeyboard_DUMMY57 = 81,
    eKeyboard_DUMMY58 = 82,
    eKeyboard_RARROW = 83,
    eKeyboard_Count = 84,
};

// The on-screen full keyboard. Only the members used by decompiled code are declared.
// The way the keyboard cursor last moved (PSP names).
enum eMovementDirection {
    eMovementDirection_Up = 0,
    eMovementDirection_Down = 1,
    eMovementDirection_Left = 2,
    eMovementDirection_Right = 3,
};

class cKeyboardPopup : public cUIState {
public:
    cKeyboardPopup() : cUIState(0, 0) { miMaxCharacters = 63; } // never called; only #pragma implementation emits it
    cKeyboardPopup(cUIEngine* pEngine, cUIState* pParentState, bool Password, unsigned char CtrlBits);
    void fillSelectableKeys();
    void setClearOnFirstCharacter(bool bClearOnFirst) { mbClearOnFirst = bClearOnFirst; } // PSP name
    void setDisableSpaceForFirst(bool bDisableForFirst) { mbDisableForFirst = bDisableForFirst; } // PSP name
    const char* getInputText() const { return mszEditString; } // PSP name
    void setCurrentKey(eScreenFullKeyboard eCharacter) { miCurrentKey = eCharacter; } // PSP name
    void setIncludeSpace(bool bIncludeSpace) { setIncludeKey(eKeyboard_SPACE, bIncludeSpace, eKeyStateType_Both); } // PSP name
    // Moves the cursor left (PSP name).
    void cursorLeft()
    {
        if (miCursorPos > 0) {
            miCursorPos--;
        }
    }
    // Descriptive names (no PSP or prototype counterpart): the other accessors of this header.
    int getInputTextLength() const { return strlen(mszEditString); }
    int getCurrentKey() const { return miCurrentKey; }
    void setType(int type) { meType = type; }
    int getType() const { return meType; }
    bool getPopOnEnd() const { return mbPopOnEnd; }
    void setPopOnEnd(bool pop) { mbPopOnEnd = pop; }
    void setPassword(bool password) { mbPassword = password; }
    void setIncludeTab(bool include) { setIncludeKey(eKeyboard_TAB, include, eKeyStateType_Both); }
    void setIncludeUp(bool include) { setIncludeKey(eKeyboard_UARROW, include, eKeyStateType_Both); }
    void setIncludeDown(bool include) { setIncludeKey(eKeyboard_DARROW, include, eKeyStateType_Both); }
    void setIncludeBackslash(bool include) { setIncludeKey(eKeyboard_BACKSLASH, include, eKeyStateType_Both); }
    void setIncludeForwardSlash(bool include) { setIncludeKey(eKeyboard_FORWARDSLASH, include, eKeyStateType_Both); }
    int getMinCharacters() const { return miMinCharacters; }
    int getMaxCharacters() const { return miMaxCharacters; }
    void setReferEventsToParent(bool refer) { mbReferEventsToParent = refer; }
    bool getReferEventsToParent() const { return mbReferEventsToParent; }
    void setCallParentsUpdate(bool call) { mbCallParentsUpdate = call; }
    bool isAcceptText() const { return mbAcceptText; }
    void setStatic(const unsigned short* ustrStatic);
    void setStatic(unsigned int iStatic);
    void setStatic(const char* szStatic);
    virtual ~cKeyboardPopup();
    virtual void onCreateScreen();
    virtual void onGainFocus(cUIState* pPrevState);
    virtual bool onGainTransition(bool bFirstTime);
    virtual bool onInputBegin(cUIInput* pInput);
    virtual bool onLoseTransition() { return true; }
    void onWidgetCreate(cUIThing* pWidget);
    virtual void onUpdate();

    void setInputText(const char* szText);
    void redrawScreen();
    // The screen object of a key (its background with the second flag); false for the unused keys.
    bool getObjName(int iCursorPos, char* objName, bool bCursor);
    void SetNameForKey(cUIText* pText, int iValue);
    void updateCursor();
    void updateViewable(bool bDropFromRight);
    void updateEdit(bool bDropFromRight);
    void setScale(cUIText* pText);
    void AddCharacterEdit();
    // Appends a quick message (the player's own or the default one), cut to the room left.
    void handleQuickKeyPress(int iKeyIndex);
    void AddAsciiEdit(char c);
    // Moves the cursor right, staying within the character limit.
    void cursorRight()
    {
        if (miCursorPos < miMaxCharacters - 1) {
            miCursorPos++;
        }
    }
    // The character each key types: capitals and digits, and the other set (symbols and small letters).
    static char m_KeyValues[eKeyboard_Count + 1];
    static char m_AltValues[eKeyboard_Count + 1];
    void setMaxCharacters(int iMaxCharacters);
    void setMinCharacters(int iMinCharacters);
    bool allowSelection(int iKey, bool* bOtherSet);
    // Moves the selection to the key that types ch, when one of them can be selected (unnamed; onInputBegin
    // calls it, see docs/unnamed_symbols.md).
    bool updateToAscii(char ch);
    // user is true for the player's own move, which remembers where it came from.
    void pressKey(bool bScreenUpdateOnly);
    void kbMoveLeft(bool bControllerInput);
    void kbMoveRight(bool bControllerInput);
    void kbMoveUp(bool bControllerInput);
    void kbMoveDown(bool bControllerInput);
    bool handleMovementDownFromQuickKeyRow(bool bUseReg);
    bool handleMovementDownToLast(bool bUseReg);
    bool handleMovementDownFromLast(bool bUseReg);
    bool handleMovementUpFromLast(bool bUseReg);
    bool handleMovementUpFromQuickKeyRow(bool bUseReg);
    bool handleMovementUpFromNumberRow(bool bUseReg);
    void checkAndFixConflict();
    void moveUpRows();
    void moveDownRows();
    void skipRowToTop();
    void skipRowToBottom(int iStartingLook);
    void setPasswordText(char* szText);
    void setDisableShiftNumbers(bool bDisable);
    void setIncludeQuickKeyRow(bool bIncludeQuickKeyRow);
    void setIncludeKey(eScreenFullKeyboard eCharacter, bool bIncludeKey, eKeyStateType eType);
    void onWidgetEvent(cUIThing* pWidget, unsigned int Event);
    int handleEvent(int msg, void* pParam);

    /* 0x48 */ cUIVector* mpBackCompact;
    /* 0x4C */ cUIVector* mpBackRegular;
    /* 0x50 */ cUIVector* mpBackExpand;
    /* 0x54 */ bool mbClearOnFirst;
    /* 0x58 */ bool mbDisableForFirst;
    /* 0x5C */ bool mbAcceptText;
    /* 0x60 */ int miMaxCharacters;
    /* 0x64 */ int miMinCharacters;
    /* 0x68 */ bool mbCapsOn; // PSP 0x60
    /* 0x6C */ bool mbShiftOn;
    /* 0x70 */ bool mbPassword;
    /* 0x74 */ char mszEditString[64];
    /* 0xB4 */ char mszViewableString[64];
    /* 0xF4 */ char mszPasswordString[64];
    /* 0x134 */ int miCursorPos;
    /* 0x138 */ int miViewableStartIndex; // PSP 0x128
    /* 0x13C */ int miViewableEndIndex;
    /* 0x140 */ int miCurrentKey;
    /* 0x144 */ eKeyStateType meSkipState;
    /* 0x148 */ bool mbRegular[84];
    /* 0x298 */ bool mbAlternate[84];
    /* 0x3E8 */ t3Vector mvPosEnter;
    /* 0x3F4 */ t3Vector mvSizeEnter;
    /* 0x400 */ t3Vector mvSizeCursor;
    /* 0x40C */ t3Vector mvPosCursor;
    /* 0x418 */ bool mbSetInputText;
    /* 0x41C */ bool mbTransistionDone;
    /* 0x420 */ bool mbPopOnEnd;
    /* 0x424 */ cBXString mszStatic;
    /* 0x428 */ unsigned short* mpustrStatic;
    /* 0x42C */ unsigned int muiStatic;
    /* 0x430 */ int meLastDirection; // eMovementDirection
    /* 0x434 */ int miLastKey;
    /* 0x438 */ bool mbReferEventsToParent;
    /* 0x43C */ int meType; // eKeyboardType
    /* 0x440 */ bool mbCallParentsUpdate;
};

#endif /* FE_FEFULLKEYBOARD_H */
