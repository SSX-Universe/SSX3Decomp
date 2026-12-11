#include "common.h"
#include "mutex.h"
#include "util/gamelinkalloc.h"

INCLUDE_ASM("_Unknown/func_002C2B28", gameLinkCreateMutex__Fv);
#ifdef SKIP_ASM
// Allocates and creates a mutex.
MUTEX* gameLinkCreateMutex()
{
    MUTEX* mutex = static_cast<MUTEX*>(gameLinkAlloc("mutex", sizeof(MUTEX), 0));
    MUTEX_create(mutex);
    return mutex;
}
#endif
