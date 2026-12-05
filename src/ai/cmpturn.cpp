#include "common.h"
#include "ai/computer.h"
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
