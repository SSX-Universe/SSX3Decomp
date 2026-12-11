#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003D1690", PATHI_debugprintf);
#ifdef SKIP_ASM
// An empty varargs hook.
void PATHI_debugprintf(const char* format, ...)
{
}
#endif
