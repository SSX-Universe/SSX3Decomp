#ifndef UI_UIINPUT_H
#define UI_UIINPUT_H

#include "common.h"

// One pad's front-end input. The virtual order is the PSP build's, where the default bodies sit in that order.
// Only the slots up to isDown are declared.
class cUIInput {
public:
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

    /* 0x0 */ int mKey;
    /* 0x4 */ unsigned char mPadNum;
    // vtable pointer at 0x8
};

#endif /* UI_UIINPUT_H */
