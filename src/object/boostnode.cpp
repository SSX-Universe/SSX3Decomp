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
cBoostNode::cBoostNode(const int id, const tObjNodeType type, tInstanceRecord* instance, tMakeBoostData* data)
    : cInstanceNode(id, type, instance)
{
    Type = static_cast<short>(data->Type); // retail loads only the low half
    BoostTime = static_cast<int>(data->BoostTime * cAppMan::TheAppMan->TimerHz);
    if (data->BoostX == 0.0f && data->BoostY == 0.0f && data->BoostZ == 0.0f) {
        if (Type == 2) {
            Boost = t4Vector::YAxis;
        } else {
            Boost = t4Vector::Zero;
        }
    } else {
        Boost = !t4Vector(data->BoostX, data->BoostY, data->BoostZ, 0.0f);
    }
    MaxSpeed = data->MaxSpeed * (100.0f / 3.6f);
    Drag = data->Drag;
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
cBoostNode::cBoostNode(const int id, cBxReplayFrame* data) : cInstanceNode(id, data)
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
void cBoostNode::applyDrag(cBeing* being)
{
    t4Vector drag = being->getVelocity() * (Drag + 1.0f) * cObjectInterface::getUpdateTime();
    being->applyBoost(drag);
}
#endif

INCLUDE_ASM("object/boostnode", applyBoost__10cBoostNodeP6cBeing);
#ifdef SKIP_ASM
// Pushes along Boost, or along the velocity when it has no direction. Type 2 pushes only a being not moving against
// it; the others push up to MaxSpeed.
void cBoostNode::applyBoost(cBeing* being)
{
    t4Vector velocity = being->getVelocity();
    t4Vector boost = Boost;

    if (boost.x == 0.0f && boost.y == 0.0f && boost.z == 0.0f) {
        boost = !velocity;
    }
    float along = velocity * boost;
    float shortfall = MaxSpeed - along;
    if (Type == 2) {
        if (along >= 0.0f) {
            t4Vector push = boost * MaxSpeed * Drag * cObjectInterface::getUpdateTime();
            being->applyBoost(push);
        }
    } else if (shortfall > 0.0f) {
        t4Vector push = boost * shortfall * Drag * cObjectInterface::getUpdateTime();
        being->applyBoost(push);
    }
}
#endif

INCLUDE_ASM("object/boostnode", signal__10cBoostNodeif);
#ifdef SKIP_ASM
// Signal 1 restarts the boost timer.
void cBoostNode::signal(int signal, float value)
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
