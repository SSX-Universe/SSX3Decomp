#include "common.h"
#include "snd.h"

INCLUDE_ASM("snd/cmn/sballoc", SNDBANKI_alloc__Fv);
#ifdef SKIP_ASM
// The first free banklist entry, or -9.
int SNDBANKI_alloc(void)
{
    int i;
    for (i = 0; i < sndgs.sso.set.maxbanks; i++) {
        if (sndgs.banklist[i].phdr == 0) {
            return i;
        }
    }
    return -9;
}
#endif

INCLUDE_ASM("snd/cmn/sballoc", SNDBANKI_getppatch__FP8BANKVER5i);
#ifdef SKIP_ASM
void* SNDBANKI_getppatch(BANKVER5* pb, int patnum)
{
    if (patnum >= pb->numpatches) {
        return 0;
    }
    if (pb->patch[patnum] == 0) {
        return 0;
    }
    return (char*)&pb->patch[patnum] + pb->patch[patnum];
}
#endif
