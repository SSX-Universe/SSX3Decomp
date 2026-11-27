#ifndef OBJECT_MODIFIERBLOCK_H
#define OBJECT_MODIFIERBLOCK_H

#include "common.h"

#include "object/transformmodifier.h"
#include "object/effectmodifier.h"
#include "object/railmodifier.h"

#include "object/physicsmodifier.h"

// Texture-scrolling and texture-flipping modifiers: no virtual functions or destructors in retail.
struct tAddUVScrollData;
struct tAddTexFlipData;
struct tInstanceRecord;

// Scrolls an instance's texture coordinates. Size 0x50; only the constructor is declared.
class cUVScrollModifier {
public:
    cUVScrollModifier(const tAddUVScrollData& data);
    cUVScrollModifier(class cBxReplayFrame* frame);
    void update();
    void signal(int signal, float value);

    /* 0x00 */ char Unknown00[0x50];
};

// Flips through an instance's textures. Size 0xE8; only the constructor is declared.
class cTexFlipModifier {
public:
    cTexFlipModifier(const tAddTexFlipData& data, tInstanceRecord* instance);
    void update();
    void signal(int signal, float value);

    /* 0x00 */ char Unknown00[0xE8];
};

// The modifiers attached to a moving object. Names from the PSP build. Only the members used by decompiled
// code are declared.
class tIntersectInfo;

struct tModifierBlock {
    tModifierBlock();
    void preUpdate();
    void render();
    cTransformModifier* getTransformModifier() { return RootTransform; }
    cMoveNode* getParent()
    {
        if (RootTransform != 0) {
            return RootTransform->getParent();
        }
        return 0;
    }
    void applyForce(const tIntersectInfo& info, const t4Vector& force);
    void postUpdate();
    void writeToReplayFrame(class cBxReplayFrame* data);
    bool isComplete();
    void signal(int signal, float value);
    void clearComplete();
    void updateIntersectInfo(tIntersectInfo& info);
    void setBoundBox(const tBoundBox& boundbox);
    void setRadius(float radius);
    float getRadius() const;
    const tBoundBox* getBoundBox() const;
    bool isRootTransformDirty() const;
    void remTransformModifier();
    bool findRail(tResourceID splineId);
    void remRailModifier(tResourceID splineId);
    void remUVScrollModifier();
    void remTexFlipModifier();
    void remPhysicsModifier();
    void fadeEffectModifier();
    void transferEffectModifier(cEffectLink& effect);
    void remEffectModifier();
    void remHaloModifier();

    /* 0x00 */ cTransformModifier* RootTransform;
    /* 0x04 */ cUVScrollModifier* UVScroll;
    /* 0x08 */ cTexFlipModifier* TexFlip;
    /* 0x0C */ cPhysicsModifier* Physics;
    /* 0x10 */ cEffectLink Effect;
    /* 0x1C */ cRailLink Rail;
};

#endif /* OBJECT_MODIFIERBLOCK_H */
