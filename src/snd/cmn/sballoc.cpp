#include "common.h"
#include "snd.h"

INCLUDE_ASM("snd/cmn/sballoc", SNDBANKI_alloc__Fv);
#ifdef SKIP_ASM
// The first free banklist entry, or -9.
int SNDBANKI_alloc(void)
{
    int i;
    for (i = 0; i < D_0050A8E8.sso.set.maxbanks; i++) {
        if (D_0050A8E8.banklist[i].phdr == 0) {
            return i;
        }
    }
    return -9;
}
#endif

INCLUDE_ASM("snd/cmn/sballoc", SNDBANKI_getppatch__FP8BANKVER5i);
#ifdef SKIP_ASM
void* SNDBANKI_getppatch(BANKVER5* header, int patch)
{
    if (patch >= header->numpatches) {
        return 0;
    }
    if (header->patch[patch] == 0) {
        return 0;
    }
    return (char*)&header->patch[patch] + header->patch[patch];
}
#endif
