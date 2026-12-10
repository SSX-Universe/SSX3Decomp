#include "common.h"
#include "ai/computer.h"
#include "ai/ai.h"
#include "ai/rider.h"
#include "main/ssxapp.h"
#include "main/game.h"
#include "eamath.h"
#include "replay/replaycache.h"

INCLUDE_ASM("_Unknown/func_00100B90", attackTargetCruise__9cComputerR10tCruiseCmd);
#ifdef SKIP_ASM
// 99.86% (see docs/problematic_functions.md): only the register for the 300.0f in the lead-point multiply differs.
// Cruise logic 3 (PSP name): chases the target rider. More than 90 degrees off, it follows the path and brakes when
// the target is over 200 away and slower; otherwise it steers at a point 300 ahead of the target along its velocity,
// crouching recklessly within 15 degrees, crouching within 50, and beyond that crouching when slower and braking when
// faster. Then it switches to jumpSetupCruise at a jump event (dropping the target), to followPathCruise when no
// target is left, or to avoidTargetCruise for a target it shouldn't attack that isn't human.
void cComputer::attackTargetCruise(tCruiseCmd& cmd)
{
    cAI* ai = SSXApp->getGame()->getAI();
    cRider* target = ai->getRider(mTargetID);
    float angle = minradian(Opponents[mTargetID].Theta - PathHeading);
    float behindAngle = deg2rad(90.0f);
    float speed = ~Velocity;
    float targetSpeed = ~target->getVelocity();
    float turn;
    if (EA::Math::fAbs(angle) > behindAngle) {
        turn = calcTurn(calculateTargetPos());
        if (Opponents[mTargetID].XYDist > 200.0f && targetSpeed < speed) {
            cmd.setCruiseBrake(1.0f);
        }
    } else {
        t4Vector dir = !target->getVelocity();
        t4Vector aim = target->getPosition() + 300.0f * dir;
        if (EA::Math::fAbs(angle) < deg2rad(50.0f)) {
            if (EA::Math::fAbs(angle) < deg2rad(15.0f)) {
                setupRecklessCrouch(cmd);
            } else {
                setupCrouch(cmd);
            }
        } else if (speed < targetSpeed) {
            setupCrouch(cmd);
        } else if (targetSpeed < speed) {
            cmd.setCruiseBrake(1.0f);
        }
        turn = calcTurn(aim);
    }
    cmd.setCruiseTurn(turn);

    bool isPrewind;
    bool toPipe;
    bool toRail;
    bool isSpin;
    bool isFlip;
    bool isAttack = true;
    if (checkForJumpEvent(mDesiredSpeed, isPrewind, toPipe, toRail, isSpin, isFlip)) {
        mTargetID = -1;
        setCruiseLogic(0);
    } else if (!checkForTargets(isAttack)) {
        setCruiseLogic(1);
    } else if (!isAttack && !ai->getRider(mTargetID)->isHuman()) {
        setCruiseLogic(2);
    }
}
#endif
