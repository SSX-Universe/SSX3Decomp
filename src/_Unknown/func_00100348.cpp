#include "common.h"
#include "ai/computer.h"
#include "eamath.h"

INCLUDE_ASM("_Unknown/func_00100348", calcTurn__9cComputerRC8t4Vector);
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
