#include "common.h"
#include "sound/monitor.h"

INCLUDE_ASM("_Unknown/func_002ADC10", MONITOR_Update__8cMonitor);
#ifdef SKIP_ASM
// Counts the 100 Hz ticks while not paused.
void cMonitor::MONITOR_Update()
{
    if (!mPaused) {
        mCounter++;
    }
}
#endif
