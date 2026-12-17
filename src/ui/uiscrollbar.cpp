#include "common.h"
#include "ui/uiengine.h"
#include "bx/memman.h"
#include "ui/uithing.h"
#include "ui/uiscreen.h"
#include "ui/uiprogress.h"
#include "ui/uianimation.h"
#include "refpack.h"
#include "realmem.h"
#include "bx/hashname.h"

INCLUDE_ASM("ui/uiscrollbar", _$_12cUIScrollBar);
#ifdef SKIP_ASM
cUIScrollBar::~cUIScrollBar()
{
    delete mpObjBackground;
    delete mpObjKnob;
}
#endif

INCLUDE_ASM("ui/uiscrollbar", setUIData__12cUIScrollBarP13tUIBaseObject);
#ifdef SKIP_ASM
void cUIScrollBar::setUIData(tUIBaseObject* pUIBase)
{
    cUIThing::setUIData(pUIBase);
}
#endif

INCLUDE_ASM("ui/uiscrollbar", render2D__12cUIScrollBarff);
#ifdef SKIP_ASM
void cUIScrollBar::render2D(float x, float y)
{
    if (mpObjBackground != 0 && mpObjKnob != 0) {
        float xPos = x + mPosition.Vector.X;
        float yPos = y + mPosition.Vector.Y;
        if (mpObjBackground->isVisible()) {
            mpObjBackground->render2D(xPos, yPos);
        }
        if (mpObjKnob->isVisible()) {
            mpObjKnob->render2D(xPos, yPos);
        }
    }
}
#endif

INCLUDE_ASM("ui/uiscrollbar", setValues__12cUIScrollBariii);
#ifdef SKIP_ASM
// Plays the up or down highlight when the value moves, then sizes and places the knob over the background and
// shows or hides the parts (mUnknown88 says what to hide when everything fits).
void cUIScrollBar::setValues(int pos, int page, int range)
{
    if (strlen(mszUpHighlight) != 0 && pos < mValue) {
        cUIScreen* screen = getScreen();
        if (screen != 0) {
            int frame = screen->getFrameByLabel(GetHashValue32(mszUpHighlight));
            if (frame != 0xFFFF) {
                screen->playFrame(frame, cUIThread::kTHREAD_NORMAL);
            }
        }
    }
    if (strlen(mszDownHighlight) != 0 && mValue < pos) {
        cUIScreen* screen = getScreen();
        if (screen != 0) {
            int frame = screen->getFrameByLabel(GetHashValue32(mszDownHighlight));
            if (frame != 0xFFFF) {
                screen->playFrame(frame, cUIThread::kTHREAD_NORMAL);
            }
        }
    }
    mNumValues = range;
    mValue = pos;
    mPage = page;
    if (mpObjBackground == 0 || mpObjKnob == 0) {
        return;
    }
    t3Vector backPos;
    t3Vector knobPos;
    t3Vector backSize;
    t3Vector knobSize;
    mpObjBackground->getPosition(backPos);
    mpObjKnob->getPosition(knobPos);
    mpObjBackground->getSize(backSize);
    mpObjKnob->getSize(knobSize);
    setScrollVisibile(true);
    if (mNumValues != 0) {
        if (mAttr.mOrientation) {
            float height = backSize.Vector.Y;
            knobPos.Vector.X = backPos.Vector.X;
            knobPos.Vector.Y = backPos.Vector.Y + height * (static_cast<float>(mValue) / static_cast<float>(mNumValues));
            knobSize.Vector.X = backSize.Vector.X;
            knobSize.Vector.Y = height * (static_cast<float>(mPage) / static_cast<float>(mNumValues));
            if (knobSize.Vector.Y > height) {
                knobSize.Vector.Y = height;
            }
        }
        if (mpUpArrow != 0) {
            if (mValue == 0) {
                mpUpArrow->setVisible(false);
            } else {
                mpUpArrow->setVisible(true);
            }
        }
        if (mpDownArrow != 0) {
            if (mValue + mPage >= mNumValues) {
                mpDownArrow->setVisible(false);
            } else {
                mpDownArrow->setVisible(true);
            }
        }
    } else {
        knobPos.Vector.Y = backPos.Vector.Y;
        knobPos.Vector.X = backPos.Vector.X;
        knobSize.Vector.X = backSize.Vector.X;
        knobSize.Vector.Y = backSize.Vector.Y;
    }
    if (knobSize.Vector.Y == backSize.Vector.Y) {
        switch (mUnknown88) {
        case 0:
            setScrollVisibile(false);
            break;
        case 1:
            if (mpUpArrow != 0) {
                mpUpArrow->setVisible(false);
            }
            if (mpDownArrow != 0) {
                mpDownArrow->setVisible(false);
            }
            mpObjKnob->setVisible(false);
            break;
        case 2:
            if (mpUpArrow != 0) {
                mpUpArrow->setVisible(true);
            }
            if (mpDownArrow != 0) {
                mpDownArrow->setVisible(true);
            }
            mpObjKnob->setVisible(false);
            break;
        }
    } else {
        if (mpHideOnEmpty != 0) {
            mpHideOnEmpty->setVisible(true);
        }
        mpObjKnob->setVisible(true);
        mpObjBackground->setVisible(true);
    }
    mpObjKnob->setPosition(knobPos);
    mpObjKnob->setSize(knobSize);
}
#endif

INCLUDE_ASM("ui/uiscrollbar", setScrollVisibile__12cUIScrollBarb);
#ifdef SKIP_ASM
// The arrows and the hide-on-empty object are optional; the knob and background aren't.
void cUIScrollBar::setScrollVisibile(bool bVisible)
{
    if (mpUpArrow != 0) {
        mpUpArrow->setVisible(bVisible);
    }
    if (mpDownArrow != 0) {
        mpDownArrow->setVisible(bVisible);
    }
    if (mpHideOnEmpty != 0) {
        mpHideOnEmpty->setVisible(bVisible);
    }
    mpObjKnob->setVisible(bVisible);
    mpObjBackground->setVisible(bVisible);
}
#endif
