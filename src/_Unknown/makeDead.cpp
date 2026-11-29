#include "common.h"
#include "object/instancenode.h"
#include "util/objectinterface.h"
#include "bx/memman.h"

INCLUDE_ASM("_Unknown/makeDead", makeDead__FP15tInstanceRecordPC13tMakeDeadData);
#ifdef SKIP_ASM
void makeDead(tInstanceRecord* instance, const tMakeDeadData* data)
{
    switch (data->Type) {
    case 1:
        if (instance->m_pActiveNode) {
            if (instance->m_pActiveNode->ObjNodeType == ATYPE_DEAD) {
                return;
            }
            delete instance->m_pActiveNode;
        }
        instance->m_iFlags &= 0xFFFF0300;
        instance->m_iFlags |= instance->m_iFlags >> 16;
        instance->m_iFlags |= 2;
        break;
    case 0:
        if (instance->m_pActiveNode) {
            if (instance->m_pActiveNode->ObjNodeType == ATYPE_DEAD) {
                return;
            }
            delete instance->m_pActiveNode;
        }
        new ("DeadNode", 0x20000000, 0) cDeadNode(instance);
        break;
    case 3:
        if (instance->m_pActiveNode) {
            if (instance->m_pActiveNode->ObjNodeType == ATYPE_DEAD ||
                instance->m_pActiveNode->ObjNodeType == ATYPE_RESTORE) {
                return;
            }
            delete instance->m_pActiveNode;
        }
        new ("RestoreNode", 0x20000000, 0) cRestoreNode(instance);
        break;
    }
}
#endif
