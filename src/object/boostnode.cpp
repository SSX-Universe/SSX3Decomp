#include "common.h"
#include "object/boostnode.h"
#include "wscript/wscriptargs.h"
#include "bx/appman.h"
#include "bx/replayframe.h"
#include "ai/being.h"
#include "util/objectinterface.h"

INCLUDE_ASM("object/boostnode", __10cBoostNodei12tObjNodeTypeP15tInstanceRecordP14tMakeBoostData);
#ifdef SKIP_ASM
// Without a direction in the data, type 2 points up its instance's y axis and the others nowhere.
cBoostNode::cBoostNode(const int bucket, const tObjNodeType type, tInstanceRecord* pInstance, tMakeBoostData* cdata)
    : cInstanceNode(bucket, type, pInstance)
{
    Type = static_cast<short>(cdata->Type); // retail loads only the low half
    BoostTime = static_cast<int>(cdata->BoostTime * cAppMan::TheAppMan->TimerHz);
    if (cdata->BoostX == 0.0f && cdata->BoostY == 0.0f && cdata->BoostZ == 0.0f) {
        if (Type == 2) {
            Boost = t4Vector::YAxis;
        } else {
            Boost = t4Vector::Zero;
        }
    } else {
        Boost = !t4Vector(cdata->BoostX, cdata->BoostY, cdata->BoostZ, 0.0f);
    }
    MaxSpeed = cdata->MaxSpeed * (100.0f / 3.6f);
    Drag = cdata->Drag;
    Time = Type ? BoostTime : 0;
    if (Type == 2) {
        const t4Matrix& transform = Instance->m_fmTransform;
        Boost = transform * (Boost * -1.0f);
        MaxSpeed = -MaxSpeed;
    }
}
#endif

INCLUDE_ASM("object/boostnode", __10cBoostNodeiP14cBxReplayFrame);
#ifdef SKIP_ASM
cBoostNode::cBoostNode(const int bucket, cBxReplayFrame* data) : cInstanceNode(bucket, data)
{
    data->read(reinterpret_cast<char*>(static_cast<cBoostNodeState*>(this)), sizeof(cBoostNodeState));
}
#endif

INCLUDE_ASM("object/boostnode", _$_10cBoostNode);
#ifdef SKIP_ASM
cBoostNode::~cBoostNode()
{
}
#endif

INCLUDE_ASM("object/boostnode", update__10cBoostNode);
#ifdef SKIP_ASM
// Type 1 stays for good; the others work while their time runs out, then once more, and expire when nothing
// touches them.
void cBoostNode::update()
{
    bool alive = false;
    if (Type != 1) {
        alive = true;
    }
    if (Time > 0) {
        if (--Time > 0) {
            alive = true;
        }
    }
    boostStart();
    if (Type == 1 || Time <= 0) {
        for (int i = 0; i < cObjectInterface::getNumBeings(); i++) {
            cBeing* being = cObjectInterface::getBeing(i);
            if (Type == 2 && being->isComputer()) {
                continue;
            }
            if (being->isIntersecting(Instance)) {
                alive = true;
                if (Drag < 0.0f) {
                    applyDrag(being);
                } else {
                    applyBoost(being);
                }
            }
        }
    }
    boostEnd();
    if (!alive) {
        expire(true);
    }
}
#endif

INCLUDE_ASM("object/boostnode", applyDrag__10cBoostNodeP6cBeing);
#ifdef SKIP_ASM
void cBoostNode::applyDrag(cBeing* pBeing)
{
    t4Vector f = pBeing->getVelocity() * (Drag + 1.0f) * cObjectInterface::getUpdateTime();
    pBeing->applyBoost(f);
}
#endif

INCLUDE_ASM("object/boostnode", applyBoost__10cBoostNodeP6cBeing);
#ifdef SKIP_ASM
// Pushes along Boost, or along the velocity when it has no direction. Type 2 pushes only a being not moving against
// it; the others push up to MaxSpeed.
void cBoostNode::applyBoost(cBeing* pBeing)
{
    t4Vector velocity = pBeing->getVelocity();
    t4Vector boost = Boost;

    if (boost.Vector.X == 0.0f && boost.Vector.Y == 0.0f && boost.Vector.Z == 0.0f) {
        boost = !velocity;
    }
    float along = velocity * boost;
    float shortfall = MaxSpeed - along;
    if (Type == 2) {
        if (along >= 0.0f) {
            t4Vector push = boost * MaxSpeed * Drag * cObjectInterface::getUpdateTime();
            pBeing->applyBoost(push);
        }
    } else if (shortfall > 0.0f) {
        t4Vector push = boost * shortfall * Drag * cObjectInterface::getUpdateTime();
        pBeing->applyBoost(push);
    }
}
#endif

INCLUDE_ASM("object/boostnode", signal__10cBoostNodeif);
#ifdef SKIP_ASM
// Signal 1 restarts the boost timer.
void cBoostNode::signal(int signal, float arg)
{
    if (signal == 1) {
        Time = BoostTime;
    }
}
#endif

INCLUDE_ASM("object/boostnode", writeToReplayFrame__10cBoostNodeP14cBxReplayFrame);
#ifdef SKIP_ASM
void cBoostNode::writeToReplayFrame(cBxReplayFrame* data)
{
    cInstanceNode::writeToReplayFrame(data);
    data->write(reinterpret_cast<const char*>(static_cast<cBoostNodeState*>(this)), sizeof(cBoostNodeState));
}
#endif
