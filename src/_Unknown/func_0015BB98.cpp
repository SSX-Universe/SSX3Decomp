#include "common.h"
#include "be/beintnewrace.h"

INCLUDE_ASM("_Unknown/func_0015BB98", getRaceTime__C19cBENewRaceInterface);
#ifdef SKIP_ASM
int cBENewRaceInterface::getRaceTime() const
{
    return newRace.iRaceTime;
}
#endif
