#include "common.h"
#include "online/dnasman.h"
#include "asyncfile.h"
#include "bx/memman.h"
#include "dnas.h"
#include "netconn.h"
#include "realmem.h"
#include "ustr.h"
#include <string.h>
#include "network/gamecomm.h"
#include "synctask.h"
#include "thread.h"
#include "filesys.h"

// This unit's .sdata (the first string is runDnasAuth's allocation name).
#ifndef SKIP_ASM
char D_004A2EC8[] = "DNASMAN";
char D_004A2ED0[] = " ";
#endif
int gOverlayBigHandle = -1; // the handle of slusovf.big
#ifdef VERSION_US
tDNASKey gDNASAuthKey = { { (int)0xA0AC7CF6, 0x55A0E8E6 } };
#else
tDNASKey gDNASAuthKey = { { (int)0xEE77B10B, (int)0xCF7A5457 } }; // PAL's own DNAS title key
#endif
#ifndef SKIP_ASM
char D_004A2EE0[] = "ElfData";
#endif
// Retail's decodeAuthData reads the key by absolute address with unaligned loads, so the key's size
// isn't known there: the C++ build must only see the header's unsized declaration. At the final cleanup the
// key has to be defined after decodeAuthData (see docs/data_sections.md).
#ifndef SKIP_ASM
char kDNASAuthDecodeKey[4] = { (char)0xAB, 0x48, (char)0x89, 0x23 };
#endif
cGameComm* cGameComm::mGameComm = 0;

INCLUDE_ASM("online/dnasman", launchNetGui__Fv);
#ifdef SKIP_ASM
void loadExec(const char* file, int argc, char** argv); // LoadExecPS2 after shutting the disc down
extern char* kNetGuiArgv[1];

// Leaves the game for the network configuration GUI.
void launchNetGui()
{
    loadExec("cdrom0:\\NETGUI\\NTGUI.ELF;1", 1, kNetGuiArgv);
}
#endif

#ifdef SKIP_ASM
// .data/.sdata/.rodata at this point of the file in retail (the linked build takes it from the asm piece).
char* kNetGuiArgv[1] = {"cdrom0:\\SLUS_207.72;1"};
#endif

INCLUDE_ASM("online/dnasman", runDnasAuth__Fv);
#ifdef SKIP_ASM
// Runs the DNAS authentication to the end, stepping it once a tick (the debug menu's network mode 4; unnamed).
void runDnasAuth()
{
    tDNASAuth* auth = new ("DNASMAN", 0x20000000, 0) tDNASAuth;
    auth->loadOverlay(0);
    while (!auth->isLoaded()) {
        auth->update();
        SYNCTASK_run(0);
        THREAD_yieldticks(1);
    }
    auth->start();
    while (!auth->isFinished()) {
        auth->update();
        SYNCTASK_run(0);
        THREAD_yieldticks(1);
    }
    auth->purge();
    delete auth;
}
#endif

INCLUDE_ASM("online/dnasman", loadOverlayBig__Fv);
#ifdef SKIP_ASM

extern int gOverlayBigHandle; // the handle of slusovf.big

// Mounts data/config/slusovf.big (the overlay archive).
void loadOverlayBig()
{
    FILESYS_addbigsync("data/config/slusovf.big", 0, 100, &gOverlayBigHandle);
}
#endif

INCLUDE_ASM("online/dnasman", __9tDNASAuth);
#ifdef SKIP_ASM
tDNASAuth::tDNASAuth()
{
    reset();
}
#endif

INCLUDE_ASM("online/dnasman", _$_9tDNASAuth);
#ifdef SKIP_ASM
tDNASAuth::~tDNASAuth()
{
    func_00256250();
}
#endif

INCLUDE_ASM("online/dnasman", reset__9tDNASAuth);
#ifdef SKIP_ASM
void tDNASAuth::reset()
{
    FileRequest = -1;
    ElfData = 0;
    ElfDataSize = 0;
    AuthData = 0;
    AuthDataSize = 0;
    Unknown14 = 0;
    State = 0;
}
#endif

INCLUDE_ASM("online/dnasman", func_00256250__9tDNASAuth);
#ifdef SKIP_ASM
void tDNASAuth::func_00256250() {}
#endif

INCLUDE_ASM("online/dnasman", loadOverlay__9tDNASAuthi);
#ifdef SKIP_ASM
void tDNASAuth::loadOverlay(int unknown)
{
    Unknown20 = unknown;
    Unknown14 = 0;
    Authenticated = 0;
    State = 1;
    ElfData = new ("ElfData", 0x4000100, 0) char[0x195000];
    FileRequest = ASYNCFILE_loadat("OVERLAY.DAT", ElfData, 0x195000);
}
#endif

INCLUDE_ASM("online/dnasman", start__9tDNASAuth);
#ifdef SKIP_ASM
void tDNASAuth::start()
{
    Authenticated = 0;
    MEM_fill(&Param, 0, sizeof(Param));
    Param.AuthData = AuthData;
    Param.AuthDataSize = AuthDataSize;
    Param.Unknown6C = 0;
    Param.Unknown68 = 0;
    Param.Key = gDNASAuthKey;
    Param.KeySize = sizeof(gDNASAuthKey);
    strcpy(Param.MACAddress, NetConnMAC());
    strcpy(Param.ProductCode, "SLUS_20772");
    Param.Unknown94 = 0;
    Param.Unknown98 = Unknown20;
    Param.Unknown9C = 1;
    State = 4;
    DirtyDnasStart(&Param);
}
#endif

INCLUDE_ASM("online/dnasman", purge__9tDNASAuth);
#ifdef SKIP_ASM
void tDNASAuth::purge()
{
    if (AuthData) {
        delete[] AuthData;
        AuthData = 0;
    }
    if (ElfData) {
        delete[] static_cast<char*>(ElfData);
        ElfData = 0;
    }
}
#endif

INCLUDE_RODATA("online/dnasman", D_00480378);

INCLUDE_RODATA("online/dnasman", D_004803D0);

INCLUDE_RODATA("online/dnasman", D_004803E8);

INCLUDE_RODATA("online/dnasman", D_004803F8);

INCLUDE_ASM("online/dnasman", update__9tDNASAuth);
#ifdef SKIP_ASM
void tDNASAuth::update()
{
    switch (State) {
    case 0:
        break;
    case 1:
        loadAuthData();
        break;
    case 2:
        decodeAuthData();
        break;
    case 3:
        break;
    case 4:
        updateAuth();
        break;
    case 5:
        break;
    }
}
#endif

INCLUDE_ASM("online/dnasman", loadAuthData__9tDNASAuth);
#ifdef SKIP_ASM
void tDNASAuth::loadAuthData()
{
    if (ASYNCFILE_getstatus(FileRequest) == 1) {
        ElfDataSize = 0;
        ASYNCFILE_release(FileRequest, 0, &ElfDataSize);
        if (ElfData && ElfDataSize > 0) {
            if (DirtyDnasInit(ElfData, ElfDataSize) >= 0) {
                AuthData = new ("AuthData", 0x4000100, 0) unsigned char[0x10000];
                FileRequest = ASYNCFILE_loadat("CONFIG.DAT", AuthData, 0x10000);
                State = 2;
            }
        }
    }
}
#endif

INCLUDE_RODATA("online/dnasman", D_00480428);

INCLUDE_RODATA("online/dnasman", D_00480438);

INCLUDE_ASM("online/dnasman", decodeAuthData__9tDNASAuth);
#ifdef SKIP_ASM
void tDNASAuth::decodeAuthData()
{
    if (ASYNCFILE_getstatus(FileRequest) == 1) {
        AuthDataSize = 0;
        ASYNCFILE_release(FileRequest, 0, &AuthDataSize);
        if (AuthData && AuthDataSize > 0) {
            State = 3;
            char key[4];
            memcpy(key, kDNASAuthDecodeKey, 4);
            int i;
            unsigned char* data;
            for (i = 0, data = AuthData; i < AuthDataSize; i++, data++) {
                *data ^= key[i % 4];
            }
        }
    }
}
#endif

INCLUDE_ASM("online/dnasman", updateAuth__9tDNASAuth);
#ifdef SKIP_ASM
void tDNASAuth::updateAuth()
{
    if (DirtyDnasUpdate(Unknown14) == 0) {
        MEM_fill(&Result, 0, sizeof(Result));
        int result = DirtyDnasStop(&Result);
        Body[0] = 0;
        Footer[0] = 0;
        Title[0] = 0;
        USTR_copy(Body, Result.Body);
        USTR_copy(Footer, Result.Footer);
        USTR_copy(Title, Result.Title);
        if (result == 0) {
            Authenticated = 1;
        } else {
            Authenticated = 0;
        }
        State = 5;
    }
}
#endif

#ifdef SKIP_ASM
// Defined at the end of the file, after the functions that read it (the linked build takes it from the asm piece).
char kDNASAuthDecodeKey[4] = { (char)0xAB, 0x48, (char)0x89, 0x23 };
#endif
