#include "common.h"
#include "object/animcombo.h"
#include "bx/memman.h"
#include "bx/replayframe.h"
#include "object/instancenode.h"
#include "intersect/intersectinfo.h"

INCLUDE_ASM("object/animcombo", __14cAnimComboNodeiP15tInstanceRecordPC18tMakeAnimComboData);
#ifdef SKIP_ASM
// 90.11%: only the order of the tick rate load differs (see docs/problematic_functions.md).
cAnimComboNode::cAnimComboNode(int id, tInstanceRecord* instance, const tMakeAnimComboData* data)
    : cAnimObjectNode(id, static_cast<tObjNodeType>(3), instance, data)
{
    tModelRecord* model = instance->m_pModel;
    float& fromTime = FromTime2;
    fromTime = (data->FromTime2 < 0.0f ? data->ToTime : data->FromTime2) * (1.0f / 30.0f);
    float& toTime = ToTime2;
    toTime = data->ToTime2 < 0.0f ? model->m_fAnimTime : data->ToTime2 * (1.0f / 30.0f);

    AnimSpeed2 = ticks2secs(data->Speed2 * (1.0f / 30.0f));
    Stop = data->Stop != 0;
    StopInPlace = data->Stop < 0;
    ComboXform = new ("ComboXform", 0x20000000, 0) t4Matrix[NumAnimMeshes];
    AnimActive2 = false;
    AnimComplete2 = false;
    CurrTime2 = 0.0f;
}
#endif

INCLUDE_ASM("object/animcombo", __14cAnimComboNodeiP14cBxReplayFrame);
#ifdef SKIP_ASM
cAnimComboNode::cAnimComboNode(const int id, cBxReplayFrame* data) : cAnimObjectNode(id, data)
{
    data->read(reinterpret_cast<char*>(static_cast<cAnimComboNodeState*>(this)), sizeof(cAnimComboNodeState));
    ComboXform = new ("ComboXform", 0x20000000, 0) t4Matrix[NumAnimMeshes];
    setComboXform();
}
#endif

INCLUDE_ASM("object/animcombo", _$_14cAnimComboNode);

INCLUDE_ASM("object/animcombo", updateNode__14cAnimComboNode);

INCLUDE_ASM("object/animcombo", updateIntersectInfo__14cAnimComboNodeR14tIntersectInfo);
#ifdef SKIP_ASM
// A blended animation reports no velocity.
void cAnimComboNode::updateIntersectInfo(tIntersectInfo& info)
{
    cMoveNode::updateIntersectInfo(info);
    info.Ivel = t4Vector::Zero;
    info.Iangvel = t4Vector::Zero;
}
#endif

INCLUDE_ASM("object/animcombo", signal__14cAnimComboNodeif);

INCLUDE_ASM("object/animcombo", setComboXform__14cAnimComboNode);

INCLUDE_ASM("object/animcombo", loseFocus__14cAnimComboNode);
#ifdef SKIP_ASM
// The node is only released once the second animation has finished with it.
void cAnimComboNode::loseFocus()
{
    if (!AnimComplete2) {
        cInstanceNode::loseFocus();
    }
}
#endif

INCLUDE_ASM("object/animcombo", writeToReplayFrame__14cAnimComboNodeP14cBxReplayFrame);
#ifdef SKIP_ASM
void cAnimComboNode::writeToReplayFrame(cBxReplayFrame* data)
{
    cAnimObjectNode::writeToReplayFrame(data);
    data->write(reinterpret_cast<const char*>(static_cast<cAnimComboNodeState*>(this)), sizeof(cAnimComboNodeState));
}
#endif

INCLUDE_ASM("object/animcombo", cacheFrame__14cAnimComboNode);

