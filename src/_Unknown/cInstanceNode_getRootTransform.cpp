#include "common.h"
#include "object/instancenode.h"

INCLUDE_ASM("_Unknown/cInstanceNode_getRootTransform", getRootTransform__13cInstanceNode);
#ifdef SKIP_ASM
const t4Matrix* cInstanceNode::getRootTransform()
{
    return &Instance->m_fmTransform;
}
#endif
