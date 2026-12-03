#include "common.h"
#include "ai/computer.h"

INCLUDE_ASM("_Unknown/func_00100610", calculateTargetPos__9cComputer);
#ifdef SKIP_ASM
t4Vector cComputer::calculateTargetPos()
{
    t4Vector dir = PathPos - Orientation.P;
    dir = dir * 0.1f;
    return AimTargetPos + dir;
}
#endif
