#include "common.h"
#include "fe/fepopupscreenpos.h"
#include "bx/hashname.h"
#include "render/graphicsman.h"
#include "ui/uiengine.h"
#include "ui/uiinput.h"
#include "ui/uiscreen.h"
#include "ui/uisound.h"

extern cUISoundInterface D_004A5A58; // the silent default sound interface

INCLUDE_ASM("_Unknown/cFEPopupScreenPos_onUpdate", onUpdate__17cFEPopupScreenPos);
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
