// Out-of-line copies of the inlines in uithing.h (see docs/decomp_workflow.md, "Inline copies"). In retail they
// follow inline/uithing_3A47A8.
#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "uithing.h"
#endif
#include "ui/uithing.h"
// Out-of-line copies of the inlines in ui/uithing.h (#pragma implementation).

INCLUDE_ASM("inline/uithing_3A47D8", __9cListNode);

// An inline destructor (ui/uithing.h); this is its out-of-line copy.
INCLUDE_ASM("inline/uithing_3A47D8", _$_9cListNode);

INCLUDE_ASM("inline/uithing_3A47D8", prev__9cListNode);

INCLUDE_ASM("inline/uithing_3A47D8", next__9cListNode);

INCLUDE_ASM("inline/uithing_3A47D8", setPrev__9cListNodeP9cListNode);

INCLUDE_ASM("inline/uithing_3A47D8", setNext__9cListNodeP9cListNode);

INCLUDE_ASM("inline/uithing_3A47D8", destroyListNode__9cListNode);
#ifdef SKIP_ASM
void cListNode::destroyListNode()
{
    removeFromList();
}
#endif
