#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003D0ED0", PATH_branchto);
#ifdef SKIP_ASM
// A path event item (16 bytes) and the event header it is appended to.
typedef struct {
    unsigned int Unknown00;
    char Unknown04[4];
    char Unknown08;
    char Unknown09; // the item type
    char Unknown0A[2];
    short Unknown0C;
    char Unknown0E;
    char Unknown0F;
} tUnknownPathItem;

typedef struct {
    int Unknown00[4];
} tUnknownPathEvent;

typedef struct {
    char Unknown00[0x30];
    unsigned int Unknown30;
    int Unknown34;
    char Unknown38[0x8F0];
} tUnknown00517610;

extern tUnknown00517610 D_00517610[];
extern unsigned char D_0044F42C[];
extern int D_0044F430[];
extern void* D_0044F420[];

int PATHI_switchproject(int value);
void* func_memset(void* dest, int value, int size) __asm__("memset"); // not the builtin, as retail calls it
void PATHI_addaction(tUnknownPathEvent* header, tUnknownPathItem* item);
int PATHI_copyevent(tUnknownPathEvent* header);
void PATHI_addevent(unsigned int mask, int event);

static inline unsigned int has(unsigned int a, unsigned int b)
{
    return a & b;
}

// Queues a type-4 item for the path players a mask selects (PATH_postPauseEvent in DevvyDont's decomp; name kept
// func_): builds a one-item event and posts a copy to each player whose class and group bits overlap the mask. Returns
// -18 unless the path system is up and idle; clears the selection at the end.
int PATH_branchto(unsigned int mask, int val)
{
    tUnknownPathItem item;
    tUnknownPathEvent eventHeader;
    unsigned int i;
    if (D_0044F42C[0] == 0 || D_0044F430[0] != 0 || PATHI_switchproject(-1) == 0) {
        return -18;
    }
    func_memset(&eventHeader, 0, 16);
    func_memset(&item, 0, 16);
    item.Unknown09 = 4;
    item.Unknown00 = mask;
    item.Unknown08 = -1;
    item.Unknown0E = -1;
    item.Unknown0C = val;
    PATHI_addaction(&eventHeader, &item);
    for (i = 0; i < 4; i++) {
        unsigned int playerMask;
        if (D_00517610[i].Unknown34 == 0)
            continue;
        playerMask = D_00517610[i].Unknown30;
        if (has(playerMask & 0xF0000000, mask) == 0)
            continue;
        if (has(playerMask & 0x0F000000, mask) == 0)
            continue;
        if (PATHI_switchproject(i & 0xFF) == 0)
            continue;
        PATHI_addevent(mask, PATHI_copyevent(&eventHeader));
    }
    D_0044F430[0] = 0;
    D_0044F420[0] = 0;
    return 0;
}
#endif
