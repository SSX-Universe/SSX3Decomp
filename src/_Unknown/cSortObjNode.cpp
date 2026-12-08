#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "objnode.h"
#endif
#include "object/objnode.h"

// Out-of-line copies of the inlines in object/objnode.h (#pragma implementation).
INCLUDE_ASM("_Unknown/cSortObjNode", compare__C12cSortObjNodeP8cObjNode);
#ifdef SKIP_ASM
// Sorts by ascending sort index.
bool cSortObjNode::compare(cObjNode* node) const
{
    return SortIndex <= node->getSortIndex();
}
#endif

INCLUDE_ASM("_Unknown/cSortObjNode", equal__C12cSortObjNodeP8cObjNode);
#ifdef SKIP_ASM
bool cSortObjNode::equal(cObjNode* node) const
{
    return SortIndex == node->getSortIndex();
}
#endif

INCLUDE_ASM("_Unknown/cSortObjNode", getSortIndex__C12cSortObjNode);
#ifdef SKIP_ASM
unsigned int cSortObjNode::getSortIndex() const
{
    return SortIndex;
}
#endif

INCLUDE_ASM("_Unknown/cSortObjNode", init__12cSortObjNode);
#ifdef SKIP_ASM
void cSortObjNode::init()
{
    ObjNodeSortIndex = 1;
    ObjNodeNoSortIndex = 1;
}
#endif

INCLUDE_ASM("_Unknown/cSortObjNode", nextSortIndex__12cSortObjNode);

INCLUDE_ASM("_Unknown/cSortObjNode", nextNoSortIndex__12cSortObjNode);
