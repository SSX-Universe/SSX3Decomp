#include "common.h"
#include "sound/bankmonitor.h"

INCLUDE_ASM("_Unknown/func_002AD810", BANKMONITOR_CameraChange__12cBankMonitor);
#ifdef SKIP_ASM
// Forgets every instance's last distance, so the Doppler shift doesn't jump on the new camera.
void cBankMonitor::BANKMONITOR_CameraChange()
{
    for (int i = 0; i < 64; i++) {
        mBankMonitorInstance[i].InvalidateDoppler();
    }
}
#endif
