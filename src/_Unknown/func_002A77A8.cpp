#include "common.h"
#include "sound/crowdsys.h"
#include "sound/bankmonitor.h"

INCLUDE_ASM("_Unknown/func_002A77A8", UpdateSwellCallback__9cCrowdSysP20cBankMonitorInstancef);
#ifdef SKIP_ASM
void cCrowdSys::UpdateSwellCallback(cBankMonitorInstance* monitor, float delta)
{
    static_cast<tUnknownCrowdInstance*>(monitor->GetPtr())->UpdateSwell(monitor, delta);
}
#endif
