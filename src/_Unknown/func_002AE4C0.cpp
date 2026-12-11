#include "common.h"
#include "_Unknown/pathxsnd.h"
#include "snd.h"
#include "stdio.h"
#include "sound/musicsys.h"

class cSpeechSys;

#ifndef SKIP_ASM
// This unit's .sdata string literals, for its functions linked from asm.
char D_004A37A8[] = "%.*s";
#endif

// The speech system's config file ("data/config/speech.inf", at D_00483288 + 0x10 in an unplaced .rodata piece)
// and the speech system instance (no source names).
extern char D_00483288[];
const char* kpSpeechConfigFilename = D_00483288 + 0x10;
cSpeechSys* gpSpeechSys = 0;

int findFreeMusicStreamSlot(void);
void resetPathPlayer(tPathPlayer* player);

INCLUDE_ASM("_Unknown/func_002AE4C0", PATHI_createplayer__FPcP11SNDPLAYOPTSiiT0i);
#ifdef SKIP_ASM
// Opens a sound player slot in the given memory (a stream, or a bank player when maxChunks is 0): claims a free slot
// (-13 when none), clears its header, lays the request table out after it with all handles -1 and the stream buffer
// 16-aligned after that, takes the play options (or the defaults) and the name (11 characters), and creates the
// stream. Returns the slot, -13, or the stream's error.
int PATHI_createplayer(char* name, SNDPLAYOPTS* desc, int count, int maxChunks, char* mem, int size)
{
    int slot = findFreeMusicStreamSlot();
    if (slot < 0) {
        return -13;
    }
    gMusicStreamSlots[slot] = reinterpret_cast<int*>(mem);
    mem += 0x70;
    resetPathPlayer(reinterpret_cast<tPathPlayer*>(gMusicStreamSlots[slot]));
    tPathPlayer* player = reinterpret_cast<tPathPlayer*>(gMusicStreamSlots[slot]);
    player->Requests = reinterpret_cast<tPathRequest*>(mem);
    mem = count * 12 + mem;
    int offset = mem - reinterpret_cast<char*>(player);
    mem = mem + (0x10 - offset % 16);
    size -= mem - reinterpret_cast<char*>(player);
    for (int i = 0; i < count; i++) {
        *reinterpret_cast<int*>(reinterpret_cast<char*>(player->Requests) + i * 12 + 4) = -1;
    }
    if (desc) {
        player->Options = *desc;
    } else {
        SNDplaysetdef(&player->Options);
    }
    player->Options.fxlevel0 = 0;
    sprintf(player->Name, "%.*s", 11, name);
    if (maxChunks > 0) {
        player->Handle = SNDSTRM_create(&player->Options, count, maxChunks, mem, size);
    } else {
        player->IsBankPlayer = 1;
    }
    if (player->Handle < 0 && player->IsBankPlayer == 0) {
        return player->Handle;
    }
    player->NumRequests = count;
    player->DryLevel = 0x7F;
    player->FxLevel = 0;
    return slot;
}
#endif
