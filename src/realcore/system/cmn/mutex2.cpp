#include "common.h"
#include "mutex.h"
#include "eekernel.h"

INCLUDE_ASM("realcore/system/cmn/mutex2", MUTEX_create);
#ifdef SKIP_ASM
int MUTEX_create(MUTEX* mutex)
{
    SemaParam param;
    mutex->reserved[2] = 0;
    mutex->reserved[1] = 0;
    param.maxCount = 1;
    param.initCount = 1;
    mutex->reserved[3] = CreateSema(&param);
    return 0;
}
#endif

INCLUDE_ASM("realcore/system/cmn/mutex2", MUTEX_destroy);
#ifdef SKIP_ASM
void MUTEX_destroy(MUTEX* mutex)
{
    DeleteSema(mutex->reserved[3]);
}
#endif

INCLUDE_ASM("realcore/system/cmn/mutex2", MUTEX_lock);

INCLUDE_ASM("realcore/system/cmn/mutex2", MUTEX_unlock);
