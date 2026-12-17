#include "common.h"
#include "object/animobject.h"
#include "replay/frameptr.h"
#include "object/keyframeanim.h"
#include "bx/appman.h"
#include "bx/bxutil.h"

INCLUDE_ASM("object/animobject", __15cAnimObjectNodei12tObjNodeTypeP15tInstanceRecordPC19tMakeAnimObjectData);
#ifdef SKIP_ASM
cAnimObjectNode::cAnimObjectNode(const int id, tObjNodeType type, tInstanceRecord* instance,
                                 const tMakeAnimObjectData* data)
    : cAnimNode(id, type, instance, data->ForceVisible != 0)
{
    tModelRecord* model = instance->m_Model.m_pModel;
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
#ifdef SKIP_ASM
bool cAnimObjectNode::updateNode()
{
    clearFrameEvent();
    if (!AnimComplete) {
        if (AnimActive && Delay >= 0) {
            if (Delay > 0) {
                Delay--;
            } else {
                FrameStart = CurrTime;
                switch (AnimType) {
                case 2:
                    updateOscillate();
                    break;
                case 1:
                    updateCycle();
                    break;
                default:
                    updateOnce();
                    break;
                }
                if (!frameUpdate()) {
                    return false;
                }
            }
        }
        setRootTransformDirty();
        CacheTime = CurrTime;
        if (AnimComplete) {
            expire(true);
            return false;
        }
    }
    return true;
}
#endif

INCLUDE_ASM("object/animobject", updateCycle__15cAnimObjectNode);
#ifdef SKIP_ASM
// Plays from one end of the range to the other, then starts again.
void cAnimObjectNode::updateCycle()
{
    if (AnimSpeed >= 0.0f) {
        CurrTime += AnimSpeed;
        FrameEnd = CurrTime;
        if (CurrTime > ToTime) {
            CurrTime = FromTime + (CurrTime - ToTime);
        }
    } else {
        CurrTime += AnimSpeed;
        FrameEnd = CurrTime;
        if (CurrTime < FromTime) {
            CurrTime = ToTime - (FromTime - CurrTime);
        }
    }
}
#endif

INCLUDE_ASM("object/animobject", updateOscillate__15cAnimObjectNode);
#ifdef SKIP_ASM
// Plays back and forth, turning round at each end of the range.
void cAnimObjectNode::updateOscillate()
{
    if (AnimSpeed >= 0.0f) {
        CurrTime += AnimSpeed;
        FrameEnd = CurrTime;
        if (CurrTime > ToTime) {
            CurrTime = ToTime - (CurrTime - ToTime);
            AnimSpeed = -AnimSpeed;
        }
    } else {
        CurrTime += AnimSpeed;
        FrameEnd = CurrTime;
        if (CurrTime < FromTime) {
            CurrTime = FromTime + (FromTime - CurrTime);
            AnimSpeed = -AnimSpeed;
        }
    }
}
#endif

INCLUDE_ASM("object/animobject", updateOnce__15cAnimObjectNode);
#ifdef SKIP_ASM
// Plays to the end of the range and stays there; complete on the update after it arrives.
void cAnimObjectNode::updateOnce()
{
    if (AnimSpeed >= 0.0f) {
        if (CurrTime == ToTime) {
            AnimComplete = true;
        }
        CurrTime += AnimSpeed;
        FrameEnd = CurrTime;
        if (CurrTime > ToTime) {
            CurrTime = ToTime;
        }
    } else {
        if (CurrTime == FromTime) {
            AnimComplete = true;
        }
        CurrTime += AnimSpeed;
        FrameEnd = CurrTime;
        if (CurrTime < FromTime) {
            CurrTime = FromTime;
        }
    }
}
#endif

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
#ifdef SKIP_ASM
// Signals 100-105 control the animation (times are in frames at 30 a second); the rest go to cMoveNode.
void cAnimObjectNode::signal(int signal, float value)
{
    if (signal == 100) {
        Delay = static_cast<int>(value * cAppMan::TheAppMan->TimerHz);
    } else if (signal == 101) {
        value *= 1.0f / 30.0f;
        if (value >= FromTime && value <= ToTime) {
            CurrTime = value;
        }
    } else if (signal == 102) {
        value *= 1.0f / 30.0f;
        AnimSpeed = ticks2secs(value);
    } else if (signal == 103) {
        value *= 1.0f / 30.0f;
        if (value > Instance->m_Model.m_pModel->m_fAnimTime) {
            value = Instance->m_Model.m_pModel->m_fAnimTime;
        }
        if (value < 0.0f) {
            value = 0.0f;
        }
        ToTime = value;
        if (value < CurrTime) {
            CurrTime = value;
        }
    } else if (signal == 104) {
        value *= 1.0f / 30.0f;
        if (value > Instance->m_Model.m_pModel->m_fAnimTime) {
            value = Instance->m_Model.m_pModel->m_fAnimTime;
        }
        if (value < 0.0f) {
            value = 0.0f;
        }
        FromTime = value;
        if (CurrTime < value) {
            CurrTime = value;
        }
    } else if (signal == 105) {
        AnimType = 0;
    } else {
        cMoveNode::signal(signal, value);
    }
}
#endif

INCLUDE_ASM("object/animobject", writeToReplayFrame__15cAnimObjectNodeP14cBxReplayFrame);
#ifdef SKIP_ASM
void cAnimObjectNode::writeToReplayFrame(cBxReplayFrame* data)
{
    cAnimNode::writeToReplayFrame(data);
    data->write(reinterpret_cast<const char*>(static_cast<cAnimObjectNodeState*>(this)), sizeof(cAnimObjectNodeState));
}
#endif

