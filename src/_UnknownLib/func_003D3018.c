#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003D3018", PATH_setcallbacks);
#ifdef SKIP_ASM
extern int songprogress[];
extern int eventrelease[];

void PATH_setcallbacks(int value0, int value1) {
    songprogress[0] = value0;
    eventrelease[0] = value1;
}
#endif
