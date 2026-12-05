#include "common.h"
#include "filesys.h"
#include "mutex.h"
#include "realmem.h"

extern MUTEX D_00519AC4; // guards the FILESYS handle pool

INCLUDE_ASM("_UnknownLib/freehandle", freehandle__FP10HANDLE_def);
#ifdef SKIP_ASM
// Returns a handle to the pool by clearing it.
void freehandle(HANDLE_def* handle)
{
    MUTEX_lock(&D_00519AC4);
    MEM_fill(handle, 0, sizeof(HANDLE_def));
    MUTEX_unlock(&D_00519AC4);
}
#endif
