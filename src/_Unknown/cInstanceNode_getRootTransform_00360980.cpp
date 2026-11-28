#include "common.h"
#include "object/instancenode.h"

INCLUDE_ASM("_Unknown/cInstanceNode_getRootTransform_00360980", getRootTransform__13cInstanceNodeP15tInstanceRecord);
#ifdef SKIP_ASM
// Ignores its argument: always the node's own instance.
const t4Matrix* cInstanceNode::getRootTransform(tInstanceRecord* instance)
{
    return &Instance->m_fmTransform;
}
#endif
