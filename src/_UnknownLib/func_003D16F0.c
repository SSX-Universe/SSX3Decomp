#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003D16F0", PATH_event);
#ifdef SKIP_ASM
// A posted event copy: its times at 0 and 8.
typedef struct {
    int Unknown0;
    int Unknown4;
    int Unknown8;
    unsigned int UnknownC; // 0x20000000: disabled
} tUnknownEvent;

// A path data header: the event count at 0xF.
typedef struct {
    char Unknown00[0xF];
    unsigned char Unknown0F;
} tUnknownPathHeader;

// A path player slot (0x928 bytes).
typedef struct {
    char Unknown00[0x30];
    unsigned int Unknown30;            // the id
    tUnknownPathHeader* Unknown34;     // the path data; 0 when the slot is free
    char Unknown38[8];
    short* Unknown40;                  // the event offsets, in words
    char Unknown44[0xDC - 0x44];
    tUnknownEvent* UnknownDC[16];      // the pending events
    char Unknown11C[0x91C - 0x11C];
    int Unknown91C;                    // their count
    char Unknown920[0x928 - 0x920];
} tUnknownPlayer;

extern tUnknownPlayer D_00517610[];
extern unsigned char D_0044F42C;        // the path system is up
extern int D_0044F430;                  // the selected id
extern tUnknownPlayer* D_0044F420;      // the selected slot

int PATHI_switchproject(int index);                       // selects a slot
tUnknownEvent* PATHI_copyevent(tUnknownEvent* event); // copies an event into the selected slot's buffer
int PATH_milliseconds__Fv(void);                        // the time in milliseconds

static __inline__ unsigned int UnkHas(unsigned int a, unsigned int b) { return a & b; }

// Posts a path event (PATH_postEvent in the DevvyDont decomp; name kept func_): bits 8-11 of the event number pick
// the group, the low byte the event; the copy is queued on every slot of the same class and group. Returns 0, -8 when
// nothing was queued, -13 for a bad event or a full list, -18 when the system is not ready.
int PATH_event(unsigned int mask, short prog)
{
    int result = 0;
    unsigned int bit;
    unsigned int i;
    if (D_0044F42C == 0 || D_0044F430 != 0 || PATHI_switchproject(-1) == 0) {
        return -18;
    }
    bit = 0x1000000 << ((prog & 0xF00) >> 8);
    prog &= 0xFF;
    for (i = 0; i < 4; i++) {
        unsigned int playerMask;
        tUnknownPathHeader* header;
        tUnknownEvent* event;
        unsigned int top;
        int k, err;
        if (D_00517610[i].Unknown34 == 0)
            continue;
        playerMask = D_00517610[i].Unknown30;
        if (UnkHas(playerMask, bit) == 0)
            continue;
        if (UnkHas(playerMask & 0x0F000000, mask) == 0)
            continue;
        if (UnkHas(playerMask & 0xF0000000, mask) == 0)
            continue;
        if (PATHI_switchproject(i & 0xFF) == 0)
            continue;
        header = D_0044F420->Unknown34;
        if (prog >= header->Unknown0F) {
            result = -13;
            break;
        }
        event = (tUnknownEvent*)((char*)header + D_0044F420->Unknown40[prog] * 4);
        if (event->UnknownC & 0x20000000)
            continue;
        err = -8;
        event = PATHI_copyevent(event);
        top = D_00517610[i].Unknown30;
        top &= 0xFF000000;
        for (k = 0; k < 4; k++) {
            int n;
            if (D_00517610[k].Unknown34 == 0)
                continue;
            if ((D_00517610[k].Unknown30 & top) != top)
                continue;
            n = D_00517610[k].Unknown91C;
            if (n >= 16) {
                result = -13;
                goto next;
            }
            err = 0;
            event->Unknown0 = event->Unknown8 = PATH_milliseconds__Fv();
            D_00517610[k].UnknownDC[n] = event;
            n++;
            D_00517610[k].Unknown91C = n;
        }
        result = err;
    next:;
    }
    D_0044F430 = 0;
    D_0044F420 = 0;
    return result;
}
#endif
