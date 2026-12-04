#include "common.h"
#include "sound/monitor.h"

INCLUDE_ASM("_Unknown/func_002ADDE0", MONITOR_DestroyAll__8cMonitorPM11cControllerFP11cControllerR11cControllerP16cMonitorInstance_i);
#ifdef SKIP_ASM
// Resets every monitor instance that calls back through callback. The PSP tests each slot with the inline
// cMonitorInstance::Calls(callback), which takes the callback by value (hence the copy and the bool here).
void cMonitor::MONITOR_DestroyAll(int (cController::*callback)(cController&, cMonitorInstance*))
{
    // unsigned: an int counter gets reversed into a down-count; retail counts up (with a signed compare).
    for (unsigned int i = 0; i < 48; i++) {
        cMonitorInstance* inst = &mMonitorInstance[i];
        int (cController::*cb)(cController&, cMonitorInstance*) = callback;
        bool same = cb == inst->mCallback;
        if (same) {
            inst->Reset();
        }
    }
}
#endif
