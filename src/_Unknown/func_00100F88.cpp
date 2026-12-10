#include "common.h"
#include "ai/computer.h"
#include "ai/ai.h"
#include "ai/rider.h"
#include "main/ssxapp.h"
#include "main/game.h"
#include "eamath.h"
#include "replay/replaycache.h"

INCLUDE_ASM("_Unknown/func_00100F88", avoidTargetCruise__9cComputerR10tCruiseCmd);
#ifdef SKIP_ASM
// Cruise logic 2 (PSP name): keeps out of the target rider's way while following the path. More than 90 degrees off,
// it follows the path and crouches (recklessly when slower). Otherwise, when the target is outside atan2(150,
// distance) of the heading or this rider isn't faster, it follows the path and crouches; when it is in the way and
// slower, a computer target gets the same (after re-picking the route if they share a path) and a human one leaves
// the steering at 0. Then it switches to jumpSetupCruise at a jump event (dropping the target), to followPathCruise
// when no target is left, or to attackTargetCruise for a target it should attack.
void cComputer::avoidTargetCruise(tCruiseCmd& cmd)
{
    cRider* target = SSXApp->getGame()->getAI()->getRider(mTargetID);
    float angle = minradian(Opponents[mTargetID].Theta - PathHeading);
    float behindAngle = deg2rad(90.0f);
    float speed = ~Velocity;
    float targetSpeed = ~target->getVelocity();
    float turn = 0.0f;
    if (EA::Math::fAbs(angle) > behindAngle) {
        turn = calcTurn(calculateTargetPos());
        if (speed < targetSpeed) {
            setupRecklessCrouch(cmd);
        } else {
            setupCrouch(cmd);
        }
    } else {
        float missAngle = EA::Math::fATan2(150.0f, Opponents[mTargetID].XYDist);
        if (missAngle < EA::Math::fAbs(angle) || speed <= targetSpeed) {
            turn = calcTurn(calculateTargetPos());
            setupCrouch(cmd);
        } else if (target->isComputer()) {
            if (target->getAIPath() == getAIPath()) {
                checkAIPathSwitch(false);
            }
            turn = calcTurn(calculateTargetPos());
            setupCrouch(cmd);
        }
    }
    cmd.setCruiseTurn(turn);

    bool isPrewind;
    bool toPipe;
    bool toRail;
    bool isSpin;
    bool isFlip;
    bool isAttack = false;
    if (checkForJumpEvent(mDesiredSpeed, isPrewind, toPipe, toRail, isSpin, isFlip)) {
        mTargetID = -1;
        setCruiseLogic(0);
    } else if (!checkForTargets(isAttack)) {
        setCruiseLogic(1);
    } else if (isAttack) {
        setCruiseLogic(3);
    }
}
#endif
