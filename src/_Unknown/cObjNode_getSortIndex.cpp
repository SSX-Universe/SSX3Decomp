#include "common.h"
#include "object/objnode.h"

INCLUDE_ASM("_Unknown/cObjNode_getSortIndex", getSortIndex__C8cObjNode);
#ifdef SKIP_ASM
unsigned int cObjNode::getSortIndex() const
{
    return 0;
}
#endif
