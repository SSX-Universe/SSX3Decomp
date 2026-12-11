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

INCLUDE_ASM("_Unknown/tUnknownIopLoader", getModulePath__17tUnknownIopLoaderPcPCc);
#ifdef SKIP_ASM
#include <string.h>
#include <stdio.h>

// Builds a module's full path: a name with a device prefix ("host0:...") is used as is, anything else goes in
// the modules folder with the ISO 9660 version suffix.
void tUnknownIopLoader::getModulePath(char* path, const char* name)
{
    if (strchr(name, ':')) {
        strcpy(path, name);
    } else {
        char folder[256];
        getModuleFolder(folder);
        sprintf(path, "%s%s%s", folder, name, ";1");
    }
}
#endif

INCLUDE_ASM("_Unknown/tUnknownIopLoader", loadModule__17tUnknownIopLoaderPCciiT1);
#ifdef SKIP_ASM
int tUnknownIopLoader::loadModule(const char* name, int retry, int argLength, const char* args)
{
    char path[256];
    int result;

    getModulePath(path, name);
    do {
        result = sceSifLoadModule(path, argLength, args);
    } while (result < 0 && (retry != 0 || result == -0xCC));
    return result;
}
#endif

INCLUDE_ASM("_Unknown/tUnknownIopLoader", unloadModule__17tUnknownIopLoaderi);
#ifdef SKIP_ASM
void tUnknownIopLoader::unloadModule(int moduleId)
{
    int result;

    sceSifStopModule(moduleId, 0, 0, &result);
    sceSifUnloadModule(moduleId);
}
#endif

INCLUDE_ASM("_Unknown/tUnknownIopLoader", loadMsifRpc__17tUnknownIopLoader);
#ifdef SKIP_ASM
void tUnknownIopLoader::loadMsifRpc()
{
    gpIopLoader->loadModule("MSIFRPC.IRX", 1, 0, 0);
}
#endif

INCLUDE_ASM("_Unknown/tUnknownIopLoader", exitMsifRpc__17tUnknownIopLoader);
#ifdef SKIP_ASM
void tUnknownIopLoader::exitMsifRpc()
{
    sceSifMExitRpc();
}
#endif

INCLUDE_ASM("_Unknown/tUnknownIopLoader", ResetIopAndLoadModules);
#ifdef SKIP_ASM
extern "C" void func_00426408(int arg);
extern "C" int sceCdInit(int mode);
extern "C" int sceCdMmode(int media);
extern "C" int sceSifRebootIop(const char* image);
extern "C" int sceSifSyncIop(void);
extern "C" void sceSifInitIopHeap(void);

// Reboots the IOP with the DNAS 2.71 image (unnamed) and waits for it to come back.
extern "C" void ResetIopAndLoadModules(tUnknownIopLoader* loader)
{
    char path[256];
    func_00426408(0);
    sceCdInit(0);
    sceCdMmode(2);
    loader->getModulePath(path, "DNAS271.IMG");
    while (!sceSifRebootIop(path)) {
    }
    while (!sceSifSyncIop()) {
    }
    func_00426408(0);
    sceSifInitIopHeap();
}
#endif

INCLUDE_ASM("_Unknown/tUnknownIopLoader", PowerOffThread);
#ifdef SKIP_ASM
extern "C" int sceDevctl(const char* devname, int cmd, const void* arg, unsigned int arglen, void* bufp, unsigned int buflen);
extern "C" int sceCdPowerOff(int* result);

// The thread that powers the console off (unnamed): waits on the semaphore, tells the DEV9 device to shut down
// (command 0x4402) and asks the drive to power off until it accepts. Never returns.
extern "C" void PowerOffThread(int semaId)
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

INCLUDE_ASM("_Unknown/tUnknownIopLoader", powerOffCallback__Fi);
#ifdef SKIP_ASM
// The drive power-off callback (unnamed): wakes the power-off thread (PowerOffThread) through its semaphore.
void powerOffCallback(int semaId)
{
    iSignalSema(semaId);
}
#endif

INCLUDE_ASM("_Unknown/tUnknownIopLoader", startPowerOffThread__17tUnknownIopLoader);
#ifdef SKIP_ASM
extern "C" int sceSifSearchModuleByName(const char* name);
extern "C" void sceCdPOffCallback(void (*callback)(int), int arg);
extern char gPowerOffThreadStack[];                  // the 0x2000-byte stack of the power-off thread
extern int gPowerOffSema;                     // its semaphore (gp data)
extern int gPowerOffThreadId;                     // its thread id (gp data)

// Only when the DEV9 module is loaded: creates the semaphore and the thread (PowerOffThread, which waits on it) that
// power the console off, and registers powerOffCallback as the drive power-off callback.
void tUnknownIopLoader::startPowerOffThread()
{
    ThreadParam thread;
    SemaParam sema;
    if (sceSifSearchModuleByName("dev9") >= 0) {
        sema.initCount = 0;
        sema.maxCount = 1;
        sema.option = 0;
        gPowerOffSema = CreateSema(&sema);
        thread.stackSize = 0x2000;
        thread.gpReg = &_gp;
        thread.entry = reinterpret_cast<void (*)(void*)>(PowerOffThread);
        thread.stack = gPowerOffThreadStack;
        thread.initPriority = 1;
        gPowerOffThreadId = CreateThread(&thread);
        StartThread(gPowerOffThreadId, reinterpret_cast<void*>(gPowerOffSema));
        sceCdPOffCallback(powerOffCallback, gPowerOffSema);
    }
}
#endif
