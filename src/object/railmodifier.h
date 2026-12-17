#ifndef OBJECT_RAILMODIFIER_H
#define OBJECT_RAILMODIFIER_H

// The out-of-line copies of this header's inlines (and its vtables) are emitted by
// src/inline/railmodifier_360D40.cpp (#pragma implementation).
#pragma interface

#include "common.h"
#include "wscript/wscriptman.h"
#include "vector.h"
#include "wscript/wscriptnulltype.h"

struct tInstanceRecord;
class cBxReplayFrame;
class cRailSpaceNode;

// What a script asks for to attach a rail to an object (PSP layout).
struct tAddRailData {
    tAddRailData()
    {
        InstId.m_uiRID = 0xFFFFFFFF;
        SplineId.m_uiRID = 0xFFFFFFFF;
    }
    tAddRailData(const WScriptNullType& null)
    {
        InstId.m_uiRID = 0xFFFFFFFF;
        SplineId.m_uiRID = 0xFFFFFFFF;
        Mesh = -1;
        Null = null;
    }

    /* 0x0 */ tResourceID InstId;
    /* 0x4 */ tResourceID SplineId;
    /* 0x8 */ int Mesh;
    /* 0xC */ WScriptNullType Null;
};

// A link in an instance's rail list. Size 0xC, vtable pointer at 0x8. The links of a tModifierBlock are
// zeroed by the block's constructor.
class cRailLink {
public:
    cRailLink() {}
    virtual ~cRailLink() { unlink(); }
    virtual void writeToReplayFrame(cBxReplayFrame* data);
    void add(cRailLink* effect);
    void unlink();
    void append(cRailLink* rail);

    /* 0x0 */ cRailLink* Next;
    /* 0x4 */ cRailLink* Prev;
};

// The saved state of a rail modifier. Size 0x30.
struct cRailModifierState {
    cRailModifierState() { SplineId.m_uiRID = 0xFFFFFFFF; }

    /* 0x00 */ tBoundBox BoundBox;
    /* 0x20 */ tResourceID SplineId;
    /* 0x24 */ int Mesh;
} __attribute__((aligned(16)));

struct tIntersectInfo;

// A rail attached to a moving object. Only the members used by decompiled code are declared.
class cRailModifier : public cRailLink, public cRailModifierState {
public:
    cRailModifier(const tAddRailData& rdata, tInstanceRecord* inst);
    cRailModifier(cBxReplayFrame* data);
    virtual ~cRailModifier();
    // PSP name and signature (the same arguments as cFlexRailNode::splineIntersect).
    void splineIntersect(const t4Vector& minBpos, const t4Vector& maxBpos, const t4Vector& bpos, unsigned int splineFilterMask,
                         bool& hit, float& dist, tIntersectInfo* intInfo);
    virtual void update(); // slot 3: new in this class (cRailLink has only the destructor and writeToReplayFrame)
    void updateBoundBox();
    void buildXform();
    void getInvMat(t4Matrix& mat);
    void writeToReplayFrame(cBxReplayFrame* data);
    virtual void render(); // vtable slot 4, empty in retail

    /* 0x40 */ tInstanceRecord* Instance;
    /* 0x44 */ cRailSpaceNode* Node; // the rail's node in the collision octree
    /* 0x48 */ char Unknown48[0x8];
    /* 0x50 */ t4Matrix XForm; // the inverse of the instance's (or mesh's) world transform
};

// Inline bodies; their out-of-line copies are in inline/railmodifier_360D40.cpp.

inline void cRailLink::writeToReplayFrame(cBxReplayFrame* data) {}

#endif /* OBJECT_RAILMODIFIER_H */
