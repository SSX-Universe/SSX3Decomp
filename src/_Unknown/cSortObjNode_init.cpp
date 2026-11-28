#include "common.h"
#include "object/objnode.h"

INCLUDE_ASM("_Unknown/cSortObjNode_init", init__12cSortObjNode);
#ifdef SKIP_ASM
void cSortObjNode::init()
{
    ObjNodeSortIndex = 1;
    ObjNodeNoSortIndex = 1;
}
#endif
