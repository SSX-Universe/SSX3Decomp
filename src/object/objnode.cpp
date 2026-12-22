#include "common.h"
#include "bx/replayframe.h"
#include "object/objnode.h"
#include "bx/memman.h"

// The live node count of each type (this unit's .data).
int cTypeObjNode::ObjNodeCount[kNumObjNodeType] = { 0 };

#ifdef SKIP_ASM
// The next sort keys handed out (gp-addressed commons).
unsigned int cSortObjNode::ObjNodeSortIndex;
unsigned int cSortObjNode::ObjNodeNoSortIndex;
#endif

#ifndef SKIP_ASM
// This unit's .sdata string literals, for its functions linked from asm.
char D_004A4020[] = "Buckets";
#endif

INCLUDE_ASM("object/objnode", __8cObjNodei);
#ifdef SKIP_ASM
cObjNode::cObjNode(const int bucket)
{
    gBucketMan.add(this, bucket);
}
#endif

INCLUDE_ASM("object/objnode", __8cObjNodeiP14cBxReplayFrame);
#ifdef SKIP_ASM
// Used when a node is rebuilt from a replay; the base node reads nothing.
cObjNode::cObjNode(const int bucket, cBxReplayFrame* data)
{
    gBucketMan.add(this, bucket);
}
#endif

INCLUDE_ASM("object/objnode", _$_8cObjNode);
#ifdef SKIP_ASM
cObjNode::~cObjNode()
{
    gBucketMan.remove(this);
}
#endif

INCLUDE_ASM("object/objnode", __12cTypeObjNodei12tObjNodeType);
#ifdef SKIP_ASM
// Counts the nodes of each type.
cTypeObjNode::cTypeObjNode(const int bucket, tObjNodeType type) : cObjNode(bucket)
{
    ObjNodeType = type;
    Flags = 0;
    ObjNodeCount[ObjNodeType]++;
}
#endif

INCLUDE_ASM("object/objnode", __12cTypeObjNodeiP14cBxReplayFrame);
#ifdef SKIP_ASM
cTypeObjNode::cTypeObjNode(const int bucket, cBxReplayFrame* data) : cObjNode(bucket, data)
{
    data->read(reinterpret_cast<char*>(&ObjNodeType), 4); // ObjNodeType and Flags
    ObjNodeCount[ObjNodeType]++;
}
#endif

INCLUDE_ASM("object/objnode", _$_12cTypeObjNode);
#ifdef SKIP_ASM
cTypeObjNode::~cTypeObjNode()
{
    ObjNodeCount[ObjNodeType]--;
}
#endif

INCLUDE_ASM("object/objnode", __12cSortObjNodei12tObjNodeType);
#ifdef SKIP_ASM
// Dead nodes are numbered separately from the others.
cSortObjNode::cSortObjNode(const int bucket, tObjNodeType type) : cTypeObjNode(bucket, type)
{
    if (type == ATYPE_DEAD) {
        SortIndex = nextNoSortIndex();
    } else {
        SortIndex = nextSortIndex();
    }
}
#endif

INCLUDE_ASM("object/objnode", __12cSortObjNodeiP14cBxReplayFrame);
#ifdef SKIP_ASM
cSortObjNode::cSortObjNode(const int bucket, cBxReplayFrame* data) : cTypeObjNode(bucket, data)
{
    data->read(reinterpret_cast<char*>(&SortIndex), 4);
}
#endif

INCLUDE_ASM("object/objnode", _$_12cSortObjNode);
#ifdef SKIP_ASM
cSortObjNode::~cSortObjNode()
{
}
#endif

INCLUDE_ASM("object/objnode", writeToReplayFrame__12cTypeObjNodeP14cBxReplayFrame);
#ifdef SKIP_ASM
// Saves the type and root-transform flags.
void cTypeObjNode::writeToReplayFrame(cBxReplayFrame* data)
{
    data->write(reinterpret_cast<const char*>(&ObjNodeType), 4);
}
#endif

INCLUDE_ASM("object/objnode", writeToReplayFrame__12cSortObjNodeP14cBxReplayFrame);
#ifdef SKIP_ASM
void cSortObjNode::writeToReplayFrame(cBxReplayFrame* data)
{
    cTypeObjNode::writeToReplayFrame(data);
    data->write(reinterpret_cast<const char*>(&SortIndex), 4);
}
#endif

INCLUDE_ASM("object/objnode", __10cBucketMan);
#ifdef SKIP_ASM
cBucketMan::cBucketMan()
{
    Buckets = 0;
    NumBuckets = 0;
}
#endif

INCLUDE_ASM("object/objnode", init__10cBucketMani);
#ifdef SKIP_ASM
void cBucketMan::init(int numBuckets)
{
    Buckets = new ("Buckets", 0, 0) tBucketHeader[numBuckets];
    NumBuckets = numBuckets;
    for (int i = 0; i < NumBuckets; i++) {
        Buckets[i].Head.Next = &Buckets[i].Tail;
        Buckets[i].Head.Prev = 0;
        Buckets[i].Tail.Next = 0;
        Buckets[i].Tail.Prev = &Buckets[i].Head;
        Buckets[i].AddHead.Next = &Buckets[i].AddTail;
        Buckets[i].AddHead.Prev = 0;
        Buckets[i].AddTail.Next = 0;
        Buckets[i].AddTail.Prev = &Buckets[i].AddHead;
        Buckets[i].Flags = 0;
    }
}
#endif

INCLUDE_ASM("object/objnode", purge__10cBucketMan);
#ifdef SKIP_ASM
void cBucketMan::purge()
{
    for (int i = 0; i < NumBuckets; i++) {
        purgeBucket(i);
    }
    delete[] Buckets;
    Buckets = 0;
    NumBuckets = 0;
}
#endif

INCLUDE_ASM("object/objnode", add__10cBucketManP8cObjNodei);
#ifdef SKIP_ASM
// Links a node in at the front of the main list of a bucket, or of its waiting list while flag 1 is set.
void cBucketMan::add(cObjNode* node, const int bucket)
{
    if (Buckets[bucket].Flags & 1) {
        node->Next = Buckets[bucket].AddHead.Next;
        Buckets[bucket].AddHead.Next->Prev = node;
        node->Prev = &Buckets[bucket].AddHead;
        Buckets[bucket].AddHead.Next = node;
    } else {
        node->Next = Buckets[bucket].Head.Next;
        Buckets[bucket].Head.Next->Prev = node;
        node->Prev = &Buckets[bucket].Head;
        Buckets[bucket].Head.Next = node;
    }
}
#endif

INCLUDE_ASM("object/objnode", mergeBucket__10cBucketMani);
#ifdef SKIP_ASM
// Moves the waiting nodes into the main list in sorted order; a node equal to one already there replaces it.
void cBucketMan::mergeBucket(int bucket)
{
    cObjNode* node = addfirst(bucket);
    while (node != 0) {
        cObjNode* waiting = addnext(node, bucket);
        node->Prev->Next = node->Next;
        node->Next->Prev = node->Prev;
        cObjNode* other;
        for (other = last(bucket); other != 0; other = prev(other, bucket)) {
            if (node->compare(other)) {
                if (node->equal(other)) {
                    node->Next = other->Next;
                    other->Next->Prev = node;
                    node->Prev = other->Prev;
                    other->Prev->Next = node;
                    other->Next = 0;
                    other->Prev = 0;
                    delete other;
                } else {
                    node->Next = other->Next;
                    other->Next->Prev = node;
                    node->Prev = other;
                    other->Next = node;
                }
                break;
            }
        }
        if (other == 0) {
            node->Next = Buckets[bucket].Head.Next;
            Buckets[bucket].Head.Next->Prev = node;
            node->Prev = &Buckets[bucket].Head;
            Buckets[bucket].Head.Next = node;
        }
        node = waiting;
    }
}
#endif

INCLUDE_ASM("object/objnode", remove__10cBucketManP8cObjNode);
#ifdef SKIP_ASM
// Unlinks a node from its bucket list; nodes that aren't linked are left alone.
void cBucketMan::remove(cObjNode* node)
{
    if (node->Next != 0 && node->Prev != 0) {
        node->Prev->Next = node->Next;
        node->Next->Prev = node->Prev;
    }
}
#endif

INCLUDE_ASM("object/objnode", unlink__10cBucketManP8cObjNode);
#ifdef SKIP_ASM
void cBucketMan::unlink(cObjNode* node)
{
    remove(node);
    node->Next = 0;
    node->Prev = 0;
}
#endif

INCLUDE_ASM("object/objnode", first__10cBucketMani);
#ifdef SKIP_ASM
// Returns the first node in a bucket's main list, or 0 when the list is empty.
cObjNode* cBucketMan::first(int bucket)
{
    cObjNode* n = Buckets[bucket].Head.Next;

    if (n == &Buckets[bucket].Tail) {
        return 0;
    }
    return n;
}
#endif

INCLUDE_ASM("object/objnode", last__10cBucketMani);
#ifdef SKIP_ASM
// The last node of the bucket's main list, or 0 when it is empty.
cObjNode* cBucketMan::last(int bucket)
{
    cObjNode* n = Buckets[bucket].Tail.Prev;
    return n == &Buckets[bucket].Head ? 0 : n;
}
#endif

INCLUDE_ASM("object/objnode", next__10cBucketManP8cObjNodei);
#ifdef SKIP_ASM
// The node after node in the bucket's main list, or 0 at the Tail sentinel.
cObjNode* cBucketMan::next(cObjNode* node, const int bucket)
{
    cObjNode* n = node->Next;
    return n == &Buckets[bucket].Tail ? 0 : n;
}
#endif

INCLUDE_ASM("object/objnode", prev__10cBucketManP8cObjNodei);
#ifdef SKIP_ASM
// The node before node in the bucket's main list, or 0 at the Head sentinel.
cObjNode* cBucketMan::prev(cObjNode* node, const int bucket)
{
    cObjNode* n = node->Prev;
    return n == &Buckets[bucket].Head ? 0 : n;
}
#endif

INCLUDE_ASM("object/objnode", addfirst__10cBucketMani);
#ifdef SKIP_ASM
// The first node waiting to be added to the bucket, or 0 when there is none.
cObjNode* cBucketMan::addfirst(int bucket)
{
    cObjNode* n = Buckets[bucket].AddHead.Next;
    if (n == &Buckets[bucket].AddTail) {
        return 0;
    }
    return n;
}
#endif

INCLUDE_ASM("object/objnode", addnext__10cBucketManP8cObjNodei);
#ifdef SKIP_ASM
// The node after node in the bucket's add list, or 0 at the AddTail sentinel.
cObjNode* cBucketMan::addnext(cObjNode* node, const int bucket)
{
    cObjNode* n = node->Next;
    return n == &Buckets[bucket].AddTail ? 0 : n;
}
#endif

INCLUDE_ASM("object/objnode", updateBucket__10cBucketMani);
#ifdef SKIP_ASM
// Each node may remove itself while updating, so the next node is fetched first. Retail calls first()
// once more at the end and ignores the result.
void cBucketMan::updateBucket(int bucket)
{
    cObjNode* node = first(bucket);
    while (node) {
        cObjNode* nextNode = next(node, bucket);
        node->update();
        node = nextNode;
    }
    first(bucket);
}
#endif

INCLUDE_ASM("object/objnode", applyBucket__10cBucketMani);
#ifdef SKIP_ASM
void cBucketMan::applyBucket(int bucket)
{
    for (cObjNode* node = first(bucket); node; node = next(node, bucket)) {
        node->apply();
    }
}
#endif

INCLUDE_ASM("object/objnode", renderBucket__10cBucketMani);
#ifdef SKIP_ASM
void cBucketMan::renderBucket(int bucket)
{
    for (cObjNode* node = first(bucket); node; node = next(node, bucket)) {
        node->render();
    }
}
#endif

INCLUDE_ASM("object/objnode", purgeBucket__10cBucketMani);
#ifdef SKIP_ASM
// Deletes every object in the bucket.
void cBucketMan::purgeBucket(int bucket)
{
    cObjNode* node = first(bucket);
    while (node) {
        cObjNode* nextNode = next(node, bucket);
        delete node;
        node = nextNode;
    }
}
#endif

INCLUDE_ASM("object/objnode", purgeBucket__10cBucketManiUi);
#ifdef SKIP_ASM
// Deletes every object in the bucket that belongs to the section.
void cBucketMan::purgeBucket(int bucket, unsigned int sectionId)
{
    cObjNode* node = first(bucket);
    while (node) {
        cObjNode* nextNode = next(node, bucket);
        if (node->getSectionId() == sectionId) {
            delete node;
        }
        node = nextNode;
    }
}
#endif

INCLUDE_ASM("object/objnode", setsortflag__10cBucketMani);
#ifdef SKIP_ASM
void cBucketMan::setsortflag(int bucket)
{
    Buckets[bucket].Flags |= 1;
}
#endif

