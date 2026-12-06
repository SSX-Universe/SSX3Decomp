#include "common.h"

INCLUDE_ASM("snd/cmn/smemman", SNDMEMI_constrain__FPUiPi);

INCLUDE_ASM("snd/cmn/smemman", SNDMEMI_init__FPvi);

int func_003C6240(); // signature not known yet

INCLUDE_ASM("snd/cmn/smemman", SNDMEMI_restore__Fv);
#ifdef SKIP_ASM
int SNDMEMI_restore__Fv(void)
{
    return func_003C6240();
}
#endif

INCLUDE_ASM("snd/cmn/smemman", SNDMEMI_allocz__Fi);

INCLUDE_ASM("snd/cmn/smemman", SNDMEMI_free__FPv);
