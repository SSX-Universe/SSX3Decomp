#include "common.h"
#include "snd.h"

INCLUDE_ASM("snd/cmn/sbvalid", SNDBANKI_valid);
#ifdef SKIP_ASM
// 0 when bank is a loaded bank that can be used; an error code otherwise.
int SNDBANKI_valid(int bank)
{
    if (bank < 0 || bank >= D_0050A8E8.sso.set.maxbanks) {
        return -8;
    }
    if (D_0050A8E8.banklist[bank].phdr == 0) {
        return -8;
    }
    if (D_0050A8E8.banklist[bank].locked != 0) {
        return -18;
    }
    return 0;
}
#endif
