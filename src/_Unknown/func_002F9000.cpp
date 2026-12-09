#include "common.h"

INCLUDE_ASM("_Unknown/func_002F9000", func_002F9000__FPCce);
#ifdef SKIP_ASM
// A variadic stub (retail has its debug printing compiled out) that returns its format string.
const char* func_002F9000(const char* format, ...)
{
    return format;
}
#endif
