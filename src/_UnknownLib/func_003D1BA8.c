#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003D1BA8", PATHI_releaseevent);
#ifdef SKIP_ASM
// A pending path event (the header is 16 bytes; the low 6 bits of Unknown0E count the 16-byte records after it).
typedef struct {
    short Unknown00;
    short Unknown02;
    short Unknown04;
    short Unknown06;
    short Unknown08;
    short Unknown0A;
    short Unknown0C;
    unsigned short Unknown0E;
} tUnknownPathEventHeader;

typedef struct {
    char Unknown00[0xDC];
    tUnknownPathEventHeader* Unknown00DC[17]; // the pending events
    char Unknown120[0x91C - 0x120];
    int Unknown91C; // the number of pending events
} tUnknown0044F420;

extern tUnknown0044F420* D_0044F420[];
extern void (*D_0044F428[])(tUnknownPathEventHeader* event, int mode); // the release hook

void* memcpy(void* dest, const void* source, unsigned int size);

// Removes pending event idx from the selected path player (PATHI_removeEvent in DevvyDont's decomp; name kept func_),
// freeing its storage: an event stored in the player's own buffer is removed by moving the rest of the buffer down over
// it and adjusting the slots above it; any other event goes to the release hook (if set) with the mode (1 timed out, 2
// cancelled, 3 finished). The slot list is then shifted down and the count decremented.
void PATHI_releaseevent(int idx, int mode)
{
    tUnknownPathEventHeader* event = D_0044F420[0]->Unknown00DC[idx];
    int size = (event->Unknown0E & 0x3F) * 16 + 16;
    tUnknownPathEventHeader save;
    char* end;
    tUnknown0044F420* pathPlayer;
    unsigned int i;
    tUnknownPathEventHeader** slots;
    save = *event; // dead copy, kept: retail copies the header to the stack
    end = (char*)D_0044F420[0] + 0x91C;
    if ((char*)event >= (char*)D_0044F420[0] + 0x11C && (char*)event < end) {
        memcpy(event, (char*)event + size, end - (char*)event);
        slots = D_0044F420[0]->Unknown00DC;
        for (i = 0; i < 17; i++) {
            tUnknownPathEventHeader* slotEvent = *slots;
            if (slotEvent > event && (char*)slotEvent < end)
                *slots = (tUnknownPathEventHeader*)((char*)slotEvent - size);
            slots++;
        }
    } else if (D_0044F428[0]) {
        D_0044F428[0](event, mode);
    }
    pathPlayer = D_0044F420[0];
    pathPlayer->Unknown00DC[idx] = 0;
    for (idx++; idx < 16; idx++)
        pathPlayer->Unknown00DC[idx - 1] = pathPlayer->Unknown00DC[idx];
    D_0044F420[0]->Unknown91C--;
}
#endif
