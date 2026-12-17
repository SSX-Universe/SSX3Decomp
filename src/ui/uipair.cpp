#include "common.h"
#include "ui/uipair.h"
#include "ui/uiengine.h"
#include "ui/uiinput.h"
#include "ui/uiscreen.h"
#include "ui/uisound.h"
#include "ui/uistate.h"

INCLUDE_ASM("ui/uipair", setUIData__7cUIPairP13tUIBaseObject);
#ifdef SKIP_ASM
void cUIPair::setUIData(tUIBaseObject* pUIBase)
{
    cUIThing::setUIData(pUIBase);
}
#endif

INCLUDE_ASM("ui/uipair", setActive__7cUIPairb);
#ifdef SKIP_ASM
void cUIPair::setActive(bool active)
{
    mAttr.mActive = active != 0;
    mpEntry->setActive(active);
    if (mpWidget)
        mpWidget->setActive(active);
}
#endif

INCLUDE_ASM("ui/uipair", setVisible__7cUIPairb);
#ifdef SKIP_ASM
void cUIPair::setVisible(bool visible)
{
    mAttr.mVisible = visible != 0;
    if (mpEntry)
        mpEntry->setVisible(visible);
    if (mpWidget)
        mpWidget->setVisible(visible);
}
#endif

INCLUDE_ASM("ui/uipair", setFocus__7cUIPairb);
#ifdef SKIP_ASM
// The value widget also plays its focus keyframe and tells the screen's state.
void cUIPair::setFocus(bool focus)
{
    mAttr.mFocused = focus != 0;
    if (mpEntry)
        mpEntry->setFocus(focus);
    if (mpWidget) {
        if (focus) {
            unsigned short frame = mpWidget->getKeyframerEvent(0);
            if (frame != 0xFFFF && mpWidget->getScreen())
                mpWidget->getScreen()->playFrame(frame, cUIThread::kTHREAD_NORMAL);
            mpWidget->setFocus(true);
            mpScreen->mpState->onWidgetEvent(mpWidget, cUIState::kONGAINFOCUS);
        } else {
            unsigned short frame = mpWidget->getKeyframerEvent(1);
            if (frame != 0xFFFF && mpWidget->getScreen())
                mpWidget->getScreen()->playFrame(frame, cUIThread::kTHREAD_NORMAL);
            mpWidget->setFocus(false);
            mpScreen->mpState->onWidgetEvent(mpWidget, cUIState::kONLOSEFOCUS);
        }
    }
}
#endif

INCLUDE_ASM("ui/uipair", traverseFlat__7cUIPairP13cListOperator);
#ifdef SKIP_ASM
void* cUIPair::traverseFlat(cListOperator* pOperator)
{
    return pOperator->onListNode(this);
}
#endif

INCLUDE_ASM("ui/uipair", traverseRecurse__7cUIPairP13cListOperator);
#ifdef SKIP_ASM
// Stops at the first of the pair, its entry and its widget that the operator accepts.
void* cUIPair::traverseRecurse(cListOperator* pOperator)
{
    if (pOperator->onListNode(this))
        return this;
    if (mpEntry && mpEntry->traverseRecurse(pOperator))
        return mpEntry;
    if (mpWidget)
        return mpWidget->traverseRecurse(pOperator);
    return 0;
}
#endif

INCLUDE_ASM("ui/uipair", updateLocale__7cUIPair);
#ifdef SKIP_ASM
void cUIPair::updateLocale()
{
    if (mpEntry)
        mpEntry->updateLocale();
    if (mpWidget)
        mpWidget->updateLocale();
}
#endif

INCLUDE_ASM("ui/uipair", destroyPair__7cUIPair);
#ifdef SKIP_ASM
void cUIPair::destroyPair()
{
    if (mpEntry) {
        delete mpEntry;
        mpEntry = 0;
    }
    if (mpWidget) {
        delete mpWidget;
        mpWidget = 0;
    }
}
#endif

INCLUDE_ASM("ui/uipair", onInput__7cUIPairPC8cUIInput);
#ifdef SKIP_ASM
// Left and right go to the screen's state, which says whether to play the pair's keyframe and which sound;
// anything else goes to the value widget.
bool cUIPair::onInput(const cUIInput* pInput)
{
    int soundID = 0;
    cUISoundInterface* sound = &gUISoundNull;
    cUISoundInterface* engineSound = getEngine()->mpSound;
    if (engineSound)
        sound = engineSound;
    if (pInput->isNext()) {
        mpScreen->mpState->onWidgetEvent(this, cUIState::kONNEXT);
        int flags = mpScreen->mpState->onWidgetPair(this, 0);
        if (flags & 0x100) {
            unsigned short frame = getKeyframerEvent(2);
            if (frame != 0xFFFF)
                mpScreen->playFrame(frame, cUIThread::kTHREAD_NORMAL);
        }
        if (flags & 1)
            soundID = getSound(cUIThing::kSOUNDSELECT);
        else if (flags & 0x10)
            soundID = getSound(cUIThing::kSOUNDERROR);
        if (sound)
            sound->playSound(soundID);
    } else if (pInput->isPrevious()) {
        mpScreen->mpState->onWidgetEvent(this, cUIState::kONPREV);
        int flags = mpScreen->mpState->onWidgetPair(this, 1);
        if (flags & 0x100) {
            unsigned short frame = getKeyframerEvent(3);
            if (frame != 0xFFFF)
                mpScreen->playFrame(frame, cUIThread::kTHREAD_NORMAL);
        }
        if (flags & 1)
            soundID = getSound(cUIThing::kSOUNDSELECT);
        else if (flags & 0x10)
            soundID = getSound(cUIThing::kSOUNDERROR);
        if (sound)
            sound->playSound(soundID);
    } else if (pInput->isSelect()) {
        mpScreen->mpState->onWidgetEvent(this, cUIState::kONSELECT);
    } else {
        if (mpWidget)
            return mpWidget->onInput(pInput);
        return false;
    }
    return true;
}
#endif

INCLUDE_ASM("ui/uipair", render2D__7cUIPairff);
#ifdef SKIP_ASM
void cUIPair::render2D(float x, float y)
{
    if (mpEntry)
        mpEntry->render2D(x + mPosition.Vector.X, y + mPosition.Vector.Y);
    if (mpWidget)
        mpWidget->render2D(x + mPosition.Vector.X, y + mPosition.Vector.Y);
}
#endif

INCLUDE_ASM("ui/uipair", update__7cUIPairUs);
#ifdef SKIP_ASM
void cUIPair::update(unsigned short FrameNum)
{
    cUIThing::update(FrameNum);
    if (mpEntry)
        mpEntry->update(FrameNum);
    if (mpWidget)
        mpWidget->update(FrameNum);
}
#endif
