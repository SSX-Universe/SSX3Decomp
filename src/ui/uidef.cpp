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
void* cListNode::traverseFlat(cListOperator* pOperator)
{
    return pOperator->onListNode(this);
}
#endif

INCLUDE_ASM("ui/uidef", traverseRecurse__9cListNodeP13cListOperator);
#ifdef SKIP_ASM
void* cListNode::traverseRecurse(cListOperator* pOperator)
{
    return pOperator->onListNode(this);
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
    cListNode* pNode = mStart.mpNext;
    if (pNode->next() == pNode)
    {
        return 0;
    }
    return pNode;
}
#endif

INCLUDE_ASM("ui/uidef", last__5cList);
#ifdef SKIP_ASM
// The last node, or 0 if the list is empty (the mirror of first()).
cListNode* cList::last()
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
    cListNode* pNode = first();
    while (index > 0) {
        if (pNode == 0) {
            return 0;
        }
        if (pNode->isSentinel()) {
            break;
        }
        pNode = pNode->next();
        index--;
    }
    if (pNode != 0 && !pNode->isSentinel()) {
        return pNode;
    }
    return 0;
}
#endif

INCLUDE_ASM("ui/uidef", getByID__5cListi);
#ifdef SKIP_ASM
// Always returns 0. Nothing in retail calls it or points to it.
cListNode* cList::getByID(int id)
{
    return 0;
}
#endif

INCLUDE_ASM("ui/uidef", addToFront__5cListP9cListNode);
#ifdef SKIP_ASM
void cList::addToFront(cListNode* pNode)
{
    cListNode* pFirstNode = mStart.mpNext;
    pNode->mpNext = pFirstNode;
    pNode->mpPrev = pFirstNode->mpPrev;
    pFirstNode->mpPrev = pNode;
    mStart.mpNext = pNode;
}
#endif

INCLUDE_ASM("ui/uidef", addToEnd__5cListP9cListNode);
#ifdef SKIP_ASM
void cList::addToEnd(cListNode* pNode)
{
    cListNode* pLastNode = mEnd.mpPrev;
    pNode->mpPrev = pLastNode;
    pNode->mpNext = pLastNode->mpNext;
    pLastNode->mpNext = pNode;
    mEnd.mpPrev = pNode;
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
void* cList::traverseFlat(cListOperator* pOperator)
{
    cListNode* pCurrNode = mStart.next();
    while (pCurrNode->next() != pCurrNode) {
        cListNode* nextNode = pCurrNode->next();
        void* result = pCurrNode->traverseFlat(pOperator);
        if (result) {
            return result;
        }
        pCurrNode = nextNode;
    }
    return 0;
}
#endif

INCLUDE_ASM("ui/uidef", traverseRecurse__5cListP13cListOperator);
#ifdef SKIP_ASM
void* cList::traverseRecurse(cListOperator* pOperator)
{
    cListNode* pCurrNode = mStart.next();
    while (pCurrNode->next() != pCurrNode) {
        cListNode* nextNode = pCurrNode->next();
        void* result = pCurrNode->traverseRecurse(pOperator);
        if (result) {
            return result;
        }
        pCurrNode = nextNode;
    }
    return 0;
}
#endif
