#include "common.h"
#include "ui/uimenu.h"

INCLUDE_ASM("_Unknown/cUIGroup_traverseRecurse", traverseRecurse__8cUIGroupP13cListOperator);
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
