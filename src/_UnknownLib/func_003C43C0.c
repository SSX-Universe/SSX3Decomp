#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003C43C0", func_003C43C0);
#ifdef SKIP_ASM
typedef struct {
    void* data;
    void* addr;
    int size;
    int mode;
} tUnknownSifDma;

int FlushCache(int operation);
int iFlushCache(int operation);
int sceSifDmaStat(int id);
int isceSifDmaStat(int id);
int sceSifSetDma(tUnknownSifDma* data, int count);
int isceSifSetDma(tUnknownSifDma* data, int count);

extern int D_0044E178[]; // the last transfer

// Sends a block to the IOP once the last transfer is done.
void func_003C43C0(void* data, void* addr, int size, int fromInterrupt)
{
    tUnknownSifDma transfer;
    transfer.data = data;
    transfer.size = size;
    transfer.addr = addr;
    transfer.mode = 0;
    if (fromInterrupt) {
        iFlushCache(0);
        while (isceSifDmaStat(D_0044E178[0]) >= 0) {
        }
        D_0044E178[0] = isceSifSetDma(&transfer, 1);
    } else {
        FlushCache(0);
        while (sceSifDmaStat(D_0044E178[0]) >= 0) {
        }
        D_0044E178[0] = sceSifSetDma(&transfer, 1);
    }
}
#endif
