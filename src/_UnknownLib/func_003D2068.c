#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003D2068", PATHI_copyevent);
#ifdef SKIP_ASM
typedef struct {
    char Unknown00[0xE];
    unsigned short Unknown0E; // low 6 bits: the number of 16-byte records after the header
} tUnknown003D2068Entry;

typedef struct {
    char Unknown00[0xDC];
    tUnknown003D2068Entry* UnknownDC[0x10];
    char Unknown11C[0x800];
    int Unknown91C;
} tUnknown0044F420;

extern tUnknown0044F420* pfstate[];
extern int debugchannels[];
extern char D_00495B48[];

void* memcpy(void* dest, const void* source, unsigned int size);
void PATHI_printf(char* format, int size, int left);

void* PATHI_copyevent(tUnknown003D2068Entry* entry)
{
    tUnknown0044F420* state = pfstate[0];
    char* end = (char*)&state->Unknown91C;
    char* top = state->Unknown11C;
    int size = ((entry->Unknown0E & 0x3F) << 4) + 0x10;
    unsigned int i;
    for (i = 0; i < 0x10; i++) {
        tUnknown003D2068Entry* used = state->UnknownDC[i];
        if ((char*)used >= top && (char*)used < end) {
            top += ((used->Unknown0E & 0x3F) << 4) + 0x10;
        }
    }
    if (top + size < end) {
        memcpy(top, entry, size);
        return top;
    }
    if (debugchannels[0] & 0x120) {
        PATHI_printf(D_00495B48, size, end - top);
    }
    return 0;
}
#endif
