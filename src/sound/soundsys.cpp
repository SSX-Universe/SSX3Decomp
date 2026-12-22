// PSP sound/soundsys.cpp: cSoundSys, then the PATH music library's SND glue (pathxSND_*, PATHI_*), which July 17 also
// puts in soundsys.cpp. The glue's types and shared declarations are in sound/pathxsnd.h.
#include "common.h"
// realtimer.h declares TIMERhz as an int, which the compiler reaches through gp; retail (PATH_milliseconds) reads it
// with an absolute lui/%lo, as an array of unknown size would. Hide the header's declaration and declare the array.
#define TIMERhz TIMERhzDeclaredByHeader
#include "realtimer.h"
#undef TIMERhz
extern int TIMERhz[];
#include "bx/bxutil.h"
#include "sound/soundsys.h"
#include "sound/musicsys.h"
#include "sound/pathxsnd.h"
#include "snd.h"
#include "synctask.h"
#include "realmem.h"
#include "abortmsg.h"
#include <string.h>
#include <stdio.h>
#include "sound/audiointerface.h"
#include "sound/ssxaudio.h"

#ifndef SKIP_ASM
// This unit's .sdata string literals, for its functions linked from asm.
char D_004A37A8[] = "%.*s";
#endif

class cSpeechSys;

// The speech system's config file and the speech system instance (no source names).
#ifdef SKIP_ASM
const char* kpSpeechConfigFilename = "data/config/speech.inf";
#else
// The asm build has the string at D_00483288 + 0x10, in an unplaced .rodata piece; a literal here would put it in
// .rodata a second time.
extern char D_00483288[];
const char* kpSpeechConfigFilename = D_00483288 + 0x10;
#endif
cSpeechSys* gpSpeechSys = 0;

// The music streams' players and banks.
tPathPlayer* gMusicStreamSlots[24];
tPathBank gMusicBanks[24];

INCLUDE_ASM("sound/soundsys", __9cSoundSys14eSOUNDDEF_MODE);
#ifdef SKIP_ASM
cSoundSys::cSoundSys(eSOUNDDEF_MODE audioMode)
{
    SoundSys = this;
    pManager = cSoundManager::Construct();
    pManager->Init(audioMode);
}
#endif

INCLUDE_ASM("sound/soundsys", _$_9cSoundSys);
#ifdef SKIP_ASM
cSoundSys::~cSoundSys()
{
    pManager->Shutdown();
    delete pManager;
    SoundSys = 0;
}
#endif

INCLUDE_RODATA("sound/soundsys", _vt$9cSoundSys);

INCLUDE_ASM("sound/soundsys", SndAssert__9cSoundSysiPcT2i);
#ifdef SKIP_ASM
// The sound system's assert; empty in retail.
void cSoundSys::SndAssert(int assertion, char* Desc, char* File, int Line) {}
#endif

INCLUDE_ASM("sound/soundsys", SndRand__9cSoundSys);
#ifdef SKIP_ASM
int cSoundSys::SndRand()
{
    return BXrand();
}
#endif

INCLUDE_ASM("sound/soundsys", SetMode__9cSoundSys14eSOUNDDEF_MODE);
#ifdef SKIP_ASM
eSOUNDMANAGER_SETMODE cSoundSys::SetMode(eSOUNDDEF_MODE mode)
{
    return pManager->SetMode(mode);
}
#endif

INCLUDE_ASM("sound/soundsys", getMusicStreamSlot__Fi);
#ifdef SKIP_ASM
tPathPlayer* getMusicStreamSlot(int index)
{
    return gMusicStreamSlots[index];
}
#endif

INCLUDE_ASM("sound/soundsys", pathxSND_alloc__Fi);
#ifdef SKIP_ASM
// Allocates through the music system's allocation hook (MEM_alloc once pathxSND_create has run), or returns 0
// when none is set.
void* pathxSND_alloc(int size)
{
    void* block = 0;
    if (gpSndAllocHook) {
        block = gpSndAllocHook("pathxSND", size, 0);
    }
    return block;
}
#endif

INCLUDE_ASM("sound/soundsys", SND_free__FPv);
#ifdef SKIP_ASM

// Frees a block (a wrapper around MEM_free); pathxSND_create installs it as the free hook.
void SND_free(void* ptr)
{
    MEM_free(ptr);
}
#endif

INCLUDE_ASM("sound/soundsys", SND_update__Fv);
#ifdef SKIP_ASM
// Calls the update hook, when set; always returns 0 (pathxSND_create adds it as a sync task).
int SND_update()
{
    if (gpSndUpdateHook) {
        gpSndUpdateHook();
    }
    return 0;
}
#endif

// realmem's resize (C++, descriptive name MEM_resize__FPvUi; realmem.h doesn't declare it), installed as a hook.
void MEM_resize(void* block, unsigned int size);

INCLUDE_ASM("sound/soundsys", pathxSND_create);
#ifdef SKIP_ASM
// Clears the music slots and bank records, installs the 100 Hz client and the update task and fills in the
// hooks (unnamed).
void pathxSND_create(PATHXSNDUPDATE update, SNDSERVERCLIENT client)
{
    for (int i = 0; i < 24; i++) {
        gMusicStreamSlots[i] = 0;
        gMusicBanks[i].Owner = -1;
        gMusicBanks[i].Handle = -1;
        gMusicBanks[i].Id = -1;
        gMusicBanks[i].Unknown18 = 0;
    }
    gpSndUpdateHook = update;
    gSndServerClient = client;
    SNDSYS_add100hzclient(client);
    SYNCTASK_add((void*)SND_update, 5, 100);
    gpSndAbortHook = (void*)REAL_abortmessage;
    gpSndHook1 = (void*)printf;
    gpSndAllocHook = MEM_alloc;
    gpSndHook2 = (void*)MEM_resize;
    gpSndFreeHook = SND_free;
}
#endif

INCLUDE_ASM("sound/soundsys", pathxSND_destroy);
#ifdef SKIP_ASM
// Undoes pathxSND_create: removes the 100 Hz sound-server client and the sync task, and clears both.
void pathxSND_destroy()
{
    if (gpSndUpdateHook) {
        SNDSYS_remove100hzclient(gSndServerClient);
        SYNCTASK_del((void*)SND_update);
        gpSndUpdateHook = 0;
        gSndServerClient = 0;
    }
}
#endif

INCLUDE_ASM("sound/soundsys", resetPathPlayer__FP11tPathPlayer);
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

INCLUDE_ASM("sound/soundsys", pathxSND_clearentry__FP11tPathPlayer);
#ifdef SKIP_ASM
// Clears the gMusicStreamSlots slots that hold the given entry.
void pathxSND_clearentry(tPathPlayer* entry)
{
    for (int i = 0; i < 24; i++) {
        if (gMusicStreamSlots[i] == entry)
            gMusicStreamSlots[i] = 0;
    }
}
#endif

INCLUDE_ASM("sound/soundsys", findFreeMusicStreamSlot__Fv);
#ifdef SKIP_ASM
// The index of the first empty slot of gMusicStreamSlots (24 slots), or -1 when all are used.
int findFreeMusicStreamSlot(void)
{
    for (int i = 0; i < 24; i++) {
        if (gMusicStreamSlots[i] == 0)
            return i;
    }
    return -1;
}
#endif

INCLUDE_ASM("sound/soundsys", pathxSND_clearbank__FP9tPathBank);
#ifdef SKIP_ASM

// Clears a music bank record and marks its id, handle and owner unused (-1).
void pathxSND_clearbank(tPathBank* record)
{
    memset(record, 0, sizeof(tPathBank));
    record->Owner = -1;
    record->Handle = -1;
    record->Id = -1;
}
#endif

INCLUDE_ASM("sound/soundsys", findMusicBank__Fii);
#ifdef SKIP_ASM
// Finds a music bank record (unnamed): with owner < 0 the first free one (owner < 0); otherwise the first owned
// by owner whose id matches, unless id < 0. Returns the record index, or -8 when there is none.
int findMusicBank(int owner, int id)
{
    tPathBank* record = gMusicBanks;
    for (int i = 0; i < 24; i++, record++) {
        if (owner < 0) {
            if (record->Owner < 0) {
                do {
                    return i;
                } while (0);
            }
        } else if (record->Owner == owner) {
            if (id < 0 || record->Id == id) {
                return i;
            }
        }
    }
    return -8;
}
#endif

INCLUDE_ASM("sound/soundsys", func_002AE290__Fv);
#ifdef SKIP_ASM
// Returns 0 (a stubbed function).
int func_002AE290()
{
    return 0;
}
#endif

INCLUDE_ASM("sound/soundsys", pathxSND_loadbank);
#ifdef SKIP_ASM
// Records a loaded music bank in the record for (owner, id), or in a free one (unnamed). Returns the handle, or
// -13 when no record is free.
int pathxSND_loadbank(int owner, int unused, int id, int handle)
{
    int index = findMusicBank(owner, id);
    if (index >= 0 || (index = findMusicBank(-1, -1)) >= 0) {
        tPathBank* bank = &gMusicBanks[index];
        bank->InUse = 1;
        bank->Owner = owner;
        bank->Id = id;
        bank->Handle = handle;
        return handle;
    }
    return -13;
}
#endif

INCLUDE_ASM("sound/soundsys", pathxSND_unloadbank);
#ifdef SKIP_ASM
// Removes the music bank for the id and clears its record (unnamed). -1 when there is none, else 0.
int pathxSND_unloadbank(int owner, int id)
{
    int none = -1;
    int index = findMusicBank(owner, id);
    if (index < 0) {
        return -1;
    }
    tPathBank* bank = &gMusicBanks[index];
    if (bank->Handle >= 0) {
        SNDbankremove(-1);
        bank->Memory = 0;
        bank->Handle = none;
        bank->Owner = none;
        bank->Id = none;
        bank->InUse = 0;
        bank->LastPlayTime = none;
    }
    return 0;
}
#endif

INCLUDE_ASM("sound/soundsys", pathxSND_freeoldestbank);
#ifdef SKIP_ASM
// Removes the owner's bank with the smallest Unknown24 among ids 0-23 (unnamed). 0 when it has none.
int pathxSND_freeoldestbank(int owner)
{
    int oldest = 0x7FFFFFF;
    int found = -1;
    for (int id = 0; id < 24; id++) {
        int index = findMusicBank(owner, id);
        if (index < 0) {
            break;
        }
        tPathBank* bank = &gMusicBanks[index];
        if (bank->LastPlayTime >= 0 && bank->LastPlayTime < oldest) {
            oldest = bank->LastPlayTime;
            found = id;
        }
    }
    if (found == -1) {
        return 0;
    }
    return pathxSND_unloadbank(owner, found);
}
#endif

INCLUDE_ASM("sound/soundsys", PATHI_memsize__Fii);
#ifdef SKIP_ASM
// Unnamed: the memory a pathx sound player slot needs, 0x70 plus 12 per request, plus SNDSTRM_overhead when there are
// priorities/streams, rounded up to the next multiple of 16 (an aligned size grows by 16).
int PATHI_memsize(int requests, int priority)
{
    int size = requests * 0xC + 0x70;
    if (priority > 0) {
        size += SNDSTRM_overhead(requests, priority);
    }
    return size + (0x10 - (size & 0xF));
}
#endif

#ifdef SKIP_ASM
// .data/.sdata/.rodata at this point of the file in retail (the linked build takes it from the asm piece).
SNDSERVERCLIENT gSndServerClient = 0;
void* gpSndAbortHook = 0;
void* gpSndHook1 = 0;
void* gpSndHook2 = 0;
#endif

INCLUDE_ASM("sound/soundsys", PATHI_createplayer__FPcP11SNDPLAYOPTSiiT0i);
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
    gMusicStreamSlots[slot] = reinterpret_cast<tPathPlayer*>(mem);
    mem += 0x70;
    resetPathPlayer(gMusicStreamSlots[slot]);
    tPathPlayer* player = gMusicStreamSlots[slot];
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

INCLUDE_ASM("sound/soundsys", pathxSND_close);
#ifdef SKIP_ASM
// Releases the music slot with the index: frees and clears every bank record it owns when it plays bank sounds,
// else destroys its stream, then takes it out of the slot table (unnamed).
void pathxSND_close(int index)
{
    tPathPlayer* slot = gMusicStreamSlots[index];
    if (slot->IsBankPlayer) {
        int record = findMusicBank(index, -1);
        while (record >= 0) {
            tPathBank* bank = &gMusicBanks[record];
            if (gpSndFreeHook && bank->Memory) {
                gpSndFreeHook(bank->Memory);
            }
            pathxSND_clearbank(bank);
            record = findMusicBank(index, -1);
        }
    } else {
        SNDSTRM_destroy(slot->Handle);
    }
    pathxSND_clearentry(slot);
}
#endif

INCLUDE_ASM("sound/soundsys", pathxSND_setstreammem);
#ifdef SKIP_ASM
// Sets two values of the music slot with the index (24 slots) when it holds a stream (unnamed).
void pathxSND_setstreammem(unsigned int index, int first, int second)
{
    if (index < 24) {
        tPathPlayer* slot = gMusicStreamSlots[index];
        if (slot && !slot->IsBankPlayer) {
            slot->PreloadData = reinterpret_cast<const char*>(first);
            slot->PreloadSize = second;
        }
    }
}
#endif

INCLUDE_ASM("sound/soundsys", pathxSND_play);
#ifdef SKIP_ASM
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

INCLUDE_ASM("sound/soundsys", pathxSND_releasehold);
#ifdef SKIP_ASM

// Sets the hold of the music slot with the index through SNDSTRM_modifyhold, unless it plays a bank sound
// (unnamed).
void pathxSND_releasehold(int index, int hold)
{
    tPathPlayer* slot = gMusicStreamSlots[index];
    if (!slot->IsBankPlayer) {
        SNDSTRM_modifyhold(slot->Requests->Handle, hold);
    }
}
#endif

INCLUDE_ASM("sound/soundsys", PATHI_getplayerposition__Fi);
#ifdef SKIP_ASM
// Reads field 0x50 of the music slot with the index, first running PATHI_serviceplayers when the slot is stopped (unnamed).
int PATHI_getplayerposition(int index)
{
    if (gMusicStreamSlots[index] && gMusicStreamSlots[index]->Stopped) {
        PATHI_serviceplayers(0);
    }
    return gMusicStreamSlots[index]->PositionTotal;
}
#endif

INCLUDE_ASM("sound/soundsys", pathxSND_getrequestposition);
#ifdef SKIP_ASM
// The value of the music slot with the index (sound -1) or of one of its sounds (unnamed); -8 for a sound out of
// range or not playing.
int pathxSND_getrequestposition(int index, int sound)
{
    tPathPlayer* slot = gMusicStreamSlots[index];
    if (slot && slot->Stopped) {
        PATHI_serviceplayers(0);
    }
    if (sound < 0) {
        return slot->Buffered;
    }
    if (sound < slot->NumRequests) {
        if (slot->Requests[sound].Handle < 0) {
            return -8;
        }
        return slot->Requests[sound].Position;
    }
    return -8;
}
#endif

INCLUDE_ASM("sound/soundsys", PATHI_gethandleposition__Fii);
#ifdef SKIP_ASM
// The value of the sound with the handle in the music slot with the index (unnamed); -8 when it has none.
int PATHI_gethandleposition(int index, int handle)
{
    tPathPlayer* slot = gMusicStreamSlots[index];
    if (slot && slot->Stopped) {
        PATHI_serviceplayers(0);
    }
    for (int i = 0; i < slot->NumRequests; i++) {
        if (slot->Requests[i].Handle == handle) {
            return slot->Requests[i].Position;
        }
    }
    return -8;
}
#endif

INCLUDE_ASM("sound/soundsys", PATHI_getplayerstatus__Fi);
#ifdef SKIP_ASM
// The slot's Busy word (refreshing the slots first when it is marked stopped), or -8 for an empty slot.
int PATHI_getplayerstatus(int index)
{
    if (gMusicStreamSlots[index] != 0) {
        if (gMusicStreamSlots[index]->Stopped != 0)
            PATHI_serviceplayers(0);
        return gMusicStreamSlots[index]->Busy;
    }
    return -8;
}
#endif

INCLUDE_ASM("sound/soundsys", pathxSND_invalidate);
#ifdef SKIP_ASM
// Marks the slot stopped (so the next read refreshes it) and returns 1, or -8 for an empty slot.
int pathxSND_invalidate(int index)
{
    tPathPlayer* entry = gMusicStreamSlots[index];
    if (entry == 0)
        return -8;
    entry->Stopped = 1;
    return 1;
}
#endif

INCLUDE_ASM("sound/soundsys", pathxSND_getposition);
#ifdef SKIP_ASM
// PATHI_serviceplayers for one music slot, returning its elapsed and remaining time through the pointers: -1 for an empty
// slot, -2 for one with no stream, else 0 (devvy: pathxSND_refreshPlayer). As in retail, a playing request's zero
// check tests the pointers rather than the times, and the slot keeps the pointers, not the times.
int pathxSND_getposition(int index, int* elapsed, int* remaining)
{
    tPathPlayer* slot = gMusicStreamSlots[index];
    *elapsed = 0;
    *remaining = 0;
    if (slot == 0) {
        return -1;
    }
    int status = -8;
    slot->Busy = 1;
    if (slot->Handle < 0) {
        return -2;
    }
    slot->Stopped = 1;
    SNDSYS_entercritical();
    SNDSTREAMSTATUS info;
    SNDREQUESTSTATUS st;
    SNDSAMPLEFORMAT format;
    char buffer[0x70];
    SNDPATCHINFO patch;
    if (slot->IsBankPlayer != 0) {
        if (slot->Patch >= 0 && slot->Requests->Handle >= 0) {
            status = SNDBANK_patchinfo(slot->Handle, slot->Patch, &format, buffer, &patch);
            if (status >= 0) {
                *remaining = SNDtimeremaining(slot->Requests->Handle);
                if (*remaining < 0) {
                    *remaining = 0;
                    slot->Requests->Handle = -1;
                } else {
                    *remaining *= 10;
                    *elapsed = (int)((float)(unsigned int)patch.Samples / (float)format.samplerate * 1000.0f) - *remaining;
                    slot->Requests->Position = *remaining;
                    slot->PositionTotal = slot->Requests->Length;
                    slot->Volume = SNDCTRL_getprogvol(slot->Requests->Handle);
                    slot->CurrentRequest = slot->Requests->Handle;
                }
            } else {
                slot->Requests->Position = *remaining;
                slot->PositionTotal = slot->Requests->Length;
                slot->Volume = SNDCTRL_getprogvol(slot->Requests->Handle);
                slot->CurrentRequest = slot->Requests->Handle;
            }
        }
    } else {
        status = SNDSTRM_status(slot->Handle, &info);
        slot->PositionTotal = 0;
        if (info.outstandingrequests >= slot->NumRequests) {
            slot->Busy = 0;
        }
        for (int j = 0; j < slot->NumRequests; j++) {
            slot->Requests[j].Position = 0;
            if (slot->Requests[j].Handle < 0) {
                continue;
            }
            SNDSTRM_requeststatus(slot->Requests[j].Handle, &st);
            switch (st.state) {
            case 1:
                slot->Requests[j].Position = slot->Requests[j].Length;
                slot->Buffered += slot->Requests[j].Length;
                slot->PositionTotal += st.timebuffered;
                slot->Busy = 0;
                slot->CurrentRequest = slot->Requests[j].Handle;
                break;
            case 0:
            case 2:
                *elapsed = st.currenttime;
                *remaining = st.timetoend;
                        if (elapsed == 0 && remaining == 0) {
                            *elapsed = 0;
                            *remaining = slot->Requests[j].Length;
                        }
                slot->Requests[j].Position = *remaining;
                slot->Buffered += *remaining;
                slot->PositionTotal += st.timebuffered;
                if (st.timebuffered < st.timetoend) {
                    slot->Busy = 0;
                }
                slot->CurrentRequest = slot->Requests[j].Handle;
                break;
            default:
                slot->Requests[j].Handle = -1;
                break;
            }
        }
        slot->Volume = SNDSTRM_getprogvol(slot->Handle);
    }
    slot->Elapsed = reinterpret_cast<int>(elapsed);
    slot->Remaining = reinterpret_cast<int>(remaining);
    slot->Status = status;
    slot->Stopped = 0;
    SNDSYS_leavecritical();
    return 0;
}
#endif

INCLUDE_ASM("sound/soundsys", PATHI_serviceplayers__Fi);
#ifdef SKIP_ASM
// Refreshes the status of the 24 music slots (or, with reset, only marks them dirty): elapsed and remaining time,
// buffered amount, volume and the current request (devvy: pathxSND_refreshAll).
void PATHI_serviceplayers(int reset)
{
    SNDSYS_entercritical();
    for (int i = 0; i < 24; i++) {
        tPathPlayer* slot = gMusicStreamSlots[i];
        if (slot == 0) {
            continue;
        }
        if (reset != 0) {
            slot->Status = 0;
            slot->Stopped = 1;
            continue;
        }
        int status = -8;
        int elapsed = 0;
        int remaining = 0;
        slot->Busy = 1;
        if (slot->Handle >= 0) {
            SNDSTREAMSTATUS info;
            SNDREQUESTSTATUS st;
            SNDSAMPLEFORMAT format;
            char buffer[0x70];
            SNDPATCHINFO patch;
            if (slot->IsBankPlayer != 0) {
                if (slot->Patch >= 0 && slot->Requests->Handle >= 0) {
                    status = SNDBANK_patchinfo(slot->Handle, slot->Patch, &format, buffer, &patch);
                    if (status >= 0) {
                        remaining = SNDtimeremaining(slot->Requests->Handle);
                        if (remaining < 0) {
                            remaining = 0;
                            slot->Requests->Handle = -1;
                            goto done;
                        }
                        remaining *= 10;
                        elapsed = (int)((float)(unsigned int)patch.Samples / (float)format.samplerate * 1000.0f) - remaining;
                    }
                    slot->Requests->Position = remaining;
                    slot->PositionTotal = slot->Requests->Length;
                    slot->Volume = SNDCTRL_getprogvol(slot->Requests->Handle);
                    slot->CurrentRequest = slot->Requests->Handle;
                }
            } else {
                status = SNDSTRM_status(slot->Handle, &info);
                slot->PositionTotal = 0;
                if (info.outstandingrequests >= slot->NumRequests) {
                    slot->Busy = 0;
                }
                for (int j = 0; j < slot->NumRequests; j++) {
                    slot->Requests[j].Position = 0;
                    if (slot->Requests[j].Handle < 0) {
                        continue;
                    }
                    SNDSTRM_requeststatus(slot->Requests[j].Handle, &st);
                    switch (st.state) {
                    case 1:
                        slot->Requests[j].Position = slot->Requests[j].Length;
                        slot->Buffered += slot->Requests[j].Length;
                        slot->PositionTotal += st.timebuffered;
                        slot->Busy = 0;
                        slot->CurrentRequest = slot->Requests[j].Handle;
                        break;
                    case 0:
                    case 2:
                        elapsed = st.currenttime;
                        remaining = st.timetoend;
                        if (elapsed == 0 && remaining == 0) {
                            elapsed = remaining;
                            remaining = slot->Requests[j].Length;
                        }
                        slot->Requests[j].Position = remaining;
                        slot->Buffered += remaining;
                        slot->PositionTotal += st.timebuffered;
                        if (st.timebuffered < st.timetoend) {
                            slot->Busy = 0;
                        }
                        slot->CurrentRequest = slot->Requests[j].Handle;
                        break;
                    default:
                        slot->Requests[j].Handle = -1;
                        break;
                    }
                }
                slot->Volume = SNDSTRM_getprogvol(slot->Handle);
            }
        }
    done:
        slot->Elapsed = elapsed;
        slot->Remaining = remaining;
        slot->Status = status;
        slot->Stopped = 0;
    }
    SNDSYS_leavecritical();
}
#endif

INCLUDE_ASM("sound/soundsys", pathxSND_status);
#ifdef SKIP_ASM
// Reads two fields of the music slot with the index (running PATHI_serviceplayers(0) first when it is stopped) and
// returns the field at 0x60, or the one at 0x5C when that is 0; -8 for an empty slot (unnamed).
int pathxSND_status(int index, int* out48, int* out4C)
{
    tPathPlayer* slot = gMusicStreamSlots[index];
    if (!slot) {
        return -8;
    }
    if (slot->Stopped) {
        PATHI_serviceplayers(0);
    }
    *out48 = slot->Elapsed;
    *out4C = slot->Remaining;
    return slot->Status ? slot->Status : slot->CurrentRequest;
}
#endif

INCLUDE_ASM("sound/soundsys", PATH_milliseconds__Fv);
#ifdef SKIP_ASM
// Unnamed: the current time in milliseconds (the timer tick over TIMERhz, times 1000).
unsigned int PATH_milliseconds()
{
    return (unsigned int)((float)TIMER_gettick() / (float)TIMERhz[0] * 1000.0f);
}
#endif

INCLUDE_ASM("sound/soundsys", PATHI_getplayerbank__Fi);
#ifdef SKIP_ASM
// The slot's bank handle when it plays bank sounds, else -1 (PATHI_getplayerstream is the opposite test).
int PATHI_getplayerbank(int index)
{
    tPathPlayer* entry = gMusicStreamSlots[index];
    if (entry != 0 && entry->IsBankPlayer != 0)
        return entry->Handle;
    return -1;
}
#endif

INCLUDE_ASM("sound/soundsys", PATHI_getplayerstream__Fi);
#ifdef SKIP_ASM
// The slot's stream handle when it plays a stream, else -1 (PATHI_getplayerbank is the opposite test).
int PATHI_getplayerstream(int index)
{
    tPathPlayer* entry = gMusicStreamSlots[index];
    if (entry != 0 && entry->IsBankPlayer == 0)
        return entry->Handle;
    return -1;
}
#endif

INCLUDE_ASM("sound/soundsys", PATHI_getplayervolume__Fi);
#ifdef SKIP_ASM
// The slot's volume (refreshing the slots first when it is marked stopped), or -8 for an empty slot.
int PATHI_getplayervolume(int index)
{
    if (gMusicStreamSlots[index] != 0) {
        if (gMusicStreamSlots[index]->Stopped != 0)
            PATHI_serviceplayers(0);
        return gMusicStreamSlots[index]->Volume;
    }
    return -8;
}
#endif

INCLUDE_ASM("sound/soundsys", pathxSND_getdrylevel);
#ifdef SKIP_ASM
// The slot's dry level, or -8 for an empty slot.
int pathxSND_getdrylevel(int index)
{
    tPathPlayer* entry = gMusicStreamSlots[index];
    if (entry != 0)
        return entry->DryLevel;
    return -8;
}
#endif

INCLUDE_ASM("sound/soundsys", pathxSND_getfxlevel);
#ifdef SKIP_ASM
// The slot's effect level, or -8 for an empty slot.
int pathxSND_getfxlevel(int index)
{
    tPathPlayer* entry = gMusicStreamSlots[index];
    if (entry != 0)
        return entry->FxLevel;
    return -8;
}
#endif

INCLUDE_ASM("sound/soundsys", pathxSND_setfxlevel);
#ifdef SKIP_ASM
// Sets an effect level on the music slot with the index, through SNDfxlevel for a bank sound or SNDSTRM_fxlevel
// for a stream, and keeps the level in the slot (unnamed). Returns the result, or -8 for an empty slot.
int pathxSND_setfxlevel(int index, int fx, int level)
{
    tPathPlayer* slot = gMusicStreamSlots[index];
    int result = -8;
    if (slot) {
        SNDSYS_entercritical();
        if (slot->IsBankPlayer) {
            result = SNDfxlevel(slot->Handle, fx, level);
        } else {
            result = SNDSTRM_fxlevel(slot->Handle, fx, level);
        }
        SNDSYS_leavecritical();
        slot->FxLevel = level;
    }
    return result;
}
#endif

INCLUDE_ASM("sound/soundsys", pathxSND_setdrylevel);
#ifdef SKIP_ASM
// Sets a value on the music slot with the index, through SNDCTRL_drylevel for a bank sound or SNDSTRM_drylevel for a
// stream, and keeps it in the slot (unnamed). Returns the result, or -8 for an empty slot.
int pathxSND_setdrylevel(int index, int value)
{
    tPathPlayer* slot = gMusicStreamSlots[index];
    int result = -8;
    if (slot) {
        SNDSYS_entercritical();
        if (slot->IsBankPlayer) {
            result = SNDCTRL_drylevel(slot->Handle, value);
        } else {
            result = SNDSTRM_drylevel(slot->Handle, value);
        }
        SNDSYS_leavecritical();
        slot->DryLevel = value;
    }
    return result;
}
#endif

INCLUDE_ASM("sound/soundsys", pathxSND_fade);
#ifdef SKIP_ASM
// Fades the music slot with the index to a volume over time (a tenth of it for a bank sound), unless skip is set
// (unnamed). Returns the result, or 0 when skipped.
int pathxSND_fade(int index, int volume, int time, char skip)
{
    tPathPlayer* slot = gMusicStreamSlots[index];
    int result = 0;
    if (!skip) {
        SNDSYS_entercritical();
        slot->PendingVolume = volume;
        if (slot->IsBankPlayer) {
            result = SNDautovol(slot->Requests->Handle, time / 10, volume);
        } else {
            result = SNDSTRM_autovol(slot->Handle, time, volume);
        }
        SNDSYS_leavecritical();
    }
    return result;
}
#endif

INCLUDE_ASM("sound/soundsys", pathxSND_setvolume);
#ifdef SKIP_ASM
// Sets the volume of the music slot with the index, unless the audio system doesn't allow it (unnamed). -8 while
// another volume is still pending, else 0.
int pathxSND_setvolume(int index, int volume)
{
    tPathPlayer* slot = gMusicStreamSlots[index];
    int result = 0;
    if (!cAudioInterface::bxAudio()->PathfinderCanChangeVolume()) {
        return 0;
    }
    if (slot->Stopped) {
        PATHI_serviceplayers(0);
    }
    int current = slot->Volume;
    if (slot->PendingVolume < 0 || slot->PendingVolume == current) {
        slot->PendingVolume = -1;
        if (current != volume && volume >= 0 && current >= 0) {
            SNDSYS_entercritical();
            if (slot->IsBankPlayer) {
                SNDvol(slot->Requests->Handle, volume);
            } else {
                SNDSTRM_vol(slot->Handle, volume);
            }
            SNDSYS_leavecritical();
            slot->Volume = volume;
        }
    } else {
        result = -8;
    }
    return result;
}
#endif

INCLUDE_ASM("sound/soundsys", pathxSND_pause);
#ifdef SKIP_ASM
// Pauses (pitch 0, keeping the pitch) or resumes the music slot with the index, then marks it stopped (unnamed).
int pathxSND_pause(int index, int pause)
{
    tPathPlayer* slot = gMusicStreamSlots[index];
    unsigned short pitch;
    if (pause) {
        slot->SavedPitch = slot->Options.pitchmult;
        pitch = 0;
    } else {
        pitch = slot->SavedPitch;
    }
    SNDSYS_entercritical();
    if (slot->IsBankPlayer) {
        SNDpitchmult(slot->Requests->Handle, pitch);
    } else {
        SNDSTRM_pitchmult(slot->Handle, pitch);
    }
    SNDSYS_leavecritical();
    slot->Stopped = 1;
    return 0;
}
#endif

INCLUDE_ASM("sound/soundsys", pathxSND_stop);
#ifdef SKIP_ASM
// Stops the music slot with the index and marks it stopped (unnamed). Returns 0.
int pathxSND_stop(int index)
{
    tPathPlayer* slot = gMusicStreamSlots[index];
    SNDSYS_entercritical();
    if (slot->IsBankPlayer) {
        SNDstop(slot->Requests->Handle);
    } else {
        SNDSTRM_purge(slot->Handle);
    }
    SNDSYS_leavecritical();
    slot->Stopped = 1;
    return 0;
}
#endif

#ifdef SKIP_ASM
// .data/.sdata/.rodata at this point of the file in retail (the linked build takes it from the asm piece).
void* (*gpSndAllocHook)(const char* name, int size, int flags) = 0;
void (*gpSndFreeHook)(void* block) = 0;
int (*gpSndUpdateHook)() = 0;
#endif
