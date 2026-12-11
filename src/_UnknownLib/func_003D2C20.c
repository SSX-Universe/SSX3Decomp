#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003D2C20", PATH_bytesperms);
#ifdef SKIP_ASM
// A player's path data: byte 0xD is the voice count.
typedef struct {
    char Unknown00[0xD];
    unsigned char Voices;
} tUnknownPathData;

typedef struct {
    char Unknown00[0x34];
    int* Data;     // the path data (words)
    char Unknown38[0x14];
    int* Table;    // each voice's first entry, as a word offset into the data
} tUnknownPathPlayer;

extern unsigned char D_0044F42C; // the path system is up
extern int D_0044F430;           // the selected path id
extern tUnknownPathPlayer* D_0044F420; // the selected path player

int PATHI_switchproject(int index); // selects a player
int PATHI_switchvoice(int id);    // selects the player with that id

static inline int bitClear(int value)
{
    return !(value & 1);
}

// Returns a rounded scale of a path voice's last stream-segment ratio: (int)(ratio * multiplier + 0.5)
// (PATH_getScaledSegmentRatio in DevvyDont's decomp; name kept func_). -18 unless the path system is up and idle, 0
// when the player or voice is missing. As in the retail code the largest ratio is tracked but the last one is scaled,
// and both early returns of 0 leave the busy id set.
int PATH_bytesperms(int pathId, int multiplier)
{
    float ratio, max;
    unsigned int i;
    tUnknownPathPlayer* player;
    int* base;
    int* segment;
    int rounded;

    ratio = 0.0f;
    max = 0.0f;
    if (D_0044F42C == 0 || D_0044F430 != 0 || PATHI_switchproject(-1) == 0) {
        return -18;
    }
    if (PATHI_switchvoice(pathId & 0xFF000000) == 0) {
        return 0;
    }
    i = 0;
    while (i < 24 && bitClear((long)pathId >> i)) {
        i++;
    }
    player = D_0044F420;
    base = player->Data;
    if (((tUnknownPathData*)base)->Voices < i) {
        return 0;
    }
    for (segment = base + player->Table[i]; segment < base + player->Table[i + 1] - 2; segment += 2) {
        ratio = (float)((unsigned int)(segment[2] - segment[0]) << 7) / (float)(unsigned int)segment[1];
        if (max < ratio) {
            max = ratio;
        }
    }
    rounded = (unsigned int)((double)(ratio * multiplier) + 0.5);
    D_0044F430 = 0;
    D_0044F420 = 0;
    return rounded;
}
#endif
