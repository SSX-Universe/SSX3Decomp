#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003E35B0", CDVD_sleep);
#ifdef SKIP_ASM
#include "eekernel.h"

void CDVD_alarmsignal(int id, unsigned short time, void* common);

// Sleeps on a semaphore that an alarm signals.
void CDVD_sleep(int time)
{
    struct SemaParam param;
    int sema;
    unsigned short ticks = time;
    param.maxCount = 1;
    param.initCount = 0;
    param.option = 0;
    sema = CreateSema(&param);
    SetAlarm(ticks, CDVD_alarmsignal, (void*)sema);
    WaitSema(sema);
    DeleteSema(sema);
}
#endif
