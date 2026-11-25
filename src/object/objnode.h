#ifndef OBJECT_OBJNODE_H
#define OBJECT_OBJNODE_H

#include "common.h"

class cBxReplayFrame;
struct t4Matrix;

// A node in an object bucket list. Size 0x10; the PS2 build has a word before Next that the PSP build
// doesn't. Virtual order from the retail cObjNode vtable (0x00491F00).
class cObjNode {
public:
    cObjNode() { Next = 0; Prev = 0; }
    cObjNode(const int id);

    virtual ~cObjNode();
    virtual void update();
    virtual void apply();
    virtual void render();
    virtual void renderModel(const t4Matrix* mat, int flags);
    virtual bool compare(const cObjNode* node);
    virtual bool equal(const cObjNode* node);
    virtual unsigned int getSortIndex() const;
    virtual bool hasParent() const;
    virtual bool isType(int type);
    virtual unsigned int getSectionId();
    virtual void writeToReplayFrame(cBxReplayFrame* data);
    virtual void readFromReplayFrame(cBxReplayFrame* data);

    /* 0x0 */ int Unknown0;
    /* 0x4 */ cObjNode* Next;
    /* 0x8 */ cObjNode* Prev;
    // vtable pointer at 0xC
};

#endif /* OBJECT_OBJNODE_H */
