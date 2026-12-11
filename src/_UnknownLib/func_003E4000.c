#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003E4000", CDVD_checkread);
#ifdef SKIP_ASM
extern int gDiscState[];
void CDVD_recoverread();

int CDVD_checkread()
{
    if ((gDiscState[0] & 6) == 6) {
        gDiscState[0] &= ~6;
        CDVD_recoverread();
    }
    return 0;
}
#endif
