#include "common.h"
#include "filesys.h"
#include "mutex.h"

INCLUDE_ASM("_UnknownLib/reservehandle", reservehandle__Fv);
#ifdef SKIP_ASM
// Takes a free open-file slot (PSP name and signature).
HANDLE_def* reservehandle()
{
    int i;

    MUTEX_lock(&D_00519AB0.Unknown14);
    for (i = 0; i < D_00519AB0.Unknown04; i++) {
        if (((HANDLE_def*)D_00519AB0.Unknown2C)[i].info.fh == 0) {
            ((HANDLE_def*)D_00519AB0.Unknown2C)[i].info.fh = 1;
            break;
        }
    }
    MUTEX_unlock(&D_00519AB0.Unknown14);
    if (i == D_00519AB0.Unknown04) {
        // The PSP build reports this with REAL_abortmessage first.
        for (;;) {
        }
    }
    return &((HANDLE_def*)D_00519AB0.Unknown2C)[i];
}
#endif
