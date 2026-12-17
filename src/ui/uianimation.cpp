#include "common.h"
#include "ui/uianimation.h"
#include "ui/uithing.h"
#include "bx/memman.h"

#ifndef SKIP_ASM
// This unit's .sdata string literals, for its functions linked from asm.
char D_004A4768[] = "UIAnim";
#endif

INCLUDE_ASM("ui/uianimation", setData__16cUIAnimationBankPc);
#ifdef SKIP_ASM
void cUIAnimationBank::setData(char* pData)
{
    mpAnimationBlock = (tUIAnimationBlock*)pData;
}
#endif

INCLUDE_ASM("ui/uianimation", getAnimationByHashName__16cUIAnimationBankUi);
#ifdef SKIP_ASM
// A new cUIAnimation for the animation with this name hash, or 0 if the bank has none.
cUIAnimation* cUIAnimationBank::getAnimationByHashName(unsigned int index)
{
    tUIAnimation* pAnim = reinterpret_cast<tUIAnimation*>(mpAnimationBlock + 1);
    for (unsigned int i = 0; i < mpAnimationBlock->mNumAnims; i++) {
        if (pAnim->mHashID == index) {
            return new ("UIAnim", 0x100, 0) cUIAnimation(pAnim);
        }
        pAnim = reinterpret_cast<tUIAnimation*>(reinterpret_cast<char*>(pAnim) + pAnim->mByteSize);
    }
    return 0;
}
#endif

INCLUDE_ASM("ui/uianimation", evalAtFrameFloat__C19cUIAnimationChanneli);
#ifdef SKIP_ASM
// The channel's value at a frame, linear between keys and held after the last one.
float cUIAnimationChannel::evalAtFrameFloat(int FrameNum) const
{
    if (!mpAnimChan) {
        return 0.0f;
    }
    const tUIAnimKey* key = mpAnimChan->mKeys;
    int previousFrame = 0;
    int keyFrame = 0;
    float value = 0.0f;
    float previousValue = key->mValue;
    key++;
    for (unsigned int i = 1; i < mpAnimChan->mNumKeys; i++) {
        value = key->mValue;
        keyFrame += key->mFrames;
        if (keyFrame >= FrameNum) {
            return (float)(FrameNum - previousFrame) / (float)key->mFrames * (value - previousValue) + previousValue;
        }
        previousFrame = keyFrame;
        previousValue = value;
        key++;
    }
    return value;
}
#endif

INCLUDE_ASM("ui/uianimation", getAnimChanType__C19cUIAnimationChannel);
#ifdef SKIP_ASM
unsigned short cUIAnimationChannel::getAnimChanType() const
{
    if (mpAnimChan)
    {
        return mpAnimChan->mType;
    }
    return 0;
}
#endif

INCLUDE_ASM("ui/uianimation", setAnimChanData__19cUIAnimationChannelP14tUIAnimChannel);
#ifdef SKIP_ASM
void cUIAnimationChannel::setAnimChanData(tUIAnimChannel* pAnimChan)
{
    mpAnimChan = pAnimChan;
}
#endif

INCLUDE_ASM("ui/uianimation", __12cUIAnimationP12tUIAnimation);
#ifdef SKIP_ASM
// Makes one channel object for each channel record that follows the header.
cUIAnimation::cUIAnimation(tUIAnimation* pAnimHeader)
{
    mpAnimHeader = pAnimHeader;
    mpAnimChannels = 0;
    mLastFrameEval = -1;
    mFrameNum = 0;
    mScreenStartFrame = 0xFFFF;
    unsigned int numChannels = pAnimHeader->mNumChannels;
    cUIAnimationChannel*& channels = mpAnimChannels;
    if (numChannels != 0) {
        channels = new ("UIAnimChan", 0x100, 0) cUIAnimationChannel[numChannels];
        char* data = reinterpret_cast<char*>(mpAnimHeader + 1);
        for (unsigned int i = 0; i < mpAnimHeader->mNumChannels; i++) {
            tUIAnimChannel* channel = reinterpret_cast<tUIAnimChannel*>(data);
            mpAnimChannels[i].setAnimChanData(channel);
            data += channel->mByteSize;
        }
    }
}
#endif

INCLUDE_ASM("ui/uianimation", _$_12cUIAnimation);
#ifdef SKIP_ASM
cUIAnimation::~cUIAnimation()
{
    delete[] mpAnimChannels;
}
#endif

INCLUDE_ASM("ui/uianimation", isLastFrame__C12cUIAnimation);
#ifdef SKIP_ASM
bool cUIAnimation::isLastFrame() const
{
    return mFrameNum >= mpAnimHeader->mNumFrames;
}
#endif

INCLUDE_ASM("ui/uianimation", getNumFrames__C12cUIAnimation);
#ifdef SKIP_ASM
short cUIAnimation::getNumFrames() const
{
    return mpAnimHeader->mNumFrames;
}
#endif

INCLUDE_ASM("ui/uianimation", start__12cUIAnimationUcUs);
#ifdef SKIP_ASM
// Mode 0 also sets the screen's start frame; mode 2 plays backwards from the last frame.
void cUIAnimation::start(unsigned char playback, unsigned short FrameNum)
{
    playback &= 7;
    if (playback == 0) {
        mScreenStartFrame = FrameNum;
    }
    if (playback == 2) {
        mFrameDirection = 1;
        mFrameNum = mpAnimHeader->mNumFrames - 1;
    } else {
        mFrameDirection = 0;
        mFrameNum = 0;
    }
}
#endif

INCLUDE_RODATA("ui/uianimation", D_00493D60);

INCLUDE_ASM("ui/uianimation", updateFrame__12cUIAnimationUc);
#ifdef SKIP_ASM
// The low 3 playback bits pick the direction (1 forwards, 2 backwards, 3 there and back);
// bit 3 loops forwards and backwards playback.
void cUIAnimation::updateFrame(unsigned char playback)
{
    if (mpAnimHeader == 0 || (playback & 7) == 0) {
        return;
    }
    switch (playback & 7) {
    case 2:
        mFrameNum--;
        if (mFrameNum < 0) {
            if (playback & 8) {
                mFrameNum = mpAnimHeader->mNumFrames - 1;
            } else {
                mFrameNum = 0;
            }
        }
        break;
    case 1:
        mFrameNum++;
        if (mFrameNum >= mpAnimHeader->mNumFrames) {
            if (!(playback & 8)) {
                mFrameNum = mpAnimHeader->mNumFrames - 1;
            } else {
                mFrameNum = 0;
            }
        }
        break;
    case 3:
        if (mFrameDirection == 0) {
            mFrameNum++;
        } else {
            mFrameNum--;
        }
        if (mFrameDirection == 0 && mFrameNum >= mpAnimHeader->mNumFrames) {
            mFrameDirection = 1;
            mFrameNum = mpAnimHeader->mNumFrames - 1;
        } else if (mFrameDirection == 1 && mFrameNum < 0) {
            mFrameDirection = 0;
            mFrameNum = 0;
        }
        break;
    }
}
#endif

INCLUDE_ASM("ui/uianimation", updateThing__12cUIAnimationP8cUIThingUcUs);
#ifdef SKIP_ASM
// Applies the current frame to the thing. With no playback bits set, the frame follows the screen's frame
// number from the start frame on.
void cUIAnimation::updateThing(cUIThing* pThing, unsigned char playback, unsigned short FrameNum)
{
    unsigned short EvalFrame = mFrameNum;
    if ((playback & 7) == 0 && mScreenStartFrame != 0xFFFF) {
        if (FrameNum < mScreenStartFrame) {
            return;
        }
        EvalFrame = FrameNum - mScreenStartFrame;
        if (mFrameNum == EvalFrame) {
            return;
        }
        mFrameNum = EvalFrame;
    }
    if (mLastFrameEval != EvalFrame) {
        if (EvalFrame < mpAnimHeader->mNumFrames) {
            for (unsigned int i = 0; i < mpAnimHeader->mNumChannels; i++) {
                float value = mpAnimChannels[i].evalAtFrameFloat(EvalFrame);
                pThing->setChannelData(mpAnimChannels[i].getAnimChanType(), value);
            }
        }
        mLastFrameEval = EvalFrame;
    }
}
#endif

