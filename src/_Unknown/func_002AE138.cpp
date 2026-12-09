#include "common.h"
#include "string.h"

INCLUDE_ASM("_Unknown/func_002AE138", func_002AE138__FP18tUnknownPathPlayer);
#ifdef SKIP_ASM
// A sound player slot of the sound server's player table (0x70 bytes; no source name, devvy: tPathPlayer). Only the
// members this function sets are declared.
struct tUnknownPathPlayer {
    /* 0x00 */ int Unknown00;
    /* 0x04 */ int Unknown04;
    /* 0x08 */ int Unknown08;
    /* 0x0C */ char Unknown0C[0x50];
    /* 0x5C */ int Unknown5C;
    /* 0x60 */ char Unknown60[5];
    /* 0x65 */ char Unknown65;
    /* 0x66 */ char Unknown66;
    /* 0x67 */ char Unknown67[9];
};

// 85.00%, see docs/problematic_functions.md. Unnamed: clears a player slot, then sets its handles to -1 and its dirty flag (+0x65).
void func_002AE138(tUnknownPathPlayer* player)
{
    memset(player, 0, sizeof(tUnknownPathPlayer));
    player->Unknown65 = 1;
    player->Unknown08 = -1;
    player->Unknown00 = -1;
    player->Unknown04 = -1;
    player->Unknown66 = -1;
    player->Unknown5C = -1;
}
#endif
