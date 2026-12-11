#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003D32A8", PATH_version);
#ifdef SKIP_ASM
extern char pathlibauthor[];

void* PATH_version(void) {
    return pathlibauthor;
}
#endif
