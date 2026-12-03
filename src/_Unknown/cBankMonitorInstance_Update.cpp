#include "common.h"
#include "sound/bankmanager.h"
#include "sound/controller.h"

INCLUDE_ASM("_Unknown/cBankMonitorInstance_Update", Update__20cBankMonitorInstanceP11cControllerf);
#ifdef SKIP_ASM
// Runs the instance's per-update callback, then positions the sound with the bank manager of the controller.
// Retail reads it as cSSXAudio's: [controller+0x118] (cMusicSys's pointer to the virtual cStreamSys), then that
// object's first word (cStreamSys's pointer to the virtual cBankManager). The plain conversion through the
// hierarchy, static_cast<cBankManager*>(controller), uses cBankSys's own pointer at controller+0x0 instead (96.65%),
// and every route through cSSXAudio (GetStreamSys, GetBankManager, static_cast to cBankMonitor) lets GCC turn the
// cBankMonitor null check into a movz (93.92%); so the two loads are written out raw.
void cBankMonitorInstance::Update(cController* controller, float delta)
{
    if (IsFree()) {
        return;
    }
    if (delta > 0.0f) {
        if (mCallback != 0) {
            (controller->*mCallback)(this, delta);
        }
        Update3D(controller != 0 ? **reinterpret_cast<cBankManager***>(reinterpret_cast<char*>(controller) + 0x118) : 0, delta);
    }
}
#endif
