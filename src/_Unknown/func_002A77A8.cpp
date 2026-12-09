#include "common.h"
#include "sound/crowdsys.h"
#include "sound/bankmonitor.h"

INCLUDE_ASM("_Unknown/func_002A77A8", func_002A77A8__9cCrowdSysP20cBankMonitorInstancef);
#ifdef SKIP_ASM
void cCrowdSys::func_002A77A8(cBankMonitorInstance* monitor, float delta)
{
    static_cast<tUnknownCrowdInstance*>(monitor->GetPtr())->func_002A68B0(monitor, delta);
}
#endif
