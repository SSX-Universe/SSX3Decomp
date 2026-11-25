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

// A node with a type and root-transform flags (cTypeObjNodeState). Size 0x14 (PSP 0x10). Virtual order from
// the retail cTypeObjNode vtable (0x00491E80): it adds one slot (14) to cObjNode's.
class cTypeObjNode : public cObjNode {
public:
    virtual bool shouldRebound();

    /* 0x10 */ char Unknown10[0x4]; // cTypeObjNodeState base: ObjNodeType, Flags
};

// A node with a render sort index (cSortObjNodeState). Size 0x18 (PSP 0x14). Its retail vtable (0x00491E00)
// adds no slots.
class cSortObjNode : public cTypeObjNode {
public:
    /* 0x14 */ char Unknown14[0x4]; // cSortObjNodeState base
};

// Keeps the objects in buckets. Each bucket has a main list (Head..Tail) and a list of nodes waiting
// to be added (AddHead..AddTail), each bounded by sentinel nodes. Size 0xC.
class cBucketMan {
public:
    // One bucket. Size 0x44 (0x34 in the PSP build, whose cObjNode is smaller).
    struct tBucketHeader {
        /* 0x00 */ int Flags;
        /* 0x04 */ cObjNode Head;
        /* 0x14 */ cObjNode Tail;
        /* 0x24 */ cObjNode AddHead;
        /* 0x34 */ cObjNode AddTail;
    };

    cObjNode* first(int bucket);
    cObjNode* next(cObjNode* node, const int bucket);
    cObjNode* addfirst(int bucket);
    cObjNode* last(int bucket);
    cObjNode* prev(cObjNode* node, const int bucket);
    void purgeBucket(int bucket);
    void purge();

    /* 0x0 */ int NumBuckets;
    /* 0x4 */ tBucketHeader* Buckets;
    /* 0x8 */ int Count;
};

#endif /* OBJECT_OBJNODE_H */
