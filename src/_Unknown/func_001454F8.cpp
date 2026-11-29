#include "common.h"
#include "be/beintnewrace.h"

INCLUDE_ASM("_Unknown/func_001454F8", getTimeLimit__C19cBENewRaceInterfacei);
#ifdef SKIP_ASM
// The peak events keep their limits in a table of their own. Otherwise the limit is looked up by location and
// heat, first for the current location and then for the next one.
int cBENewRaceInterface::getTimeLimit(int heat) const
{
    if (newRace.cGameEvent >= 6 && newRace.cGameEvent <= 11) {
        return getPeakTimeLimit(static_cast<eBEGameEvent>(newRace.cGameEvent), heat);
    }
    if (heat == 0) {
        heat = 1;
    }
    for (int i = 0; i < 30; i++) {
        if (D_00440B38[i].Location == newRace.iLocationIdx && D_00440B38[i].Heat == heat) {
            return D_00440B38[i].TimeLimit;
        }
    }
    for (int i = 0; i < 30; i++) {
        if (D_00440B38[i].Location == mNextLocation && D_00440B38[i].Heat == heat) {
            return D_00440B38[i].TimeLimit;
        }
    }
    return -1;
}
#endif
