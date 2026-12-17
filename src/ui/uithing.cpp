#include "common.h"
#include "ui/uiscreen.h"
#include "ui/uithread.h"
#include "vector.h"
#include "ui/uianimation.h"
#include "ui/uithing.h"

INCLUDE_ASM("ui/uithing", __8cUIThingP9cUIScreenP8cUIThing);
#ifdef SKIP_ASM
cUIThing::cUIThing(cUIScreen* pScreen, cUIThing* pParent)
    : mpAnim(0), mAnimPlaybackStatus(0)
{
    mMiscData = 0;
    mColour.A = 1.0f;
    mColour.R = 1.0f;
    mColour.G = 1.0f;
    mColour.B = 1.0f;
    mAngle = t3Vector::Zero;
    mHashName = 0;
    mpEvents = 0;
    mpParent = pParent;
    mPosition = t3Vector::Zero;
    mScale.Vector.X = 1.0f;
    mScale.Vector.Y = 1.0f;
    mScale.Vector.Z = 1.0f;
    mpScreen = pScreen;
    mSize = t3Vector::Zero;
    mSound[0] = 4;
    mSound[1] = 6;
}
#endif

INCLUDE_ASM("ui/uithing", _$_8cUIThing);
#ifdef SKIP_ASM
cUIThing::~cUIThing()
{
    delete mpAnim;
}
#endif

INCLUDE_ASM("ui/uithing", playAnimation__8cUIThingP12cUIAnimationUcUsb);
#ifdef SKIP_ASM
void cUIThing::playAnimation(cUIAnimation* pAnim, unsigned char playback, unsigned short FrameNum, bool expire)
{
    if (mpAnim != pAnim)
    {
        deleteAnimation();
    }
    mAnimPlaybackStatus = playback;
    mpAnim = pAnim;
    mpAnim->start(mAnimPlaybackStatus, FrameNum);
}
#endif

INCLUDE_ASM("ui/uithing", deleteAnimation__8cUIThing);
#ifdef SKIP_ASM
void cUIThing::deleteAnimation()
{
    if (mpAnim)
    {
        delete mpAnim;
        mpAnim = 0;
    }
}
#endif

INCLUDE_ASM("ui/uithing", setFrameByPercent__8cUIThingf);
#ifdef SKIP_ASM
void cUIThing::setFrameByPercent(float percent)
{
    if (mpAnim)
    {
        float frame = mpAnim->getNumFrames() * percent;
        mpAnim->setFrameNumber(static_cast<short>(frame));
    }
}
#endif

INCLUDE_ASM("ui/uithing", isLastAnimFrame__8cUIThing);
#ifdef SKIP_ASM
bool cUIThing::isLastAnimFrame()
{
    if (mpAnim)
    {
        return mpAnim->isLastFrame();
    }
    return false;
}
#endif

INCLUDE_ASM("ui/uithing", setUIData__8cUIThingP13tUIBaseObject);
#ifdef SKIP_ASM
void cUIThing::setUIData(tUIBaseObject* pObj)
{
    setHashName(pObj->mHashID);
    setDrawLayer(pObj->mBaseFlags & 0x1F);
    setOrientation(static_cast<tOrientation>(static_cast<int>((pObj->mBaseFlags & 0x40) != 0)));
    setVisible((pObj->mBaseFlags & 0x200) != 0);
    setWrap((pObj->mBaseFlags & 0x80) != 0);
    mpEvents = pObj->mEventAnims;
}
#endif

INCLUDE_ASM("ui/uithing", applyPivot__8cUIThingP8t3VectorRC8t3Vector);
#ifdef SKIP_ASM
// Moves a position from the pivot point to the top left: the pivot bits pick top/middle/bottom (0x1, 0x4)
// and left/centre/right (0x8, 0x20).
void cUIThing::applyPivot(t3Vector* pNewPosition, const t3Vector& size)
{
    unsigned char pivot = mAttr.mPivot;
    if ((pivot & 0x1) == 0)
    {
        if (pivot & 0x4)
        {
            float height = size.Vector.Y;
            pNewPosition->Vector.Y -= height;
        }
        else
        {
            pNewPosition->Vector.Y -= size.Vector.Y * 0.5f;
        }
    }
    if ((pivot & 0x8) == 0)
    {
        if (pivot & 0x20)
        {
            pNewPosition->Vector.X -= size.Vector.X;
        }
        else
        {
            pNewPosition->Vector.X -= size.Vector.X * 0.5f;
        }
    }
}
#endif

INCLUDE_ASM("ui/uithing", getEngine__8cUIThing);
#ifdef SKIP_ASM
cUIEngine* cUIThing::getEngine()
{
    return mpScreen->getEngine();
}
#endif

INCLUDE_ASM("ui/uithing", getObjectByHashName__8cUIThingUi);
#ifdef SKIP_ASM
cUIThing* cUIThing::getObjectByHashName(unsigned int hashname)
{
    if (mHashName == hashname)
    {
        return this;
    }
    return 0;
}
#endif

INCLUDE_ASM("ui/uithing", getKeyframerEvent__8cUIThingc);
#ifdef SKIP_ASM
unsigned short cUIThing::getKeyframerEvent(char e)
{
    if (mpEvents)
    {
        return mpEvents[e];
    }
    return 0xFFFF;
}
#endif

INCLUDE_ASM("ui/uithing", playKeyframerEvent__8cUIThingc);
#ifdef SKIP_ASM
// Starts a thread at the event's keyframe, if the thing has that event and a screen.
bool cUIThing::playKeyframerEvent(char event)
{
    if (mpEvents)
    {
        if (mpEvents[event] != 0xFFFF && mpScreen)
        {
            mpScreen->playFrame(mpEvents[event], cUIThread::kTHREAD_NORMAL);
            return true;
        }
    }
    return false;
}
#endif

INCLUDE_ASM("ui/uithing", update__8cUIThingUs);
#ifdef SKIP_ASM
void cUIThing::update(unsigned short FrameNum)
{
    if (mpAnim)
    {
        mpAnim->updateThing(this, mAnimPlaybackStatus, FrameNum);
        mpAnim->updateFrame(mAnimPlaybackStatus);
    }
}
#endif

INCLUDE_ASM("ui/uithing", setChannelData__8cUIThingUsf);
#ifdef SKIP_ASM
void cUIThing::setChannelData(unsigned short channel, float data)
{
    switch (channel) {
    case 0:
        mPosition.Vector.X = data;
        break;
    case 1:
        mPosition.Vector.Y = data;
        break;
    case 9:
        mScale.Vector.X = data * (1.0f / 100.0f);
        break;
    case 10:
        mScale.Vector.Y = data * (1.0f / 100.0f);
        break;
    case 3:
        mAngle.Vector.X = data * (3.14f / 180.0f);
        break;
    case 4:
        mAngle.Vector.Y = data * (3.14f / 180.0f);
        break;
    case 5:
        mAngle.Vector.Z = data * (3.14f / 180.0f);
        break;
    case 12:
        setPivot(static_cast<unsigned char>(data));
        break;
    case 13:
        mColour.A = data * (1.0f / 255.0f);
        break;
    case 14:
        mColour.R = data * (1.0f / 255.0f);
        break;
    case 15:
        mColour.G = data * (1.0f / 255.0f);
        break;
    case 16:
        mColour.B = data * (1.0f / 255.0f);
        break;
    case 6:
        mSize.Vector.X = data;
        break;
    case 7:
        mSize.Vector.Y = data;
        break;
    }
}
#endif

INCLUDE_ASM("ui/uithing", setChannelDataKCP__8cUIThingUiPs);
#ifdef SKIP_ASM
// setChannelData for a keyframe packet's (channel, value) pairs.
void cUIThing::setChannelDataKCP(unsigned int NumChannels, short* pPtr)
{
    for (unsigned int i = 0; i < NumChannels; i++, pPtr += 2) {
        float value = pPtr[1];
        switch (pPtr[0]) {
        case 0:
            mPosition.Vector.X = value;
            break;
        case 1:
            mPosition.Vector.Y = value;
            break;
        case 9:
            mScale.Vector.X = value * (1.0f / 100.0f);
            break;
        case 10:
            mScale.Vector.Y = value * (1.0f / 100.0f);
            break;
        case 3:
            mAngle.Vector.X = value * (3.14f / 180.0f);
            break;
        case 4:
            mAngle.Vector.Y = value * (3.14f / 180.0f);
            break;
        case 5:
            mAngle.Vector.Z = value * (3.14f / 180.0f);
            break;
        case 12:
            setPivot(static_cast<unsigned char>(value));
            break;
        case 13:
            mColour.A = value * (1.0f / 255.0f);
            break;
        case 14:
            mColour.R = value * (1.0f / 255.0f);
            break;
        case 15:
            mColour.G = value * (1.0f / 255.0f);
            break;
        case 16:
            mColour.B = value * (1.0f / 255.0f);
            break;
        case 6:
            mSize.Vector.X = value;
            break;
        case 7:
            mSize.Vector.Y = value;
            break;
        }
    }
}
#endif

INCLUDE_ASM("ui/uithing", getAbsPosition__C8cUIThingR8t3Vector);
#ifdef SKIP_ASM
void cUIThing::getAbsPosition(t3Vector& pos) const
{
    getPosition(pos);
    for (cUIThing* parent = mpParent; parent; parent = parent->mpParent)
    {
        t3Vector parentPos;
        parent->getPosition(parentPos);
        pos.Vector.X += parentPos.Vector.X;
        pos.Vector.Y += parentPos.Vector.Y;
        pos.Vector.Z += parentPos.Vector.Z;
    }
}
#endif

INCLUDE_ASM("ui/uithing", getSound__C8cUIThingc);
#ifdef SKIP_ASM
int cUIThing::getSound(char s) const
{
    return mSound[s];
}
#endif

INCLUDE_ASM("ui/uithing", setSound__8cUIThingci);
#ifdef SKIP_ASM
void cUIThing::setSound(char s, int SoundID)
{
    mSound[s] = SoundID;
}
#endif

