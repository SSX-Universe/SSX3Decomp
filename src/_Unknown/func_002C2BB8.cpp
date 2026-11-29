#include "common.h"
#include "mutex.h"

INCLUDE_ASM("_Unknown/func_002C2BB8", func_002C2BB8__FP5MUTEX);
#ifdef SKIP_ASM
void func_002C2BB8(MUTEX* mutex)
{
    MUTEX_unlock(mutex);
}
#endif
