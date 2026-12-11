#include "common.h"
#include "mutex.h"

INCLUDE_ASM("_Unknown/func_002C2BB8", gameLinkUnlockMutex__FP5MUTEX);
#ifdef SKIP_ASM
void gameLinkUnlockMutex(MUTEX* mutex)
{
    MUTEX_unlock(mutex);
}
#endif
