#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003C4D78", SNDPLATFORM_memfree);
#ifdef SKIP_ASM
typedef struct {
    unsigned short Unknown00;
    unsigned short Unknown02;
} tUnknown0050AD00Block;

typedef struct {
    char Unknown00[0x1A98];
    unsigned short Unknown1A98; // the number of blocks
    char Unknown1A9A[6];
    tUnknown0050AD00Block* Unknown1AA0;
} tUnknown0050AD00;

extern tUnknown0050AD00 SndDrvPs2;

int sceSifFreeIopHeap(unsigned int address);

int SNDPLATFORM_memfree(int type, unsigned int address)
{
    int i;
    if (type == 0x100) {
        return sceSifFreeIopHeap(address);
    }
    address >>= 6;
    for (i = 0; i < SndDrvPs2.Unknown1A98; i++) {
        int offset = i * 4;
        if (*(unsigned short*)((char*)SndDrvPs2.Unknown1AA0 + offset) == address) {
            SndDrvPs2.Unknown1A98--;
            for (; i < SndDrvPs2.Unknown1A98; i++) {
                SndDrvPs2.Unknown1AA0[i] = SndDrvPs2.Unknown1AA0[i + 1];
            }
            return 0;
        }
    }
    return -8;
}
#endif
