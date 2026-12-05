#include "common.h"
#include "mutex.h"
#include "eekernel.h"

// Nonzero while running in an interrupt handler (the thread code reads it too): signal with iSignalSema then.
extern int D_00450DE4;

INCLUDE_ASM("realcore/system/cmn/mutex2", MUTEX_create);
#ifdef SKIP_ASM
int MUTEX_create(MUTEX* mutex)
{
    SemaParam param;
    mutex->reserved[2] = 0;
    mutex->reserved[1] = 0;
    param.maxCount = 1;
    param.initCount = 1;
    mutex->reserved[3] = CreateSema(&param);
    return 0;
}
#endif

INCLUDE_ASM("realcore/system/cmn/mutex2", MUTEX_destroy);
#ifdef SKIP_ASM
void MUTEX_destroy(MUTEX* mutex)
{
    DeleteSema(mutex->reserved[3]);
}
#endif

INCLUDE_ASM("realcore/system/cmn/mutex2", MUTEX_lock);
#ifdef SKIP_ASM
// Takes the mutex; the owning thread may take it again (the lock counts).
void MUTEX_lock(MUTEX* mutex)
{
    if (mutex->reserved[1] == GetThreadId()) {
        mutex->reserved[2]++;
    } else {
        WaitSema(mutex->reserved[3]);
        mutex->reserved[1] = GetThreadId();
        mutex->reserved[2]++;
    }
}
#endif

INCLUDE_ASM("realcore/system/cmn/mutex2", MUTEX_unlock);
#ifdef SKIP_ASM
// Releases one lock; the semaphore is signalled when the owner's count reaches 0 (or by a non-owner).
void MUTEX_unlock(MUTEX* mutex)
{
    if (mutex->reserved[1] == GetThreadId()) {
        if (--mutex->reserved[2] != 0) {
            return;
        }
        mutex->reserved[1] = 0;
    }
    if (D_00450DE4 != 0) {
        iSignalSema(mutex->reserved[3]);
    } else {
        SignalSema(mutex->reserved[3]);
    }
}
#endif
