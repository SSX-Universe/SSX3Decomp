#include "common.h"
#include "_Unknown/pathxsnd.h"
#include "string.h"

INCLUDE_ASM("_Unknown/func_002AE138", resetPathPlayer__FP11tPathPlayer);
#ifdef SKIP_ASM
// Unnamed: clears a player slot, then sets its handles to -1 and its dirty flag (+0x65).
void resetPathPlayer(tPathPlayer* player)
{
    memset(player, 0, sizeof(tPathPlayer));
    player->Handle = -1;
    player->Patch = -1;
    player->NumRequests = -1;
    player->CurrentRequest = -1;
    player->PendingVolume = -1;
    player->Stopped = 1;
}
#endif
