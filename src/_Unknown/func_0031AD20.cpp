#include "common.h"

INCLUDE_ASM("_Unknown/func_0031AD20", discTraySyncTask__Fv);
#ifdef SKIP_ASM
extern "C" int sceCdTrayReq(int mode, unsigned int* traycnt);
extern "C" void CDVD_recoverread();
extern int gDiscTrayOpened; // set when the disc tray has been opened
extern int gDiscTrayClearRequest; // set to clear the tray count on the next call
extern int gDiscState[]; // the disc state flags (first word)

// The disc tray sync task systemInit installs (unnamed): clears the tray count when asked, and when the flags show
// the tray moved, notes whether it was opened, clears those flags and calls CDVD_recoverread.
int discTraySyncTask()
{
    int flags = gDiscState[0];
    unsigned int count[2];
    if (gDiscTrayClearRequest) {
        gDiscTrayClearRequest = 0;
        count[0] = 0;
        sceCdTrayReq(2, &count[0]);
    }
    if ((flags & 6) == 6) {
        count[1] = 0;
        sceCdTrayReq(2, &count[1]);
        if (count[1]) {
            gDiscTrayOpened = 1;
        }
        gDiscState[0] &= ~6;
        CDVD_recoverread();
    }
    return 0;
}
#endif
