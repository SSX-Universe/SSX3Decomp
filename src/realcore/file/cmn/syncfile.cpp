#include "common.h"
#include "filesys.h"

int syncblockio(int handle, int offset, void* data, int size, int priority,
                int (*op)(int, int, void*, int, int, void*));

INCLUDE_ASM("realcore/file/cmn/syncfile", synccallback__FiiPv);

INCLUDE_ASM("realcore/file/cmn/syncfile", syncblockio__FiiPviiPFiiPviiPv_i);

INCLUDE_ASM("realcore/file/cmn/syncfile", FILESYS_opensync);

INCLUDE_ASM("realcore/file/cmn/syncfile", FILESYS_readsync);
#ifdef SKIP_ASM
int FILESYS_readsync(int handle, int offset, void* data, int size, int priority)
{
    return syncblockio(handle, offset, data, size, priority, FILESYS_read);
}
#endif

INCLUDE_ASM("realcore/file/cmn/syncfile", FILESYS_writesync);
#ifdef SKIP_ASM
int FILESYS_writesync(int handle, int offset, const void* data, int size, int priority)
{
    return syncblockio(handle, offset, (void*)data, size, priority, FILESYS_write);
}
#endif

INCLUDE_ASM("realcore/file/cmn/syncfile", FILESYS_closesync);
#ifdef SKIP_ASM
int FILESYS_closesync(int handle, int priority)
{
    int result = 0;
    int op = FILESYS_close(handle, priority, 0);
    if (op != 0) {
        FILESYS_waitop(op);
        result = FILESYS_completeop(op) != 0;
    }
    return result;
}
#endif

INCLUDE_ASM("realcore/file/cmn/syncfile", FILESYS_sizesync);

INCLUDE_ASM("realcore/file/cmn/syncfile", FILESYS_addbigsync);

INCLUDE_ASM("realcore/file/cmn/syncfile", FILESYS_delbigsync);

INCLUDE_ASM("realcore/file/cmn/syncfile", FILESYS_existssync);
