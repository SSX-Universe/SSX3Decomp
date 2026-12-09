// Out-of-line copies of the inlines in monitor.h (see docs/decomp_workflow.md, "Inline copies"). In retail they
// follow inline/sndplayopts_2B9140.
#ifdef SKIP_ASM
#pragma implementation "monitor.h"
#endif
#include "common.h"
#include "sound/monitor.h"

INCLUDE_ASM("inline/monitor_2B9D88", MONITOR_Pause__8cMonitor);

INCLUDE_ASM("inline/monitor_2B9D88", MONITOR_Resume__8cMonitor);

INCLUDE_ASM("inline/monitor_2B9D88", MONITOR_Paused__8cMonitor);

INCLUDE_ASM("inline/monitor_2B9D88", MONITOR_Counter__8cMonitor);

INCLUDE_ASM("inline/monitor_2B9D88", MONITOR_Delta__8cMonitor);
