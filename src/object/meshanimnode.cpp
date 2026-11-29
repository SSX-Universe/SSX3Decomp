#include "common.h"
#include "object/meshanimnode.h"
#include "bx/replayframe.h"

INCLUDE_ASM("object/meshanimnode", __13cMeshAnimNodeiP15tInstanceRecordP17tMakeMeshAnimDataPC12tCollideInfoP13cInstanceNode);

INCLUDE_ASM("object/meshanimnode", __13cMeshAnimNodeiP14cBxReplayFrame);
#ifdef SKIP_ASM
cMeshAnimNode::cMeshAnimNode(const int id, cBxReplayFrame* data) : cInstanceNode(id, data)
{
    data->read(reinterpret_cast<char*>(static_cast<cMeshAnimNodeState*>(this)), sizeof(cMeshAnimNodeState));
    Life = -1.0f;
}
#endif

INCLUDE_ASM("object/meshanimnode", _$_13cMeshAnimNode);
#ifdef SKIP_ASM
cMeshAnimNode::~cMeshAnimNode()
{
}
#endif

INCLUDE_ASM("object/meshanimnode", init__13cMeshAnimNode);

INCLUDE_ASM("object/meshanimnode", update__13cMeshAnimNode);

INCLUDE_ASM("object/meshanimnode", expire__13cMeshAnimNodeb);
#ifdef SKIP_ASM
void cMeshAnimNode::expire(const bool runScript)
{
    if (runScript && runExpireScript()) {
        return;
    }
    if (Type == 0) {
        makeThisDead();
    }
    if (Type == 2) {
        delete this;
    }
}
#endif

INCLUDE_ASM("object/meshanimnode", loseFocus__13cMeshAnimNode);
#ifdef SKIP_ASM
// A node of type 0 just dies; the others give the instance its saved flags back and delete the node.
void cMeshAnimNode::loseFocus()
{
    if (Type) {
        Instance->m_iFlags &= 0xFFFF0300;
        Instance->m_iFlags |= Instance->m_iFlags >> 16;
        Instance->m_iFlags |= 2;
        delete this;
    } else {
        makeThisDead();
    }
}
#endif

INCLUDE_ASM("object/meshanimnode", render__13cMeshAnimNode);

INCLUDE_ASM("object/meshanimnode", writeToReplayFrame__13cMeshAnimNodeP14cBxReplayFrame);
#ifdef SKIP_ASM
void cMeshAnimNode::writeToReplayFrame(cBxReplayFrame* data)
{
    cInstanceNode::writeToReplayFrame(data);
    const cMeshAnimNodeState* state = this;
    data->write(reinterpret_cast<const char*>(state), sizeof(cMeshAnimNodeState));
}
#endif

