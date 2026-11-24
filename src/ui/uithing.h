#ifndef UI_UITHING_H
#define UI_UITHING_H

#include "common.h"
#include "vector.h"

class cUIAnimation;
class cUIRenderContext;
struct tUIBaseObject;

class cUIThing {
public:
    void render2D(float, float);
    void update(unsigned short FrameNum);
    unsigned short getKeyframerEvent(char event);
    void render3D(cUIRenderContext *);
    void updateLocale();
    void setUIData(tUIBaseObject* data);
    void deleteAnimation();
    void playAnimation(cUIAnimation* anim, unsigned char status, unsigned short frame, bool loop);
    void applyPivot(t3Vector* pos, const t3Vector& size);
    void setPosition(const t3Vector& pos) { mPosition = pos; }
    cUIThing* getObjectByHashName(unsigned int hashName);

    // The PSP build has mHashName at 0x3C.
    // Size 4.
    struct tAttrThing {
        unsigned int mOrientation : 1;
        unsigned int mActive : 1;
        unsigned int mCached : 1;
        unsigned int mEnabled : 1;
        unsigned int mFocused : 1;
        unsigned int mStatic : 1;
        unsigned int mVisible : 1;
        unsigned int mWrap : 1;
        unsigned int mLayer : 5;
        unsigned int mPivot : 6;
    };

    /* 0x00 */ char Unknown00[0xC];
    /* 0x0C */ cUIAnimation* mpAnim;
    /* 0x10 */ unsigned char mAnimPlaybackStatus;
    /* 0x14 */ tAttrThing mAttr;
    /* 0x18 */ char Unknown18[0x20];
    /* 0x38 */ unsigned int mHashName;
    /* 0x3C */ unsigned short* mpEvents;
    /* 0x40 */ char Unknown40[0x4]; // mpParent
    /* 0x44 */ t3Vector mPosition;
};

#endif /* UI_UITHING_H */
