#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "uimenu.h"
#endif
#include "ui/uimenu.h"

// Out-of-line copies of the inlines in ui/uimenu.h (#pragma implementation).
INCLUDE_ASM("_Unknown/cUIGroup", _$_8cUIGroup);

// An inline (ui/uimenu.h); this is its out-of-line copy.
INCLUDE_ASM("_Unknown/cUIGroup", getType__8cUIGroup);

INCLUDE_ASM("_Unknown/cUIGroup", first__8cUIGroup);

INCLUDE_ASM("_Unknown/cUIGroup", last__8cUIGroup);

INCLUDE_ASM("_Unknown/cUIGroup", getByIndex__8cUIGroupi);

INCLUDE_ASM("_Unknown/cUIGroup", addToFront__8cUIGroupP9cListNode);

INCLUDE_ASM("_Unknown/cUIGroup", addToEnd__8cUIGroupP9cListNode);

INCLUDE_ASM("_Unknown/cUIGroup", traverseFlat__8cUIGroupP13cListOperator);
#ifdef SKIP_ASM
// A group counts as one node here: its children aren't visited.
void* cUIGroup::traverseFlat(cListOperator* op)
{
    return op->onListNode(this);
}
#endif

INCLUDE_ASM("_Unknown/cUIGroup", traverseRecurse__8cUIGroupP13cListOperator);
#ifdef SKIP_ASM
// Visits the group, then its children unless the group itself returned a result.
void* cUIGroup::traverseRecurse(cListOperator* op)
{
    if (op->onListNode(this)) {
        return this;
    }
    return mList.traverseRecurse(op);
}
#endif
