#include "common.h"
#include "object/animcombo.h"

INCLUDE_ASM("_Unknown/func_00361D88", getNodeState__14cAnimComboNode);
#ifdef SKIP_ASM
void* cAnimComboNode::getNodeState()
{
    return static_cast<cAnimComboNodeState*>(this);
}
#endif
