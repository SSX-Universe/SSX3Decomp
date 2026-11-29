#include "common.h"
#include "sound/monitor.h"

INCLUDE_ASM("_Unknown/func_002ADCA0", MONITOR_Create__8cMonitoriPM11cControllerFP11cControllerR11cControllerP16cMonitorInstance_iPviiii);
#ifdef SKIP_ASM
// Posts the callback in a free slot. Nested calls take successive free slots.
int cMonitor::MONITOR_Create(int delayMs, int (cController::*callback)(cController&, cMonitorInstance*), void* ptr,
                             int data1, int data2, int data3, int data4)
{
    int slot = func_002ADC30(++mReEntryCheck);
    if (slot >= 0) {
        mMonitorInstance[slot].func_002AD888(delayMs, callback, ptr, data1, data2, data3, data4);
    }
    mReEntryCheck--;
    return slot;
}
#endif
