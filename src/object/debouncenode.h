#ifndef OBJECT_DEBOUNCENODE_H
#define OBJECT_DEBOUNCENODE_H

#include "common.h"
#include "wscript/wscriptnulltype.h"
#include "object/movenode.h"

class cBxReplayFrame;

// What a script asks for to make a debounce node (PSP layout; only the members used so far).
struct tMakeDebounceData {
    tMakeDebounceData()
    {
        InstId.m_ID = 0xFFFFFFFF;
    }
    tMakeDebounceData(const WScriptNullType& null)
    {
        InstId.m_ID = 0xFFFFFFFF;
        Time = 1.0f;
        Type = 1;
        Visible = -1;
        Null = null;
    }

    /* 0x00 */ tResourceID InstId;
    /* 0x04 */ float Time;
    /* 0x08 */ int Type;
    /* 0x0C */ int Visible;
    /* 0x10 */ WScriptNullType Null;
};

// A node that ignores further collisions for a while. Retail vtable D_004906F0. Only the members used by
// decompiled code are declared.
class cDebounceNode : public cMoveNode {
public:
    virtual ~cDebounceNode();
    cDebounceNode(const int id, tInstanceRecord* instance, const tMakeDebounceData* data, cInstanceNode* oldNode);
    cDebounceNode(const int id, cBxReplayFrame* data);

    virtual bool updateNode();
    virtual void loseFocus();
    virtual void signal(int signal, float value);
    virtual void writeToReplayFrame(cBxReplayFrame* data);
    virtual void expire(const bool runScript);
    virtual void onCollide(const tCollideInfo* collide, const tIntersectInfo* intersect, cBeing* being);

    /* 0x2C */ int Life; // PSP 0x28
    /* 0x30 */ int Type;
};

#endif /* OBJECT_DEBOUNCENODE_H */
