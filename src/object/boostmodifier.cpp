#include "common.h"
#include "object/physicsmodifier.h"
#include "bx/appman.h"
#include "ai/being.h"
#include "bx/replayframe.h"
#include "util/objectinterface.h"

INCLUDE_ASM("object/boostmodifier", __14cBoostModifierRC13tAddBoostDataP15tInstanceRecord);
#ifdef SKIP_ASM
cBoostModifier::cBoostModifier(const tAddBoostData& data, tInstanceRecord* instance)
{
    Instance = instance;
    Type = static_cast<short>(data.Type);
    BoostTime = static_cast<int>(data.BoostTime * cAppMan::getAppMan()->getTimerHz());
    Boost = t4Vector(data.BoostX, data.BoostY, data.BoostZ, 0.0f);
    MaxSpeed = data.MaxSpeed * 100.0f;
    Drag = data.Drag;
    Time = Type == 1 ? BoostTime : 0;
}
#endif

INCLUDE_ASM("object/boostmodifier", __14cBoostModifierP14cBxReplayFrame);
#ifdef SKIP_ASM
cBoostModifier::cBoostModifier(cBxReplayFrame* frame)
{
    frame->read(reinterpret_cast<char*>(static_cast<cBoostModifierState*>(this)), sizeof(cBoostModifierState));
    Instance = frame->readReplayInstance();
}
#endif

INCLUDE_ASM("object/boostmodifier", update__14cBoostModifier);
#ifdef SKIP_ASM
// A timed boost (type 1) or one that is not running yet boosts every being touching the pad; negative
// drag slows them instead.
void cBoostModifier::update()
{
    Active = false;
    if (Type == 0) {
        Active = true;
    }
    if (Time > 0) {
        Time--;
        if (Time > 0) {
            Active = true;
        }
    }
    boostStart();
    if (Type == 1 || Time <= 0) {
        for (int i = 0; i < cObjectInterface::getNumBeings(); i++) {
            cBeing* being = cObjectInterface::getBeing(i);
            if (being->isIntersecting(Instance)) {
                Active = true;
                if (Drag < 0.0f) {
                    applyDrag(being);
                } else {
                    applyBoost(being);
                }
            }
        }
    }
    boostEnd();
}
#endif

INCLUDE_ASM("object/boostmodifier", applyDrag__14cBoostModifierP6cBeing);
#ifdef SKIP_ASM
void cBoostModifier::applyDrag(cBeing* being)
{
    const t4Vector& boost = (being->getVelocity() * (Drag + 1.0f)) * cObjectInterface::getUpdateTime();
    being->applyBoost(boost);
}
#endif

INCLUDE_ASM("object/boostmodifier", applyBoost__14cBoostModifierP6cBeing);
#ifdef SKIP_ASM
// Pushes the being along the boost until its speed that way reaches the maximum.
void cBoostModifier::applyBoost(cBeing* being)
{
    float excess = MaxSpeed - being->getVelocity() * Boost;
    if (excess > 0.0f) {
        const t4Vector& push = Boost * excess;
        const t4Vector& dragged = push * Drag;
        t4Vector boost = dragged * cObjectInterface::getUpdateTime();
        being->applyBoost(boost);
    }
}
#endif

INCLUDE_ASM("object/boostmodifier", signal__14cBoostModifierif);
#ifdef SKIP_ASM
void cBoostModifier::signal(int signal, float value)
{
    if (signal == 600) {
        Time = BoostTime;
    }
}
#endif

INCLUDE_ASM("object/boostmodifier", writeToReplayFrame__14cBoostModifierP14cBxReplayFrame);
#ifdef SKIP_ASM
void cBoostModifier::writeToReplayFrame(cBxReplayFrame* frame)
{
    cPhysicsModifier::writeToReplayFrame(frame);
    frame->write(reinterpret_cast<char*>(static_cast<cBoostModifierState*>(this)), sizeof(cBoostModifierState));
    frame->writeReplayInstance(Instance);
}
#endif
