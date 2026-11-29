#include "common.h"
#include "sound/monitor.h"
#include "sound/soundsys.h"

INCLUDE_ASM("sound/monitor", __16cMonitorInstance);
#ifdef SKIP_ASM
cMonitorInstance::cMonitorInstance()
{
    mEnabled = 0;
    mCountReset = -1;
}
#endif

INCLUDE_ASM("sound/monitor", _$_16cMonitorInstance);
#ifdef SKIP_ASM
cMonitorInstance::~cMonitorInstance()
{
}
#endif

INCLUDE_ASM("sound/monitor", func_002AD888__16cMonitorInstanceiPM11cControllerFP11cControllerR11cControllerP16cMonitorInstance_iPviiii);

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

INCLUDE_ASM("sound/monitor", __8cMonitori14eSOUNDDEF_MODE);
#ifdef SKIP_ASM
// mPaused is left as it is on the PS2.
cMonitor::cMonitor(eSOUNDDEF_MODE mode)
    : cSoundSys(mode), cSndPlayOpts(mode), mCounter(0), mLastCounter(0), mReEntryCheck(0)
{
    gMonitor = this;
}
#endif

INCLUDE_ASM("sound/monitor", func_002ADAC8);

INCLUDE_ASM("sound/monitor", MONITOR_BeginMonitoring__8cMonitor);
#ifdef SKIP_ASM
// Starts the monitor's periodic update by registering its callback with the sound library.
void cMonitor::MONITOR_BeginMonitoring()
{
    SNDSYS_add100hzclient(MONITOR_Callback);
}
#endif

INCLUDE_RODATA("sound/monitor", _vt$8cMonitor);

INCLUDE_RODATA("sound/monitor", D_00483BC0);

