#include "common.h"
#include "ui/uiengine.h"
#include "bx/memman.h"
#include "ui/uithing.h"
#include "ui/uiscreen.h"
#include "ui/uiprogress.h"
#include "ui/uianimation.h"
#include "refpack.h"
#include "realmem.h"
#include "ui/uiinput.h"
#include "ui/uislider.h"
#include "ui/uisound.h"
#include "ui/uistate.h"

INCLUDE_ASM("ui/uislider", _$_9cUISlider);
#ifdef SKIP_ASM
cUISlider::~cUISlider()
{
    delete mpObjBackground;
    delete mpObjKnob;
}
#endif

INCLUDE_ASM("ui/uislider", setUIData__9cUISliderP13tUIBaseObject);
#ifdef SKIP_ASM
void cUISlider::setUIData(tUIBaseObject* pUIBase)
{
    cUIThing::setUIData(pUIBase);
    mNumValues = 10;
    mBackWidth = 100;
}
#endif

INCLUDE_ASM("ui/uislider", onInput__9cUISliderPC8cUIInput);
#ifdef SKIP_ASM
extern cUISoundInterface gUISoundNull; // the silent default sound interface

// Moves the slider, playing the screen's animation for that direction (keyframer events 8 and 9).
bool cUISlider::onInput(const cUIInput* pInput)
{
    cUISoundInterface* sound = &gUISoundNull;
    cUISoundInterface* engineSound = getEngine()->mpSound;
    if (engineSound) {
        sound = engineSound;
    }
    if (pInput->isLeft()) {
        if (mValue > 0) {
            unsigned short frame = getKeyframerEvent(8);
            if (frame != 0xFFFF) {
                mpScreen->playFrame(frame, cUIThread::kTHREAD_NORMAL);
            }
            mValue--;
            mpScreen->getParentState()->onWidgetEvent(this, cUIState::kONCHANGE);
            sound->playSound(1);
        }
        return true;
    } else if (pInput->isRight()) {
        if (mValue + 1 < mNumValues) {
            unsigned short frame = getKeyframerEvent(9);
            if (frame != 0xFFFF) {
                mpScreen->playFrame(frame, cUIThread::kTHREAD_NORMAL);
            }
            mValue++;
            mpScreen->getParentState()->onWidgetEvent(this, cUIState::kONCHANGE);
            sound->playSound(1);
        }
        return true;
    }
    return false;
}
#endif

INCLUDE_ASM("ui/uislider", render2D__9cUISliderff);
#ifdef SKIP_ASM
// Draws the background, then the knob moved along it to the current value.
void cUISlider::render2D(float x, float y)
{
    if (!mpObjBackground || !mpObjKnob) {
        return;
    }
    float px = x + mPosition.Vector.X;
    float py = y + mPosition.Vector.Y;
    mpObjBackground->render2D(px, py);
    t3Vector start;
    mpObjBackground->getPosition(start);
    t3Vector backSize;
    mpObjBackground->getSize(backSize);
    t3Vector knobSize;
    mpObjKnob->getSize(knobSize);
    float width = backSize.Vector.X - knobSize.Vector.X;
    t3Vector knobPos;
    mpObjKnob->getPosition(knobPos);
    knobPos.Vector.X = start.Vector.X + width / (mNumValues - 1.0f) * mValue;
    mpObjKnob->setPosition(knobPos);
    mpObjKnob->render2D(px, py);
}
#endif
