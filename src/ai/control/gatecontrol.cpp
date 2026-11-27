#include "common.h"
#include "ai/control/gatecontrol.h"
#include "eamath.h"
#include "main/ssxapp.h"
#include "main/game.h"
#include "ai/ai.h"
#include "ai/rideranim.h"

INCLUDE_ASM("ai/control/gatecontrol", gainFocus__12cGateControl13eControlState);

INCLUDE_ASM("ai/control/gatecontrol", update__12cGateControlRC8tGateCmd);
#ifdef SKIP_ASM
void cGateControl::update(const tGateCmd& cmd)
{
    setupBoostWarp(false, false);
    switch (GateState) {
    case GS_GateRock:
        doGateRock(cmd);
        break;
    case GS_GateLaunch:
        doGateLaunch(cmd);
        break;
    case GS_Sit:
        doSit(cmd);
        break;
    case GS_GetupFromSit:
        doGetupFromSit(cmd);
        break;
    }
}
#endif

INCLUDE_ASM("ai/control/gatecontrol", isLaunchAllowed__12cGateControl);
#ifdef SKIP_ASM
bool cGateControl::isLaunchAllowed()
{
    cAI* ai = SSXApp->getGame()->getAI();
    bool allowed = false;
    if (ai->getAIState() == AIS_Race) {
        allowed = ai->getRaceTimeElapsed() >= getLaunchDelaySecs();
    }
    return allowed;
}
#endif

INCLUDE_ASM("ai/control/gatecontrol", isForceLaunch__12cGateControl);
#ifdef SKIP_ASM
bool cGateControl::isForceLaunch()
{
    if (SSXApp->getGame()->getAI()->getAIState() == AIS_Race) {
        return true;
    }
    if (PostFinishSec >= 0.0f) {
        return true;
    }
    return false;
}
#endif

INCLUDE_ASM("ai/control/gatecontrol", doSit__12cGateControlRC8tGateCmd);
#ifdef SKIP_ASM
void cGateControl::doSit(const tGateCmd& cmd)
{
    if (cmd.getAnticipate() > 0.0f) {
        RiderAnim->play((tAIAnimID)2, false, -1.0f);
        GateState = GS_GetupFromSit;
    }
}
#endif

INCLUDE_ASM("ai/control/gatecontrol", doGetupFromSit__12cGateControlRC8tGateCmd);
#ifdef SKIP_ASM
void cGateControl::doGetupFromSit(const tGateCmd& cmd)
{
    setupCrouchBrake(1.0f, 0.0f);
    if (RiderAnim->getCurrentAnimID(kSEQR_Body) == (tAIAnimID)2) {
        if (getMotionState() == MS_Static && RiderAnim->getCurrentAnimFramePercent(kSEQR_Body) > 0.5f) {
            Velocity = getFront() * 555.55554f; // kph2cps(20) in the PSP build
            setMotionState(MS_Ground);
        }
    } else {
        if (getMotionState() == MS_Air) {
            setControlState(CS_NaturalAir);
        } else {
            setControlState(CS_Cruise);
        }
        GateState = GS_GateRock;
    }
}
#endif

INCLUDE_ASM("ai/control/gatecontrol", doGateRock__12cGateControlRC8tGateCmd);
#ifdef SKIP_ASM
void cGateControl::doGateRock(const tGateCmd& cmd)
{
    const float kMaxAnticipate = 0.62f;
    const float kMinAnticipateRate = 0.2f;
    float prevAnticipate = GateAnticipate;
    float target;
    if (cmd.getAnticipate() > 0.0f) {
        target = kMaxAnticipate;
    } else if (cmd.getAnticipate() < 0.0f) {
        target = 0.0f;
    } else {
        target = kMaxAnticipate * 0.5f;
    }
    {
        cRider* rider = this;
        float knee = rider->getStartGateKneeOffset();
        rider = this;
        // KneeOffset.Set(knee) in the PSP build; the inline call doesn't reproduce retail's schedule
        rider->KneeOffset.Terminus = knee;
        rider->KneeOffset.Value = knee;
        rider->KneeOffset.Rate = 0.0f;
    }
    float diff = EA::Math::fAbs(target - GateAnticipate);
    float rate = 4.5f * (kMinAnticipateRate <= diff ? diff : kMinAnticipateRate);
    GateAnticipate = rateslide(GateAnticipate, target, rate * (1.0f / 60.0f));
    HeldAtExtremeSec += 1.0f / 60.0f;
    if (prevAnticipate != GateAnticipate) {
        HeldAtExtremeSec = 0.0f;
        if (prevAnticipate < GateAnticipate) {
            CurThrustMax = GateAnticipate;
        } else {
            CurThrustMin = GateAnticipate;
        }
    }
    if (isLaunchAllowed() && isForceLaunch()) {
        float speed = 0.0f;
        if (target > 0.5f && HeldAtExtremeSec < 0.4f) {
            // kph2cps(73) in the PSP build
            speed = 2027.7778f * (CurThrustMax - CurThrustMin) * (1.0f - GateAnticipate) / (HeldAtExtremeSec + 1.0f);
        }
        if (speed < 555.55554f) { // kph2cps(20)
            speed = 555.55554f;
        }
        CurThrustMax = speed;
        GateState = GS_GateLaunch;
    }
}
#endif

INCLUDE_ASM("ai/control/gatecontrol", doGateLaunch__12cGateControlRC8tGateCmd);

