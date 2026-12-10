#include "common.h"
#include "fe/feinput.h"
#include "input/input.h"
#include "main/ssxapp.h"
#include "online/usbkeyboard.h"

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
        if (func_00266BA8(gpUsbKeyboard, 0, &miVKey, &miAsciiKey)) {
            mbKeyReady = true;
        }
    }
}
#endif
