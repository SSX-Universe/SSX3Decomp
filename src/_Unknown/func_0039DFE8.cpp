#include "common.h"
#include "ui/uislider.h"
#include "ui/uiscreen.h"
#include "ui/uistate.h"
#include "ui/uiengine.h"
#include "ui/uisound.h"
#include "ui/uiinput.h"

INCLUDE_ASM("_Unknown/func_0039DFE8", onInput__9cUISliderPC8cUIInput);
#ifdef SKIP_ASM
extern cUISoundInterface D_004A5A58; // the silent default sound interface

// Moves the slider, playing the screen's animation for that direction (keyframer events 8 and 9).
bool cUISlider::onInput(const cUIInput* input)
{
    cUISoundInterface* sound = &D_004A5A58;
    cUISoundInterface* engineSound = getEngine()->mpSound;
    if (engineSound) {
        sound = engineSound;
    }
    if (input->isLeft()) {
        if (mValue > 0) {
            unsigned short frame = getKeyframerEvent(8);
            if (frame != 0xFFFF) {
                mpScreen->playFrame(frame, static_cast<cUIThread::tType>(1));
            }
            mValue--;
            mpScreen->getParentState()->onWidgetEvent(this, 9);
            sound->playSound(1);
        }
        return true;
    } else if (input->isRight()) {
        if (mValue + 1 < mNumValues) {
            unsigned short frame = getKeyframerEvent(9);
            if (frame != 0xFFFF) {
                mpScreen->playFrame(frame, static_cast<cUIThread::tType>(1));
            }
            mValue++;
            mpScreen->getParentState()->onWidgetEvent(this, 9);
            sound->playSound(1);
        }
        return true;
    }
    return false;
}
#endif
