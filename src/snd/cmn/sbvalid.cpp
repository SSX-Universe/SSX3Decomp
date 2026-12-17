#include "common.h"
#include "snd.h"

INCLUDE_ASM("snd/cmn/sbvalid", SNDBANKI_valid);
#ifdef SKIP_ASM
// 0 when bank is a loaded bank that can be used; an error code otherwise.
int SNDBANKI_valid(int bhandle)
{
    if (bhandle < 0 || bhandle >= sndgs.sso.set.maxbanks) {
        return -8;
    }
    if (sndgs.banklist[bhandle].phdr == 0) {
        return -8;
    }
    if (sndgs.banklist[bhandle].locked != 0) {
        return -18;
    }
    return 0;
}
#endif
