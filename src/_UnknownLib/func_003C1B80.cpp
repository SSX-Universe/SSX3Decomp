#include "common.h"
#include "eekernel.h" // before snd.h, so its SemaParam and ThreadParam data are declared with the full types
#include "snd.h"
#include "sifdev.h"
#include "sifcmd.h"
#include "libgraph.h"
#include <string.h>

// IOP module names: the file under sso.set.iopmodulepath, then the development host path.
extern char D_00495830[]; // "libsd.irx"
extern char D_00495840[]; // "host0:/usr/local/sce/iop/modules/libsd.irx"
extern char D_00495870[]; // "snddrv.irx"
extern char D_00495880[]; // "host0:snddrv.irx"
extern char D_004A30F0[]; // the gp value

INCLUDE_ASM("_UnknownLib/func_003C1B80", SNDPLATFORM_init__Fv);
#ifdef SKIP_ASM
// 99.29%: the RPC bind loop reads the client's serve flag from the client pointer; retail from the state base
// (see docs/problematic_functions.md).
// Starts the PS2 sound platform: the per-bank table, the frame length, the DTS encoder (sso.set.outputspdifmode bit
// 2), the IOP modules and RPC, the sound thread, the software mixer, the timer, then the snddrv init command.
int SNDPLATFORM_init()
{
    char path[0x80];
    struct tUnknownSndMixParams mix;
    int rate;
    int stateSize;
    int workSize;
    int size;
    unsigned int base;
    unsigned int i;
    int status;

    D_0050AD00.Unknown1AAE = 0;
    SNDSYS_entercritical();
    D_0050AD00.Unknown1AA0 = SNDMEMI_allocz(sndgs.sso.set.maxbanks * 4);
    rate = sndgs.sso.set.outputrate;
    if (rate == 24000) {
        D_0050AD00.Unknown1AB0 = 0x100;
    } else if (rate == 36000) {
        D_0050AD00.Unknown1AB0 = 0x180;
    } else {
        D_0050AD00.Unknown1AB0 = 0x200;
    }
    func_003C1638(rate);
    D_0050AD00.Unknown0CB0->Unknown008 = 0xFFFFFFFFFFFFUL;
    if (sndgs.sso.set.outputspdifmode & 2) {
        if (sndgs.sso.set.outputchannels == 5) {
            D_0050C840(2, sndgs.sso.set.dtsquality, &stateSize, &workSize);
        } else {
            D_0050C840(1, sndgs.sso.set.dtsquality, &stateSize, &workSize);
        }
        if (sndgs.sso.set.fastramaddr != 0 && workSize < sndgs.sso.set.fastramsize) {
            D_0050AD00.Unknown1AF8 = static_cast<char*>(SNDMEMI_allocz(stateSize));
            D_0050AD00.Unknown1AFC = static_cast<char*>(sndgs.sso.set.fastramaddr);
            D_0050AD00.Unknown1AAE = workSize;
        } else {
            D_0050AD00.Unknown1AF8 = static_cast<char*>(SNDMEMI_allocz(stateSize + workSize));
            D_0050AD00.Unknown1AFC = D_0050AD00.Unknown1AF8 + stateSize;
        }
        if (sndgs.sso.set.outputchannels == 5) {
            D_0050C844(2, sndgs.sso.set.dtsquality, D_0050AD00.Unknown1AF8);
        } else {
            D_0050C844(1, sndgs.sso.set.dtsquality, D_0050AD00.Unknown1AF8);
        }
        size = ((sndgs.sso.set.outputchannels + sndgs.sso.set.outputlfe) << 10) + 0x40;
        D_0050AD00.Unknown1AD4 = static_cast<char*>(SNDMEMI_allocz(size));
        memset(D_0050AD00.Unknown1AD4, 0, size);
        base = ((reinterpret_cast<unsigned int>(D_0050AD00.Unknown1AD4) + 0x3F) >> 6) << 6;
        D_0050AD00.Unknown1AD8 = base;
        if (sndgs.sso.set.outputchannels == 4) {
            D_0050AD00.Unknown1AE0 = base;
            D_0050AD00.Unknown1ADC = base + 0xC00;
            D_0050AD00.Unknown1AE4 = base + 0x800;
            D_0050AD00.Unknown1AE8 = base + 0x400;
        } else {
            D_0050AD00.Unknown1ADC = base;
            D_0050AD00.Unknown1AE0 = base + 0x1000;
            D_0050AD00.Unknown1AE4 = base + 0x400;
            D_0050AD00.Unknown1AE8 = base + 0xC00;
            D_0050AD00.Unknown1AEC = base + 0x800;
            D_0050AD00.Unknown1AF0 = base + 0x1400;
        }
    }
    func_003C36C8(0, 8);
    D_0050AD00.Unknown0CB0->Unknown013 = sndgs.sso.set.iopcpuresamplequality;
    D_0050AD00.Unknown1A9A = 321;
    D_0050AD00.Unknown1A9C = 0x8000;
    SNDSYS_leavecritical();
    D_0050ACB0.maxCount = 1;
    D_0050ACB0.initCount = 0;
    D_0050AD00.Unknown1AA4 = CreateSema(&D_0050ACB0);
    if (D_0044DD40 == 0) {
        func_00426408(0);
        sceSifInitIopHeap();
    }
    if (sndgs.sso.set.loadiopmodules != 0 && D_0044DD40 == 0) {
        path[0] = 0;
        func_003C15D8(path, sndgs.sso.set.iopmodulepath);
        func_003C15D8(path, D_00495830);
        if (sceSifLoadModule(path, 0, 0) < 0 && sceSifLoadModule(D_00495840, 0, 0) < 0) {
            return -1;
        }
        path[0] = 0;
        func_003C15D8(path, sndgs.sso.set.iopmodulepath);
        func_003C15D8(path, D_00495870);
        if (sceSifLoadModule(path, 0, 0) < 0 && sceSifLoadModule(D_00495880, 0, 0) < 0) {
            return -1;
        }
    }
    for (i = 0; i < 1; i++) {
        D_0050AD00.Unknown0E8C[i].Unknown0 = sceSifAllocIopHeap(0x1000);
        D_0050AD00.Unknown0E8C[i].Unknown8 = 0;
    }
    D_0050AC80.entry = func_003C19A8;
    D_0050AC80.stack = D_0050CB20;
    D_0050AC80.stackSize = 0x6000;
    D_0050AC80.initPriority = 6;
    D_0050AC80.gpReg = D_004A30F0;
    D_0050AC80.option = 0;
    D_00512B20 = CreateThread(&D_0050AC80);
    StartThread(D_00512B20, 0);
    ChangeThreadPriority(GetThreadId(), 100);
    func_003C35F8(8);
    func_003C35F8(4);
    for (i = 0; i < sndgs.sso.set.numrendermodes; i++) {
        if (sndgs.sso.set.rendermode[i] & 4) {
            mix.Unknown5 = sndgs.sso.set.outputchannels + sndgs.sso.set.outputlfe;
            mix.Unknown4 = sndgs.sso.set.voicesmaincpu;
            mix.Unknown0 = sndgs.sso.set.outputrate;
            mix.Unknown8 = func_003C0BE8;
            mix.Unknown6 = 0;
            func_003C7D00(&mix);
            break;
        }
    }
    if (sndgs.sso.set.fastramaddr != 0 && sndgs.sso.set.fastramsize - D_00515D24 > D_0050AD00.Unknown1AAE) {
        D_0050AD00.Unknown1AAE = sndgs.sso.set.fastramsize - D_00515D24;
    }
    if (D_0050AD00.Unknown1AAE != 0) {
        SNDSYS_entercritical();
        D_0050AD00.Unknown1B38 = SNDMEMI_allocz(D_0050AD00.Unknown1AAE + 0x10);
        SNDSYS_leavecritical();
    }
    if (D_0044DD40 == 0) {
        // Interrupts off (di only takes once the status register says so).
        do {
            asm volatile("di\n"
                         "sync.p\n"
                         "mfc0 %0, $12"
                         : "=r"(status));
        } while (status & 0x10000);
        sceSifSetCmdBuffer(D_0050C880, 0x10);
        sceSifAddCmdHandler(1, func_003C1578, D_0050C900);
        asm volatile("ei");
        do {
            if (func_00426B48(&D_0050AD00.UnknownC80, 0x534E44, 0) < 0) {
                return -1;
            }
        } while (D_0050AD00.UnknownC80.serve == 0);
    }
    if (sndgs.sso.set.updateperiod == -1.0f) {
        sndgs.Unknown1C4 = (sceGsGetGParam()->sceGsOutMode == 2) ? 16.683349609375f : 20.0f;
        DisableIntc(2);
        D_0050AD00.Unknown1AA8 = AddIntcHandler(2, func_003C1980, 0);
        EnableIntc(2);
    } else {
        sndgs.Unknown1C4 = 10.666667f;
        D_0050AD00.Unknown1AA8 = -1;
    }
    D_0050ACC8.Unknown00 = 0x80303;
    D_0050ACC8.Unknown04 = &D_0050B740;
    D_0050ACC8.Unknown08 = D_0050B740.Unknown1098;
    D_0050ACC8.Unknown10 = sndgs.sso.set.outputchannels;
    D_0050ACC8.Unknown11 = sndgs.sso.set.outputlfe;
    D_0050ACC8.Unknown12 = sndgs.sso.set.voicesiopcpu;
    D_0050ACC8.Unknown0C = sndgs.sso.set.outputrate;
    D_0050ACC8.Unknown0E = sndgs.sso.set.outputrateiopcpu;
    if (sndgs.sso.set.outputchannels >= 4) {
        D_0050ACC8.Unknown13 = sndgs.sso.set.routespufxtoiopcpu;
    } else {
        D_0050ACC8.Unknown13 = 0;
    }
    func_003C0B10(0, &D_0050ACC8, 20);
    D_0050AD00.Unknown1AAD = D_0044DD40 = 1;
    func_003C7480();
    return 0;
}
#endif
