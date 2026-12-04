#include "common.h"
#include "mutex.h"
#include "eekernel.h"

INCLUDE_ASM("realcore/system/cmn/mutex2", MUTEX_create);

INCLUDE_ASM("realcore/system/cmn/mutex2", MUTEX_destroy);
#ifdef SKIP_ASM
void MUTEX_destroy(MUTEX* mutex)
{
    DeleteSema(mutex->reserved[3]);
}
#endif

INCLUDE_ASM("realcore/system/cmn/mutex2", MUTEX_lock);

INCLUDE_ASM("realcore/system/cmn/mutex2", MUTEX_unlock);
