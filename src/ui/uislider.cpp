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
void cUISlider::setUIData(tUIBaseObject* data)
{
    cUIThing::setUIData(data);
    mNumValues = 10;
    mBackWidth = 100;
}
#endif

INCLUDE_ASM("ui/uislider", onInput__9cUISliderPC8cUIInput);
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
            mpScreen->getParentState()->onWidgetEvent(this, cUIState::kONCHANGE);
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
    float px = x + mPosition.x;
    float py = y + mPosition.y;
    mpObjBackground->render2D(px, py);
    t3Vector start;
    mpObjBackground->getPosition(start);
    t3Vector backSize;
    mpObjBackground->getSize(backSize);
    t3Vector knobSize;
    mpObjKnob->getSize(knobSize);
    float width = backSize.x - knobSize.x;
    t3Vector knobPos;
    mpObjKnob->getPosition(knobPos);
    knobPos.x = start.x + width / (mNumValues - 1.0f) * mValue;
    mpObjKnob->setPosition(knobPos);
    mpObjKnob->render2D(px, py);
}
#endif
