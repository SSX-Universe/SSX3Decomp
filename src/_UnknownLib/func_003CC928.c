#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003CC928", CODASetDelete);
#ifdef SKIP_ASM
extern int codadeletehook[];

void CODASetDelete(int value) {
    codadeletehook[0] = value;
}
#endif
