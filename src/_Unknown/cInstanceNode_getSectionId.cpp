#include "common.h"
#include "object/instancenode.h"

INCLUDE_ASM("_Unknown/cInstanceNode_getSectionId", getSectionId__13cInstanceNode);
#ifdef SKIP_ASM
unsigned int cInstanceNode::getSectionId()
{
    return Instance->m_RID.m_Section;
}
#endif
