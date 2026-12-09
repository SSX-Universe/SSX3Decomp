// Out-of-line copies of the inlines in bankmonitor.h (see docs/decomp_workflow.md, "Inline copies"). In retail they
// follow inline/monitor_2B9D88.
#ifdef SKIP_ASM
#pragma implementation "bankmonitor.h"
#endif
#include "common.h"
#include "sound/bankmonitor.h"

INCLUDE_ASM("inline/bankmonitor_2B9DE0", BANKMONITOR_GetInstance__12cBankMonitori);

INCLUDE_ASM("inline/bankmonitor_2B9DE0", BANKMONITOR_Paused__12cBankMonitor);

INCLUDE_ASM("inline/bankmonitor_2B9DE0", BANKMONITOR_SetDoppler__12cBankMonitorb);

INCLUDE_ASM("inline/bankmonitor_2B9DE0", BANKMONITOR_SetPositional__12cBankMonitorb);

INCLUDE_ASM("inline/bankmonitor_2B9DE0", BANKMONITOR_DopplerEnabled__12cBankMonitor);

INCLUDE_ASM("inline/bankmonitor_2B9DE0", BANKMONITOR_PositionalEnabled__12cBankMonitor);
