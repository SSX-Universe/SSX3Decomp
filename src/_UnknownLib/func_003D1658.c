#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003D1658", PATHI_printf);
#ifdef SKIP_ASM
// An empty varargs hook.
void PATHI_printf(const char* format, ...)
{
}
#endif
