#include "common.h"
#include "snd.h"
#include <string.h>

INCLUDE_ASM("snd/cmn/SNDI_mult16", SNDI_findmult16__Fii);
#ifdef SKIP_ASM
int SNDI_findmult16(int value1, int value2)
{
    return SNDI_findprime(value1, value2 / 16) * 16;
}
#endif
