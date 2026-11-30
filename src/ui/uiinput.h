#ifndef UI_UIINPUT_H
#define UI_UIINPUT_H

#include "common.h"

// One pad's front-end input. The virtual order is the PSP build's, where the default bodies sit in that order.
// getPadNum is not virtual (setPadNum is slot 44 in both builds).
class cUIInput {
public:
    cUIInput() { mPadNum = 0; }
    virtual ~cUIInput();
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
    // Slots 21-46 in PSP declaration order; getPadNum isn't virtual (cUIState::onUpdate calls setPadNum at
    // +0x160 and isActive at +0x168, and cUIEngine::update calls update at +0x170). Parameters and results of the
    // slots no decompiled code calls are guesses from the PSP names.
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
    virtual void setKey(int key);
    virtual bool keyPressed() const;     // slot 40
    virtual bool getKeyReady() const;    // slot 41
    virtual int getVKey() const;
    virtual int getAsciiKey() const;
    virtual void setPadNum(unsigned char padNum); // slot 44 (cUIState::onUpdate)
    virtual bool isActive();                      // slot 45
    unsigned char getPadNum() const { return mPadNum; }
    virtual void update();

    /* 0x0 */ int mKey;
    /* 0x4 */ unsigned char mPadNum;
    // vtable pointer at 0x8
};

#endif /* UI_UIINPUT_H */
