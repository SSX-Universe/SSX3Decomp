#include "common.h"
#include "ui/uimenu.h"

INCLUDE_ASM("_Unknown/cUIGroup_traverseFlat", traverseFlat__8cUIGroupP13cListOperator);
#ifdef SKIP_ASM
// A group counts as one node here: its children aren't visited.
void* cUIGroup::traverseFlat(cListOperator* op)
{
    return op->onListNode(this);
}
#endif
