#include "common.h"
#include "debug.h"

INCLUDE_ASM("_Unknown/bxLogPrint", bxLogPrint);

#ifdef SKIP_ASM
void bxLogPrint(const char* format, ...)
{
}
#endif
