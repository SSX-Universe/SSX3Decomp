#include "common.h"
#include "object/objnode.h"

INCLUDE_ASM("_Unknown/cTypeObjNode_isType", isType__C12cTypeObjNodei);
#ifdef SKIP_ASM
bool cTypeObjNode::isType(int type) const
{
    return ObjNodeType == type;
}
#endif
