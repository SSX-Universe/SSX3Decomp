#include "common.h"
#include "object/objnode.h"

INCLUDE_ASM("_Unknown/cObjNode_hasParent", hasParent__C8cObjNode);
#ifdef SKIP_ASM
bool cObjNode::hasParent() const
{
    return false;
}
#endif
