#include "common.h"
#include "be/beintnewrace.h"

INCLUDE_ASM("_Unknown/func_00145668", getPeakSplitTimePoints__C19cBENewRaceInterface12eBEGameEventii);
#ifdef SKIP_ASM
// Peak race game events start at 6; there are three difficulties each.
int cBENewRaceInterface::getPeakSplitTimePoints(eBEGameEvent gameEvent, int difficulty, int split) const
{
    difficulty += (gameEvent - 6) * 3;
    return D_00440D18[difficulty].SplitPoints[split];
}
#endif
