#include "common.h"
#include "snd.h"
#include "string.h"

INCLUDE_ASM("_UnknownLib/func_003B5158", SNDSYSI_init__FPvii);
#ifdef SKIP_ASM
int SNDSYSI_init(void* heap, int size, int flags)
{
    int result;

    D_0044E180[0] = 0x53;
    if (D_0050A8E8.installed) {
        return 0;
    }
    memset(heap, 0, size);
    func_003B5BD0(heap, size);
    if (D_0050A8E8.Unknown17E == 0) {
        result = SNDSYS_getopts(&D_0050A8E8.sso);
        if (result < 0) {
            return result;
        }
        SNDSYS_setopts(&D_0050A8E8.sso);
    }
    func_003BC588(D_0050A8E8.sso.set.randomseed);
    func_003C3300();
    D_0050A8E8.installed = 1;
    SNDSYS_entercritical();
    D_0050A8E8.chan = (CHANPUB*)func_003B5C60(D_0050A8E8.Unknown17E * sizeof(CHANPUB));
    D_0050A8E8.banklist = (BANKLIST*)func_003B5C60(D_0050A8E8.sso.set.maxbanks * sizeof(BANKLIST));
    SNDSYS_leavecritical();
    D_0050A8E8.Unknown330 = 0;
    D_0050A8E8.Unknown175 = 127;
    D_0050A8E8.Unknown180 = 0;
    D_0050A8E8.numuserdataclients = 0;
    D_0050A8E8.numserverclients100hz = 0;
    D_0050A8E8.Unknown178 = 0;
    result = func_003C1B80();
    if (result < 0) {
        func_003C2268();
        func_003C3358();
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
    func_003BC0B0();
    return 0;
}
#endif
