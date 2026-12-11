#include "common.h"
#include "snd.h"
#include "synctask.h"
#include "realmem.h"
#include "abortmsg.h"

INCLUDE_ASM("_Unknown/func_002AE048", pathxSND_create);
#ifdef SKIP_ASM
// One loaded music bank record (unnamed, see pathxSND_unloadbank). Size 0x28.
struct tUnknownMusicBank {
    /* 0x00 */ int Id;
    /* 0x04 */ int Handle;
    /* 0x08 */ int Owner;
    char Unknown0C[0xC];
    /* 0x18 */ int Unknown18;
    char Unknown1C[0xC];
};
extern tUnknownMusicBank gMusicBanks[];
extern void* gMusicStreamSlots[]; // the music stream slots

// The music system hooks (unnamed gp data).
extern void* gpSndAbortHook; // REAL_abortmessage
extern void* gpSndHook1;
extern void* gpSndAllocHook; // MEM_alloc
extern void* gpSndHook2;
extern void* gpSndFreeHook;
extern int gpSndUpdateHook;
extern SNDSERVERCLIENT gSndServerClient;

extern "C" void func_004175C8();
void MEM_resize(void* block, unsigned int size);
extern "C" void SND_free();
extern "C" void SND_update();

// Clears the music slots and bank records, installs the 100 Hz client and the update task and fills in the
// hooks (unnamed).
extern "C" void pathxSND_create(int arg, SNDSERVERCLIENT client)
{
    for (int i = 0; i < 24; i++) {
        gMusicStreamSlots[i] = 0;
        gMusicBanks[i].Owner = -1;
        gMusicBanks[i].Handle = -1;
        gMusicBanks[i].Id = -1;
        gMusicBanks[i].Unknown18 = 0;
    }
    gpSndUpdateHook = arg;
    gSndServerClient = client;
    SNDSYS_add100hzclient(client);
    SYNCTASK_add((void*)SND_update, 5, 100);
    gpSndAbortHook = (void*)REAL_abortmessage;
    gpSndHook1 = (void*)func_004175C8;
    gpSndAllocHook = (void*)MEM_alloc;
    gpSndHook2 = (void*)MEM_resize;
    gpSndFreeHook = (void*)SND_free;
}
#endif
