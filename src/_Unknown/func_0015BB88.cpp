#include "common.h"
#include "be/beintnewrace.h"

INCLUDE_ASM("_Unknown/func_0015BB88", setRaceTime__19cBENewRaceInterfacei);
#ifdef SKIP_ASM
void cBENewRaceInterface::setRaceTime(int time)
{
    newRace.iRaceTime = time;
}
#endif
