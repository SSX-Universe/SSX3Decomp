#ifndef OBJECT_DEBOUNCENODE_H
#define OBJECT_DEBOUNCENODE_H

#include "common.h"
#include "object/movenode.h"

class cBxReplayFrame;

// A node that ignores further collisions for a while. Retail vtable D_004906F0. Only the members used by
// decompiled code are declared.
class cDebounceNode : public cMoveNode {
public:
    cDebounceNode(const int id, cBxReplayFrame* data);

    virtual bool updateNode();

    /* 0x2C */ int Life; // PSP 0x28
    /* 0x30 */ int Type;
};

#endif /* OBJECT_DEBOUNCENODE_H */
