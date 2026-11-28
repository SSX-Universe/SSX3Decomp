#include "common.h"
#include "object/objnode.h"

INCLUDE_ASM("_Unknown/cObjNode_equal", equal__C8cObjNodeP8cObjNode);
#ifdef SKIP_ASM
bool cObjNode::equal(cObjNode* node) const
{
    return false;
}
#endif
