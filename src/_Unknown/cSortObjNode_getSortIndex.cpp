#include "common.h"
#include "object/objnode.h"

INCLUDE_ASM("_Unknown/cSortObjNode_getSortIndex", getSortIndex__C12cSortObjNode);
#ifdef SKIP_ASM
unsigned int cSortObjNode::getSortIndex() const
{
    return SortIndex;
}
#endif
