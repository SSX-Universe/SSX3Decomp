#include "common.h"
#include "be/beintnewrace.h"

INCLUDE_ASM("_Unknown/func_001455D0", getPeakGoal__C19cBENewRaceInterface12eBEGameEventi);
#ifdef SKIP_ASM
int cBENewRaceInterface::getPeakGoal(eBEGameEvent gameEvent, int difficulty) const
{
    difficulty += (gameEvent - 6) * 3;
    return D_00440D18[difficulty].Goal;
}
#endif
