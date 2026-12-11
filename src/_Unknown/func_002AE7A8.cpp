#include "common.h"
#include "_Unknown/pathxsnd.h"
#include "snd.h"

INCLUDE_ASM("_Unknown/func_002AE7A8", pathxSND_play);
#ifdef SKIP_ASM
extern tPathPlayer* gMusicStreamSlots[];
extern tPathBank gMusicBanks[];
int findMusicBank(int owner, int id);
unsigned int PATH_milliseconds();

// Plays on a sound server slot (devvy: pathxSND_play): a bank slot plays patch (key & 0xFFFF) + patchOffset - 1 of
// bank key >> 16, a stream slot queues the file section at key * 128 (from the preloaded data when it lies inside
// it), purging the stream first when asked. Request 0 gets the new handle and length. Returns the handle, or -1
// when the bank is not loaded.
int pathxSND_play(int index, int priority, const char* fileName, unsigned int key, int length, signed char volume,
                  int patchOffset, int purge)
{
    int bankHandle = -1;
    signed char dirty = 1;
    tPathPlayer* slot = gMusicStreamSlots[index];
    if (volume >= 0) {
        slot->Options.vol = volume;
        pathxSND_setvolume(index, volume);
    }
    int handle;
    if (slot->IsBankPlayer) {
        if (patchOffset <= bankHandle) {
            patchOffset = 0;
        }
        int bank = findMusicBank(index, key >> 16);
        if (bank >= 0) {
            bankHandle = gMusicBanks[bank].Handle;
        }
        if (bankHandle < 0) {
            return -1;
        }
        slot->Patch = (key & 0xFFFF) + patchOffset - 1;
        SNDSYS_entercritical();
        handle = SNDBANK_play(bankHandle, slot->Patch, &slot->Options);
        SNDSYS_leavecritical();
        gMusicBanks[bank].LastPlayTime = PATH_milliseconds();
        slot->Handle = bankHandle;
        slot->Requests[0].Handle = handle;
        slot->Requests[0].Length = length;
        slot->Stopped = dirty;
    } else {
        unsigned int offset = key << 7;
        int i;
        if (purge) {
            SNDSTRM_purge(slot->Handle);
            for (i = slot->NumRequests - 1; i > 0; i--) {
                slot->Requests[i - 1].Handle = -1;
                slot->Requests[i - 1].Length = -1;
            }
        }
        if (slot->PreloadData && offset < slot->PreloadSize) {
            handle = SNDSTRM_queuemem(slot->Handle, priority, slot->PreloadData, offset);
        } else {
            handle = SNDSTRM_queuefile(slot->Handle, priority, fileName, offset);
        }
        if (handle >= 0) {
            for (i = slot->NumRequests - 1; i > 0; i--) {
                slot->Requests[i] = slot->Requests[i - 1];
            }
            slot->Requests[0].Handle = handle;
            slot->Requests[0].Length = length;
        }
        slot->Stopped = dirty;
    }
    return handle;
}
#endif
