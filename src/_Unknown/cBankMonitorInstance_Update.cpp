#include "common.h"
#include "sound/bankmanager.h"
#include "sound/controller.h"

INCLUDE_ASM("_Unknown/cBankMonitorInstance_Update", Update__20cBankMonitorInstanceP11cControllerf);
#ifdef SKIP_ASM
// Runs the instance's per-update callback, then positions the sound with the controller's bank manager.
void cBankMonitorInstance::Update(cController* controller, float delta)
{
    if (IsFree()) {
        return;
    }
    if (delta > 0.0f) {
        if (mCallback != 0) {
            (controller->*mCallback)(this, delta);
        }
        Update3D(controller != 0 ? *controller->Unknown118 : 0, delta);
    }
}
#endif
