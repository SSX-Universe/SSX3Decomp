#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003DBED0", USTR_format1);
#ifdef SKIP_ASM
extern int USTR_format2(void* a, void* b, void* c, int d);

int USTR_format1(void* a, void* b, void* c) {
    return USTR_format2(a, b, c, 0);
}
#endif
