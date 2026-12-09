#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003E3588", func_003E3588);
#ifdef SKIP_ASM
void iSignalSema(int sema);

// A handler's tail: signals the semaphore in its third argument, then switches interrupts back on.
void func_003E3588(int arg0, int arg1, int sema)
{
    iSignalSema(sema);
    __asm__ volatile("sync");
    __asm__ volatile("ei");
}
#endif
