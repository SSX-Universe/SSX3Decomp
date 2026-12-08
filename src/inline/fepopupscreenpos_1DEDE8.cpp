// Out-of-line copies of the inlines in fepopupscreenpos.h (see docs/decomp_workflow.md, "Inline copies"). In retail they
// follow _Unknown/cFEPopupVideoCalibration.
#include "common.h"
#include "fe/fepopupscreenpos.h"
#include "be/be.h"
#include "be/beintoption.h"
#include "bx/hashname.h"
#include "ui/uiengine.h"
#include "ui/uiscreen.h"
#include "render/graphicsman.h"
#include "ui/uiinput.h"
#include "ui/uisound.h"

INCLUDE_ASM("inline/fepopupscreenpos_1DEDE8", _$_17cFEPopupScreenPos);
#ifdef SKIP_ASM
cFEPopupScreenPos::~cFEPopupScreenPos()
{
}
#endif

INCLUDE_ASM("inline/fepopupscreenpos_1DEDE8", onCreateScreen__17cFEPopupScreenPos);
#ifdef SKIP_ASM
// Shows the screen position screen and starts from the current horizontal and vertical offsets.
void cFEPopupScreenPos::onCreateScreen()
{
    mpScreen = getEngine()->addScreenByHashName(this, GetHashValue32("24screen_position"), 0);
    if (mpScreen) {
        mpScreen->playFrame(0, cUIThread::kTHREAD_PRIMARY);
        mHashName = GetHashValue32("24screen_position");
    }
    cBEOptionInterface* options =
        static_cast<cBEOptionInterface*>(cBE::getBE()->getInterface(kInt_Option));
    mX = options->getOptions().iHzDelta;
    mY = options->getOptions().iVtDelta;
}
#endif

INCLUDE_ASM("inline/fepopupscreenpos_1DEDE8", getData__17cFEPopupScreenPosi);
#ifdef SKIP_ASM
// 0 and 1 give the position, anything else whether it was accepted.
void* cFEPopupScreenPos::getData(int index)
{
    switch (index) {
    case 0:
        return reinterpret_cast<void*>(mX);
    case 1:
        return reinterpret_cast<void*>(mY);
    }
    return reinterpret_cast<void*>(mAccept);
}
#endif

extern cUISoundInterface D_004A5A58; // the silent default sound interface

INCLUDE_ASM("inline/fepopupscreenpos_1DEDE8", onUpdate__17cFEPopupScreenPos);
#ifdef SKIP_ASM
// The engine's sound interface, or the silent default when it has none.
static inline cUISoundInterface* getSoundOrDefault(cUIEngine* engine)
{
    cUISoundInterface* silent = &D_004A5A58;
    return engine->mpSound ? engine->mpSound : silent;
}

static inline int clampOffset(int value, int low, int high)
{
    return value < low ? low : (value > high ? high : value);
}

// The first pad with a key pressed accepts, cancels or moves the picture, which stays within 20 each way.
void cFEPopupScreenPos::onUpdate()
{
    cUIInput* input = getEngine()->mpInput;
    for (int i = 0; i < 2; i++) {
        input->setPadNum(i);
        if (input->keyPressed()) {
            if (input->isNext()) {
                cUISoundInterface* sound = getSoundOrDefault(getEngine());
                if (sound) {
                    sound->playSound(6);
                }
                mAccept = 1;
                setPendingDelete(true);
                getEngine()->getStateStack()->pop(1);
            } else if (input->isPrevious()) {
                cUISoundInterface* sound = getSoundOrDefault(getEngine());
                if (sound) {
                    sound->playSound(3);
                }
                mAccept = 0;
                setPendingDelete(true);
                getEngine()->getStateStack()->pop(1);
            } else if (input->isLeft()) {
                mX--;
                unsigned short frame = mpScreen->getFrameByLabel(GetHashValue32("hl left"));
                if (frame != 0xFFFF) {
                    mpScreen->playFrame(frame, cUIThread::kTHREAD_NORMAL);
                }
            } else if (input->isRight()) {
                mX++;
                unsigned short frame = mpScreen->getFrameByLabel(GetHashValue32("hl right"));
                if (frame != 0xFFFF) {
                    mpScreen->playFrame(frame, cUIThread::kTHREAD_NORMAL);
                }
            } else if (input->isUp()) {
                mY++;
                unsigned short frame = mpScreen->getFrameByLabel(GetHashValue32("hl up"));
                if (frame != 0xFFFF) {
                    mpScreen->playFrame(frame, cUIThread::kTHREAD_NORMAL);
                }
            } else if (input->isDown()) {
                mY--;
                unsigned short frame = mpScreen->getFrameByLabel(GetHashValue32("hl down"));
                if (frame != 0xFFFF) {
                    mpScreen->playFrame(frame, cUIThread::kTHREAD_NORMAL);
                }
            }
            if (mX < -20 || mX > 20 || mY < -20 || mY > 20) {
                cUISoundInterface* sound = getSoundOrDefault(getEngine());
                if (sound) {
                    sound->playSound(4);
                }
            }
            mX = clampOffset(mX, -20, 20);
            mY = clampOffset(mY, -20, 20);
            cGraphicsMan::TheGraphicsMan->SetScreenOffset(mX, mY);
            break;
        }
    }
}
#endif

INCLUDE_ASM("inline/fepopupscreenpos_1DEDE8", onLoseTransition__17cFEPopupScreenPos);
#ifdef SKIP_ASM
bool cFEPopupScreenPos::onLoseTransition()
{
    return true;
}
#endif
