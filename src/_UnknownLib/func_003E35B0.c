#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003E35B0", func_003E35B0);
#ifdef SKIP_ASM
#include "eekernel.h"

void func_003E3588(int id, unsigned short time, void* common);

// Sleeps on a semaphore that an alarm signals.
void func_003E35B0(int time)
{
    struct SemaParam param;
    int sema;
    unsigned short ticks = time;
    param.maxCount = 1;
    param.initCount = 0;
    param.option = 0;
    sema = CreateSema(&param);
    SetAlarm(ticks, func_003E3588, (void*)sema);
    WaitSema(sema);
    DeleteSema(sema);
}
#endif
