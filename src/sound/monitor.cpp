#include "common.h"
#include "sound/monitor.h"
#include "sound/soundsys.h"

INCLUDE_ASM("sound/monitor", func_002AD848);

INCLUDE_ASM("sound/monitor", func_002AD860);

INCLUDE_ASM("sound/monitor", func_002AD888);

INCLUDE_ASM("sound/monitor", func_002AD930);

INCLUDE_ASM("sound/monitor", func_002AD940);

INCLUDE_ASM("sound/monitor", func_002AD970);

INCLUDE_ASM("sound/monitor", func_002AD980);

INCLUDE_ASM("sound/monitor", func_002AD990);

INCLUDE_ASM("sound/monitor", MONITOR_Callback__Fv);
#ifdef SKIP_ASM
void MONITOR_Callback()
{
    gMonitor->MONITOR_Update();
}
#endif

INCLUDE_ASM("sound/monitor", __8cMonitor14eSOUNDDEF_MODE);

INCLUDE_ASM("sound/monitor", func_002ADAC8);

INCLUDE_ASM("sound/monitor", MONITOR_BeginMonitoring__8cMonitor);
#ifdef SKIP_ASM
// Starts the monitor's periodic update by registering its callback with the sound library.
void cMonitor::MONITOR_BeginMonitoring()
{
    SNDSYS_add100hzclient(MONITOR_Callback);
}
#endif

INCLUDE_RODATA("sound/monitor", D_00483BA8);

INCLUDE_RODATA("sound/monitor", D_00483BC0);

