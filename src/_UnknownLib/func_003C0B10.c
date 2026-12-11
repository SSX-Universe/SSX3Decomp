#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003C0B10", SNDDRV_iopcall);
#ifdef SKIP_ASM
typedef struct {
    char Unknown000[0xC80]; // the data sent with each call
    char Unknown0C80[0x40];  // the RPC client data
} tUnknown0050AD00;

extern tUnknown0050AD00 SndDrvPs2;

void func_003C51E8(void* dest, void* source, int size);
int sceSifCheckStatRpc(void* client);
int sceSifCallRpc(void* client, int number, int mode, void* send, int sendSize, void* receive, int receiveSize,
                  void* endFunction, void* endParameter);

void SNDDRV_iopcall(int number, void* source, int size)
{
    int mode = number == 2;
    volatile int i;
    if (size) {
        func_003C51E8(SndDrvPs2.Unknown000, source, size);
    }
    while (sceSifCheckStatRpc(SndDrvPs2.Unknown0C80)) {
        for (i = 0; i < 10000; i++) {
        }
    }
    sceSifCallRpc(SndDrvPs2.Unknown0C80, number, mode, SndDrvPs2.Unknown000, size, 0, 0, 0, 0);
}
#endif
