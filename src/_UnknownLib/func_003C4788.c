#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003C4788", func_003C4788);
#ifdef SKIP_ASM
typedef struct {
    char Unknown0000[0xCC0];
    volatile unsigned char Unknown0CC0; // the number of transfers queued (volatile: the retail load is not folded into a signed lb)
} tUnknown0050AD00;

extern tUnknown0050AD00 D_0050AD00;
void func_003C45E8(int unknown); // drives the queued transfers
int func_003C4668(int a, int b, int c, int d, int e); // queues one transfer

// Queues a transfer to sound memory in pieces of up to 4 KB (devvy SNDDRV_queueUpload; name kept func_). Before each
// piece it waits until at least 5 of the 28 queue slots are free. Returns the last piece's id, 0 for a size of 0.
int func_003C4788(int playLoc, int source, int dest, int size, int priority)
{
    int id = 0;
    int chunk;
    while (size > 0) {
        chunk = 0x1000;
        if (!(size > 0xFFF)) {
            chunk = size;
        }
        while (0x1C - (signed char)D_0050AD00.Unknown0CC0 < 5) {
            func_003C45E8(0);
        }
        id = func_003C4668(playLoc, source, dest, chunk, priority);
        source += chunk;
        dest += chunk;
        size -= chunk;
    }
    return id;
}
#endif
