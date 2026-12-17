#include "common.h"
#include "snd.h"
#include "string.h"

// Whether SNDSYS_getopts has set the defaults yet, and the output capabilities it got then.
int gotcaps = 0;
int ret = 0; // ret: a static of SNDSYS_getopts in the MOH and GoldenEye GameCube symbol maps

INCLUDE_ASM("snd/cmn/ssysinit", SNDSYS_getopts);
#ifdef SKIP_ASM
int SNDSYS_getopts(SNDSYSOPTS* psso)
{
    if (gotcaps == 0) {
        ret = SNDPLATFORM_outputcaps();
        gotcaps = 1;
        sndgs.sso.set.maxbanks = 16;
        sndgs.sso.set.sndheapthreshold = 90;
        sndgs.sso.set.stealequalpriorityvoices = 1;
        sndgs.sso.set.updateperiod = -1.0f;
        sndgs.prevset = sndgs.sso.set;
    }
    *psso = sndgs.sso;
    return ret;
}
#endif

INCLUDE_ASM("snd/cmn/ssysinit", SNDSYS_setopts);
#ifdef SKIP_ASM
// Applies the caller's settings and callbacks, sets the output up from them, and keeps a copy of the settings.
int SNDSYS_setopts(SNDSYSOPTS* psso)
{
    sndgs.sso.set = psso->set;
    sndgs.sso.vec = psso->vec;
    SNDPLATFORM_outputset();
    sndgs.prevset = sndgs.sso.set;
    return 0;
}
#endif

INCLUDE_ASM("snd/cmn/ssysinit", SNDSYSI_init__FPvii);
#ifdef SKIP_ASM
int SNDSYSI_init(void* psndheap, int heapsize, int headerversion)
{
    int result;

    sndlibauthor[0] = 0x53;
    if (sndgs.installed) {
        return 0;
    }
    memset(psndheap, 0, heapsize);
    SNDMEMI_init(psndheap, heapsize);
    if (sndgs.voicestotal == 0) {
        result = SNDSYS_getopts(&sndgs.sso);
        if (result < 0) {
            return result;
        }
        SNDSYS_setopts(&sndgs.sso);
    }
    SNDI_randomseed(sndgs.sso.set.randomseed);
    SNDI_mutexalloc();
    sndgs.installed = 1;
    SNDSYS_entercritical();
    sndgs.chan = (CHANPUB*)SNDMEMI_allocz(sndgs.voicestotal * sizeof(CHANPUB));
    sndgs.banklist = (BANKLIST*)SNDMEMI_allocz(sndgs.sso.set.maxbanks * sizeof(BANKLIST));
    SNDSYS_leavecritical();
    sndgs.servertick = 0;
    sndgs.mastervol = 127;
    sndgs.audiotick = 0;
    sndgs.numuserdataclients = 0;
    sndgs.numserverclients100hz = 0;
    sndgs.numserverclients = 0;
    result = SNDPLATFORM_init();
    if (result < 0) {
        SNDPLATFORM_restore();
        SNDI_mutexfree();
        sndgs.installed = 0;
        return result;
    }
    if (sndgs.sso.set.outputchannels == 2) {
        sndgs.srcchancfg3d[1][0] = 0xC000;
        sndgs.srcchancfg3d[1][1] = 0x4000;
    } else {
        sndgs.srcchancfg3d[1][0] = 0xE000;
        sndgs.srcchancfg3d[1][1] = 0x2000;
    }
    sndgs.srcchancfg3d[2][0] = sndgs.sso.set.virtualspkrcfg3d[2][2];
    sndgs.srcchancfg3d[2][1] = sndgs.sso.set.virtualspkrcfg3d[2][0];
    sndgs.srcchancfg3d[2][2] = sndgs.sso.set.virtualspkrcfg3d[2][1];
    sndgs.srcchancfg3d[3][0] = 0xE000;
    sndgs.srcchancfg3d[3][1] = 0x2000;
    sndgs.srcchancfg3d[3][2] = 0xA000;
    sndgs.srcchancfg3d[3][3] = 0x6000;
    sndgs.srcchancfg3d[4][0] = 0xE000;
    sndgs.srcchancfg3d[4][1] = 0;
    sndgs.srcchancfg3d[4][2] = 0x2000;
    sndgs.srcchancfg3d[4][3] = 0xA000;
    sndgs.srcchancfg3d[4][4] = 0x6000;
    sndgs.srcchancfg3d[5][0] = 0xE000;
    sndgs.srcchancfg3d[5][1] = 0;
    sndgs.srcchancfg3d[5][2] = 0x2000;
    sndgs.srcchancfg3d[5][3] = 0xA000;
    sndgs.srcchancfg3d[5][4] = 0x6000;
    sndgs.srcchancfg3d[5][5] = 0;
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
    SNDI_fxrestore(0, 0, 0, -1, -1);
    if (sndgs.aemsrestore) {
        sndgs.aemsrestore();
    }
    if (sndgs.aemsstreamrestore) {
        sndgs.aemsstreamrestore();
    }
    if (sndgs.eventrestore) {
        sndgs.eventrestore();
    }
    if (sndgs.streamrestore) {
        sndgs.streamrestore();
    }
    if (sndgs.midirestore) {
        sndgs.midirestore();
    }
    SNDI_freespkrtable();
    SNDstopall();
    if (sndgs.bankremove) {
        sndgs.bankremove(-1);
    }
    SNDPLATFORM_restore();
    SNDSYS_entercritical();
    SNDMEMI_free(sndgs.chan);
    SNDMEMI_free(sndgs.banklist);
    SNDSYS_leavecritical();
    int result = SNDMEMI_restore();
    sndgs.installed = 0;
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
