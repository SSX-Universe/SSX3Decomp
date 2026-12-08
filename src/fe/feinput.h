#ifndef FE_FEINPUT_H
#define FE_FEINPUT_H

#pragma interface

#include "common.h"
#include "ui/uiinput.h"
#include "ui/uiscreen.h"

class cInput;

// The front end's UI input, read from a cInput (PSP name and members; July 17 has _vt$8cFEInput). Size 0x1C.
// Retail vtable 0x0046D1D0. The inlines are emitted once (#pragma implementation in inline/feinput_1DD508); the
// overrides read the UI input states of the pad's cInput.
class cFEInput : public cUIInput {
public:
    cFEInput()
    {
        mpInput = 0;
        mbKeyReady = false;
        miVKey = 0;
        miAsciiKey = 0;
    }
    virtual ~cFEInput() {}
    virtual bool getState(char key) const;
    virtual bool isStart() const;
    virtual bool isSelect() const;
    virtual bool isNext() const;
    virtual bool isPrevious() const;
    virtual bool isOption() const;
    virtual bool isMisc() const;
    virtual bool isNextHeld() const;
    virtual bool isPreviousHeld() const;
    virtual bool isOptionHeld() const;
    virtual bool isMiscHeld() const;
    virtual bool isNextReleased() const;
    virtual bool isPreviousReleased() const;
    virtual bool isOptionReleased() const;
    virtual bool isMiscReleased() const;
    virtual bool isUp() const;
    virtual bool isDown() const;
    virtual bool isLeft() const;
    virtual bool isRight() const;
    virtual bool isUpHeld() const;
    virtual bool isDownHeld() const;
    virtual bool isLeftHeld() const;
    virtual bool isRightHeld() const;
    virtual bool isRShift1() const;
    virtual bool isRShift2() const;
    virtual bool isLShift1() const;
    virtual bool isLShift2() const;
    virtual bool isRShift1Held() const;
    virtual bool isRShift2Held() const;
    virtual bool isLShift1Held() const;
    virtual bool isLShift2Held() const;
    virtual bool isCamZoom() const;
    virtual bool isCamPan() const;
    virtual bool isCamRotate() const;
    virtual float getCamZoom() const;
    virtual float getCamPan() const;
    virtual float getCamRotate() const;
    virtual bool keyPressed() const;
    virtual bool getKeyReady() const { return mbKeyReady; }
    virtual int getVKey() const { return miVKey; }
    virtual int getAsciiKey() const { return miAsciiKey; }
    cInput* getInput() const { return mpInput; } // PSP name
    virtual void setPadNum(unsigned char padNum);
    virtual bool isActive();
    virtual void update();

    /* 0x0C */ bool mbKeyReady;
    /* 0x10 */ int miVKey;
    /* 0x14 */ int miAsciiKey;
    /* 0x18 */ cInput* mpInput;
};

// An on-screen keyboard screen (PSP name and members from its DWARF; the PSP's bools are ints here). Size 0x174.
// Retail vtable 0x0046D1A0. Its code follows cFEInput's in retail, so it shares this header.
class cScreenKeyboard : public cUIScreen {
public:
    cScreenKeyboard() : cUIScreen(0) {}
    cScreenKeyboard(cUIState* state);
    virtual bool onInput(const cUIInput* input);
    void initScreenKeyboard(cUIScreen* screen);
    // Unnamed (no PSP or July 17 copy); see _Unknown/cScreenKeyboard.
    void func_001805D8(const char* text);       // sets the text, cursor at its end
    void func_00180618();                       // selection left
    void func_00180678();                       // selection right
    void func_001806D8();                       // selection up
    void func_00180768();                       // selection down
    void func_001807C8();                       // toggles shift
    char* func_001807D8();                      // the text masked with '*'
    void func_00180840();                       // presses the selected key
    void func_001809B0(int key, char* name);    // a key's text widget name
    void func_00180A90(int key, char* name);    // a key's cursor widget name
    // Descriptive names, after the members and cKeyboardPopup's cursorLeft and cursorRight.
    char* getHiScoreName() { return mHiScoreName; }
    int getCurrentKey() { return mCurrentKey; }
    void setIncludeNumbers(int include) { mIncludeNumbers = include; }
    void setIncludeShift(int include) { mIncludeShift = include; }
    void setIncludeSpace(int include) { mIncludeSpace = include; }
    void cursorRight()
    {
        int pos = mCursorPos + 1;
        if (pos < mMaxChars) {
            mCursorPos = pos;
        }
    }
    void cursorLeft()
    {
        if (mCursorPos > 0) {
            mCursorPos--;
        }
    }

    /* 0x0D4 */ int mMaxChars;
    /* 0x0D8 */ int mIncludeNumbers;
    /* 0x0DC */ int mIncludeShift;
    /* 0x0E0 */ int mIncludeSpace;
    /* 0x0E4 */ int mShiftOn;
    /* 0x0E8 */ int mFirstKey;
    /* 0x0EC */ char mHiScoreName[64];
    /* 0x12C */ char mPasswordText[64];
    /* 0x16C */ int mCursorPos;
    /* 0x170 */ int mCurrentKey;
};

#endif /* FE_FEINPUT_H */
