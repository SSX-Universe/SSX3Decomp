#include "common.h"
#include "snd.h"

INCLUDE_ASM("snd/cmn/sserver", SNDSYSI_variabletimerservice__Fv);

INCLUDE_ASM("snd/cmn/sserver", SNDSYSI_timerservice__Fi);

INCLUDE_ASM("snd/cmn/sserver", SNDSYSI_100hzserver__Fv);

INCLUDE_ASM("snd/cmn/sserver", DefaultMutexLockFn__3Sndv);
#ifdef SKIP_ASM
// The default lock and unlock hooks of SNDSYS_entercritical and SNDSYS_leavecritical.
namespace Snd {
int DefaultMutexLockFn()
{
    return SNDI_mutexlock();
}
}
#endif

INCLUDE_ASM("snd/cmn/sserver", DefaultMutexUnlockFn__3Sndv);
#ifdef SKIP_ASM
namespace Snd {
int DefaultMutexUnlockFn()
{
    return SNDI_mutexunlock();
}
}
#endif

INCLUDE_ASM("snd/cmn/sserver", SNDSYS_entercritical);
#ifdef SKIP_ASM
void SNDSYS_entercritical()
{
    D_0044C46C();
    D_0050A8E8.incritical++;
}
#endif

INCLUDE_ASM("snd/cmn/sserver", SNDSYS_leavecritical);
#ifdef SKIP_ASM
void SNDSYS_leavecritical()
{
    D_0050A8E8.incritical--;
    D_0044C470();
}
#endif
