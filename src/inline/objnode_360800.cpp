// Out-of-line copies of the inlines in objnode.h (see docs/decomp_workflow.md, "Inline copies"). In retail they
// follow _Unknown/func_003607E8.
#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "objnode.h"
#endif
#include "object/objnode.h"
// Out-of-line copies of the inlines in object/objnode.h (#pragma implementation).

INCLUDE_ASM("inline/objnode_360800", compare__C12cSortObjNodeP8cObjNode);
#ifdef SKIP_ASM
// Sorts by ascending sort index.
bool cSortObjNode::compare(cObjNode* node) const
{
    return SortIndex <= node->getSortIndex();
}
#endif

INCLUDE_ASM("inline/objnode_360800", equal__C12cSortObjNodeP8cObjNode);
#ifdef SKIP_ASM
bool cSortObjNode::equal(cObjNode* node) const
{
    return SortIndex == node->getSortIndex();
}
#endif

INCLUDE_ASM("inline/objnode_360800", getSortIndex__C12cSortObjNode);
#ifdef SKIP_ASM
unsigned int cSortObjNode::getSortIndex() const
{
    return SortIndex;
}
#endif

INCLUDE_ASM("inline/objnode_360800", init__12cSortObjNode);
#ifdef SKIP_ASM
void cSortObjNode::init()
{
    ObjNodeSortIndex = 1;
    ObjNodeNoSortIndex = 1;
}
#endif

INCLUDE_ASM("inline/objnode_360800", nextSortIndex__12cSortObjNode);

INCLUDE_ASM("inline/objnode_360800", nextNoSortIndex__12cSortObjNode);
