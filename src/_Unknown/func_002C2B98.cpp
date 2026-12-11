#include "common.h"
#include "mutex.h"

INCLUDE_ASM("_Unknown/func_002C2B98", gameLinkLockMutex__FP5MUTEX);
#ifdef SKIP_ASM
void gameLinkLockMutex(MUTEX* mutex)
{
    MUTEX_lock(mutex);
}
#endif
