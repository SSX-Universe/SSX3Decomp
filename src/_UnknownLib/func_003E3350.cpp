#include "common.h"
#include "filesys.h"

INCLUDE_ASM("_UnknownLib/func_003E3350", FILEDEV_readreq__FiPvii);
#ifdef SKIP_ASM
// Starts a read of size bytes at offset: at once on the disc (device 1, the fd's top byte), else queued for the
// sync task (returning 1).
int FILEDEV_readreq(int fd, void* data, int offset, int size)
{
    int handle = fd & 0xFFFFFF;
    int device = fd >> 24;

    if (device == 1) {
        return func_003E4648(handle, data, offset, size);
    } else {
        gReadRequest.Unknown00 = 1;
        gReadRequest.fd = handle;
        gReadRequest.data = data;
        gReadRequest.offset = offset;
        gReadRequest.size = size;
        return 1;
    }
}
#endif
