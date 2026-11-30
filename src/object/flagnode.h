#ifndef OBJECT_FLAGNODE_H
#define OBJECT_FLAGNODE_H

#include "common.h"
#include "object/objnode.h"
#include "object/instancenode.h"
#include "vector.h"
#include "wscript/wscriptman.h"

struct tInstanceRecord;

// The debug switches for flags. Only what decompiled code uses is declared.
class cFlags {
public:
    static int EnableUpdate() { return m_EnableUpdate; }
    static int m_EnableUpdate;
    static int m_EnableRender;
};

// A grid of vertices drawn by the graphics manager (PSP size 0x8). Vtable pointer at 0x4; the virtual order is
// the PSP build's.
class cGridMesh {
public:
    /* 0x0 */ char Unknown0[0x4];
    virtual ~cGridMesh();
    virtual bool IsOk();
    virtual void Update(t3Vector* verts);
};

// How a kind of flag moves (PSP layout). Size 0x58.
struct tFlagState {
    /* 0x00 */ char mBaseSideHeld;
    /* 0x01 */ char mOppositeSideHeld;
    /* 0x02 */ char mPerpSideHeld;
    /* 0x03 */ char mOverSaturate;
    /* 0x04 */ float mSpeed[4];
    /* 0x14 */ float mMagnitude[4];
    /* 0x24 */ float mFrequency[4];
    /* 0x34 */ t3Vector mLowWindMovement;
    /* 0x40 */ t3Vector mHighWindMovement;
    /* 0x4C */ float mMinWindFactor;
    /* 0x50 */ float mUScrollRate;
    /* 0x54 */ float mVScrollRate;
};

// What identifies a set's kind of flag and how many flags it holds. Size 0x60.
struct tFlagSetState {
    tFlagSetState();

    /* 0x00 */ tFlagState mFlagData;
    /* 0x58 */ tResourceID mModelID;
    /* 0x5C */ int mCurrentNumInstances;
};

// One set of flags of the same kind. Size 0x188. Only the members used by decompiled code are declared.
class cFlagSet : public tFlagSetState {
public:
    cFlagSet();
    void update();
    void updateGrid(t3Vector* verts);
    void render();
    void writeToReplayFrame(cBxReplayFrame* frame);
    void readFromReplayFrame(cBxReplayFrame* frame);
    void CreateMesh(tInstanceRecord* instance);
    bool Empty() { return mCurrentNumInstances == 0; }
    bool RemoveFlag(tInstanceRecord* instance);
    void PurgeMesh();

    bool SameKind(tFlagState* state, tInstanceRecord* instance);
    void AddFlag(tFlagState* state, tInstanceRecord* instance);

    // The sets take turns updating their grids, over two frames.
    static int mgFrameToUpdateGridCounter;

    /* 0x60 */ cGridMesh* mGridMesh;
    /* 0x64 */ char Unknown64[0x10];
    /* 0x74 */ t3Vector* mVerts;
    /* 0x78 */ float mFlagTime[4];
    /* 0x88 */ float mScrollU;
    /* 0x8C */ float mScrollV;
    /* 0x90 */ int mFrameToUpdateGrid;
    /* 0x94 */ tInstanceRecord* mInstances[60];
    // vtable pointer at 0x184
    virtual ~cFlagSet();
};

// Keeps all the flags of the world. Only the members used by decompiled code are declared.
class cFlagManager : public cObjNode {
public:
    cFlagManager(int id);
    ~cFlagManager();
    virtual void render();
    virtual void writeToReplayFrame(cBxReplayFrame* frame);
    virtual void readFromReplayFrame(cBxReplayFrame* frame);
    void update();
    void AddFlag(tInstanceRecord* instance, tFlagState* state);
    void RemoveFlag(tInstanceRecord* instance);

    /* 0x10 */ float mCurrentWindFactor;
    /* 0x14 */ float mWindBase;
    /* 0x18 */ float mWindDelta;
    /* 0x1C */ float mWindTime;
    /* 0x20 */ cFlagSet mFlagSets[15];
};

struct tMakeFlagData;

// A flag instance (PSP name). Only the constructor decompiled code uses is declared.
class cFlagNode : public cInstanceNode {
public:
    cFlagNode(const int id, tInstanceRecord* instance, tMakeFlagData* data);
};

#endif /* OBJECT_FLAGNODE_H */
