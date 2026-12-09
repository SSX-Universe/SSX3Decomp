#include "common.h"
#include "snd.h"
#include "synctask.h"
#include "realmem.h"
#include "abortmsg.h"

INCLUDE_ASM("_Unknown/func_002AE048", func_002AE048);
#ifdef SKIP_ASM
// One loaded music bank record (unnamed, see func_002AE328). Size 0x28.
struct tUnknownMusicBank {
    /* 0x00 */ int Id;
    /* 0x04 */ int Handle;
    /* 0x08 */ int Owner;
    char Unknown0C[0xC];
    /* 0x18 */ int Unknown18;
    char Unknown1C[0xC];
};
extern tUnknownMusicBank D_004D3EF8[];
extern void* D_004D3E98[]; // the music stream slots

// The music system hooks (unnamed gp data).
extern void* D_004A3780; // REAL_abortmessage
extern void* D_004A3784;
extern void* D_004A378C; // MEM_alloc
extern void* D_004A3790;
extern void* D_004A3794;
extern int D_004A3798;
extern SNDSERVERCLIENT D_004A379C;

extern "C" void func_004175C8();
void func_002526B8(void* block, unsigned int size);
extern "C" void func_002AE000();
extern "C" void func_002AE020();

// Clears the music slots and bank records, installs the 100 Hz client and the update task and fills in the
// hooks (unnamed).
extern "C" void func_002AE048(int arg, SNDSERVERCLIENT client)
{
    for (int i = 0; i < 24; i++) {
        D_004D3E98[i] = 0;
        D_004D3EF8[i].Owner = -1;
        D_004D3EF8[i].Handle = -1;
        D_004D3EF8[i].Id = -1;
        D_004D3EF8[i].Unknown18 = 0;
    }
    D_004A3798 = arg;
    D_004A379C = client;
    SNDSYS_add100hzclient(client);
    SYNCTASK_add((void*)func_002AE020, 5, 100);
    D_004A3780 = (void*)REAL_abortmessage;
    D_004A3784 = (void*)func_004175C8;
    D_004A378C = (void*)MEM_alloc;
    D_004A3790 = (void*)func_002526B8;
    D_004A3794 = (void*)func_002AE000;
}
#endif
