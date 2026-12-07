#include "common.h"
#include "filesys.h"
#include "sifdev.h"

INCLUDE_ASM("_UnknownLib/func_003E34E8", FILEDEV_getsize__Fi);
#ifdef SKIP_ASM
// The size of a device file; the top byte of handle is the device (1 for the disc).
int FILEDEV_getsize(int handle)
{
    int device = handle >> 24;
    int fd = handle & 0xFFFFFF;
    int size;

    if (device == 1) {
        size = func_003E48D8(fd, 0, 0, 0);
    } else {
        size = sceLseek(fd, 0, 2);
    }
    return size;
}
#endif
