#include "common.h"
#include "be/beintnewrace.h"

INCLUDE_ASM("_Unknown/func_0015BB78", getNumberMission__C19cBENewRaceInterface);
#ifdef SKIP_ASM
int cBENewRaceInterface::getNumberMission() const
{
    return newRace.iNumberMissionRiders;
}
#endif
