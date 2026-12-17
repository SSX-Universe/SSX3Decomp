#include "common.h"
#include "ui/uiengine.h"
#include "bx/memman.h"
#include "ui/uithing.h"
#include "ui/uiscreen.h"
#include "ui/uiprogress.h"
#include "ui/uianimation.h"
#include "refpack.h"
#include "realmem.h"

INCLUDE_ASM("ui/uiprogress", _$_11cUIProgress);
#ifdef SKIP_ASM
cUIProgress::~cUIProgress()
{
    delete mpObjBackground;
    delete mpObjKnob;
}
#endif

INCLUDE_ASM("ui/uiprogress", setUIData__11cUIProgressP13tUIBaseObject);
#ifdef SKIP_ASM
void cUIProgress::setUIData(tUIBaseObject* pUIBase)
{
    cUIThing::setUIData(pUIBase);
    mNumValues = 10;
    mBackWidth = 100;
}
#endif

INCLUDE_ASM("ui/uiprogress", render2D__11cUIProgressff);
#ifdef SKIP_ASM
void cUIProgress::render2D(float x, float y)
{
    if (mpObjBackground != 0 && mpObjKnob != 0) {
        float xPos = x + mPosition.Vector.X;
        float yPos = y + mPosition.Vector.Y;
        mpObjBackground->render2D(xPos, yPos);
        mpObjKnob->render2D(xPos, yPos);
    }
}
#endif

INCLUDE_ASM("ui/uiprogress", update__11cUIProgressUs);
#ifdef SKIP_ASM
void cUIProgress::update(unsigned short FrameNum)
{
    if (mpAnim) {
        mpAnim->updateThing(this, mAnimPlaybackStatus, FrameNum);
        mpAnim->updateFrame(mAnimPlaybackStatus);
    }
    if (mpObjKnob != 0) {
        mpObjKnob->update(FrameNum);
    }
    if (mpObjBackground != 0) {
        mpObjBackground->update(FrameNum);
    }
}
#endif

INCLUDE_ASM("ui/uiprogress", setValue__11cUIProgressi);
#ifdef SKIP_ASM
void cUIProgress::setValue(int value)
{
    mValue = value;
    t3Vector size = t3Vector::Zero;
    if (mpObjBackground != 0) {
        mpObjBackground->getSize(size);
    }
    if (mpObjKnob != 0 && mNumValues != 0) {
        bool horizontal = mAttr.mOrientation == 0; // isHorizontal(), inline here
        if (horizontal) {
            size.Vector.X *= static_cast<float>(mValue) / static_cast<float>(mNumValues);
        } else {
            size.Vector.Y *= static_cast<float>(mValue) / static_cast<float>(mNumValues);
        }
        mpObjKnob->setSize(size);
    }
}
#endif

