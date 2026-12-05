#include "common.h"
#include "filesys.h"
#include "sifdev.h"

INCLUDE_ASM("_UnknownLib/func_003E3478", FILEDEV_write__FiPvii);
#ifdef SKIP_ASM
// Writes size bytes of data at offset in the device file fd, then finishes the running file operation. Returns 0.
int FILEDEV_write(int fd, void* data, int offset, int size)
{
    fd &= 0xFFFFFF;
    sceLseek(fd, offset, 0);
    sceWrite(fd, data, size);
    iFILESYS_CommandCompleteCallback(1);
    return 0;
}
#endif
