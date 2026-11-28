#include "common.h"
#include "object/objnode.h"

INCLUDE_ASM("_Unknown/cObjNode_isType", isType__C8cObjNodei);
#ifdef SKIP_ASM
bool cObjNode::isType(int type) const
{
    return false;
}
#endif
