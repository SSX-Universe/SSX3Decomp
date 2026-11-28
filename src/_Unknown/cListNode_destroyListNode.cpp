#include "common.h"
#include "ui/uithing.h"

INCLUDE_ASM("_Unknown/cListNode_destroyListNode", destroyListNode__9cListNode);
#ifdef SKIP_ASM
void cListNode::destroyListNode()
{
    removeFromList();
}
#endif
