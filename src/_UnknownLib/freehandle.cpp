#include "common.h"
#include "mutex.h"
#include "realmem.h"

// A FILESYS file handle (the name is from the mangled symbol). Size 0x110; its members are not known yet.
struct HANDLE_def {
    /* 0x000 */ char Unknown000[0x110];
};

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
