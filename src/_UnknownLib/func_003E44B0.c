#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003E44B0", func_003E44B0);
#ifdef SKIP_ASM
typedef struct {
    int Unknown00;
    int Unknown04;
    int Unknown08; // a thread id
    int Unknown0C; // a semaphore id
} tUnknown00519C40;

extern tUnknown00519C40 D_00519C40;
void SYNCTASK_del(void* func);
void sceCdCallback(void* func);
int TerminateThread(int id);
int DeleteThread(int id);
int DeleteSema(int id);
int sceCdInit(int mode);
int func_003E4000();

void func_003E44B0(void)
{
    SYNCTASK_del(func_003E4000);
    sceCdCallback(0);
    TerminateThread(D_00519C40.Unknown08);
    DeleteThread(D_00519C40.Unknown08);
    DeleteSema(D_00519C40.Unknown0C);
    sceCdInit(5);
}
#endif
