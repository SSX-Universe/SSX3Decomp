#include "common.h"
#include "object/animteeter.h"
#include "object/instancenode.h"
#include "wscript/wscriptargs.h"
#include "bx/appman.h"
#include "object/keyframeanim.h"

INCLUDE_ASM("_Unknown/func_003421A0", __15cAnimTeeterNodeiP15tInstanceRecordPC19tMakeAnimTeeterData);
#ifdef SKIP_ASM
// Times in the data are in 30ths of a second; a negative from or to time means the animation's start or end.
cAnimTeeterNode::cAnimTeeterNode(const int id, tInstanceRecord* instance, const tMakeAnimTeeterData* data)
    : cAnimNode(id, ATYPE_ANIMTEETER, instance, false)
{
    tModelRecord* model = instance->m_pModel;
    float start = 0.0f;
    if (AnimFrames) {
        start = AnimFrames->getStartTime();
    }
    FromTime = data->FromTime >= 0.0f ? data->FromTime * (1.0f / 30.0f) : start;
    ToTime = data->ToTime < 0.0f ? model->m_fAnimTime : data->ToTime * (1.0f / 30.0f);
    BounceFactor = data->BounceFactor;
    TorqueScale = data->TorqueScale * 1.0e-6f;
    MaxAnimSpeed = data->MaxSpeed * (1.0f / 30.0f) / (float)TheAppMan->getTimerHz();
    AnimSign = data->AnimSign;
    PivotTime = data->PivotTime * (1.0f / 30.0f);
    Damp = data->Damp;
    Spring = data->Spring;
    setRootTransformDirty();
    TorqueSum = 0.0f;
    AnimSpeed = 0.0f;
    W = 0.0f;
}
#endif
