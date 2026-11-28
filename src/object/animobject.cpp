#include "common.h"
#include "object/animobject.h"
#include "replay/frameptr.h"
#include "object/keyframeanim.h"
#include "bx/appman.h"
#include "bx/bxutil.h"

INCLUDE_ASM("object/animobject", __15cAnimObjectNodei12tObjNodeTypeP15tInstanceRecordPC19tMakeAnimObjectData);
#ifdef SKIP_ASM
// A per-second rate as a per-timer-tick one (a global inline in the PSP build).
inline float ticks2secs(float ticks)
{
    return ticks / cAppMan::getAppMan()->getTimerHz();
}

cAnimObjectNode::cAnimObjectNode(const int id, tObjNodeType type, tInstanceRecord* instance,
                                 const tMakeAnimObjectData* data)
    : cAnimNode(id, type, instance, data->ForceVisible != 0)
{
    tModelRecord* model = instance->m_pModel;
    float time = 0.0f;
    if (AnimFrames) {
        time = AnimFrames->getStartTime();
    }

    AnimType = data->Type;
    float& fromTime = FromTime;
    fromTime = data->FromTime >= 0.0f ? data->FromTime * (1.0f / 30.0f) : time;
    float& toTime = ToTime;
    toTime = data->ToTime < 0.0f ? model->m_fAnimTime : data->ToTime * (1.0f / 30.0f);

    time = data->StartTime < 0.0f ? FromTime : data->StartTime * (1.0f / 30.0f);
    if (time < FromTime) {
        time = FromTime;
    }
    if (ToTime < time) {
        time = ToTime;
    }
    if (data->RandomStart) {
        time = AIfrand(FromTime, ToTime);
    }
    CurrTime = time;

    if (data->SpeedRange != 0.0f) {
        AnimSpeed = ticks2secs(AIrangernd(data->Speed * (1.0f / 30.0f), data->SpeedRange * (1.0f / 30.0f)));
    } else {
        AnimSpeed = ticks2secs(data->Speed * (1.0f / 30.0f));
    }
    if (data->Dir == 1) {
        AnimSpeed = -AnimSpeed;
    }

    CacheTime = CurrTime;
    Delay = 0;
    AnimActive = true;
    AnimComplete = false;
    Flags |= 1;
}
#endif

INCLUDE_ASM("object/animobject", __15cAnimObjectNodeiP14cBxReplayFrame);
#ifdef SKIP_ASM
cAnimObjectNode::cAnimObjectNode(const int id, cBxReplayFrame* data) : cAnimNode(id, data)
{
    data->read(reinterpret_cast<char*>(static_cast<cAnimObjectNodeState*>(this)), sizeof(cAnimObjectNodeState));
    Flags |= 1;
}
#endif

INCLUDE_ASM("object/animobject", _$_15cAnimObjectNode);
#ifdef SKIP_ASM
cAnimObjectNode::~cAnimObjectNode() {}
#endif

INCLUDE_ASM("object/animobject", updateNode__15cAnimObjectNode);

INCLUDE_ASM("object/animobject", updateCycle__15cAnimObjectNode);

INCLUDE_ASM("object/animobject", updateOscillate__15cAnimObjectNode);

INCLUDE_ASM("object/animobject", updateOnce__15cAnimObjectNode);

INCLUDE_ASM("object/animobject", expire__15cAnimObjectNodeb);
#ifdef SKIP_ASM
void cAnimObjectNode::expire(const bool runScript)
{
    if (runScript) {
        runExpireScript();
    }
}
#endif

INCLUDE_ASM("object/animobject", signal__15cAnimObjectNodeif);

INCLUDE_ASM("object/animobject", writeToReplayFrame__15cAnimObjectNodeP14cBxReplayFrame);
#ifdef SKIP_ASM
void cAnimObjectNode::writeToReplayFrame(cBxReplayFrame* data)
{
    cAnimNode::writeToReplayFrame(data);
    data->write(reinterpret_cast<const char*>(static_cast<cAnimObjectNodeState*>(this)), sizeof(cAnimObjectNodeState));
}
#endif

