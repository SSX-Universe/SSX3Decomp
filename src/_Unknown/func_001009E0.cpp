#include "common.h"
#include "ai/computer.h"
#include "replay/replaycache.h"
#include "eamath.h"

INCLUDE_ASM("_Unknown/func_001009E0", jumpSetupCruise__9cComputerR10tCruiseCmd);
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
