#include "common.h"
#include "ui/uimenu.h"

INCLUDE_ASM("ui/uidef", isSentinel__9cListNode);
#ifdef SKIP_ASM
// A sentinel (a list's start/end node) links back to itself.
bool cListNode::isSentinel()
{
    return next() == this || prev() == this;
}
#endif

INCLUDE_ASM("ui/uidef", removeFromList__9cListNode);
#ifdef SKIP_ASM
// Unlinks the node from its neighbours and leaves it pointing at itself. A neighbour that was linked to this
// node as its own end becomes self-linked on that side.
void cListNode::removeFromList()
{
    cListNode* prevNode = prev();
    cListNode* nextNode = next();
    if (prevNode && prevNode != this) {
        if (nextNode == this) {
            prevNode->setNext(prevNode);
        } else {
            prevNode->setNext(nextNode);
        }
    }
    if (nextNode && nextNode != this) {
        if (prevNode == this) {
            nextNode->setPrev(nextNode);
        } else {
            nextNode->setPrev(prevNode);
        }
    }
    setNext(this);
    setPrev(this);
}
#endif

INCLUDE_ASM("ui/uidef", traverseFlat__9cListNodeP13cListOperator);
#ifdef SKIP_ASM
void* cListNode::traverseFlat(cListOperator* op)
{
    return op->onListNode(this);
}
#endif

INCLUDE_ASM("ui/uidef", traverseRecurse__9cListNodeP13cListOperator);
#ifdef SKIP_ASM
void* cListNode::traverseRecurse(cListOperator* op)
{
    return op->onListNode(this);
}
#endif

INCLUDE_ASM("ui/uidef", __5cList);
#ifdef SKIP_ASM
cList::cList()
{
    clear();
}
#endif

INCLUDE_ASM("ui/uidef", first__5cList);
#ifdef SKIP_ASM
cListNode* cList::first()
{
    cListNode* node = mStart.mpNext;
    if (node->next() == node)
    {
        return 0;
    }
    return node;
}
#endif

INCLUDE_ASM("ui/uidef", func_00397858__5cList);
#ifdef SKIP_ASM
// The last node, or 0 if the list is empty (the mirror of first()).
cListNode* cList::func_00397858()
{
    cListNode* node = mEnd.mpPrev;
    if (node->prev() == node)
    {
        return 0;
    }
    return node;
}
#endif

INCLUDE_ASM("ui/uidef", getByIndex__5cListi);
#ifdef SKIP_ASM
// The node at a position in the list, or 0 if the list is shorter.
cListNode* cList::getByIndex(int index)
{
    cListNode* node = first();
    while (index > 0) {
        if (node == 0) {
            return 0;
        }
        if (node->isSentinel()) {
            break;
        }
        node = node->next();
        index--;
    }
    if (node != 0 && !node->isSentinel()) {
        return node;
    }
    return 0;
}
#endif

INCLUDE_ASM("ui/uidef", func_003978E8__5cList);
#ifdef SKIP_ASM
// Always returns 0. Nothing in retail calls it or points to it.
cListNode* cList::func_003978E8()
{
    return 0;
}
#endif

INCLUDE_ASM("ui/uidef", addToFront__5cListP9cListNode);
#ifdef SKIP_ASM
void cList::addToFront(cListNode* node)
{
    cListNode* next = mStart.mpNext;
    node->mpNext = next;
    node->mpPrev = next->mpPrev;
    next->mpPrev = node;
    mStart.mpNext = node;
}
#endif

INCLUDE_ASM("ui/uidef", addToEnd__5cListP9cListNode);
#ifdef SKIP_ASM
void cList::addToEnd(cListNode* node)
{
    cListNode* prev = mEnd.mpPrev;
    node->mpPrev = prev;
    node->mpNext = prev->mpNext;
    prev->mpNext = node;
    mEnd.mpPrev = node;
}
#endif

INCLUDE_ASM("ui/uidef", clear__5cList);
#ifdef SKIP_ASM
void cList::clear()
{
    mStart.mpPrev = &mStart;
    mStart.mpNext = &mEnd;
    mEnd.mpPrev = &mStart;
    mEnd.mpNext = &mEnd;
}
#endif

INCLUDE_ASM("ui/uidef", destroyList__5cList);
#ifdef SKIP_ASM
// Deletes every node, then empties the list.
void cList::destroyList()
{
    cListNode* node = mStart.next();
    while (node->next() != node) {
        cListNode* next = node->next();
        delete node;
        node = next;
    }
    clear();
}
#endif

INCLUDE_ASM("ui/uidef", size__5cList);
#ifdef SKIP_ASM
int cList::size()
{
    int count = 0;
    for (cListNode* node = mStart.next(); node->next() != node; node = node->next()) {
        count++;
    }
    return count;
}
#endif

INCLUDE_ASM("ui/uidef", traverseFlat__5cListP13cListOperator);
#ifdef SKIP_ASM
// Visits the nodes until one returns a result. The next node is read first, so a node may remove itself.
void* cList::traverseFlat(cListOperator* op)
{
    cListNode* node = mStart.next();
    while (node->next() != node) {
        cListNode* nextNode = node->next();
        void* result = node->traverseFlat(op);
        if (result) {
            return result;
        }
        node = nextNode;
    }
    return 0;
}
#endif

INCLUDE_ASM("ui/uidef", traverseRecurse__5cListP13cListOperator);
#ifdef SKIP_ASM
void* cList::traverseRecurse(cListOperator* op)
{
    cListNode* node = mStart.next();
    while (node->next() != node) {
        cListNode* nextNode = node->next();
        void* result = node->traverseRecurse(op);
        if (result) {
            return result;
        }
        node = nextNode;
    }
    return 0;
}
#endif
