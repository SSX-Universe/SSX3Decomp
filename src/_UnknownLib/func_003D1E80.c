#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003D1E80", PATHI_serviceeventqueue);
#ifdef SKIP_ASM
typedef struct {
    unsigned int Unknown00;
    unsigned int Unknown04; // 0 when the entry has no limit
    char Unknown08[4];
    unsigned int Unknown0C; // two 6-bit counts at bits 16 and 22
} tUnknownEntry;

typedef struct {
    char Unknown00[0xDC];
    tUnknownEntry* Unknown0DC[16];
    char Unknown11C[0x800];
    int Unknown91C; // the number of entry slots in use
} tUnknown0044F420;

extern tUnknown0044F420* D_0044F420[];
extern unsigned int D_0044F438[];

// Takes a second argument (status) that it never reads: PATH_clearallevents passes 2 in a1, this function its status.
void PATHI_releaseevent(int index, int status);
int PATHI_serviceevent(int index);

// Updates the entries and removes the finished ones (no source names).
int PATHI_serviceeventqueue(void)
{
    int i;
    int total = 0;
    for (i = 0; i < 16; i++) {
        tUnknownEntry* entry;
        int status;
        unsigned int size;
        if (i >= D_0044F420[0]->Unknown91C) {
            D_0044F420[0]->Unknown0DC[i] = 0;
            continue;
        }
        entry = D_0044F420[0]->Unknown0DC[i];
        if (!entry) {
            break;
        }
        status = ((entry->Unknown0C >> 22) & 0x3F) < ((entry->Unknown0C >> 16) & 0x3F) ? 0 : 3;
        size = entry->Unknown04;
        if (size && entry->Unknown00 + size < D_0044F438[0]) {
            status = 1;
        }
        if (status) {
            PATHI_releaseevent(i, status);
            i--;
        } else {
            total += PATHI_serviceevent(i);
        }
    }
    return total;
}
#endif
