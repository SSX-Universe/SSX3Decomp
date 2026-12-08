#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "uithing.h"
#endif
#include "ui/uithing.h"

// Out-of-line copies of the inlines in ui/uithing.h (#pragma implementation).
INCLUDE_ASM("_Unknown/cListNode", __9cListNode);

// An inline destructor (ui/uithing.h); this is its out-of-line copy.
INCLUDE_ASM("_Unknown/cListNode", _$_9cListNode);

INCLUDE_ASM("_Unknown/cListNode", prev__9cListNode);

INCLUDE_ASM("_Unknown/cListNode", next__9cListNode);

INCLUDE_ASM("_Unknown/cListNode", setPrev__9cListNodeP9cListNode);

INCLUDE_ASM("_Unknown/cListNode", setNext__9cListNodeP9cListNode);

INCLUDE_ASM("_Unknown/cListNode", destroyListNode__9cListNode);
#ifdef SKIP_ASM
void cListNode::destroyListNode()
{
    removeFromList();
}
#endif
