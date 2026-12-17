#ifndef FE_FEPOPUPSCREENPOS_H
#define FE_FEPOPUPSCREENPOS_H

#pragma interface

#include "common.h"
#include "ui/uistate.h"

// The screen position popup (vtable _vt$17cFEPopupScreenPos). The class name is retail's allocation tag. Size 0x54; the
// constructor is inline in cFEStateOptionsGame::onWidgetEvent.
class cFEPopupScreenPos : public cUIState {
public:
    cFEPopupScreenPos(cUIEngine* engine, cUIState* parentState) : cUIState(engine, parentState)
    {
        mY = 0;
        mX = 0;
        mAccept = 0;
    }
    virtual ~cFEPopupScreenPos();
    virtual void onCreateScreen();
    virtual bool onLoseTransition();
    virtual void onUpdate();
    virtual void* getData(int index);

    /* 0x48 */ int mX; // PSP names
    /* 0x4C */ int mY;
    /* 0x50 */ char mAccept;
};


// Out-of-line copies in inline/fepopupscreenpos_1DEDE8 (#pragma implementation).
// These use string literals, static data or other headers, so the real build (which links every function
// from asm) only gets the declarations (docs/data_sections.md).
#ifdef SKIP_ASM
#include "be/be.h"
#include "be/beintoption.h"
#include "bx/hashname.h"
#include "ui/uiengine.h"
#include "ui/uiscreen.h"
#include "render/graphicsman.h"
#include "ui/uiinput.h"
#include "ui/uisound.h"

extern cUISoundInterface gUISoundNull; // the silent default sound interface

inline cFEPopupScreenPos::~cFEPopupScreenPos()
{
}

// Shows the screen position screen and starts from the current horizontal and vertical offsets.
inline void cFEPopupScreenPos::onCreateScreen()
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

// 0 and 1 give the position, anything else whether it was accepted.
inline void* cFEPopupScreenPos::getData(int index)
{
    switch (index) {
    case 0:
        return reinterpret_cast<void*>(mX);
    case 1:
        return reinterpret_cast<void*>(mY);
    }
    return reinterpret_cast<void*>(mAccept);
}

inline bool cFEPopupScreenPos::onLoseTransition()
{
    return true;
}

// The engine's sound interface, or the silent default when it has none.
static inline cUISoundInterface* getSoundOrDefault(cUIEngine* engine)
{
    cUISoundInterface* silent = &gUISoundNull;
    return engine->mpSound ? engine->mpSound : silent;
}

static inline int clampOffset(int value, int low, int high)
{
    return value < low ? low : (value > high ? high : value);
}

// The first pad with a key pressed accepts, cancels or moves the picture, which stays within 20 each way.
inline void cFEPopupScreenPos::onUpdate()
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

#endif /* FE_FEPOPUPSCREENPOS_H */
