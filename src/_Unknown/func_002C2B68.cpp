#include "common.h"
#include "mutex.h"
#include "util/gamelinkalloc.h"

INCLUDE_ASM("_Unknown/func_002C2B68", gameLinkDestroyMutex__FP5MUTEX);
#ifdef SKIP_ASM
void gameLinkDestroyMutex(MUTEX* mutex)
{
    MUTEX_destroy(mutex);
    gameLinkFree(mutex);
}
#endif
