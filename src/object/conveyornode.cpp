#include "common.h"
#include "bx/replayframe.h"
#include "wscript/wscriptargs.h"
#include "object/conveyornode.h"

INCLUDE_ASM("object/conveyornode", __13cConveyorNodeiP15tInstanceRecordP17tMakeConveyorData);
#ifdef SKIP_ASM
cConveyorNode::cConveyorNode(const int id, tInstanceRecord* instance, tMakeConveyorData* data)
    : cInstanceNode(id, ATYPE_CONVEYOR, instance)
{
    Vel = data->Vel;
    UVScroll = t2Vector(data->UScroll, data->VScroll);
    UV.x = 0.0f;
    UV.y = 0.0f;
    for (int i = 0; i < 8; i++) {
        Rotate[i] = (&data->Rotate0)[i];
    }
    Instance->m_iFlags = (Instance->m_iFlags & ~2u) | 4;
}
#endif

INCLUDE_ASM("object/conveyornode", __13cConveyorNodeiP14cBxReplayFrame);
#ifdef SKIP_ASM
cConveyorNode::cConveyorNode(const int id, cBxReplayFrame* data)
    : cInstanceNode(id, data)
{
    data->read(reinterpret_cast<char*>(static_cast<cConveyorNodeState*>(this)), sizeof(cConveyorNodeState));
}
#endif

INCLUDE_ASM("object/conveyornode", updateIntersectInfo__13cConveyorNodeR14tIntersectInfo);

INCLUDE_ASM("object/conveyornode", update__13cConveyorNode);

INCLUDE_ASM("object/conveyornode", render__13cConveyorNode);

INCLUDE_ASM("object/conveyornode", writeToReplayFrame__13cConveyorNodeP14cBxReplayFrame);
#ifdef SKIP_ASM
void cConveyorNode::writeToReplayFrame(cBxReplayFrame* data)
{
    cInstanceNode::writeToReplayFrame(data);
    data->write(reinterpret_cast<const char*>(static_cast<cConveyorNodeState*>(this)), sizeof(cConveyorNodeState));
}
#endif

