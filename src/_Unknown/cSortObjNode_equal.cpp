#include "common.h"
#include "object/objnode.h"

INCLUDE_ASM("_Unknown/cSortObjNode_equal", equal__C12cSortObjNodeP8cObjNode);
#ifdef SKIP_ASM
bool cSortObjNode::equal(cObjNode* node) const
{
    return SortIndex == node->getSortIndex();
}
#endif
