#include "common.h"
#include "mutex.h"
#include "util/gamelinkalloc.h"

INCLUDE_ASM("_Unknown/func_002C2B28", func_002C2B28__Fv);
#ifdef SKIP_ASM
// Allocates and creates a mutex.
MUTEX* func_002C2B28()
{
    MUTEX* mutex = static_cast<MUTEX*>(func_002C28C0("mutex", sizeof(MUTEX), 0));
    MUTEX_create(mutex);
    return mutex;
}
#endif
