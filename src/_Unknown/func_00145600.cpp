#include "common.h"
#include "be/beintnewrace.h"

INCLUDE_ASM("_Unknown/func_00145600", getPeakTimeLimit__C19cBENewRaceInterface12eBEGameEventi);
#ifdef SKIP_ASM
int cBENewRaceInterface::getPeakTimeLimit(eBEGameEvent gameEvent, int difficulty) const
{
    difficulty += (gameEvent - 6) * 3;
    return D_00440D18[difficulty].TimeLimit;
}
#endif
