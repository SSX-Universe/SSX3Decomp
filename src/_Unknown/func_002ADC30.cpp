#include "common.h"
#include "sound/monitor.h"

INCLUDE_ASM("_Unknown/func_002ADC30", func_002ADC30__8cMonitori);
#ifdef SKIP_ASM
int cMonitor::func_002ADC30(int nth)
{
    for (int i = 0; i < 48; i++) {
        if (mMonitorInstance[i].IsFree()) {
            if (--nth == 0) {
                return i;
            }
        }
    }
    return -1;
}
#endif
