#include "common.h"
#include "libcdvd.h"
#include "sifdev.h"
#include "sifrpc.h"
#include "bx/ps2main.h"
#include <stdio.h>
#include "libmrpc.h"
#include <string.h>

#ifdef SKIP_ASM
// Set by tIopLoader's constructor (bx/dynamicmem_tail's gIopLoader). Retail has it in small data between
// cBXString::EmptyString and this unit's strings (the bx library was one unity build); the matching build takes it
// from that asm piece.
tIopLoader* gpIopLoader = 0;
#endif

#ifndef SKIP_ASM
// This unit's .sdata string literals, for its functions linked from asm.
char D_004A3E98[] = "%s%s%s";
char D_004A3EA0[] = ";1";
char D_004A3EA8[] = "dev9x:";
char D_004A3EB0[] = "dev9";
#endif

INCLUDE_ASM("bx/ioploader", init__10tIopLoader);
#ifdef SKIP_ASM
void tIopLoader::init()
{
    func_00426408(0);
    sceSifInitIopHeap();
    ResetIopAndLoadModules(this);
    sceCdInit(SCECdINIT);
    sceCdMmode(SCECdDVD);
    sceFsReset();
}
#endif

INCLUDE_ASM("bx/ioploader", getModuleFolder__10tIopLoaderPc);
#ifdef SKIP_ASM

void tIopLoader::getModuleFolder(char* path)
{
    sprintf(path, "%sDATA\\MODULES\\", "cdrom0:\\");
}
#endif

INCLUDE_ASM("bx/ioploader", getModulePath__10tIopLoaderPcPCc);
#ifdef SKIP_ASM

// Builds a module's full path: a name with a device prefix ("host0:...") is used as is, anything else goes in
// the modules folder with the ISO 9660 version suffix.
void tIopLoader::getModulePath(char* path, const char* name)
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

INCLUDE_ASM("bx/ioploader", loadModule__10tIopLoaderPCciiT1);
#ifdef SKIP_ASM
int tIopLoader::loadModule(const char* name, int retry, int argLength, const char* args)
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

INCLUDE_ASM("bx/ioploader", unloadModule__10tIopLoaderi);
#ifdef SKIP_ASM
void tIopLoader::unloadModule(int moduleId)
{
    int result;

    sceSifStopModule(moduleId, 0, 0, &result);
    sceSifUnloadModule(moduleId);
}
#endif

INCLUDE_ASM("bx/ioploader", loadMsifRpc__10tIopLoader);
#ifdef SKIP_ASM
void tIopLoader::loadMsifRpc()
{
    gpIopLoader->loadModule("MSIFRPC.IRX", 1, 0, 0);
}
#endif

INCLUDE_ASM("bx/ioploader", exitMsifRpc__10tIopLoader);
#ifdef SKIP_ASM
void tIopLoader::exitMsifRpc()
{
    sceSifMExitRpc();
}
#endif

INCLUDE_ASM("bx/ioploader", ResetIopAndLoadModules__FP10tIopLoader);
#ifdef SKIP_ASM

// Reboots the IOP with the DNAS 2.71 image (unnamed) and waits for it to come back.
void ResetIopAndLoadModules(tIopLoader* loader)
{
    char path[256];
    func_00426408(0);
    sceCdInit(SCECdINIT);
    sceCdMmode(SCECdDVD);
    loader->getModulePath(path, "DNAS271.IMG");
    while (!sceSifRebootIop(path)) {
    }
    while (!sceSifSyncIop()) {
    }
    func_00426408(0);
    sceSifInitIopHeap();
}
#endif

INCLUDE_ASM("bx/ioploader", PowerOffThread__Fi);
#ifdef SKIP_ASM

// The thread that powers the console off (unnamed): waits on the semaphore, tells the DEV9 device to shut down
// (command 0x4402) and asks the drive to power off until it accepts. Never returns.
void PowerOffThread(int semaId)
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

INCLUDE_ASM("bx/ioploader", powerOffCallback__Fi);
#ifdef SKIP_ASM
// The drive power-off callback (unnamed): wakes the power-off thread (PowerOffThread) through its semaphore.
void powerOffCallback(int semaId)
{
    iSignalSema(semaId);
}
#endif

INCLUDE_ASM("bx/ioploader", startPowerOffThread__10tIopLoader);
#ifdef SKIP_ASM
char gPowerOffThreadStack[0x2000];                 // the 0x2000-byte stack of the power-off thread
int gPowerOffSema;                     // its semaphore (gp data)
int gPowerOffThreadId;                     // its thread id (gp data)

// Only when the DEV9 module is loaded: creates the semaphore and the thread (PowerOffThread, which waits on it) that
// power the console off, and registers powerOffCallback as the drive power-off callback.
void tIopLoader::startPowerOffThread()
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

INCLUDE_RODATA("bx/ioploader", D_0048D850);

INCLUDE_RODATA("bx/ioploader", jtbl_0048D860);

INCLUDE_RODATA("bx/ioploader", jtbl_0048D900);

INCLUDE_RODATA("bx/ioploader", D_0048D9C8);

INCLUDE_RODATA("bx/ioploader", D_0048D9D8);

INCLUDE_RODATA("bx/ioploader", D_0048D9E8);

INCLUDE_RODATA("bx/ioploader", D_0048D9F8);

