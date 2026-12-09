#include "common.h"
#include "filesys.h"
#include "sifdev.h"

INCLUDE_ASM("_UnknownLib/func_003E33B0", FILEDEV_readexec);
#ifdef SKIP_ASM
// Does the host read FILEDEV_readreq queued: seeks unless the file is already there, reads, remembers where the
// file now is and finishes the running file operation with whether everything was read. Returns 0.
int FILEDEV_readexec(void)
{
    if (D_00519C20.Unknown00 != 0) {
        if (D_00450C40[0] != D_00519C20.fd || D_00450C4C[0] != D_00519C20.offset) {
            sceLseek(D_00519C20.fd, D_00519C20.offset, 0);
        }
        {
            int ok = sceRead(D_00519C20.fd, D_00519C20.data, D_00519C20.size) == D_00519C20.size;
            D_00450C40[0] = D_00519C20.fd;
            D_00450C4C[0] = D_00519C20.offset + D_00519C20.size;
            D_00519C20.Unknown00 = 0;
            iFILESYS_CommandCompleteCallback(ok);
        }
    }
    return 0;
}
#endif
