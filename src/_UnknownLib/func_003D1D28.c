#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003D1D28", PATHI_serviceevent);
#ifdef SKIP_ASM
// One item of a path event (16 bytes).
typedef struct {
    unsigned int Unknown00;
    unsigned int Time;  // 0 when it has none
    unsigned int Flags; // 0x4000000: skipped
    unsigned int Unknown0C;
} tUnknownPathItem;

// A pending path event: its items follow the 0x10-byte header.
typedef struct {
    unsigned int Start;
    unsigned int Unknown04;
    unsigned int Stamp; // the tick of the last item passed
    unsigned int Unknown0C_lo : 16;
    unsigned int Count : 6;
    unsigned int Index : 6;
    unsigned int Unknown0C_hi : 4;
    tUnknownPathItem Items[1];
} tUnknownPathEvent;

typedef struct {
    char Unknown00[0xDC];
    tUnknownPathEvent* Events[16];
} tUnknownPathPlayer;

extern tUnknownPathPlayer* pfstate; // the selected path player
extern unsigned int milliseconds;        // the path tick
int PATHI_serviceaction(tUnknownPathEvent* event, tUnknownPathItem* item); // runs an item, 0 when it isn't ready yet

// Runs the due items of a pending event of the selected path player and returns how many it got through
// (PATHI_runEventItems in DevvyDont's decomp; name kept func_). An item time earlier than the event start is made
// absolute by adding the tick, and an item whose time has passed is flagged skipped; the others are run by
// PATHI_serviceaction, and the first that isn't ready stops the walk.
int PATHI_serviceevent(int slot)
{
    tUnknownPathEvent* event = pfstate->Events[slot];
    unsigned int i = event->Index;
    int count = 0;
    tUnknownPathItem* item;
    if (i < event->Count) {
        do {
            item = &event->Items[i];
            if (item->Time != 0) {
                if (item->Time < event->Start) {
                    item->Time += milliseconds;
                }
                if (item->Time < milliseconds) {
                    item->Flags |= 0x4000000;
                }
            }
            if (!(item->Flags & 0x4000000)) {
                if (!PATHI_serviceaction(event, item)) {
                    break;
                }
            }
            count++;
            i++;
            event->Stamp = milliseconds;
            event->Index++;
        } while (i < event->Count);
    }
    return count;
}
#endif
