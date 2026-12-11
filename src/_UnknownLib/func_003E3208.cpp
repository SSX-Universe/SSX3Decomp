#include "common.h"
#include "filesys.h"
#include "sifdev.h"

extern "C" {
// Splits a path into the device it names (1 for the disc, 2 for the host) and the file name without the prefix.
int FILEDEV_resolvename(const char* path, char* name, int* device);
// Opens a disc file for the given mode (see FILEDEV_open); sets *handle to the file number.
int CDVD_findfile(const char* name, unsigned int mode, int* handle);
}

INCLUDE_ASM("_UnknownLib/func_003E3208", FILEDEV_open__FPCcUiPi);
#ifdef SKIP_ASM
// Opens a file on the disc or the host. The handle gets the device in its top byte. On the host, mode 1 reads and
// 0, 2 and 6 write (the three sceOpen flag sets differ in the create, truncate and append bits). Returns 1 on success.
int FILEDEV_open(const char* path, unsigned int mode, int* handle)
{
    char name[0x100];
    int device;
    int flags;

    FILEDEV_resolvename(path, name, &device);
    if (device == 1) {
        if (CDVD_findfile(name, mode, handle) == 0) {
            return 0;
        }
        *handle |= 0x1000000;
        return 1;
    }
    if (device != 2) {
        return 0;
    }
    switch (mode & 7) {
    case 1:
        flags = 1;
        break;
    case 0:
        flags = 0x103;
        break;
    case 2:
        flags = 0x203;
        break;
    case 6:
        flags = 0x603;
        break;
    default:
        *handle = -1;
        return 0;
    }
    *handle = sceOpen(name, flags);
    if (*handle < 0) {
        *handle = 0;
        return 0;
    }
    *handle |= device << 24;
    return 1;
}
#endif
