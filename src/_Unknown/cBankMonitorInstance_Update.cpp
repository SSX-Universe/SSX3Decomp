#include "common.h"
#include "sound/bankmanager.h"
#include "sound/controller.h"

INCLUDE_ASM("_Unknown/cBankMonitorInstance_Update", Update__20cBankMonitorInstanceP11cControllerf);
#ifdef SKIP_ASM
// Runs the instance's per-update callback, then positions the sound with the bank manager of the controller,
// which retail reaches as cSSXAudio's: [controller+0x118] (its cStreamSys), then that object's first word. Written
// as raw loads because going through cSSXAudio::GetStreamSys() lets GCC turn the cBankMonitor null check into a
// movz, which retail doesn't have.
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
