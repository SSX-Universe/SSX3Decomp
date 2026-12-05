#include "common.h"
#include "sound/monitor.h"

INCLUDE_ASM("_Unknown/func_002AB828", Update__16cMonitorInstanceP11cController);
#ifdef SKIP_ASM
void cMonitorInstance::Update(cController* controller)
{
    if (mEnabled == 0) {
        return;
    }
    mCountdown -= 10;
    if (mCountdown < 5) {
        // Retail passes only the slot: the callbacks stored here take a cMonitorInstance* alone.
        if ((controller->*reinterpret_cast<int (cController::*)(cMonitorInstance*)>(mCallback))(this) != 0) {
            Reset();
        } else {
            mCountdown += mCountReset;
        }
    }
}
#endif
