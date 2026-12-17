#ifndef OBJECT_COUNTERNODE_H
#define OBJECT_COUNTERNODE_H

#pragma interface

#include "common.h"
#include "object/instancenode.h"
#include "bx/replayframe.h"

struct tMakeCounterData;

// A counter node's saved state (PSP layout). Size 0x8.
class cCounterNodeState {
public:
    /* 0x0 */ int Count;
    /* 0x4 */ int Counted;
};

// An instance that counts its collisions (PSP name). Only what decompiled code uses is declared.
class cCounterNode : public cInstanceNode, public cCounterNodeState {
public:
    cCounterNode(const int bucket, tInstanceRecord* pInst, tMakeCounterData* cdata);
    cCounterNode(const int bucket, cBxReplayFrame* data);
    virtual ~cCounterNode();
    virtual void update();
    virtual void writeToReplayFrame(cBxReplayFrame* data);
    virtual void signal(int signal, float arg);
};

// Inline bodies (their out-of-line copies are in inline/counternode_361530).
inline cCounterNode::~cCounterNode()
{
}

#endif /* OBJECT_COUNTERNODE_H */
