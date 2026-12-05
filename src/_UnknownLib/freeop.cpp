#include "common.h"
#include "mutex.h"
#include "realmem.h"

// A file system operation (the mangled name's type). Only its size (0x30) is known.
struct FILEOPERATION_def {
    char Unknown0[0x30];
};

// The file system's mutex (D_00519AC4), declared without a size so it is reached by its address, not $gp.
extern MUTEX D_00519AC4[];

INCLUDE_ASM("_UnknownLib/freeop", freeop__FP17FILEOPERATION_def);
#ifdef SKIP_ASM
// Clears the operation so it can be reserved again (reserveop).
void freeop(FILEOPERATION_def* op)
{
    MUTEX_lock(D_00519AC4);
    MEM_fill(op, 0, sizeof(FILEOPERATION_def));
    MUTEX_unlock(D_00519AC4);
}
#endif
