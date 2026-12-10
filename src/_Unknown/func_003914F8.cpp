#include "common.h"
#include "_Unknown/tUnknownVu0Patch.h"

INCLUDE_ASM("_Unknown/func_003914F8", func_003914F8__16tUnknownVu0Patch);
#ifdef SKIP_ASM
// EA hand-written VU0 code: cfc2.i interlocks, so this waits for the microprogram before reading vi1.
int tUnknownVu0Patch::func_003914F8()
{
    int vi1;
    asm volatile("cfc2.i %0, $vi1" : "=r"(vi1));
    return vi1;
}
#endif
