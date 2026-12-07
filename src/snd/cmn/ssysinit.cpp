#include "common.h"
#include "snd.h"
#include "string.h"

// Whether SNDSYS_getopts has set the defaults yet, and the output capabilities it got then.
extern int D_0044C45C;
extern int D_0044C460;

INCLUDE_ASM("snd/cmn/ssysinit", SNDSYS_getopts);
#ifdef SKIP_ASM
int SNDSYS_getopts(SNDSYSOPTS* options)
{
    if (D_0044C45C == 0) {
        D_0044C460 = SNDPLATFORM_outputcaps();
        D_0044C45C = 1;
        D_0050A8E8.sso.set.maxbanks = 16;
        D_0050A8E8.sso.set.sndheapthreshold = 90;
        D_0050A8E8.sso.set.stealequalpriorityvoices = 1;
        D_0050A8E8.sso.set.updateperiod = -1.0f;
        D_0050A8E8.prevset = D_0050A8E8.sso.set;
    }
    *options = D_0050A8E8.sso;
    return D_0044C460;
}
#endif

INCLUDE_ASM("snd/cmn/ssysinit", SNDSYS_setopts);
#ifdef SKIP_ASM
// Applies the caller's settings and callbacks, sets the output up from them, and keeps a copy of the settings.
int SNDSYS_setopts(SNDSYSOPTS* options)
{
    D_0050A8E8.sso.set = options->set;
    D_0050A8E8.sso.vec = options->vec;
    SNDPLATFORM_outputset();
    D_0050A8E8.prevset = D_0050A8E8.sso.set;
    return 0;
}
#endif

INCLUDE_ASM("snd/cmn/ssysinit", SNDSYSI_init__FPvii);
#ifdef SKIP_ASM
int SNDSYSI_init(void* heap, int size, int flags)
{
    int result;

    D_0044E180[0] = 0x53;
    if (D_0050A8E8.installed) {
        return 0;
    }
    memset(heap, 0, size);
    SNDMEMI_init(heap, size);
    if (D_0050A8E8.Unknown17E == 0) {
        result = SNDSYS_getopts(&D_0050A8E8.sso);
        if (result < 0) {
            return result;
        }
        SNDSYS_setopts(&D_0050A8E8.sso);
    }
    SNDI_randomseed(D_0050A8E8.sso.set.randomseed);
    SNDI_mutexalloc();
    D_0050A8E8.installed = 1;
    SNDSYS_entercritical();
    D_0050A8E8.chan = (CHANPUB*)SNDMEMI_allocz(D_0050A8E8.Unknown17E * sizeof(CHANPUB));
    D_0050A8E8.banklist = (BANKLIST*)SNDMEMI_allocz(D_0050A8E8.sso.set.maxbanks * sizeof(BANKLIST));
    SNDSYS_leavecritical();
    D_0050A8E8.servertick = 0;
    D_0050A8E8.Unknown175 = 127;
    D_0050A8E8.audiotick = 0;
    D_0050A8E8.numuserdataclients = 0;
    D_0050A8E8.numserverclients100hz = 0;
    D_0050A8E8.numserverclients = 0;
    result = SNDPLATFORM_init();
    if (result < 0) {
        SNDPLATFORM_restore();
        SNDI_mutexfree();
        D_0050A8E8.installed = 0;
        return result;
    }
    if (D_0050A8E8.sso.set.outputchannels == 2) {
        D_0050A8E8.srcchancfg3d[1][0] = 0xC000;
        D_0050A8E8.srcchancfg3d[1][1] = 0x4000;
    } else {
        D_0050A8E8.srcchancfg3d[1][0] = 0xE000;
        D_0050A8E8.srcchancfg3d[1][1] = 0x2000;
    }
    D_0050A8E8.srcchancfg3d[2][0] = D_0050A8E8.sso.set.virtualspkrcfg3d[2][2];
    D_0050A8E8.srcchancfg3d[2][1] = D_0050A8E8.sso.set.virtualspkrcfg3d[2][0];
    D_0050A8E8.srcchancfg3d[2][2] = D_0050A8E8.sso.set.virtualspkrcfg3d[2][1];
    D_0050A8E8.srcchancfg3d[3][0] = 0xE000;
    D_0050A8E8.srcchancfg3d[3][1] = 0x2000;
    D_0050A8E8.srcchancfg3d[3][2] = 0xA000;
    D_0050A8E8.srcchancfg3d[3][3] = 0x6000;
    D_0050A8E8.srcchancfg3d[4][0] = 0xE000;
    D_0050A8E8.srcchancfg3d[4][1] = 0;
    D_0050A8E8.srcchancfg3d[4][2] = 0x2000;
    D_0050A8E8.srcchancfg3d[4][3] = 0xA000;
    D_0050A8E8.srcchancfg3d[4][4] = 0x6000;
    D_0050A8E8.srcchancfg3d[5][0] = 0xE000;
    D_0050A8E8.srcchancfg3d[5][1] = 0;
    D_0050A8E8.srcchancfg3d[5][2] = 0x2000;
    D_0050A8E8.srcchancfg3d[5][3] = 0xA000;
    D_0050A8E8.srcchancfg3d[5][4] = 0x6000;
    D_0050A8E8.srcchancfg3d[5][5] = 0;
    SNDI_precalcaztospkrvol();
    return 0;
}
#endif

INCLUDE_ASM("snd/cmn/ssysinit", SNDSYS_restore);
#ifdef SKIP_ASM
int SNDSYS_restore()
{
    if (!SNDSYS_inited()) {
        return -14;
    }
    func_003B82B8(0, 0, 0, -1, -1);
    if (D_0050A8E8.aemsrestore) {
        D_0050A8E8.aemsrestore();
    }
    if (D_0050A8E8.aemsstreamrestore) {
        D_0050A8E8.aemsstreamrestore();
    }
    if (D_0050A8E8.eventrestore) {
        D_0050A8E8.eventrestore();
    }
    if (D_0050A8E8.streamrestore) {
        D_0050A8E8.streamrestore();
    }
    if (D_0050A8E8.midirestore) {
        D_0050A8E8.midirestore();
    }
    SNDI_freespkrtable();
    SNDstopall();
    if (D_0050A8E8.bankremove) {
        D_0050A8E8.bankremove(-1);
    }
    SNDPLATFORM_restore();
    SNDSYS_entercritical();
    SNDMEMI_free(D_0050A8E8.chan);
    SNDMEMI_free(D_0050A8E8.banklist);
    SNDSYS_leavecritical();
    int result = SNDMEMI_restore();
    D_0050A8E8.installed = 0;
    SNDI_mutexfree();
    return result;
}
#endif

INCLUDE_ASM("snd/cmn/ssysinit", SNDSYS_inited);
#ifdef SKIP_ASM
extern signed char D_0050AA5C[];

int SNDSYS_inited(void) {
    return D_0050AA5C[0];
}
#endif
