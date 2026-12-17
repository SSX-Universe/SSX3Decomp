#ifndef SOUND_PATHXSND_H
#define SOUND_PATHXSND_H

// The PATH music library's SND glue, defined at the end of sound/soundsys.cpp (July 17 puts it in soundsys.cpp).

#include "common.h"
#include "snd.h"

// The type names are DevvyDont's (tPathPlayer, tPathBank)
// or descriptive (tPathRequest); the real names aren't known. Member names are descriptive.

// One queued request of a player (size 0xC).
struct tPathRequest {
    /* 0x0 */ int Length;
    /* 0x4 */ int Handle;   // the SND request, or -1
    /* 0x8 */ int Position;
};

// A player slot: an SND stream, or a bank sound (gMusicStreamSlots). Size 0x70.
struct tPathPlayer {
    /* 0x00 */ int Handle;          // the SND stream, or the bank last played from; -1 for none
    /* 0x04 */ int Patch;
    /* 0x08 */ int PendingVolume;   // a volume still to be reached; -1 when there is none
    /* 0x0C */ int Volume;          // the volume last set
    /* 0x10 */ int FxLevel;
    /* 0x14 */ int DryLevel;        // 127 once opened
    /* 0x18 */ int SavedPitch;      // the pitch to restore after a pause
    /* 0x1C */ char Name[0xC];
    /* 0x28 */ const char* PreloadData;
    /* 0x2C */ unsigned int PreloadSize;
    /* 0x30 */ SNDPLAYOPTS Options;
    /* 0x48 */ int Elapsed;
    /* 0x4C */ int Remaining;
    /* 0x50 */ int PositionTotal;
    /* 0x54 */ int Buffered;
    /* 0x58 */ int Busy;
    /* 0x5C */ int CurrentRequest;
    /* 0x60 */ int Status;
    /* 0x64 */ signed char IsBankPlayer; // set when the slot plays a bank sound rather than a stream
    /* 0x65 */ signed char Stopped;
    /* 0x66 */ signed char NumRequests;
    /* 0x67 */ char Unknown67[5];
    /* 0x6C */ tPathRequest* Requests;
};

// A loaded sound bank (gMusicBanks). Size 0x28.
struct tPathBank {
    /* 0x00 */ int Id;
    /* 0x04 */ int Handle;
    /* 0x08 */ int Owner;
    /* 0x0C */ char Unknown0C[0x8];
    /* 0x14 */ void* Memory;      // freed through gpSndFreeHook
    /* 0x18 */ int Unknown18;
    /* 0x1C */ int InUse;
    /* 0x20 */ char Unknown20[0x4];
    /* 0x24 */ int LastPlayTime;  // ms (PATH_milliseconds) when it was last played from; the oldest is freed first
};

// The glue's state (descriptive names).
extern tPathPlayer* gMusicStreamSlots[24];
extern tPathBank gMusicBanks[24];
// The sound server's hooks (unnamed gp data), filled in by pathxSND_create.
extern void* gpSndAbortHook; // REAL_abortmessage
extern void* gpSndHook1;     // printf
extern void* (*gpSndAllocHook)(const char* name, int size, int flags); // MEM_alloc
extern void* gpSndHook2;     // MEM_resize
extern void (*gpSndFreeHook)(void* block); // SND_free
extern int (*gpSndUpdateHook)(); // the update callback SND_update runs
extern SNDSERVERCLIENT gSndServerClient;

// The glue's own helpers (C++).
void* pathxSND_alloc(int size);
void SND_free(void* ptr);
int SND_update();
void resetPathPlayer(tPathPlayer* player);
void pathxSND_clearentry(tPathPlayer* entry);
int findFreeMusicStreamSlot(void);
void pathxSND_clearbank(tPathBank* record);
int findMusicBank(int owner, int id);
int func_002AE290();
int PATHI_memsize(int requests, int priority);
int PATHI_createplayer(char* name, SNDPLAYOPTS* desc, int count, int maxChunks, char* mem, int size);
int PATHI_getplayerposition(int index); // descriptive name
int PATHI_gethandleposition(int index, int handle); // descriptive name
int PATHI_getplayerstatus(int index);
void PATHI_serviceplayers(int reset);
unsigned int PATH_milliseconds();
int PATHI_getplayerbank(int index); // descriptive name
int PATHI_getplayerstream(int index); // descriptive name
int PATHI_getplayervolume(int index);

// What the PATH library calls (C names: lib/path/pathi.h declares them for the library, the SSX 3 build of PATH
// being older than the mangled GoldenEye/MOH tables).
extern "C" {
// The update task pathxSND_create adds; declared here (like SNDSERVERCLIENT in snd.h) so the definition gets the
// same C-linkage type as this declaration.
typedef int (*PATHXSNDUPDATE)();
void pathxSND_create(PATHXSNDUPDATE update, SNDSERVERCLIENT client);
void pathxSND_destroy();
int pathxSND_loadbank(int owner, int unused, int id, int handle);
int pathxSND_unloadbank(int owner, int id);
int pathxSND_freeoldestbank(int owner);
void pathxSND_close(int index);
void pathxSND_setstreammem(unsigned int index, int first, int second);
int pathxSND_play(int index, int priority, const char* fileName, unsigned int key, int length, signed char volume,
                  int patchOffset, int purge);
void pathxSND_releasehold(int index, int hold);
int pathxSND_getrequestposition(int index, int sound); // descriptive name
int pathxSND_invalidate(int index); // descriptive name
int pathxSND_getposition(int index, int* elapsed, int* remaining);
int pathxSND_status(int index, int* out48, int* out4C);
int pathxSND_getdrylevel(int index);
int pathxSND_getfxlevel(int index);
int pathxSND_setfxlevel(int index, int fx, int level);
int pathxSND_setdrylevel(int index, int value);
int pathxSND_fade(int index, int volume, int time, char skip);
int pathxSND_setvolume(int index, int volume);
int pathxSND_pause(int index, int pause);
int pathxSND_stop(int index);
}

#endif
