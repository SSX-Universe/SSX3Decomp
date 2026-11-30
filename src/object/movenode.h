#ifndef OBJECT_MOVENODE_H
#define OBJECT_MOVENODE_H

#include "common.h"
#include "object/instancenode.h"
#include "wscript/wscriptman.h"

struct tModifierBlock;
struct tMaterialBlockRecord;

// The settings of a particle burst. Size 0xE0 in the PSP build; the fields aren't needed yet.
struct tAddParticleData {
    char Unknown00[0xE0];
};

// What a script asks for to fade an object.
struct tAddFadeData {
    tAddFadeData()
    {
        InstId.m_ID = 0xFFFFFFFF;
    }
    tAddFadeData(const WScriptNullType& null)
    {
        InstId.m_ID = 0xFFFFFFFF;
        Fade = 1.0f;
        Null = null;
    }

    /* 0x0 */ tResourceID InstId;
    /* 0x4 */ float Fade;
    /* 0x8 */ WScriptNullType Null;
};

// What a script asks for to debounce an object.
struct tAddDebounceData {
    tAddDebounceData()
    {
        InstId.m_ID = 0xFFFFFFFF;
    }
    tAddDebounceData(const WScriptNullType& null)
    {
        InstId.m_ID = 0xFFFFFFFF;
        Time = 1.0f;
        Null = null;
    }

    /* 0x0 */ tResourceID InstId;
    /* 0x4 */ float Time;
    /* 0x8 */ WScriptNullType Null;
};

// A moving object in the world. Only the members used by decompiled code are declared (PS2 offsets; the PSP
// build has ModifierBlock at 0x18). Virtual order from the retail vtable (0x00491028, 51 slots): slots 47-51
// are its new virtuals (slot 48 is setupOverlapSystem by symbol; the others follow the PSP declaration order).
class cUVScrollModifier;
class cTexFlipModifier;
class cPhysicsModifier;
class cEffectModifier;
class cTransformModifier;
class cWorldIntersectType;
class tIntersectInfo;
class cRailModifier;
struct tAddUVScrollData;
struct tAddTexFlipData;
struct tAddBoostData;
struct tAddHaloData;
struct tAddRailData;
struct tAddMultiSplineData;
struct tAddRollerData;
struct tAddSplineData;
struct tParticleData;
struct tCollideInfo;
class cMoveNode : public cInstanceNode {
public:
    cMoveNode(const int id, tObjNodeType type, tInstanceRecord* instance);
    cMoveNode(const int id, cBxReplayFrame* data);
    virtual ~cMoveNode();

    void addParticle(tAddParticleData* data);
    void addPosition(const t4Vector& position);
    void addSpline(const tAddSplineData& data);
    void addDynamicParticle(tParticleData* data, int mesh, const t4Vector& offset);
    void addMagnet(const t4Matrix& transform, float radius, float strength);
    void addParent(tInstanceRecord* parent, int mesh, const t4Vector& offset);
    void addUVScroll(const tAddUVScrollData& data);
    void addTexFlip(const tAddTexFlipData& data);
    void addBoost(const tAddBoostData& data);
    void addHalo(const tAddHaloData& data);
    void addRailModifier(cRailModifier* modifier);
    void addRail(const tAddRailData& data);
    void addAvaSpline(tInstanceRecord* instance); // the argument is unused
    void addRoller(const tAddRollerData& data, const tIntersectInfo* intersect, const tCollideInfo* collide);
    void transferFromOld(cInstanceNode* oldNode);
    void addPosition(const t4Matrix& transform);
    void onCollide(const tCollideInfo* collide, const tIntersectInfo* intersect, cBeing* being);
    virtual int incFocusCount(tInstanceRecord* instance);
    virtual int decFocusCount(tInstanceRecord* instance);
    void addFade(const tAddFadeData& data);
    void addDebounce(const tAddDebounceData& data);
    void addModifierBlock();
    void preUpdateModifierBlock();
    bool hasIntersect() const;
    virtual void renderModel(const t4Matrix* animMats, int flags);
    // The modifier block's texture matrix and material block (PSP names).
    bool hasTextureMat() const;
    const t4Matrix* getTextureMat(t4Matrix& mat) const;
    bool hasMaterialBlock() const;
    const tMaterialBlockRecord* getMaterialBlock() const;
    cTransformModifier* getTransformModifier() const;
    int getParentMesh() const;
    int intersect(cWorldIntersectType& type, tIntersectInfo* info, int mesh, int flags);
    void transferEffectModifier(cMoveNode* node);
    bool shouldRebound();
    bool hasFocusCount() const;
    int getFocusCount() const;
    void postUpdateModifierBlock();
    void updateIntersectInfo(tIntersectInfo& info);
    void setDebounce(float time);
    void addSpline(const tAddMultiSplineData& data);
    void addUVScrollModifier(cUVScrollModifier* modifier);
    void addTexFlipModifier(cTexFlipModifier* modifier);
    void addPhysicsModifier(cPhysicsModifier* modifier);
    void addEffectModifier(cEffectModifier* modifier);
    void addTransformModifier(cTransformModifier* modifier);

    // cInstanceNode slots 24 and 25.
    virtual const t4Matrix* getRootTransform();
    virtual const t4Matrix* getRootTransform(tInstanceRecord* instance);
    virtual const t4Matrix* getInstAnimMats(tInstanceRecord* instance);
    virtual void signal(int signal, float value);
    virtual void update();
    virtual bool hasBoundBox();
    virtual const tBoundBox* getBoundBox() const;
    virtual void updateAnimState();
    virtual void setupOverlapSystem();
    virtual void restoreOverlapSystem();
    virtual void updateOverlapSystem();
    virtual void apply(); // cObjNode slot 3: updates the overlap system
    virtual void updateRootTransform();
    virtual bool isMoveNode();
    virtual void writeToReplayFrame(cBxReplayFrame* data);
    virtual void applyForce(const tIntersectInfo& info, const t4Vector& force);

    /* 0x1C */ tModifierBlock* ModifierBlock;
    /* 0x20 */ int Debounce;
    /* 0x24 */ float Fade;
    /* 0x28 */ bool TransferHack;
};

// A solid object instance (PSP name). Only the constructor decompiled code uses is declared.
class cObjectNode : public cMoveNode {
public:
    cObjectNode(const int id, tInstanceRecord* instance, int solid, bool forceVisible);
    cObjectNode(const int id, cBxReplayFrame* data);
    virtual void writeToReplayFrame(cBxReplayFrame* data);
};

#endif /* OBJECT_MOVENODE_H */
