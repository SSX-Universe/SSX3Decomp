#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003D32A8", PATH_version);
#ifdef SKIP_ASM
extern char D_0044ED48[];

void* PATH_version(void) {
    return D_0044ED48;
}
#endif
