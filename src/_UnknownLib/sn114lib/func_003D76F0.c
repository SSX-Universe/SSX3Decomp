#include "common.h"

INCLUDE_ASM("_UnknownLib/sn114lib/func_003D76F0", func_003D76F0);
#ifdef SKIP_ASM
#include <stdarg.h>

void func_003D7418(int* args);

void func_003D76F0(int first, int count, ...) {
    int args[20];
    int* p;
    va_list ap;

    args[0] = first;
    va_start(ap, count);
    if (count > 0) {
        p = &args[1];
        do {
            count--;
            *p++ = va_arg(ap, int);
        } while (count != 0);
    }
    va_end(ap);
    func_003D7418(args);
}
#endif
