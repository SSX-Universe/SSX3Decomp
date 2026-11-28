#include "common.h"
#include "object/objnode.h"

INCLUDE_ASM("_Unknown/cObjNode_compare", compare__C8cObjNodeP8cObjNode);
#ifdef SKIP_ASM
bool cObjNode::compare(cObjNode* node) const
{
    return false;
}
#endif
