#include "common.h"
#include "mutex.h"

INCLUDE_ASM("_Unknown/func_002C2B98", func_002C2B98__FP5MUTEX);
#ifdef SKIP_ASM
void func_002C2B98(MUTEX* mutex)
{
    MUTEX_lock(mutex);
}
#endif
