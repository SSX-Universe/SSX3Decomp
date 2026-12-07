#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003C0B10", func_003C0B10);
#ifdef SKIP_ASM
typedef struct {
    char Unknown000[0xC80]; // the data sent with each call
    char Unknown0C80[0x40];  // the RPC client data
} tUnknown0050AD00;

extern tUnknown0050AD00 D_0050AD00;

void func_003C51E8(void* dest, void* source, int size);
int sceSifCheckStatRpc(void* client);
int sceSifCallRpc(void* client, int number, int mode, void* send, int sendSize, void* receive, int receiveSize,
                  void* endFunction, void* endParameter);

void func_003C0B10(int number, void* source, int size)
{
    int mode = number == 2;
    volatile int i;
    if (size) {
        func_003C51E8(D_0050AD00.Unknown000, source, size);
    }
    while (sceSifCheckStatRpc(D_0050AD00.Unknown0C80)) {
        for (i = 0; i < 10000; i++) {
        }
    }
    sceSifCallRpc(D_0050AD00.Unknown0C80, number, mode, D_0050AD00.Unknown000, size, 0, 0, 0, 0);
}
#endif
