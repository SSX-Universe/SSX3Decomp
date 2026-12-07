#include "common.h"
#include "filesys.h"
#include "sifdev.h"

INCLUDE_ASM("_UnknownLib/func_003E32F8", FILEDEV_close__Fi);
#ifdef SKIP_ASM
// Closes a device file; the top byte of handle is the device (2 for the host, the only one that needs closing here).
int FILEDEV_close(int handle)
{
    int device = handle >> 24;
    int fd = handle & 0xFFFFFF;

    if (device == 2) {
        sceClose(fd);
        if (D_00450C40[0] == fd) {
            D_00450C40[0] = -1;
        }
    }
    return 0;
}
#endif
