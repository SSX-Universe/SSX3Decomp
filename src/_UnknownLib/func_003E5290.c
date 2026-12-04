#include "common.h"
#include "eekernel.h"

INCLUDE_ASM("_UnknownLib/func_003E5290", func_003E5290);
#ifdef SKIP_ASM
// An alarm handler: wakes the thread passed as its argument.
int func_003E5290(int alarm, unsigned short time, int thread) {
    return iWakeupThread(thread);
}
#endif
