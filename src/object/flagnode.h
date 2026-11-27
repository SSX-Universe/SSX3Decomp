#ifndef OBJECT_FLAGNODE_H
#define OBJECT_FLAGNODE_H

#include "common.h"
#include "object/objnode.h"
#include "vector.h"
#include "wscript/wscriptman.h"

struct tInstanceRecord;
class cGridMesh;

// How a kind of flag moves (members used so far; PSP size 0x58).
struct tFlagState {
    /* 0x00 */ char Unknown00[0x58];
};

// One set of flags of the same kind. Size 0x188. Only the members used by decompiled code are declared.
class cFlagSet {
public:
    cFlagSet();
    void render();
    void writeToReplayFrame(cBxReplayFrame* frame);
    void readFromReplayFrame(cBxReplayFrame* frame);
    bool Empty() { return mCurrentNumInstances == 0; }
    bool RemoveFlag(tInstanceRecord* instance);
    void PurgeMesh();

    bool SameKind(tFlagState* state, tInstanceRecord* instance);

    /* 0x00 */ tFlagState mFlagData;
    /* 0x58 */ tResourceID mModelID;
    /* 0x5C */ int mCurrentNumInstances;
    /* 0x60 */ cGridMesh* mGridMesh;
    /* 0x64 */ char Unknown64[0x10];
    /* 0x74 */ t3Vector* mVerts;
    /* 0x78 */ char Unknown78[0x10C];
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
    void RemoveFlag(tInstanceRecord* instance);

    /* 0x10 */ float mCurrentWindFactor;
    /* 0x14 */ float mWindBase;
    /* 0x18 */ float mWindDelta;
    /* 0x1C */ float mWindTime;
    /* 0x20 */ cFlagSet mFlagSets[15];
};

#endif /* OBJECT_FLAGNODE_H */
