#include "common.h"
#include "object/objnode.h"

INCLUDE_ASM("_Unknown/cSortObjNode_compare", compare__C12cSortObjNodeP8cObjNode);
#ifdef SKIP_ASM
// Sorts by ascending sort index.
bool cSortObjNode::compare(cObjNode* node) const
{
    return SortIndex <= node->getSortIndex();
}
#endif
