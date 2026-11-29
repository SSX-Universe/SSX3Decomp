#include "common.h"
#include "mutex.h"
#include "util/gamelinkalloc.h"

INCLUDE_ASM("_Unknown/func_002C2B68", func_002C2B68__FP5MUTEX);
#ifdef SKIP_ASM
void func_002C2B68(MUTEX* mutex)
{
    MUTEX_destroy(mutex);
    func_002C28F8(mutex);
}
#endif
