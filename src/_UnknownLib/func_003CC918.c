#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003CC918", CODASetNew);
#ifdef SKIP_ASM
extern int codanewhook[];

void CODASetNew(int value) {
    codanewhook[0] = value;
}
#endif
