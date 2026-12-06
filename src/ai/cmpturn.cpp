#include "common.h"
#include "ai/computer.h"
#include "ai/ai.h"
#include "main/ssxapp.h"
#include "main/game.h"
#include "eamath.h"
#include "replay/replaycache.h"

INCLUDE_ASM("ai/cmpturn", calcTurn__9cComputerRC8t4Vector);
#ifdef SKIP_ASM
// The stick value that turns towards the target: the target's angle from the velocity, in the plane across the
// rider's up axis (world up when the rider is upside down), scaled, with a small dead zone and capped at 0.98.
float cComputer::calcTurn(const t4Vector& target)
{
    t4Vector up = getUp();
    if (up.z <= 0.0f) {
        up = t4Vector::ZAxis;
    }
    t4Vector velocity = getVelocity();
    t4Vector right = velocity % up;
    t4Vector dir = target - getPosition();
    dir.z = 0.0f;
    dir = !dir;
    dir = !(dir - up * (dir * up));
    float forward = dir * velocity;
    float side = dir * right;
    float angle = EA::Math::fATan2(side, forward);
    float turn = EA::Math::fAbs(angle) * 6.2897024f;
    if (turn < 0.02f) {
        turn = 0.0f;
    } else {
        if (turn > 0.98f) {
            turn = 0.98f;
        }
        if (angle < 0.0f) {
            turn = -turn;
        }
    }
    return turn;
}
#endif

INCLUDE_ASM("ai/cmpturn", calculateTargetPos__9cComputer);
#ifdef SKIP_ASM
t4Vector cComputer::calculateTargetPos()
{
    t4Vector dir = PathPos - Orientation.P;
    dir = dir * 0.1f;
    return AimTargetPos + dir;
}
#endif

INCLUDE_ASM("ai/cmpturn", followPathCruise__9cComputerR10tCruiseCmd);
#ifdef SKIP_ASM
// Follows the path: steers at the target, keeps to a speed zone's speed, presses the board where the path asks
// for it and boosts when it can. A jump event ahead switches to the jump setup; a target switches to the
// chase or attack behaviour.
void cComputer::followPathCruise(tCruiseCmd& cmd)
{
    const float kSpeedZoneTol = 138.8889f; // 5 km/h in cm/s; kph2cps(5.0f) loads it after mDesiredSpeed
    cmd.setCruiseTurn(calcTurn(calculateTargetPos()));

    bool isInZone;
    bool isSpeedZone = checkForSpeedZone(mDesiredSpeed, isInZone);
    if (isSpeedZone) {
        float speed = ~Velocity;
        if (speed > mDesiredSpeed + kSpeedZoneTol) {
            if (isInZone) {
                cmd.setCruiseBrake(1.0f);
            }
        } else if (speed < mDesiredSpeed - kSpeedZoneTol) {
            if (isInZone) {
                setupRecklessCrouch(cmd);
            } else {
                setupCrouch(cmd);
            }
        }
    } else {
        bool isReversed;
        if (checkForBoardPress(isReversed)) {
            float value = isReversed ? -1.0f : 1.0f;
            if (mBoardPressTimer == 0) {
                cmd.setBoardPress(-value);
                mBoardPressTimer = 60;
            } else if (mBoardPressTimer > 0) {
                if (--mBoardPressTimer <= 0) {
                    mBoardPressTimer = -1;
                }
                cmd.setBoardPress(-value);
            } else {
                cmd.setBoardPress(value);
            }
        } else {
            mBoardPressTimer = 0;
            if (BoostPowerBar >= 0.9f && UberStateSec > 0.0f && mRiderDifficulty > 50.0f) {
                cmd.BoostHeld = true;
            }
            setupCrouch(cmd);
        }
    }

    bool isPrewind;
    bool toPipe;
    bool toRail;
    bool isSpin;
    bool isFlip;
    bool isAttack = false;
    if (checkForJumpEvent(mDesiredSpeed, isPrewind, toPipe, toRail, isSpin, isFlip)) {
        mTargetID = -1;
        setCruiseLogic(0);
    } else if (checkForTargets(isAttack)) {
        if (isAttack) {
            setCruiseLogic(3);
        } else if (!SSXApp->Game->AI->getRider(mTargetID)->isHuman()) {
            setCruiseLogic(2);
        }
    }
}
#endif

INCLUDE_ASM("ai/cmpturn", jumpSetupCruise__9cComputerR10tCruiseCmd);
#ifdef SKIP_ASM
// Heads for the jump: with no jump event ahead it goes back to following the path. When the jump is close and
// straight ahead it prewinds and jumps; otherwise it crouches or brakes to reach the desired speed.
void cComputer::jumpSetupCruise(tCruiseCmd& cmd)
{
    bool inRange;
    bool toPipe;
    bool toRail;
    bool spin;
    bool flip;
    if (!checkForJumpEvent(mDesiredSpeed, inRange, toPipe, toRail, spin, flip)) {
        setCruiseLogic(1);
        followPathCruise(cmd);
        return;
    }

    float turn = calcTurn(calculateTargetPos());
    cmd.setCruiseTurn(turn);
    float speed = ~Velocity;
    if (inRange && PathDistXY < 10000.0f && EA::Math::fAbs(turn) < 1.0f) {
        setupPrewindState(spin, flip, toRail, toPipe);
        cmd.JumpPressed = 1;
        cmd.JumpHeld = 1;
    } else if (speed < mDesiredSpeed - 138.8889f) {
        setupRecklessCrouch(cmd);
    } else if (mDesiredSpeed + 138.8889f < speed) {
        cmd.setCruiseBrake(1.0f);
    }
}
#endif
