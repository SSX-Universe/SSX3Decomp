#include "common.h"
#include "filesys.h"
#include "sifdev.h"

INCLUDE_ASM("_UnknownLib/func_003E33B0", FILEDEV_readexec);
#ifdef SKIP_ASM
// Does the host read FILEDEV_readreq queued: seeks unless the file is already there, reads, remembers where the
// file now is and finishes the running file operation with whether everything was read. Returns 0.
int FILEDEV_readexec(void)
{
    if (gReadRequest.Unknown00 != 0) {
        if (D_00450C40[0] != gReadRequest.fd || hostreadpos[0] != gReadRequest.offset) {
            sceLseek(gReadRequest.fd, gReadRequest.offset, 0);
        }
        {
            int ok = sceRead(gReadRequest.fd, gReadRequest.data, gReadRequest.size) == gReadRequest.size;
            D_00450C40[0] = gReadRequest.fd;
            hostreadpos[0] = gReadRequest.offset + gReadRequest.size;
            gReadRequest.Unknown00 = 0;
            iFILESYS_CommandCompleteCallback(ok);
        }
    }
    return 0;
}
#endif
