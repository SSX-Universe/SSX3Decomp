#include "common.h"
#include "bx/appman.h"
#include "object/debouncenode.h"
#include "replay/frameptr.h"
#include "bx/memman.h"

INCLUDE_ASM("object/debouncenode", __13cDebounceNodeiP15tInstanceRecordPC17tMakeDebounceDataP13cInstanceNode);
#ifdef SKIP_ASM
cDebounceNode::cDebounceNode(const int id, tInstanceRecord* instance, const tMakeDebounceData* data,
                             cInstanceNode* oldNode)
    : cMoveNode(id, ATYPE_DEBOUNCE, instance)
{
    Life = static_cast<int>(data->Time * cAppMan::getAppMan()->getTimerHz());
    Type = data->Type;
    transferFromOld(oldNode);
    // The instance's low four flag bits, by what the debounced instance should still do.
    if (data->Visible == 0) {
        Instance->m_iFlags &= ~0xFu;
    } else if (data->Visible == 1) {
        Instance->m_iFlags |= 1;
        Instance->m_iFlags = (Instance->m_iFlags & ~2u) | 4;
    } else if ((Instance->m_iFlags & 3) == 3) {
        Instance->m_iFlags = (Instance->m_iFlags & ~2u) | 4;
    }
}
#endif

INCLUDE_ASM("object/debouncenode", __13cDebounceNodeiP14cBxReplayFrame);
#ifdef SKIP_ASM
cDebounceNode::cDebounceNode(const int id, cBxReplayFrame* data) : cMoveNode(id, data)
{
    data->read(reinterpret_cast<char*>(&Life), 4);
    data->read(reinterpret_cast<char*>(&Type), 4);
}
#endif

INCLUDE_ASM("object/debouncenode", updateNode__13cDebounceNode);
#ifdef SKIP_ASM
// Expires the node once its time has run out.
bool cDebounceNode::updateNode()
{
    if (Life > 0 && --Life == 0) {
        expire(true);
        return false;
    }
    return true;
}
#endif

INCLUDE_ASM("object/debouncenode", loseFocus__13cDebounceNode);
#ifdef SKIP_ASM
// Once its time is up, a type-0 node leaves a dead node behind; any other type is just destroyed.
void cDebounceNode::loseFocus()
{
    if (Life < 0) {
        return;
    }
    if (Type == 0) {
        tInstanceRecord* instance = Instance;
        delete this;
        new ("DeadNode", 0x20000000, 0) cDeadNode(instance);
    } else {
        delete this;
    }
}
#endif

INCLUDE_ASM("object/debouncenode", signal__13cDebounceNodeif);
#ifdef SKIP_ASM
void cDebounceNode::signal(int signal, float value)
{
    cMoveNode::signal(signal, value);
}
#endif

INCLUDE_ASM("object/debouncenode", expire__13cDebounceNodeb);
#ifdef SKIP_ASM
// Unless the expire script takes over: type 0 leaves a dead node behind, type 3 a restore node.
void cDebounceNode::expire(const bool runScript)
{
    if (runScript && runExpireScript()) {
        return;
    }
    if (Life < 0) {
        return;
    }
    if (Type == 0) {
        tInstanceRecord* instance = Instance;
        delete this;
        new ("DeadNode", 0x20000000, 0) cDeadNode(instance);
    } else if (Type == 3) {
        tInstanceRecord* instance = Instance;
        delete this;
        new ("RestoreNode", 0x20000000, 0) cRestoreNode(instance);
    } else {
        delete this;
    }
}
#endif

INCLUDE_ASM("object/debouncenode", writeToReplayFrame__13cDebounceNodeP14cBxReplayFrame);
#ifdef SKIP_ASM
void cDebounceNode::writeToReplayFrame(cBxReplayFrame* data)
{
    cMoveNode::writeToReplayFrame(data);
    data->write(reinterpret_cast<char*>(&Life), 4);
    data->write(reinterpret_cast<char*>(&Type), 4);
}
#endif

INCLUDE_RODATA("object/debouncenode", D_0048E650);

INCLUDE_RODATA("object/debouncenode", _vt$10cWorldLine);

INCLUDE_RODATA("object/debouncenode", D_0048E738);

INCLUDE_RODATA("object/debouncenode", D_0048E748);

