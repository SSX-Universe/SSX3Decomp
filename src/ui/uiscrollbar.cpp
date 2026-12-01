#include "common.h"
#include "ui/uiengine.h"
#include "bx/memman.h"
#include "ui/uithing.h"
#include "ui/uiscreen.h"
#include "ui/uiprogress.h"
#include "ui/uianimation.h"
#include "refpack.h"
#include "realmem.h"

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
void cUIScrollBar::setUIData(tUIBaseObject* data)
{
    cUIThing::setUIData(data);
}
#endif

INCLUDE_ASM("ui/uiscrollbar", render2D__12cUIScrollBarff);
#ifdef SKIP_ASM
void cUIScrollBar::render2D(float x, float y)
{
    if (mpObjBackground != 0 && mpObjKnob != 0) {
        float xPos = x + mPosition.x;
        float yPos = y + mPosition.y;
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

INCLUDE_ASM("ui/uiscrollbar", setScrollVisibile__12cUIScrollBarb);
#ifdef SKIP_ASM
// The arrows and the hide-on-empty object are optional; the knob and background aren't.
void cUIScrollBar::setScrollVisibile(bool visible)
{
    if (mpUpArrow != 0) {
        mpUpArrow->setVisible(visible);
    }
    if (mpDownArrow != 0) {
        mpDownArrow->setVisible(visible);
    }
    if (mpHideOnEmpty != 0) {
        mpHideOnEmpty->setVisible(visible);
    }
    mpObjKnob->setVisible(visible);
    mpObjBackground->setVisible(visible);
}
#endif
