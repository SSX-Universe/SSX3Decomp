#include "common.h"
#include "bx/ps2main.h"
#include "sifdev.h"
#include "libmrpc.h"

#ifndef SKIP_ASM
// This unit's .sdata string literals, for its functions linked from asm.
char D_004A3E98[] = "%s%s%s";
char D_004A3EA0[] = ";1";
char D_004A3EA8[] = "dev9x:";
#endif

INCLUDE_ASM("_Unknown/tUnknownIopLoader", func_00319690__17tUnknownIopLoaderPcPCc);
#ifdef SKIP_ASM
#include <string.h>
#include <stdio.h>

// Builds a module's full path: a name with a device prefix ("host0:...") is used as is, anything else goes in
// the modules folder with the ISO 9660 version suffix.
void tUnknownIopLoader::func_00319690(char* path, const char* name)
{
    if (strchr(name, ':')) {
        strcpy(path, name);
    } else {
        char folder[256];
        func_00319660(folder);
        sprintf(path, "%s%s%s", folder, name, ";1");
    }
}
#endif

INCLUDE_ASM("_Unknown/tUnknownIopLoader", func_00319718__17tUnknownIopLoaderPCciiT1);
#ifdef SKIP_ASM
int tUnknownIopLoader::func_00319718(const char* name, int retry, int argLength, const char* args)
{
    char path[256];
    int result;

    func_00319690(path, name);
    do {
        result = sceSifLoadModule(path, argLength, args);
    } while (result < 0 && (retry != 0 || result == -0xCC));
    return result;
}
#endif

INCLUDE_ASM("_Unknown/tUnknownIopLoader", func_00319790__17tUnknownIopLoaderi);
#ifdef SKIP_ASM
void tUnknownIopLoader::func_00319790(int moduleId)
{
    int result;

    sceSifStopModule(moduleId, 0, 0, &result);
    sceSifUnloadModule(moduleId);
}
#endif

INCLUDE_ASM("_Unknown/tUnknownIopLoader", func_003197D0__17tUnknownIopLoader);
#ifdef SKIP_ASM
void tUnknownIopLoader::func_003197D0()
{
    D_004A3E94->func_00319718("MSIFRPC.IRX", 1, 0, 0);
}
#endif

INCLUDE_ASM("_Unknown/tUnknownIopLoader", func_00319800__17tUnknownIopLoader);
#ifdef SKIP_ASM
void tUnknownIopLoader::func_00319800()
{
    sceSifMExitRpc();
}
#endif

INCLUDE_ASM("_Unknown/tUnknownIopLoader", func_00319820);
#ifdef SKIP_ASM
extern "C" void func_00426408(int arg);
extern "C" int sceCdInit(int mode);
extern "C" int sceCdMmode(int media);
extern "C" int sceSifRebootIop(const char* image);
extern "C" int sceSifSyncIop(void);
extern "C" void sceSifInitIopHeap(void);

// Reboots the IOP with the DNAS 2.71 image (unnamed) and waits for it to come back.
extern "C" void func_00319820(tUnknownIopLoader* loader)
{
    char path[256];
    func_00426408(0);
    sceCdInit(0);
    sceCdMmode(2);
    loader->func_00319690(path, "DNAS271.IMG");
    while (!sceSifRebootIop(path)) {
    }
    while (!sceSifSyncIop()) {
    }
    func_00426408(0);
    sceSifInitIopHeap();
}
#endif

INCLUDE_ASM("_Unknown/tUnknownIopLoader", func_003198A0);
#ifdef SKIP_ASM
extern "C" int sceDevctl(const char* devname, int cmd, const void* arg, unsigned int arglen, void* bufp, unsigned int buflen);
extern "C" int sceCdPowerOff(int* result);

// The thread that powers the console off (unnamed): waits on the semaphore, tells the DEV9 device to shut down
// (command 0x4402) and asks the drive to power off until it accepts. Never returns.
extern "C" void func_003198A0(int semaId)
{
    for (;;) {
        WaitSema(semaId);
        while (sceDevctl("dev9x:", 0x4402, 0, 0, 0, 0) < 0) {
        }
        int result = 0;
        while (!sceCdPowerOff(&result) || result) {
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tUnknownIopLoader", func_00319910__Fi);
#ifdef SKIP_ASM
// The drive power-off callback (unnamed): wakes the power-off thread (func_003198A0) through its semaphore.
void func_00319910(int semaId)
{
    iSignalSema(semaId);
}
#endif

INCLUDE_ASM("_Unknown/tUnknownIopLoader", func_00319930__17tUnknownIopLoader);
#ifdef SKIP_ASM
extern "C" int sceSifSearchModuleByName(const char* name);
extern "C" void sceCdPOffCallback(void (*callback)(int), int arg);
extern char D_00538B10[];                  // the 0x2000-byte stack of the power-off thread
extern int D_004A5B54;                     // its semaphore (gp data)
extern int D_004A5B70;                     // its thread id (gp data)

// Only when the DEV9 module is loaded: creates the semaphore and the thread (func_003198A0, which waits on it) that
// power the console off, and registers func_00319910 as the drive power-off callback.
void tUnknownIopLoader::func_00319930()
{
    ThreadParam thread;
    SemaParam sema;
    if (sceSifSearchModuleByName("dev9") >= 0) {
        sema.initCount = 0;
        sema.maxCount = 1;
        sema.option = 0;
        D_004A5B54 = CreateSema(&sema);
        thread.stackSize = 0x2000;
        thread.gpReg = &_gp;
        thread.entry = reinterpret_cast<void (*)(void*)>(func_003198A0);
        thread.stack = D_00538B10;
        thread.initPriority = 1;
        D_004A5B70 = CreateThread(&thread);
        StartThread(D_004A5B70, reinterpret_cast<void*>(D_004A5B54));
        sceCdPOffCallback(func_00319910, D_004A5B54);
    }
}
#endif
