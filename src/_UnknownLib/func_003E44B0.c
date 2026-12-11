#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003E44B0", CDVD_restore);
#ifdef SKIP_ASM
typedef struct {
    int Unknown00;
    int Unknown04;
    int Unknown08; // a thread id
    int Unknown0C; // a semaphore id
} tUnknown00519C40;

extern tUnknown00519C40 gDiscState;
void SYNCTASK_del(void* func);
void sceCdCallback(void* func);
int TerminateThread(int id);
int DeleteThread(int id);
int DeleteSema(int id);
int sceCdInit(int mode);
int CDVD_checkread();

void CDVD_restore(void)
{
    SYNCTASK_del(CDVD_checkread);
    sceCdCallback(0);
    TerminateThread(gDiscState.Unknown08);
    DeleteThread(gDiscState.Unknown08);
    DeleteSema(gDiscState.Unknown0C);
    sceCdInit(5);
}
#endif
