#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003F43D0", NetPrintfCode);
#ifdef SKIP_ASM
int NetPrintfCode(const char* format, ...)
{
    return 1;
}
#endif
