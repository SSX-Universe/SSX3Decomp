#include "common.h"

INCLUDE_ASM("snd/extern/coda/cmn/coda", CODASetNew);
#ifdef SKIP_ASM
extern int codanewhook[];

void CODASetNew(int value) {
    codanewhook[0] = value;
}
#endif

INCLUDE_ASM("snd/extern/coda/cmn/coda", CODASetDelete);
#ifdef SKIP_ASM
extern int codadeletehook[];

void CODASetDelete(int value) {
    codadeletehook[0] = value;
}
#endif
