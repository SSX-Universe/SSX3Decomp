#include "common.h"
#include "eekernel.h" // before snd.h, so its SemaParam and ThreadParam data are declared with the full types
#include "snd.h"
#include "sifdev.h"
#include "sifcmd.h"
#include "libgraph.h"
#include <string.h>

// The DTS encoder's scale factor index for LFE peaks under 4 (snd/ps2/dtsencoder reads it). It is the first
// variable of this unit's .data, which starts 8-aligned at 0x0044DD38: the arrays below are 8-aligned from there.
signed char snddtslfescale[4] = { 0, 2, 6, 9 };
// The IOP module path prefix.
char* snddrvmodulepath = "host0:";
int snddrvbound = 0;
// The reverb memory each mode takes.
int sndreverbmemsize[10] = { 16, 0x226C0, 0x21F40, 0x24840, 0x26FE0, 0x2ADE0, 0x2F6C0, 0x38040, 0x38040, 0x23C00 };
// The IOP command that turns the effect off.
char D_0044DD70[8] = "FX\n";
// Pairs of 16-bit gains, 256 angles.
short sndanglegains[512] = {
    0x5A82, 0x5A82, 0x5C13, 0x58EA, 0x5E5F, 0x5679, 0x609A, 0x53F9,
    0x62C4, 0x516B, 0x64DD, 0x4ECD, 0x6639, 0x4D08, 0x6834, 0x4A54,
    0x6A1D, 0x4793, 0x6BF4, 0x44C6, 0x6DB7, 0x41EC, 0x6F67, 0x3F07,
    0x707D, 0x3D13, 0x720C, 0x3A1C, 0x7387, 0x371A, 0x74EF, 0x340F,
    0x7641, 0x30FB, 0x7717, 0x2EE9, 0x7847, 0x2BC7, 0x7962, 0x289D,
    0x7A68, 0x256C, 0x7B58, 0x2234, 0x7C32, 0x1EF7, 0x7CB8, 0x1CCB,
    0x7D6E, 0x1984, 0x7E0E, 0x163A, 0x7E98, 0x12EB, 0x7F0B, 0x0F99,
    0x7F4C, 0x0D61, 0x7F9A, 0x0A0A, 0x7FD3, 0x06B2, 0x7FF4, 0x0359,
    0x7FFF, 0x0000, 0x7FFE, 0x011D, 0x7FFE, 0x011D, 0x7FF4, 0x0359,
    0x7FEC, 0x0477, 0x7FEC, 0x0477, 0x7FE0, 0x0595, 0x7FC2, 0x07D0,
    0x7FC2, 0x07D0, 0x7FB0, 0x08ED, 0x7F83, 0x0B27, 0x7F83, 0x0B27,
    0x7F69, 0x0C44, 0x7F4C, 0x0D61, 0x7F4C, 0x0D61, 0x7F0B, 0x0F99,
    0x7EE7, 0x10B5, 0x7EE7, 0x10B5, 0x7E98, 0x12EB, 0x7E98, 0x12EB,
    0x7E6C, 0x1406, 0x7E3E, 0x1520, 0x7E3E, 0x1520, 0x7DDB, 0x1753,
    0x7DA5, 0x186C, 0x7DA5, 0x186C, 0x7D33, 0x1A9C, 0x7CF7, 0x1BB4,
    0x7CF7, 0x1BB4, 0x7C76, 0x1DE1, 0x7C32, 0x1EF7, 0x7C32, 0x1EF7,
    0x7BEC, 0x200C, 0x7B58, 0x2234, 0x7B58, 0x2234, 0x7B0A, 0x2348,
    0x7A68, 0x256C, 0x7A68, 0x256C, 0x7A13, 0x267D, 0x79BC, 0x278D,
    0x79BC, 0x278D, 0x7906, 0x29AC, 0x78A8, 0x2ABA, 0x78A8, 0x2ABA,
    0x77E4, 0x2CD3, 0x777F, 0x2DDF, 0x777F, 0x2DDF, 0x7717, 0x2EE9,
    0x7641, 0x30FB, 0x7641, 0x30FB, 0x75D3, 0x3203, 0x75D3, 0x3203,
    0x74EF, 0x340F, 0x7479, 0x3514, 0x7479, 0x3514, 0x7387, 0x371A,
    0x730B, 0x381C, 0x730B, 0x381C, 0x728D, 0x391D, 0x7189, 0x3B1A,
    0x7189, 0x3B1A, 0x7104, 0x3C17, 0x6FF3, 0x3E0E, 0x6FF3, 0x3E0E,
    0x6F67, 0x3F07, 0x6ED9, 0x4000, 0x6ED9, 0x4000, 0x6DB7, 0x41EC,
    0x6D23, 0x42E1, 0x6D23, 0x42E1, 0x6BF4, 0x44C6, 0x6B59, 0x45B6,
    0x6ABC, 0x46A5, 0x6ABC, 0x46A5, 0x697C, 0x4880, 0x68D9, 0x496A,
    0x68D9, 0x496A, 0x678D, 0x4B3C, 0x66E4, 0x4C23, 0x66E4, 0x4C23,
    0x6639, 0x4D08, 0x64DD, 0x4ECD, 0x64DD, 0x4ECD, 0x642C, 0x4FAE,
    0x62C4, 0x516B, 0x62C4, 0x516B, 0x620D, 0x5246, 0x609A, 0x53F9,
    0x5FDD, 0x54D0, 0x5FDD, 0x54D0, 0x5F1F, 0x55A6, 0x5D9C, 0x574B,
    0x5D9C, 0x574B, 0x5CD9, 0x581C, 0x5B4B, 0x59B7, 0x5B4B, 0x59B7,
    0x5A82, 0x5A82, 0x59B7, 0x5B4B, 0x59B7, 0x5B4B, 0x581C, 0x5CD9,
    0x574B, 0x5D9C, 0x574B, 0x5D9C, 0x55A6, 0x5F1F, 0x54D0, 0x5FDD,
    0x53F9, 0x609A, 0x53F9, 0x609A, 0x5246, 0x620D, 0x516B, 0x62C4,
    0x516B, 0x62C4, 0x4FAE, 0x642C, 0x4ECD, 0x64DD, 0x4ECD, 0x64DD,
    0x4D08, 0x6639, 0x4C23, 0x66E4, 0x4C23, 0x66E4, 0x4B3C, 0x678D,
    0x496A, 0x68D9, 0x496A, 0x68D9, 0x4880, 0x697C, 0x46A5, 0x6ABC,
    0x45B6, 0x6B59, 0x45B6, 0x6B59, 0x44C6, 0x6BF4, 0x42E1, 0x6D23,
    0x42E1, 0x6D23, 0x41EC, 0x6DB7, 0x4000, 0x6ED9, 0x4000, 0x6ED9,
    0x3F07, 0x6F67, 0x3E0E, 0x6FF3, 0x3E0E, 0x6FF3, 0x3C17, 0x7104,
    0x3B1A, 0x7189, 0x3B1A, 0x7189, 0x391D, 0x728D, 0x381C, 0x730B,
    0x381C, 0x730B, 0x371A, 0x7387, 0x3514, 0x7479, 0x3514, 0x7479,
    0x340F, 0x74EF, 0x3203, 0x75D3, 0x3203, 0x75D3, 0x30FB, 0x7641,
    0x2EE9, 0x7717, 0x2EE9, 0x7717, 0x2DDF, 0x777F, 0x2DDF, 0x777F,
    0x2CD3, 0x77E4, 0x2ABA, 0x78A8, 0x2ABA, 0x78A8, 0x29AC, 0x7906,
    0x278D, 0x79BC, 0x278D, 0x79BC, 0x267D, 0x7A13, 0x256C, 0x7A68,
    0x256C, 0x7A68, 0x2348, 0x7B0A, 0x2234, 0x7B58, 0x2234, 0x7B58,
    0x200C, 0x7BEC, 0x1EF7, 0x7C32, 0x1EF7, 0x7C32, 0x1DE1, 0x7C76,
    0x1BB4, 0x7CF7, 0x1BB4, 0x7CF7, 0x1A9C, 0x7D33, 0x186C, 0x7DA5,
    0x186C, 0x7DA5, 0x1753, 0x7DDB, 0x1520, 0x7E3E, 0x1520, 0x7E3E,
    0x1406, 0x7E6C, 0x12EB, 0x7E98, 0x12EB, 0x7E98, 0x10B5, 0x7EE7,
    0x0F99, 0x7F0B, 0x0F99, 0x7F0B, 0x0D61, 0x7F4C, 0x0D61, 0x7F4C,
    0x0C44, 0x7F69, 0x0B27, 0x7F83, 0x0B27, 0x7F83, 0x08ED, 0x7FB0,
    0x07D0, 0x7FC2, 0x07D0, 0x7FC2, 0x0595, 0x7FE0, 0x0477, 0x7FEC,
    0x0477, 0x7FEC, 0x0359, 0x7FF4, 0x011D, 0x7FFE, 0x011D, 0x7FFE,
    0x0000, 0x7FFF, 0x0359, 0x7FF4, 0x06B2, 0x7FD3, 0x0A0A, 0x7F9A,
    0x0D61, 0x7F4C, 0x0F99, 0x7F0B, 0x12EB, 0x7E98, 0x163A, 0x7E0E,
    0x1984, 0x7D6E, 0x1CCB, 0x7CB8, 0x1EF7, 0x7C32, 0x2234, 0x7B58,
    0x256C, 0x7A68, 0x289D, 0x7962, 0x2BC7, 0x7847, 0x2EE9, 0x7717,
    0x330A, 0x7562, 0x3618, 0x7401, 0x381C, 0x730B, 0x3B1A, 0x7189,
    0x3E0E, 0x6FF3, 0x40F7, 0x6E49, 0x43D4, 0x6C8C, 0x46A5, 0x6ABC,
    0x4880, 0x697C, 0x4B3C, 0x678D, 0x4DEB, 0x658C, 0x508D, 0x6379,
    0x5321, 0x6154, 0x54D0, 0x5FDD, 0x574B, 0x5D9C, 0x59B7, 0x5B4B,
};
int snddrvlastdma = 0; // the last transfer

// The driver's .bss, in retail's order (0x0050AC80 to 0x005157B0).
struct ThreadParam snddrvthreadparam;
struct SemaParam snddrvsemaparam;
struct SNDDRVINITCMD snddrvinitcmd;
struct SemaParam snddrvmutexparam;
SNDPLATFORMSTATE SndDrvPs2;
int (*snddtsgetsizes)(int mode, int quality, int* stateSize, int* workSize);
int (*snddtsinit)(int mode, int quality, char* state);
int (*snddtsencode)(int* data, int output, char* work);
char snddrvsifcmdbuffer[0x80] __attribute__((aligned(64))); // 0x10 SIF command handler slots
char snddrvsifcmddata[0x10];
char snddrvthreadstate[0x210]; // where the sound thread saves VU0
char snddrvthreadstack[0x6000] __attribute__((aligned(16)));
int snddrvthread;
char snddrvcmdbuffer[0x2C00] __attribute__((aligned(64))); // the packet buffer
// The 0x30-byte request sent to the IOP (names unknown).
typedef struct {
    char Command;
    char Unknown01[0xF];
    int Unknown10;
    int Key;
    int Staging;
    int Size;
    unsigned short Length;
    unsigned short Priority;
    char Unknown24[0xC];
} tRequest;

tRequest snddrvrequest;


INCLUDE_ASM("snd/ps2/snddrv", SNDDRV_vu0setmacflags);
#ifdef SKIP_ASM
// Recreates saved VU0 MAC flags by performing one vector multiply that sets them (SNDDRV_setVu0MacFlags in
// DevvyDont's decomp; name kept func_). For each of four lanes (flags shifted left each time) it picks a pair of
// operands: 0 for the zero bit, 1 otherwise, or 1e-30 / 1e30 when the underflow / overflow bits (0x8800) are set,
// the second operand negated for the sign bit (0x80); vf1 and vf2 are preserved around the vmul.
void SNDDRV_vu0setmacflags(int flags)
{
    float lhs[4] __attribute__((aligned(16)));
    float rhs[4] __attribute__((aligned(16)));
    int i;
    for (i = 0; i < 4; i++) {
        float laneValue;
        if ((flags & 0x8800) == 0) {
            laneValue = 0.0f;
            if (!(flags & 8)) {
                laneValue = 1.0f;
            }
        } else {
            laneValue = 1.0000000031710769e-30f;
            if (!(flags & 8)) {
                laneValue = 1.0000000150474662e+30f;
            }
        }
        lhs[i] = laneValue;
        if (flags & 0x80) {
            laneValue = -laneValue;
        }
        rhs[i] = laneValue;
        flags <<= 1;
    }
    __asm__ __volatile__("qmfc2.ni   $8, $vf1\n"
                         "qmfc2.ni   $9, $vf2\n"
                         "lqc2       $vf1, %0\n"
                         "lqc2       $vf2, %1\n"
                         "vmul.xyzw  $vf1, $vf1, $vf2\n"
                         "qmtc2.ni   $8, $vf1\n"
                         "qmtc2.ni   $9, $vf2\n"
                         "vnop\n"
                         :
                         : "m"(lhs[0]), "m"(rhs[0])
                         : "$8", "$9");
}
#endif

INCLUDE_ASM("snd/ps2/snddrv", SNDDRV_vu0save);
#ifdef SKIP_ASM
// Saves the VU0 register file (vf1-vf31, the accumulator and the MAC flags) into a 0x208-byte buffer before the
// sound thread uses VU0 (SNDDRV_saveVu0 in DevvyDont's decomp; name kept func_). Hand-written in retail, so one
// inline asm block. Kept from retail: the flags are written back with ctc2 to $vi16 and stored a second time at 0x204.
void SNDDRV_vu0save(void* buf)
{
    __asm__ volatile(".set push
"
                     ".set noreorder
"
                     "daddu      $8, %0, $0
"
                     "cfc2.i     $9, $vi17
"
                     "sqc2       $vf1, 0x0($8)
"
                     "sqc2       $vf2, 0x10($8)
"
                     "sw         $9, 0x200($8)
"
                     "sqc2       $vf3, 0x20($8)
"
                     "sqc2       $vf4, 0x30($8)
"
                     "ctc2.ni    $9, $vi16
"
                     "sqc2       $vf5, 0x40($8)
"
                     "sqc2       $vf6, 0x50($8)
"
                     "sw         $9, 0x204($8)
"
                     "sqc2       $vf7, 0x60($8)
"
                     "sqc2       $vf8, 0x70($8)
"
                     "vmaddx.xyzw $vf1, $vf0, $vf0x
"
                     "sqc2       $vf9, 0x80($8)
"
                     "sqc2       $vf10, 0x90($8)
"
                     "sqc2       $vf11, 0xA0($8)
"
                     "sqc2       $vf12, 0xB0($8)
"
                     "sqc2       $vf13, 0xC0($8)
"
                     "sqc2       $vf14, 0xD0($8)
"
                     "sqc2       $vf15, 0xE0($8)
"
                     "sqc2       $vf16, 0xF0($8)
"
                     "sqc2       $vf17, 0x100($8)
"
                     "sqc2       $vf18, 0x110($8)
"
                     "sqc2       $vf19, 0x120($8)
"
                     "sqc2       $vf20, 0x130($8)
"
                     "sqc2       $vf21, 0x140($8)
"
                     "sqc2       $vf22, 0x150($8)
"
                     "sqc2       $vf23, 0x160($8)
"
                     "sqc2       $vf24, 0x170($8)
"
                     "sqc2       $vf25, 0x180($8)
"
                     "sqc2       $vf26, 0x190($8)
"
                     "sqc2       $vf27, 0x1A0($8)
"
                     "sqc2       $vf28, 0x1B0($8)
"
                     "sqc2       $vf29, 0x1C0($8)
"
                     "sqc2       $vf30, 0x1D0($8)
"
                     "sqc2       $vf31, 0x1E0($8)
"
                     "sqc2       $vf1, 0x1F0($8)
"
                     ".set pop
"
                     :
                     : "r"(buf)
                     : "$8", "$9", "memory");
}
#endif

INCLUDE_ASM("snd/ps2/snddrv", SNDDRV_vu0restore);
#ifdef SKIP_ASM
void SNDDRV_vu0setmacflags(int flags); // recreates the VU0 MAC flags

// Restores the VU0 register file that the matching save wrote at buf (SNDDRV_restoreVu0 in DevvyDont's decomp; name
// kept func_): the accumulator from 0x1F0, vf1..vf6, the MAC flags from 0x200 (SNDDRV_vu0setmacflags keeps vf1/vf2), then
// vf7..vf31 and the control register vi16 from 0x204. The same as the full restore without its vi22/vi18 part.
void SNDDRV_vu0restore(void* buf)
{
    __asm__ __volatile__(".set push
"
                         ".set noreorder
"
                         "daddu      $8, %0, $0
"
                         "lqc2       $vf1, 0x1F0($8)
"
                         "vaddax.xyzw ACC, $vf1, $vf0x
"
                         "lqc2       $vf1, 0x0($8)
"
                         "lqc2       $vf2, 0x10($8)
"
                         "lqc2       $vf3, 0x20($8)
"
                         "lqc2       $vf4, 0x30($8)
"
                         "lqc2       $vf5, 0x40($8)
"
                         "lqc2       $vf6, 0x50($8)
"
                         ".set pop
"
                         :
                         : "r"(buf)
                         : "$8", "$9", "memory");
    SNDDRV_vu0setmacflags(*(int*)((char*)buf + 0x200));
    __asm__ __volatile__(".set push
"
                         ".set noreorder
"
                         "daddu      $8, %0, $0
"
                         "lqc2       $vf7, 0x60($8)
"
                         "lqc2       $vf8, 0x70($8)
"
                         "lqc2       $vf9, 0x80($8)
"
                         "lqc2       $vf10, 0x90($8)
"
                         "lqc2       $vf11, 0xA0($8)
"
                         "lqc2       $vf12, 0xB0($8)
"
                         "lw         $9, 0x204($8)
"
                         "lqc2       $vf13, 0xC0($8)
"
                         "lqc2       $vf14, 0xD0($8)
"
                         "ctc2.ni    $9, $vi16
"
                         "lqc2       $vf15, 0xE0($8)
"
                         "lqc2       $vf16, 0xF0($8)
"
                         "lqc2       $vf17, 0x100($8)
"
                         "lqc2       $vf18, 0x110($8)
"
                         "lqc2       $vf19, 0x120($8)
"
                         "lqc2       $vf20, 0x130($8)
"
                         "lqc2       $vf21, 0x140($8)
"
                         "lqc2       $vf22, 0x150($8)
"
                         "lqc2       $vf23, 0x160($8)
"
                         "lqc2       $vf24, 0x170($8)
"
                         "lqc2       $vf25, 0x180($8)
"
                         "lqc2       $vf26, 0x190($8)
"
                         "lqc2       $vf27, 0x1A0($8)
"
                         "lqc2       $vf28, 0x1B0($8)
"
                         "lqc2       $vf29, 0x1C0($8)
"
                         "lqc2       $vf30, 0x1D0($8)
"
                         "lqc2       $vf31, 0x1E0($8)
"
                         ".set pop
"
                         :
                         : "r"(buf)
                         : "$8", "$9", "memory");
}
#endif

INCLUDE_ASM("snd/ps2/snddrv", SNDDRV_sprsave);
#ifdef SKIP_ASM

// Saves the DMA channel registers (0x1000D010, D080, D020, D410, D430, D480, D420) in the sound platform state
// and starts a transfer of its size / 16 units, waiting for it to finish.
void SNDDRV_sprsave(void)
{
    SndDrvPs2.Unknown1B1C = *(volatile int*)0x1000D010;
    SndDrvPs2.Unknown1B20 = *(volatile int*)0x1000D080;
    SndDrvPs2.Unknown1B24 = *(volatile int*)0x1000D020;
    SndDrvPs2.Unknown1B28 = *(volatile int*)0x1000D410;
    SndDrvPs2.Unknown1B2C = *(volatile int*)0x1000D430;
    SndDrvPs2.Unknown1B30 = *(volatile int*)0x1000D480;
    SndDrvPs2.Unknown1B34 = *(volatile int*)0x1000D420;
    SNDDRV_dmafromspr((int)sndgs.sso.set.fastramaddr, (int)SndDrvPs2.pscratchsave, SndDrvPs2.fastramsize >> 4, 0x10000);
}
#endif

INCLUDE_ASM("snd/ps2/snddrv", SNDDRV_sprrestore);
#ifdef SKIP_ASM
// Copies the saved area back and restores the DMA channel registers SNDDRV_sprsave saved (SNDDRV_restoreScratchpad in
// DevvyDont's decomp).
void SNDDRV_sprrestore(void)
{
    SNDDRV_dmatospr((int)SndDrvPs2.pscratchsave, (int)sndgs.sso.set.fastramaddr, SndDrvPs2.fastramsize >> 4, 0x10000);
    *(volatile int*)0x1000D010 = SndDrvPs2.Unknown1B1C;
    *(volatile int*)0x1000D080 = SndDrvPs2.Unknown1B20;
    *(volatile int*)0x1000D020 = SndDrvPs2.Unknown1B24;
    *(volatile int*)0x1000D410 = SndDrvPs2.Unknown1B28;
    *(volatile int*)0x1000D430 = SndDrvPs2.Unknown1B2C;
    *(volatile int*)0x1000D480 = SndDrvPs2.Unknown1B30;
    *(volatile int*)0x1000D420 = SndDrvPs2.Unknown1B34;
}
#endif

INCLUDE_ASM("snd/ps2/snddrv", SNDDRV_iopcall);
#ifdef SKIP_ASM
// Calls an snddrv RPC function with size bytes of data, once the last call is done (mode 1, no wait, for function 2).
void SNDDRV_iopcall(int number, void* source, int size)
{
    int mode = number == 2;
    volatile int i;
    if (size) {
        SNDI_memcpy(SndDrvPs2.Unknown000, source, size);
    }
    while (sceSifCheckStatRpc(&SndDrvPs2.sifclient)) {
        for (i = 0; i < 10000; i++) {
        }
    }
    sceSifCallRpc(&SndDrvPs2.sifclient, number, mode, SndDrvPs2.Unknown000, size, 0, 0, 0, 0);
}
#endif

INCLUDE_ASM("snd/ps2/snddrv", SNDDRV_freegroupvoice);
#ifdef SKIP_ASM
// Frees a software mixer voice, given by its mixer index (the mixer's voice-done callback).
void SNDDRV_freegroupvoice(void* voice)
{
    int index = (int)voice;

    index += sndgs.sso.set.voicesspu;
    index += sndgs.sso.set.voicesiopcpu;
    SNDVOICEI_free(index);
}
#endif

INCLUDE_ASM("snd/ps2/snddrv", SNDPLATFORM_getvoicerange__FiPiT1);
#ifdef SKIP_ASM

// Gives the first voice and the end of the voice range for a rendermode bit: 8, 0x100 or 4.
void SNDPLATFORM_getvoicerange(int playloc, int* minvoicerange, int* maxvoicerange)
{
    if (playloc & 0x8) {
        *minvoicerange = 0;
        *maxvoicerange = sndgs.sso.set.voicesspu;
    } else if (playloc & 0x100) {
        *minvoicerange = sndgs.sso.set.voicesspu;
        *maxvoicerange = sndgs.sso.set.voicesspu + sndgs.sso.set.voicesiopcpu;
    } else if (playloc & 0x4) {
        *minvoicerange = sndgs.sso.set.voicesspu + sndgs.sso.set.voicesiopcpu;
        *maxvoicerange = sndgs.voicestotal;
    }
}
#endif


INCLUDE_ASM("snd/ps2/snddrv", SNDPLATFORM_outputcaps__Fv);
#ifdef SKIP_ASM
// Fills in the output capabilities and the default set-up values (48 SPU voices, 3 render modes, a 48 kHz output).
// Returns 0.
int SNDPLATFORM_outputcaps()
{
    SNDSYSCAP* cap = reinterpret_cast<SNDSYSCAP*>(sndgs.sso.cap);
    cap->Unknown0C = 0;
    cap->outputratemin = 24000;
    cap->voicesmaincpumax = 0x20;
    cap->outputratemax = 48000;
    cap->voicesiopcpumax = 0x10;
    cap->outputchannelsmax = 5;
    cap->outputchannelsmin = 1;
    sndgs.sso.set.outputspdifmode = 1;
    cap->voicesspumax = 0x30;
    cap->rendermode[0] = 40;
    cap->numrendermodes = 6;
    sndgs.sso.set.useeax = 0;
    sndgs.sso.set.voicesmaincpu = 8;
    cap->rendermode[3] = 72;
    cap->rendermode[1] = 36;
    cap->rendermode[4] = 68;
    cap->rendermode[2] = 288;
    sndgs.sso.set.voicesiopcpu = 8;
    sndgs.sso.set.rendermode[0] = 40;
    sndgs.sso.set.rendermode[1] = 36;
    sndgs.sso.set.outputrate = 48000;
    cap->rendermode[5] = 320;
    sndgs.sso.set.numrendermodes = 3;
    sndgs.sso.set.rendermode[2] = 288;
    sndgs.sso.set.voicesspu = 0x30;
    sndgs.sso.set.maxstreams = 8;
    sndgs.sso.set.outputrateiopcpu = 48000;
    sndgs.sso.set.outputchannels = 2;
    sndgs.sso.set.routemaincpufxtoiopcpu = 0;
    sndgs.sso.set.resamplequality = 25;
    sndgs.sso.set.loadiopmodules = 1;
    sndgs.sso.set.iopmodulepath = snddrvmodulepath;
    sndgs.sso.set.iopcpuresamplequality = 25;
    sndgs.sso.set.virtualspkrcfg3d[0][0] = 0;
    sndgs.sso.set.virtualspkrcfg3d[1][0] = 0x4000;
    sndgs.sso.set.virtualspkrcfg3d[1][1] = 0xC000;
    sndgs.sso.set.virtualspkrcfg3d[2][0] = 10922;
    sndgs.sso.set.virtualspkrcfg3d[2][1] = 0x8000;
    sndgs.sso.set.virtualspkrcfg3d[2][2] = 54613;
    sndgs.sso.set.virtualspkrcfg3d[3][0] = 0x2000;
    sndgs.sso.set.virtualspkrcfg3d[3][1] = 0x6000;
    sndgs.sso.set.virtualspkrcfg3d[3][2] = 40960;
    sndgs.sso.set.virtualspkrcfg3d[3][3] = 0xE000;
    sndgs.sso.set.virtualspkrcfg3d[4][0] = 0;
    sndgs.sso.set.virtualspkrcfg3d[4][1] = 0x2000;
    sndgs.sso.set.virtualspkrcfg3d[4][2] = 0x6000;
    sndgs.sso.set.virtualspkrcfg3d[4][3] = 40960;
    sndgs.sso.set.virtualspkrcfg3d[4][4] = 0xE000;
    return 0;
}
#endif


INCLUDE_ASM("snd/ps2/snddrv", SNDPLATFORM_outputset__Fv);
#ifdef SKIP_ASM
// Applies the output settings in sndgs.sso.set: clamps them to what the hardware can do, then (when the sound
// system is installed) moves the channels to the new channel count, or (before that) keeps them as they are.
// Returns 0.
int SNDPLATFORM_outputset()
{
    SNDSYSSET set = sndgs.sso.set;
    if (sndgs.installed) {
        sndgs.sso.set = sndgs.prevset;
        if (sndgs.prevset.outputspdifmode != set.outputspdifmode) {
            return 0;
        }
    }
    if (set.outputrate <= 24000) {
        set.outputrate = 24000;
    } else if (set.outputrate <= 36000) {
        set.outputrate = 36000;
    } else {
        set.outputrate = 48000;
    }
    if (set.outputrateiopcpu <= 24000) {
        set.outputrateiopcpu = 24000;
    } else if (set.outputrateiopcpu <= 36000) {
        set.outputrateiopcpu = 36000;
    } else {
        set.outputrateiopcpu = 48000;
    }
    if (set.outputspdifmode & 2) {
        set.voicesspu = 0x18;
        if (set.outputchannels < 4) {
            set.outputchannels = 4;
        }
    }
    if (set.outputspdifmode & 1) {
        if (set.outputchannels >= 3) {
            set.outputchannels = 2;
        }
        set.outputlfe = 0;
    }
    if (set.dtsquality > 100) {
        set.dtsquality = 100;
    }
    SNDSYSCAP* cap = reinterpret_cast<SNDSYSCAP*>(sndgs.sso.cap);
    if (set.outputchannels < cap->outputchannelsmin) {
        set.outputchannels = cap->outputchannelsmin;
    } else if (cap->outputchannelsmax < set.outputchannels) {
        set.outputchannels = cap->outputchannelsmax;
    }
    if (set.outputchannels == 5) {
        set.outputlfe = 1;
    } else {
        set.outputlfe = 0;
    }
    SNDGLOBALSTATE* state = &sndgs;
    cap = reinterpret_cast<SNDSYSCAP*>(state->sso.cap);
    if (cap->voicesmaincpumax < set.voicesmaincpu) {
        set.voicesmaincpu = cap->voicesmaincpumax;
    }
    if (set.voicesiopcpu > cap->voicesiopcpumax) {
        set.voicesiopcpu = cap->voicesiopcpumax;
    }
    if (cap->voicesspumax < set.voicesspu) {
        set.voicesspu = cap->voicesspumax;
    }
    if (set.maxstreams > 0x20) {
        set.maxstreams = 0x20;
    }
    MIX_setresamplequality(set.resamplequality);
    if (state->sso.set.fastramaddr && (reinterpret_cast<unsigned int>(set.fastramaddr) & 0xF)) {
        set.fastramaddr = reinterpret_cast<void*>(((reinterpret_cast<unsigned int>(set.fastramaddr) + 0xF) >> 4) << 4);
        set.fastramsize -= 0x10;
    }
    if (sndgs.installed) {
        sndgs.sso.set.resamplequality = set.resamplequality;
        sndgs.sso.set.iopcpuresamplequality = set.iopcpuresamplequality;
        SndDrvPs2.pvoicetable->Unknown013 = set.iopcpuresamplequality;
        if (sndgs.prevset.outputchannels != set.outputchannels) {
            sndgs.sso.set.outputchannels = set.outputchannels;
            for (int i = 0; i < sndgs.voicestotal; i++) {
                CHANPUB* channel = reinterpret_cast<CHANPUB*>(i * 0x8C + reinterpret_cast<int>(sndgs.chan));
                if (channel->status == 1 && channel->masterchan < 0) {
                    SNDPLATFORM_set3dpos(i);
                }
            }
        }
    } else {
        sndgs.voicestotal = set.voicesmaincpu + set.voicesiopcpu + set.voicesspu;
        sndgs.sso.set = set;
    }
    return 0;
}
#endif

INCLUDE_ASM("snd/ps2/snddrv", SNDDRV_freeendedvoices);
#ifdef SKIP_ASM
// Frees the driver voices whose sound has ended on the IOP (SNDDRV_getEndedVoices in the DevvyDont decomp).
void SNDDRV_freeendedvoices(void)
{
    int i;
    int j;
    int groupVoice;

    for (i = 0; i < sndgs.sso.set.voicesspu; i++) {
        if (SndDrvPs2.pvoicetable->Unknown020[i].Unknown0 != 0 && sndgs.chan[i].masterchan == -1) {
            if (SndDrvPs2.Unknown83C[i].Unknown0 != SndDrvPs2.pvoicetable->Unknown020[i].Unknown0) {
                SndDrvPs2.Unknown83C[i].Unknown4 = SndDrvPs2.pvoicetable->Unknown020[i].Unknown0 & 0x7FFFFF;
            }
            if (SndDrvPs2.Unknown83C[i].Unknown4 == 0) {
                for (j = 0; j < sndgs.chan[i].numchan; j++) {
                    groupVoice = sndgs.chan[i].voices[j];
                    SndDrvPs2.pvoicetable->Unknown020[groupVoice].Unknown0 = 0;
                    SNDVOICEI_free(groupVoice);
                    if (sndgs.sso.set.outputspdifmode == 2) {
                        SndDrvPs2.pvoicetable->Unknown020[groupVoice + 0x18].Unknown0 = 0;
                    }
                }
            }
        }
    }
    for (i = 0; i < sndgs.sso.set.voicesiopcpu; i++) {
        if (SndDrvPs2.pvoicetable->Unknown1A0[i].Unknown0 != 0 &&
            sndgs.chan[i + sndgs.sso.set.voicesspu].masterchan == -1) {
            if (SndDrvPs2.Unknown9BC[i].Unknown0 != SndDrvPs2.pvoicetable->Unknown1A0[i].Unknown0) {
                SndDrvPs2.Unknown9BC[i].Unknown4 = 0;
            }
            if (SndDrvPs2.Unknown9BC[i].Unknown4 == -1) {
                for (j = 0; j < sndgs.chan[i + sndgs.sso.set.voicesspu].numchan; j++) {
                    groupVoice = sndgs.chan[i + sndgs.sso.set.voicesspu].voices[j];
                    SndDrvPs2.pvoicetable->Unknown1A0[groupVoice - sndgs.sso.set.voicesspu].Unknown0 = 0;
                    SNDVOICEI_free(groupVoice);
                }
            }
        }
    }
}
#endif

INCLUDE_ASM("snd/ps2/snddrv", SNDDRV_sifcmdhandler);
#ifdef SKIP_ASM
// A SIF command from snddrv (names unknown).
struct SNDDRVSIFCMD {
    /* 0x00 */ char Unknown00[0xC];
    /* 0x0C */ int Unknown0C; // the value
    /* 0x10 */ int Unknown10; // what it is: 0 a reply word, 2 a finished transfer's id
};

// The SIF command handler: a finished transfer frees its queue slot; a reply word is kept and wakes the sound thread.
void SNDDRV_sifcmdhandler(void* packet, void* data)
{
    SNDDRVSIFCMD* message = (SNDDRVSIFCMD*)packet;

    switch (message->Unknown10) {
    case 2:
        SNDDRV_transferdone(message->Unknown0C);
        break;
    case 0:
        SndDrvPs2.Unknown1B04 = message->Unknown0C;
        iSignalSema(SndDrvPs2.threadsema);
        break;
    case 3:
        break;
    }
}
#endif

INCLUDE_ASM("snd/ps2/snddrv", SNDDRV_strcat);
#ifdef SKIP_ASM
// strcat without a return value.
void SNDDRV_strcat(char* dest, const char* src)
{
    while (*dest) {
        dest++;
    }
    while (*src) {
        *dest++ = *src++;
    }
    *dest = 0;
}
#endif

INCLUDE_ASM("snd/ps2/snddrv", SNDDRV_initpacketbuffer);
#ifdef SKIP_ASM

// Lays out the buffer of tagged blocks the sound thread sends the IOP each frame. The rate is not used: the frame
// length comes from sso.set.outputrate.
void SNDDRV_initpacketbuffer(int rate)
{
    int samples;
    int length;
    int* size;
    unsigned short* pcmSize;
    int channels;
    int i;

    SndDrvPs2.ppacketbuf = (char*)((int)snddrvcmdbuffer | 0x20000000);
    memset(SndDrvPs2.ppacketbuf, 0, 0x2C00);
    length = samples = (sndgs.sso.set.outputrate << 9) / 48000;
    SndDrvPs2.packetbufused = 0;
    *(int*)(SndDrvPs2.ppacketbuf + SndDrvPs2.packetbufused) = 0;
    SndDrvPs2.packetbufused += 4;
    SndDrvPs2.ppackethdr = (int*)(SndDrvPs2.ppacketbuf + SndDrvPs2.packetbufused);
    SndDrvPs2.packetbufused += 0xC;
    *(int*)(SndDrvPs2.ppacketbuf + SndDrvPs2.packetbufused) = 3;
    SndDrvPs2.packetbufused += 4;
    size = (int*)(SndDrvPs2.ppacketbuf + SndDrvPs2.packetbufused);
    SndDrvPs2.packetbufused += 4;
    SndDrvPs2.pvoicetable = (SNDVOICETABLE*)(SndDrvPs2.ppacketbuf + SndDrvPs2.packetbufused);
    *size = 0x2A0;
    SndDrvPs2.packetbufused += 0x2A0;
    while (SndDrvPs2.packetbufused & 0xF) {
        SndDrvPs2.packetbufused++;
        (*size)++;
    }
    if (sndgs.sso.set.routemaincpufxtoiopcpu) {
        *(int*)(SndDrvPs2.ppacketbuf + SndDrvPs2.packetbufused) = 2;
        SndDrvPs2.packetbufused += 0x10;
        MIX_setfxdest((int)(SndDrvPs2.ppacketbuf + SndDrvPs2.packetbufused));
        SndDrvPs2.packetbufused += samples * 4;
    }
    *(int*)(SndDrvPs2.ppacketbuf + SndDrvPs2.packetbufused) = 1;
    SndDrvPs2.packetbufused += 4;
    pcmSize = (unsigned short*)(SndDrvPs2.ppacketbuf + SndDrvPs2.packetbufused);
    SndDrvPs2.packetbufused += 0xC;
    channels = sndgs.sso.set.outputchannels + sndgs.sso.set.outputlfe;
    for (i = 0; i < channels; i++) {
        SndDrvPs2.pmixout[i] = SndDrvPs2.ppacketbuf + (SndDrvPs2.packetbufused + i * length * 2);
    }
    *pcmSize = length * ((sndgs.sso.set.outputchannels + sndgs.sso.set.outputlfe) << 1);
    if (sndgs.sso.set.outputchannels == 1) {
        SndDrvPs2.pmixout[1] = SndDrvPs2.ppacketbuf + (SndDrvPs2.packetbufused + samples * 2);
        *pcmSize += samples * 2;
    }
    SndDrvPs2.packetbufused += *pcmSize;
    if (sndgs.sso.set.outputspdifmode & 2) {
        *(int*)(SndDrvPs2.ppacketbuf + SndDrvPs2.packetbufused) = 4;
        SndDrvPs2.packetbufused += 4;
        // The DTS block is a 0xC-byte header and 0x800 bytes of output.
        unsigned short dtsBlock = SndDrvPs2.packetbufused;
        SndDrvPs2.packetbufused += 0xC;
        SndDrvPs2.pdtsout = SndDrvPs2.ppacketbuf + SndDrvPs2.packetbufused;
        SndDrvPs2.packetbufused = dtsBlock + 0x80C;
    }
    *(int*)(SndDrvPs2.ppacketbuf + SndDrvPs2.packetbufused) = 5;
    SndDrvPs2.packetbufused += 4;
    SndDrvPs2.Unknown0CB8 = (int*)(SndDrvPs2.ppacketbuf + SndDrvPs2.packetbufused);
    SndDrvPs2.packetbufused += 0xC;
    *(int*)(SndDrvPs2.ppacketbuf + SndDrvPs2.packetbufused) = 6;
    SndDrvPs2.packetbufused += 0x10;
    SndDrvPs2.ppackethdr[1] = SndDrvPs2.packetbufused;
    SndDrvPs2.ppacketbufcached = snddrvcmdbuffer;
    SndDrvPs2.Unknown1B0C = 0;
    SndDrvPs2.packetbufsize = SndDrvPs2.packetbufused;
}
#endif

INCLUDE_ASM("snd/ps2/snddrv", SNDDRV_enableinterrupts);
#ifdef SKIP_ASM
// The VBlank handler: counts one more call and switches interrupts back on (sync before ei, as the PS2 requires).
int SNDDRV_enableinterrupts(int cause)
{
    sndgs.variabletimertick++;
    __asm__ volatile("sync");
    __asm__ volatile("ei");
    return 0;
}
#endif

INCLUDE_ASM("snd/ps2/snddrv", SNDDRV_thread);
#ifdef SKIP_ASM

// The sound thread: mixes, encodes and sends one buffer to the IOP every time its semaphore is signalled
// (SNDDRV_thread in DevvyDont's decomp). Never returns.
void SNDDRV_thread(void* arg)
{
    unsigned int status;

    for (;;) {
        WaitSema(SndDrvPs2.threadsema);
        if (SndDrvPs2.initialized == 0) {
            continue;
        }
        gMutexLockFn();
        if (sndgs.profileenter != 0) {
            sndgs.profileenter();
        }
        SNDSYSI_timerservice(94);
        if (SndDrvPs2.vblankhandler < 0) {
            sndgs.variabletimertick++;
        }
        SNDSYSI_variabletimerservice();
        SNDI_memcpy(SndDrvPs2.Unknown800, SndDrvPs2.UnknownA40, 0x240);
        SNDDRV_freeendedvoices();
        SNDDRV_vu0save(snddrvthreadstate);
        if (SndDrvPs2.fastramsize != 0) {
            SNDDRV_sprsave();
        }
        MIX_audio((void**)SndDrvPs2.pmixout, SndDrvPs2.framesamples);
        if (sndgs.sso.set.outputspdifmode & 2) {
            snddtsencode((int*)&SndDrvPs2.Unknown1ADC, (int)SndDrvPs2.pdtsout, SndDrvPs2.pdtswork);
        } else if (sndgs.sso.set.outputchannels == 1) {
            SNDI_memcpy(SndDrvPs2.pmixout[1], SndDrvPs2.pmixout[0], SndDrvPs2.framesamples << 1);
        }
        if (SndDrvPs2.fastramsize != 0) {
            SNDDRV_sprrestore();
        }
        SNDDRV_vu0restore(snddrvthreadstate);
        SNDPKTPLAYI_flushcallbackdata();
        *SndDrvPs2.ppackethdr = sndgs.servertick;
        *SndDrvPs2.Unknown0CB8 = sndgs.servertick;
        FlushCache(0);
        do {
            __asm__ volatile("di");
            __asm__ volatile("sync.p");
            __asm__ volatile("mfc0 %0, $12" : "=r"(status));
        } while (status & 0x10000);
        // the packet buffer's transfer to the IOP: ppacketbufcached, Unknown1B04, packetbufsize and Unknown1B0C are a
        // sceSifDmaData
        sceSifSetDma(reinterpret_cast<sceSifDmaData*>(&SndDrvPs2.ppacketbufcached), 1);
        __asm__ volatile("ei");
        if (sndgs.profileleave != 0) {
            sndgs.profileleave();
        }
        gMutexUnlockFn();
    }
}
#endif

// IOP module names: the file under sso.set.iopmodulepath, then the development host path.
extern char D_00495830[]; // "libsd.irx"
extern char D_00495840[]; // "host0:/usr/local/sce/iop/modules/libsd.irx"
extern char D_00495870[]; // "snddrv.irx"
extern char D_00495880[]; // "host0:snddrv.irx"
extern char D_004A30F0[]; // the gp value

INCLUDE_ASM("snd/ps2/snddrv", SNDPLATFORM_init__Fv);
#ifdef SKIP_ASM
// Starts the PS2 sound platform: the per-bank table, the frame length, the DTS encoder (sso.set.outputspdifmode bit
// 2), the IOP modules and RPC, the sound thread, the software mixer, the timer, then the snddrv init command.
int SNDPLATFORM_init()
{
    char path[0x80];
    struct MIXCONFIG mix;
    int rate;
    int stateSize;
    int workSize;
    int size;
    unsigned int base;
    unsigned int i;
    int status;

    SndDrvPs2.fastramsize = 0;
    SNDSYS_entercritical();
    SndDrvPs2.psegments = static_cast<SNDDRVSEGMENT*>(SNDMEMI_allocz(sndgs.sso.set.maxbanks * 4));
    rate = sndgs.sso.set.outputrate;
    if (rate == 24000) {
        SndDrvPs2.framesamples = 0x100;
    } else if (rate == 36000) {
        SndDrvPs2.framesamples = 0x180;
    } else {
        SndDrvPs2.framesamples = 0x200;
    }
    SNDDRV_initpacketbuffer(rate);
    SndDrvPs2.pvoicetable->Unknown008 = 0xFFFFFFFFFFFFUL;
    if (sndgs.sso.set.outputspdifmode & 2) {
        if (sndgs.sso.set.outputchannels == 5) {
            snddtsgetsizes(2, sndgs.sso.set.dtsquality, &stateSize, &workSize);
        } else {
            snddtsgetsizes(1, sndgs.sso.set.dtsquality, &stateSize, &workSize);
        }
        if (sndgs.sso.set.fastramaddr != 0 && workSize < sndgs.sso.set.fastramsize) {
            SndDrvPs2.pdtsstate = static_cast<char*>(SNDMEMI_allocz(stateSize));
            SndDrvPs2.pdtswork = static_cast<char*>(sndgs.sso.set.fastramaddr);
            SndDrvPs2.fastramsize = workSize;
        } else {
            SndDrvPs2.pdtsstate = static_cast<char*>(SNDMEMI_allocz(stateSize + workSize));
            SndDrvPs2.pdtswork = SndDrvPs2.pdtsstate + stateSize;
        }
        if (sndgs.sso.set.outputchannels == 5) {
            snddtsinit(2, sndgs.sso.set.dtsquality, SndDrvPs2.pdtsstate);
        } else {
            snddtsinit(1, sndgs.sso.set.dtsquality, SndDrvPs2.pdtsstate);
        }
        size = ((sndgs.sso.set.outputchannels + sndgs.sso.set.outputlfe) << 10) + 0x40;
        SndDrvPs2.Unknown1AD4 = static_cast<char*>(SNDMEMI_allocz(size));
        memset(SndDrvPs2.Unknown1AD4, 0, size);
        base = ((reinterpret_cast<unsigned int>(SndDrvPs2.Unknown1AD4) + 0x3F) >> 6) << 6;
        SndDrvPs2.Unknown1AD8 = base;
        if (sndgs.sso.set.outputchannels == 4) {
            SndDrvPs2.Unknown1AE0 = base;
            SndDrvPs2.Unknown1ADC = base + 0xC00;
            SndDrvPs2.Unknown1AE4 = base + 0x800;
            SndDrvPs2.Unknown1AE8 = base + 0x400;
        } else {
            SndDrvPs2.Unknown1ADC = base;
            SndDrvPs2.Unknown1AE0 = base + 0x1000;
            SndDrvPs2.Unknown1AE4 = base + 0x400;
            SndDrvPs2.Unknown1AE8 = base + 0xC00;
            SndDrvPs2.Unknown1AEC = base + 0x800;
            SndDrvPs2.Unknown1AF0 = base + 0x1400;
        }
    }
    SNDDRV_setfxpair(0, 8);
    SndDrvPs2.pvoicetable->Unknown013 = sndgs.sso.set.iopcpuresamplequality;
    SndDrvPs2.memlimitlow = 321;
    SndDrvPs2.memlimithigh = 0x8000;
    SNDSYS_leavecritical();
    snddrvsemaparam.maxCount = 1;
    snddrvsemaparam.initCount = 0;
    SndDrvPs2.threadsema = CreateSema(&snddrvsemaparam);
    if (snddrvbound == 0) {
        func_00426408(0);
        sceSifInitIopHeap();
    }
    if (sndgs.sso.set.loadiopmodules != 0 && snddrvbound == 0) {
        path[0] = 0;
        SNDDRV_strcat(path, sndgs.sso.set.iopmodulepath);
        SNDDRV_strcat(path, D_00495830);
        if (sceSifLoadModule(path, 0, 0) < 0 && sceSifLoadModule(D_00495840, 0, 0) < 0) {
            return -1;
        }
        path[0] = 0;
        SNDDRV_strcat(path, sndgs.sso.set.iopmodulepath);
        SNDDRV_strcat(path, D_00495870);
        if (sceSifLoadModule(path, 0, 0) < 0 && sceSifLoadModule(D_00495880, 0, 0) < 0) {
            return -1;
        }
    }
    for (i = 0; i < 1; i++) {
        SndDrvPs2.Unknown0E8C[i].Unknown0 = sceSifAllocIopHeap(0x1000);
        SndDrvPs2.Unknown0E8C[i].Unknown8 = 0;
    }
    snddrvthreadparam.entry = SNDDRV_thread;
    snddrvthreadparam.stack = snddrvthreadstack;
    snddrvthreadparam.stackSize = 0x6000;
    snddrvthreadparam.initPriority = 6;
    snddrvthreadparam.gpReg = D_004A30F0;
    snddrvthreadparam.option = 0;
    snddrvthread = CreateThread(&snddrvthreadparam);
    StartThread(snddrvthread, 0);
    ChangeThreadPriority(GetThreadId(), 100);
    SNDDRV_initfx(8);
    SNDDRV_initfx(4);
    for (i = 0; i < sndgs.sso.set.numrendermodes; i++) {
        if (sndgs.sso.set.rendermode[i] & 4) {
            mix.outputchannels = sndgs.sso.set.outputchannels + sndgs.sso.set.outputlfe;
            mix.inputchannels = sndgs.sso.set.voicesmaincpu;
            mix.outputrate = sndgs.sso.set.outputrate;
            mix.chanovercallback = SNDDRV_freegroupvoice;
            mix.outputinterleaved = 0;
            MIX_create(&mix);
            break;
        }
    }
    if (sndgs.sso.set.fastramaddr != 0 && sndgs.sso.set.fastramsize - D_00515D24 > SndDrvPs2.fastramsize) {
        SndDrvPs2.fastramsize = sndgs.sso.set.fastramsize - D_00515D24;
    }
    if (SndDrvPs2.fastramsize != 0) {
        SNDSYS_entercritical();
        SndDrvPs2.pscratchsave = SNDMEMI_allocz(SndDrvPs2.fastramsize + 0x10);
        SNDSYS_leavecritical();
    }
    if (snddrvbound == 0) {
        // Interrupts off (di only takes once the status register says so).
        do {
            asm volatile("di\n"
                         "sync.p\n"
                         "mfc0 %0, $12"
                         : "=r"(status));
        } while (status & 0x10000);
        sceSifSetCmdBuffer(snddrvsifcmdbuffer, 0x10);
        sceSifAddCmdHandler(1, SNDDRV_sifcmdhandler, snddrvsifcmddata);
        asm volatile("ei");
        do {
            if (func_00426B48(&SndDrvPs2.sifclient, 0x534E44, 0) < 0) {
                return -1;
            }
        } while (SndDrvPs2.sifclient.serve == 0);
    }
    if (sndgs.sso.set.updateperiod == -1.0f) {
        sndgs.variabletimerincr = (sceGsGetGParam()->sceGsOutMode == SCE_GS_NTSC) ? 16.683349609375f : 20.0f;
        DisableIntc(INTC_VBLANK_S);
        SndDrvPs2.vblankhandler = AddIntcHandler(INTC_VBLANK_S, SNDDRV_enableinterrupts, 0);
        EnableIntc(INTC_VBLANK_S);
    } else {
        sndgs.variabletimerincr = 10.666667f;
        SndDrvPs2.vblankhandler = -1;
    }
    snddrvinitcmd.version = 0x80303;
    snddrvinitcmd.iopdata = SndDrvPs2.UnknownA40;
    snddrvinitcmd.Unknown08 = SndDrvPs2.Unknown1AD8;
    snddrvinitcmd.outputchannels = sndgs.sso.set.outputchannels;
    snddrvinitcmd.outputlfe = sndgs.sso.set.outputlfe;
    snddrvinitcmd.voicesiopcpu = sndgs.sso.set.voicesiopcpu;
    snddrvinitcmd.outputrate = sndgs.sso.set.outputrate;
    snddrvinitcmd.outputrateiopcpu = sndgs.sso.set.outputrateiopcpu;
    if (sndgs.sso.set.outputchannels >= 4) {
        snddrvinitcmd.routespufxtoiopcpu = sndgs.sso.set.routespufxtoiopcpu;
    } else {
        snddrvinitcmd.routespufxtoiopcpu = 0;
    }
    SNDDRV_iopcall(0, &snddrvinitcmd, 20);
    SndDrvPs2.initialized = snddrvbound = 1;
    SNDI_defaultspeakers();
    return 0;
}
#endif

INCLUDE_ASM("snd/ps2/snddrv", SNDPLATFORM_restore__Fv);
#ifdef SKIP_ASM
// Shuts the PS2 sound platform down: leaves the critical section, lets the server run 10 more ticks, removes the
// VBlank handler, stops snddrv and the sound thread, then frees what SNDPLATFORM_init allocated. Returns 0.
int SNDPLATFORM_restore()
{
    struct ThreadParam status;
    unsigned int end;
    int i;

    while ((unsigned char)sndgs.incritical) {
        SNDSYS_leavecritical();
    }
    end = sndgs.audiotick + 10;
    while (sndgs.audiotick < end) {
        SNDSYS_service();
    }
    if (SndDrvPs2.vblankhandler >= 0) {
        DisableIntc(2);
        if (RemoveIntcHandler(2, SndDrvPs2.vblankhandler) > 0) {
            EnableIntc(2);
        }
    }
    SNDDRV_iopcall(1, 0, 0);
    ReferThreadStatus(snddrvthread, &status);
    if (status.status == 0x10) {
        DeleteThread(snddrvthread);
    } else {
        TerminateThread(snddrvthread);
        DeleteThread(snddrvthread);
    }
    DeleteSema(SndDrvPs2.threadsema);
    for (i = 0; i < 1; i++) {
        sceSifFreeIopHeap(SndDrvPs2.Unknown0E8C[i].Unknown0);
    }
    MIX_setfxdest(0);
    SndDrvPs2.initialized = 0;
    SNDSYS_entercritical();
    if (SndDrvPs2.Unknown1AD4) {
        SNDMEMI_free(SndDrvPs2.Unknown1AD4);
        SndDrvPs2.Unknown1AD4 = 0;
        SndDrvPs2.Unknown1AD8 = 0;
    }
    if (SndDrvPs2.pdtsstate) {
        SNDMEMI_free(SndDrvPs2.pdtsstate);
        SndDrvPs2.pdtsstate = 0;
    }
    if (SndDrvPs2.pscratchsave) {
        SNDMEMI_free(SndDrvPs2.pscratchsave);
        SndDrvPs2.pscratchsave = 0;
    }
    MIX_destroy();
    SNDMEMI_free(SndDrvPs2.psegments);
    SNDSYS_leavecritical();
    return 0;
}
#endif

INCLUDE_ASM("snd/ps2/snddrv", iSNDserve__Fv);
#ifdef SKIP_ASM
void iSNDserve() {}
#endif

INCLUDE_ASM("snd/ps2/snddrv", SNDPLATFORM_stop__Fi);
#ifdef SKIP_ASM
int SNDPLATFORM_stop(int voice)
{
    CHANPUB* ppubv = &sndgs.chan[voice];
    int i;

    if (ppubv->rendermode & 0x8) {
        for (i = 0; i < ppubv->numchan; i++) {
            SndDrvPs2.pvoicetable->Unknown020[ppubv->voices[i]].Unknown0 = 0;
            SNDVOICEI_free(ppubv->voices[i]);
            if (sndgs.sso.set.outputspdifmode == 2) {
                SndDrvPs2.pvoicetable->Unknown020[ppubv->voices[i] + 24].Unknown0 = 0;
            }
        }
    } else if (ppubv->rendermode & 0x100) {
        for (i = 0; i < ppubv->numchan; i++) {
            SndDrvPs2.pvoicetable->Unknown1A0[ppubv->voices[i] - sndgs.sso.set.voicesspu].Unknown0 = 0;
            SNDVOICEI_free(ppubv->voices[i]);
        }
    } else {
        for (i = 0; i < ppubv->numchan; i++) {
            MIX_stop(ppubv->voices[i] - (sndgs.sso.set.voicesspu + sndgs.sso.set.voicesiopcpu));
            SNDVOICEI_free(ppubv->voices[i]);
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("snd/ps2/snddrv", SNDPLATFORM_setpitch__Fi);
#ifdef SKIP_ASM
// The voice pitch is samplerate scaled to the output rate (4096 = 1.0), times finalpitch. SPU voices (rendermode 8,
// at 48000 Hz, clamped to 0x3FFF; the second core's copy too when outputspdifmode is 2) and rendermode 0x100 voices
// (at outputrateiopcpu) are written straight into the voice table; the rest (at outputrate) go through
// MIX_setpitch.
int SNDPLATFORM_setpitch(int voice)
{
    CHANPUB* ppubv = &sndgs.chan[voice];
    unsigned int pitch;
    int i;

    if (ppubv->rendermode & 8) {
        pitch = (unsigned int)((ppubv->samplerate << 12) / 48000 * ppubv->finalpitch) >> 12;
        if (pitch >= 0x4000) {
            pitch = 0x3FFF;
        }
        for (i = 0; i < ppubv->numchan; i++) {
            SndDrvPs2.pvoicetable->Unknown020[ppubv->voices[i]].Unknown4 = pitch;
            if (sndgs.sso.set.outputspdifmode == 2) {
                SndDrvPs2.pvoicetable->Unknown020[ppubv->voices[i] + 24].Unknown4 = pitch;
            }
        }
    } else if (ppubv->rendermode & 0x100) {
        pitch = (unsigned int)((ppubv->samplerate << 12) / sndgs.sso.set.outputrateiopcpu * ppubv->finalpitch) >> 12;
        for (i = 0; i < ppubv->numchan; i++) {
            SndDrvPs2.pvoicetable->Unknown1A0[ppubv->voices[i] - sndgs.sso.set.voicesspu].Unknown4 = pitch;
        }
    } else {
        pitch = (unsigned int)((ppubv->samplerate << 12) / sndgs.sso.set.outputrate * ppubv->finalpitch) >> 8;
        for (i = 0; i < ppubv->numchan; i++) {
            MIX_setpitch(ppubv->voices[i] - (sndgs.sso.set.voicesspu + sndgs.sso.set.voicesiopcpu), pitch);
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("snd/ps2/snddrv", SNDPLATFORM_setfxlevel__Fii);
#ifdef SKIP_ASM
// The per-voice effect send levels in the voice table (SNDVOICETABLE's Unknown1A0 entries, from 0x1AC).
typedef struct {
    char Unknown000[0x1AC];
    char v[1][16];
} tVoiceLevels;

/* Applies the level SNDI_calcfxlevel worked out for an fx bus to each of the channels voices. SPU voices (rendermode
   8) only have the send switched on or off in the voice mask (the second cores copy too when outputspdifmode is 2);
   rendermode 0x100 voices get a byte level (finalvol * level scaled to 127) in the voice table; the rest go to the
   mixer as a 0 to 1 level. */
int SNDPLATFORM_setfxlevel(int voice, int bus)
{
    CHANPUB* chan = &sndgs.chan[voice];
    int i;

    if (chan->rendermode & 8) {
        for (i = 0; i < chan->numchan; i++) {
            if (chan->Unknown62[0] != 0) {
                *(unsigned long*)SndDrvPs2.pvoicetable |= 1UL << chan->voices[i];
            } else {
                *(unsigned long*)SndDrvPs2.pvoicetable &= ~(1UL << chan->voices[i]);
            }
            if (sndgs.sso.set.outputspdifmode == 2) {
                if (chan->Unknown62[0] != 0) {
                    *(unsigned long*)SndDrvPs2.pvoicetable |= 1UL << (chan->voices[i] + 24);
                } else {
                    *(unsigned long*)SndDrvPs2.pvoicetable &= ~(1UL << (chan->voices[i] + 24));
                }
            }
        }
    } else if (chan->rendermode & 0x100) {
        int level = (int)(chan->finalvol * chan->Unknown62[bus] * (127.0f / 32767.0f));
        for (i = 0; i < chan->numchan; i++) {
            ((tVoiceLevels*)SndDrvPs2.pvoicetable)->v[chan->voices[i] - sndgs.sso.set.voicesspu][bus] = level;
        }
    } else {
        float level = chan->finalvol * chan->Unknown62[bus] / 32767.0f;
        for (i = 0; i < chan->numchan; i++) {
            SNDMIX_setwetgain(chan->voices[i] - (sndgs.sso.set.voicesspu + sndgs.sso.set.voicesiopcpu), bus, level);
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("snd/ps2/snddrv", SNDPLATFORM_setvol__Fi);
#ifdef SKIP_ASM
// Applies a channel's volume and speaker gains to each of its voices (SNDDRV_applyVolume in the DevvyDont decomp).
void SNDPLATFORM_setvol(int key)
{
    CHANPUB* ch;
    float sc;
    int i;
    int j;
    int outputCount;

    ch = &sndgs.chan[key];
    if (ch->rendermode & 8) {
        for (i = 0; i < ch->numchan; i++) {
            if (sndgs.sso.set.outputspdifmode != 2) {
                SndDrvPs2.pvoicetable->Unknown020[ch->voices[i]].Unknown6 =
                    (signed char)(SndDrvPs2.UnknownE8C.Unknown0C[ch->voices[i]].balances[1] * ch->finalvol * 127.0f);
                SndDrvPs2.pvoicetable->Unknown020[ch->voices[i]].Unknown7 =
                    (signed char)(SndDrvPs2.UnknownE8C.Unknown0C[ch->voices[i]].balances[0] * ch->finalvol * 127.0f);
            } else {
                if (sndgs.sso.set.outputchannels == 4) {
                    SndDrvPs2.pvoicetable->Unknown020[ch->voices[i]].Unknown6 =
                        (signed char)(SndDrvPs2.UnknownE8C.Unknown0C[ch->voices[i]].balances[3] * ch->finalvol * 127.0f);
                    SndDrvPs2.pvoicetable->Unknown020[ch->voices[i]].Unknown7 =
                        (signed char)(SndDrvPs2.UnknownE8C.Unknown0C[ch->voices[i]].balances[0] * ch->finalvol * 127.0f);
                    SndDrvPs2.pvoicetable->Unknown020[ch->voices[i] + 0x18].Unknown6 =
                        (signed char)(SndDrvPs2.UnknownE8C.Unknown0C[ch->voices[i]].balances[2] * ch->finalvol * 127.0f);
                    SndDrvPs2.pvoicetable->Unknown020[ch->voices[i] + 0x18].Unknown7 =
                        (signed char)(SndDrvPs2.UnknownE8C.Unknown0C[ch->voices[i]].balances[1] * ch->finalvol * 127.0f);
                } else {
                    SndDrvPs2.pvoicetable->Unknown020[ch->voices[i]].Unknown6 =
                        (signed char)(SndDrvPs2.UnknownE8C.Unknown0C[ch->voices[i]].balances[4] * ch->finalvol * 127.0f);
                    SndDrvPs2.pvoicetable->Unknown020[ch->voices[i]].Unknown7 =
                        (signed char)(SndDrvPs2.UnknownE8C.Unknown0C[ch->voices[i]].balances[1] * ch->finalvol * 127.0f);
                    SndDrvPs2.pvoicetable->Unknown020[ch->voices[i] + 0x18].Unknown6 =
                        (signed char)(SndDrvPs2.UnknownE8C.Unknown0C[ch->voices[i]].balances[3] * ch->finalvol * 127.0f);
                    SndDrvPs2.pvoicetable->Unknown020[ch->voices[i] + 0x18].Unknown7 =
                        (signed char)(SndDrvPs2.UnknownE8C.Unknown0C[ch->voices[i]].balances[2] * ch->finalvol * 127.0f);
                }
            }
        }
    } else if (ch->rendermode & 0x100) {
        outputCount = sndgs.sso.set.outputchannels + sndgs.sso.set.outputlfe;
        sc = ch->finalvol * (float)ch->drylevel * 0.0078740157186985016f;
        for (i = 0; i < ch->numchan; i++) {
            for (j = 0; j < outputCount; j++) {
                SndDrvPs2.pvoicetable->Unknown1A0[ch->voices[i] - sndgs.sso.set.voicesspu].Unknown6[j] =
                    (signed char)(sc * SndDrvPs2.UnknownE8C.Unknown0C[ch->voices[i]].balances[j] * 127.0f);
            }
        }
    } else {
        outputCount = sndgs.sso.set.outputchannels + sndgs.sso.set.outputlfe;
        sc = ch->finalvol * (float)ch->drylevel * 0.0078740157186985016f;
        for (i = 0; i < ch->numchan; i++) {
            for (j = 0; j < outputCount; j++) {
                SNDMIX_setdrygain(ch->voices[i] - (sndgs.sso.set.voicesspu + sndgs.sso.set.voicesiopcpu), j,
                                  sc * SndDrvPs2.UnknownE8C.Unknown0C[ch->voices[i]].balances[j]);
            }
        }
    }
}
#endif

INCLUDE_ASM("snd/ps2/snddrv", SNDPLATFORM_setdrylevel);
#ifdef SKIP_ASM
// Applies a channel's dry level to its voices (SNDDRV_applyDryLevel in DevvyDont's decomp): for a rendermode with
// bit 8 it sets or clears each voice's bit in the mask (and the twin 0x18 higher) by whether the dry level is
// non-zero; the other modes fold the dry level into the volume, so they recompute it.
void SNDPLATFORM_setdrylevel(int idx)
{
    CHANPUB* channel = &sndgs.chan[idx];
    int i;
    if (channel->rendermode & 8) {
        for (i = 0; i < channel->numchan; i++) {
            if (channel->drylevel)
                SndDrvPs2.pvoicetable->Unknown008 |= (long)1 << channel->voices[i];
            else
                SndDrvPs2.pvoicetable->Unknown008 &= ~((long)1 << channel->voices[i]);
            if (sndgs.sso.set.outputspdifmode == 2) {
                if (channel->drylevel)
                    SndDrvPs2.pvoicetable->Unknown008 |= (long)1 << (channel->voices[i] + 0x18);
                else
                    SndDrvPs2.pvoicetable->Unknown008 &= ~((long)1 << (channel->voices[i] + 0x18));
            }
        }
    } else if (channel->rendermode & 0x100) {
        SNDPLATFORM_setvol(idx);
    } else {
        SNDPLATFORM_setvol(idx);
    }
}
#endif

INCLUDE_ASM("snd/ps2/snddrv", SNDPLATFORM_timemult__Fii);
#ifdef SKIP_ASM
int SNDPLATFORM_timemult(int voice, int timemult)
{
    CHANPUB* ppubv = &sndgs.chan[voice];
    int i;

    if (ppubv->rendermode & 4) {
        for (i = 0; i < ppubv->numchan; i++) {
            MIX_settimemult(ppubv->voices[i] - (sndgs.sso.set.voicesspu + sndgs.sso.set.voicesiopcpu), timemult);
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("snd/ps2/snddrv", SNDDRV_setcliplevel);
#ifdef SKIP_ASM
// Sets the clip level of a channel's software-mixer voices (SNDDRV_setClipLevel in DevvyDont's decomp): only for
// channels with render bit 4, each voice (as a mixer index) goes to the clip filter, which adds the voice's clipping
// node for a positive amount and removes it for 0 or less.
void SNDDRV_setcliplevel(int channelIndex, int amount)
{
    CHANPUB* channel;
    int i;
    channel = &sndgs.chan[channelIndex];
    if (channel->rendermode & 4) {
        for (i = 0; i < channel->numchan; i++)
            MIX_setclip(channel->voices[i] - (sndgs.sso.set.voicesspu + sndgs.sso.set.voicesiopcpu), amount);
    }
}
#endif

INCLUDE_ASM("snd/ps2/snddrv", SNDPLATFORM_lowpass__Fii);
#ifdef SKIP_ASM
// Sets the low-pass cutoff of each of a channel's voices, as a fraction of half the output rate.
void SNDPLATFORM_lowpass(int voice, int cutofffreq)
{
    CHANPUB* chan = &sndgs.chan[voice];
    int i;

    if (chan->rendermode & 4) {
        float ratio = cutofffreq * (1.0f / (sndgs.sso.set.outputrate * 0.5f));

        for (i = 0; i < chan->numchan; i++) {
            MIX_setlowpass(chan->voices[i] - (sndgs.sso.set.voicesspu + sndgs.sso.set.voicesiopcpu), ratio);
        }
    }
}
#endif

INCLUDE_ASM("snd/ps2/snddrv", SNDPLATFORM_highpass);
#ifdef SKIP_ASM
// Sets the high-pass cutoff of a channel's software-mixer voices (SNDPLATFORM_highpass in DevvyDont's decomp). Only
// render kind 4 channels are affected.
void SNDPLATFORM_highpass(int voice, int highpasscutoff)
{
    CHANPUB* channel;
    int i;
    channel = &sndgs.chan[voice];
    if (channel->rendermode & 4) {
        for (i = 0; i < channel->numchan; i++) {
            MIX_sethighpass(channel->voices[i] - (sndgs.sso.set.voicesspu + sndgs.sso.set.voicesiopcpu), highpasscutoff);
        }
    }
}
#endif

INCLUDE_ASM("snd/ps2/snddrv", SNDI_mutexalloc__Fv);
#ifdef SKIP_ASM
// Creates the sound library's mutex, unowned.
void SNDI_mutexalloc()
{
    volatile SNDPLATFORMSTATE* state = &SndDrvPs2;

    snddrvmutexparam.maxCount = 20;
    state->mutexowner = -1;
    snddrvmutexparam.initCount = 1;
    state->mutexlocks = 0;
    state->mutex = CreateSema(&snddrvmutexparam);
}
#endif

INCLUDE_ASM("snd/ps2/snddrv", SNDI_mutexfree__Fv);
#ifdef SKIP_ASM
void SNDI_mutexfree()
{
    volatile SNDPLATFORMSTATE* state = &SndDrvPs2;
    DeleteSema(state->mutex);
}
#endif

INCLUDE_ASM("snd/ps2/snddrv", SNDI_mutexlock__Fv);
#ifdef SKIP_ASM
void SNDI_mutexlock()
{
    int thread = GetThreadId();
    volatile SNDPLATFORMSTATE* state = &SndDrvPs2;

    if (state->mutexowner == thread) {
        state->mutexlocks++;
    } else {
        WaitSema(state->mutex);
        state->mutexowner = thread;
        state->mutexlocks++;
    }
}
#endif

INCLUDE_ASM("snd/ps2/snddrv", SNDI_mutexunlock__Fv);
#ifdef SKIP_ASM
void SNDI_mutexunlock()
{
    int thread = GetThreadId();
    volatile SNDPLATFORMSTATE* state = &SndDrvPs2;
    if (state->mutexowner == thread) {
        state->mutexlocks--;
        if (state->mutexlocks == 0) {
            state->mutexowner = -1;
        }
    }
    volatile SNDPLATFORMSTATE* after = &SndDrvPs2;
    if (after->mutexlocks <= 0) {
        SignalSema(after->mutex);
    }
}
#endif

INCLUDE_ASM("snd/ps2/snddrv", SNDDRV_setupiopfx);
#ifdef SKIP_ASM
// Sets up the IOP effect for the bus type (SNDDRV_setupIopEffect in DevvyDont's decomp): with the IOP flag set it
// installs SNDMIXI_sendfxtoiop as the effect callback; type 1 sends the effect data of bus 1 over RPC 2, any other
// type sends the 4-byte "FX" (effect off) and clears the active flag.
void SNDDRV_setupiopfx(int busType)
{
    SNDFXBUS* bus = sndgs.fxbus1;
    char* effectData;
    if (sndgs.sso.set.routemaincpufxtoiopcpu != 0) {
        sndmix.fxadd = SNDMIXI_sendfxtoiop;
        sndmix.wetbusactive[0] = 1;
    }
    if (busType != 1) {
        SNDDRV_iopcall(2, D_0044DD70, 4);
        if (sndgs.sso.set.routemaincpufxtoiopcpu != 0) {
            sndmix.wetbusactive[0] = 0;
        }
    } else {
        effectData = (char*)bus->Unknown04.Word;
        if (sndgs.sso.set.routemaincpufxtoiopcpu != 0) {
            sndmix.wetbusactive[0] = busType;
        }
        SNDDRV_iopcall(2, effectData, SNDI_getb(effectData + 4, 4));
    }
}
#endif

INCLUDE_ASM("snd/ps2/snddrv", SNDDRV_reverbmode);
#ifdef SKIP_ASM

// Maps a reverb setting (0, 5, 10, 20, 30, 40, 50, 100, 110 or 120) to a mode number, then sets the SPU memory
// limit from that mode's size and fills in the reverb settings.
void SNDDRV_reverbmode(unsigned int setting)
{
    if (setting < 2) {
        setting = 0;
    } else if (setting == 5) {
        setting = 1;
    } else if (setting == 10) {
        setting = 2;
    } else if (setting == 20) {
        setting = 3;
    } else if (setting == 30) {
        setting = 4;
    } else if (setting == 40) {
        setting = 5;
    } else if (setting == 50) {
        setting = 6;
    } else if (setting == 100) {
        setting = 9;
    } else if (setting == 110) {
        setting = 8;
    } else if (setting == 120) {
        setting = 7;
    }
    SndDrvPs2.Unknown1A9E = (0x200000 - sndreverbmemsize[setting]) >> 6;
    SndDrvPs2.pvoicetable->Unknown010 = setting;
    SndDrvPs2.pvoicetable->Unknown011 = sndgs.fxbus2[0].Unknown04.Byte;
    SndDrvPs2.pvoicetable->Unknown012 = sndgs.fxbus2[0].Unknown08.Byte;
}
#endif

INCLUDE_ASM("snd/ps2/snddrv", SNDDRV_initfx);
#ifdef SKIP_ASM

// Applies the sound platform setting for one rendermode bit (8, 0x100 or 4), inside the critical section.
void SNDDRV_initfx(int rendermode)
{
    SNDSYS_entercritical();
    if (rendermode == 0x8) {
        SNDDRV_reverbmode(sndgs.fxbus2[0].Unknown00);
    } else if (rendermode == 0x100) {
        SNDDRV_setupiopfx(sndgs.fxbus1[0].Unknown00);
    } else if (rendermode == 0x4) {
        if (sndgs.fxbus0[0].Unknown00 != 1 || sndgs.sso.set.routemaincpufxtoiopcpu != 0) {
            if (sndgs.sso.set.routemaincpufxtoiopcpu == 0) {
                sndmix.fxadd = 0;
            }
            MIX_restorereverb();
        } else {
            MIX_initreverb(sndgs.sso.set.outputrate, (unsigned char*)sndgs.fxbus0[0].Unknown04.Word);
        }
    }
    SNDSYS_leavecritical();
}
#endif

INCLUDE_ASM("snd/ps2/snddrv", SNDDRV_resetfx);
#ifdef SKIP_ASM
// Applies the platform setting for a rendermode bit again (see SNDDRV_initfx). Returns 0.
int SNDDRV_resetfx(int unused, int rendermode)
{
    SNDDRV_initfx(rendermode);
    return 0;
}
#endif

INCLUDE_ASM("snd/ps2/snddrv", SNDDRV_setfxpair);
#ifdef SKIP_ASM
// With the 8 bit of the flags set, copies bus 2's two floats (times 32767) into the voice table.
void SNDDRV_setfxpair(int unknown, int flags)
{
    if (SndDrvPs2.pvoicetable != 0 && (flags & 0x8)) {
        SNDFXBUS* bus = sndgs.fxbus2;
        SndDrvPs2.pvoicetable->Unknown014 = (int)(bus->Pair.Unknown00 * 32767.0f);
        SndDrvPs2.pvoicetable->Unknown016 = (int)(bus->Pair.Unknown04 * 32767.0f);
    }
}
#endif

INCLUDE_ASM("snd/ps2/snddrv", SNDDRV_azimuthgains);
#ifdef SKIP_ASM

// Looks up the pair of values for an angle (the top bits of a 32-bit angle pick it) and gives them as floats in -1 to 1.
void SNDDRV_azimuthgains(unsigned int angle, float* out)
{
    char* base = (char*)sndanglegains;
    short* in;
    int i;
    in = (short*)(base + ((angle >> 6) & 0x3FC));
    for (i = 1; i >= 0; i--) {
        *out++ = (float)*in++ / 32767.0f;
    }
}
#endif

INCLUDE_ASM("snd/ps2/snddrv", SNDDRV_mirrorgains);
#ifdef SKIP_ASM
// Mirrors a pair of speaker gains into the quadrant of a direction (SNDDRV_mirrorGains in DevvyDont's decomp; name kept
// func_): classifies the direction (dx, dy) into one of four regions by its signs and which component is larger, and the
// gains into another by the azimuth (front or rear half) and which gain is larger; negates x for a negative dx and y for
// a negative dy, then one more axis when the two regions disagree.
void SNDDRV_mirrorgains(int ang, float* x, float* y, int dx, int dy)
{
    int deltaRegion, flipAxis, pointRegion;
    if (dx < 0 && dy < 0) {
        deltaRegion = dx < dy ? 1 : 2;
    } else if (dx >= 0 && dy >= 0) {
        deltaRegion = dx < dy ? 2 : 1;
    } else {
        int ax = dx > -1 ? dx : -dx;
        if (dy < 0 ? -dy < ax : dy < ax)
            deltaRegion = 4;
        else
            deltaRegion = 3;
    }
    flipAxis = 0;
    if ((unsigned)(ang - 0x4000) < 0x8000) {
        pointRegion = 4;
        if (*x < *y)
            pointRegion = 3;
        if (deltaRegion < 3)
            flipAxis = (pointRegion == 3 && deltaRegion == 2) ? 1 : 2;
    } else {
        pointRegion = 1;
        if (*x < *y)
            pointRegion = 2;
        if (deltaRegion >= 3)
            flipAxis = (pointRegion == 2 && deltaRegion == 3) ? 1 : 2;
    }
    if (dx < 0)
        *x = -*x;
    if (dy < 0)
        *y = -*y;
    if (flipAxis == 1)
        *x = -*x;
    else if (flipAxis == 2)
        *y = -*y;
}
#endif

INCLUDE_ASM("snd/ps2/snddrv", SNDPLATFORM_set3dpos__Fi);
#ifdef SKIP_ASM
// 90.07%: same behaviour, see docs/problematic_functions.md.
// Works out the speaker gains of a channel's voices from its direction, then applies the volume.
void SNDPLATFORM_set3dpos(int key)
{
    CHANPUB* ch = &sndgs.chan[key];
    SNDDRVVOICE* gains = &SndDrvPs2.UnknownE8C.Unknown0C[key];
    float rear[8];
    int i;
    int j;
    int layout = 0;

    if (sndgs.sso.set.outputchannels == 1) {
        for (i = 0; i < ch->numchan; i++) {
            int voice = ch->voices[i];
            SndDrvPs2.UnknownE8C.Unknown0C[voice].balances[1] = 0.7071068f;
            SndDrvPs2.UnknownE8C.Unknown0C[voice].balances[0] = 0.7071068f;
        }
        if (ch->numchan == 6) {
            SndDrvPs2.UnknownE8C.Unknown0C[ch->voices[5]].balances[0] = 0.0f;
            SndDrvPs2.UnknownE8C.Unknown0C[ch->voices[5]].balances[1] = 0.0f;
        }
        SNDPLATFORM_setvol(key);
        return;
    }

    if (ch->numchan == 1) {
        if (sndgs.sso.set.outputlfe) {
            gains->balances[sndgs.sso.set.outputchannels] = 0.0f;
        }
        if (ch->rendermode & 0x40) {
            SNDDRV_azimuthgains(ch->azimuth, gains->balances);
            SNDDRV_mirrorgains(ch->azimuth, &gains->balances[1], &gains->balances[0], gains->Unknown1C, gains->Unknown1E);
            gains->Unknown1C = (int)(gains->balances[1] * 32767.0f);
            gains->Unknown1E = (int)(gains->balances[0] * 32767.0f);
        } else {
            SNDI_aztospkrvol(ch->azimuth, gains->balances);
        }
        if (sndgs.sso.set.outputchannels == 5 && (ch->rendermode & 8)) {
            SNDI_aztospkrvol((unsigned short)(ch->azimuth - 0x8000), rear);
            gains->balances[4] = rear[2];
            gains->balances[1] = rear[3];
        }
    } else {
        if (sndgs.sso.set.outputchannels == 5 && !sndgs.sso.set.outputlfe) {
            if (ch->numchan == 6) {
                layout = 1;
            }
        } else if (sndgs.sso.set.outputchannels == 4) {
            if (ch->numchan == 5 || ch->numchan == 6) {
                layout = 2;
            }
        } else if (sndgs.sso.set.outputchannels == 2) {
            if (ch->rendermode & 0x40) {
                if (ch->numchan == 6) {
                    layout = 1;
                }
            } else if (ch->numchan == 5 || ch->numchan == 6) {
                layout = 3;
            } else if (ch->numchan == 4) {
                layout = 5;
            }
        }

        for (i = 0; i < ch->numchan; i++) {
            if (i == 5 && sndgs.sso.set.outputlfe) {
                for (j = 0; j < sndgs.sso.set.outputchannels; j++) {
                    SndDrvPs2.UnknownE8C.Unknown0C[ch->voices[i]].balances[j] = 0.0f;
                }
                SndDrvPs2.UnknownE8C.Unknown0C[ch->voices[i]].balances[j] = 1.0f;
            } else if (ch->rendermode & 0x40) {
                SNDDRV_azimuthgains((unsigned short)(ch->azimuthOffsets[i] + sndgs.speakers.layout[layout][i].azimuth),
                                    SndDrvPs2.UnknownE8C.Unknown0C[ch->voices[i]].balances);
            } else {
                SNDI_aztospkrvol(ch->azimuthOffsets[i] + (short)sndgs.speakers.layout[layout][i].azimuth,
                                 SndDrvPs2.UnknownE8C.Unknown0C[ch->voices[i]].balances);
                if (ch->numchan >= 5 && i == 1 && sndgs.sso.set.outputchannels == 5 && (ch->rendermode & 8)) {
                    SNDI_aztospkrvol(0x8000, rear);
                    SndDrvPs2.UnknownE8C.Unknown0C[ch->voices[1]].balances[4] = rear[2];
                    SndDrvPs2.UnknownE8C.Unknown0C[ch->voices[1]].balances[1] = rear[3];
                }
            }
            for (j = 0; j < sndgs.sso.set.outputchannels + sndgs.sso.set.outputlfe; j++) {
                SndDrvPs2.UnknownE8C.Unknown0C[ch->voices[i]].balances[j] =
                    SndDrvPs2.UnknownE8C.Unknown0C[ch->voices[i]].balances[j] * sndgs.speakers.layout[layout][i].level / 32767.0f;
            }
            if ((ch->rendermode & 0x40) &&
                (unsigned int)(ch->azimuthOffsets[i] + (short)sndgs.speakers.layout[layout][i].azimuth - 0x4001) < 0x7FFF) {
                SndDrvPs2.UnknownE8C.Unknown0C[ch->voices[i]].balances[0] = -SndDrvPs2.UnknownE8C.Unknown0C[ch->voices[i]].balances[0];
            }
        }
    }
    SNDPLATFORM_setvol(key);
}
#endif

INCLUDE_ASM("snd/ps2/snddrv", SNDPLATFORM_asyncresolvetimbre);
#ifdef SKIP_ASM
// Points a patch's sound memory address at its sample once the bank's sample data is placed at offset; *start keeps
// the first sample offset seen. Returns 0.
int SNDPLATFORM_asyncresolvetimbre(SNDIPATCHHEADER* patch, char* mem, int* start)
{
    if (*start == 0) {
        *start = patch->sampleoffset[0];
    }
    *patch->paudioramaddr = (int)mem + (patch->sampleoffset[0] - *start);
    return 0;
}
#endif

INCLUDE_ASM("snd/ps2/snddrv", SNDPLATFORM_playtimbre__FP15SNDIPATCHHEADERPviiiii);
#ifdef SKIP_ASM
// Starts a timbre's voices on a channel through its render path (SPU, IOP CPU or the mixer).
int SNDPLATFORM_playtimbre(SNDIPATCHHEADER* patchHeader, void* bank, int key, int timeMult, int clip, int lowpass,
                           int highpass)
{
    CHANPUB* ch;
    int i;
    char* base = (char*)bank;

    ch = &sndgs.chan[key];
    if (ch->rendermode & 8) {
        SNDPLATFORM_setpitch(key);
        SNDPLATFORM_set3dpos(key);
        SNDPLATFORM_setdrylevel(key);
        SNDPLATFORM_setfxlevel(key, 0);
        for (i = 0; i < ch->numchan; i++) {
            SndDrvPs2.UnknownE8C.Unknown0C[ch->voices[i]].Unknown18 =
                *patchHeader->paudioramaddr + (patchHeader->sampleoffset[i] - patchHeader->sampleoffset[0]);
            SndDrvPs2.Unknown1AB8 += 0x800000;
            SndDrvPs2.pvoicetable->Unknown020[ch->voices[i]].Unknown0 =
                SndDrvPs2.UnknownE8C.Unknown0C[ch->voices[i]].Unknown18 | SndDrvPs2.Unknown1AB8;
            SndDrvPs2.Unknown83C[ch->voices[i]].Unknown4 = SndDrvPs2.UnknownE8C.Unknown0C[ch->voices[i]].Unknown18;
            if (sndgs.sso.set.outputspdifmode == 2) {
                SndDrvPs2.pvoicetable->Unknown020[ch->voices[i] + 0x18].Unknown0 =
                    SndDrvPs2.UnknownE8C.Unknown0C[ch->voices[i]].Unknown18 | SndDrvPs2.Unknown1AB8;
                SndDrvPs2.Unknown83C[ch->voices[i] + 0x18].Unknown4 =
                    SndDrvPs2.UnknownE8C.Unknown0C[ch->voices[i]].Unknown18;
            }
        }
    } else if (ch->rendermode & 0x100) {
        SNDPLATFORM_setpitch(key);
        SNDPLATFORM_set3dpos(key);
        SNDPLATFORM_setfxlevel(key, 0);
        for (i = 0; i < ch->numchan; i++) {
            SndDrvPs2.UnknownE8C.Unknown0C[ch->voices[i]].Unknown18 =
                *patchHeader->paudioramaddr + (patchHeader->sampleoffset[i] - patchHeader->sampleoffset[0]);
            SndDrvPs2.Unknown1AB8 += 0x800000;
            SndDrvPs2.pvoicetable->Unknown1A0[ch->voices[i] - sndgs.sso.set.voicesspu].Unknown0 =
                SndDrvPs2.UnknownE8C.Unknown0C[ch->voices[i]].Unknown18 | SndDrvPs2.Unknown1AB8;
            SndDrvPs2.Unknown9BC[ch->voices[i] - sndgs.sso.set.voicesspu].Unknown4 = 0;
        }
    } else {
        for (i = 0; i < ch->numchan; i++) {
            MIX_playinit(ch->voices[i] - (sndgs.sso.set.voicesspu + sndgs.sso.set.voicesiopcpu), patchHeader->samplerep,
                         1, base + patchHeader->sampleoffset[i],
                         base + patchHeader->sampleoffset[0] + patchHeader->loopoffset[i],
                         patchHeader->ptimestretchdata[i], ch->numchan, ch->frames, patchHeader->sustainstart,
                         patchHeader->sustainend, 0, 0, (signed char)patchHeader->platformver, i);
        }
        SNDPLATFORM_setpitch(ch->voices[0]);
        SNDPLATFORM_set3dpos(ch->voices[0]);
        SNDPLATFORM_setfxlevel(ch->voices[0], 0);
        SNDPLATFORM_timemult(ch->voices[0], timeMult);
        SNDDRV_setcliplevel(ch->voices[0], clip);
        SNDPLATFORM_lowpass(ch->voices[0], lowpass);
        SNDPLATFORM_highpass(ch->voices[0], highpass);
        for (i = 0; i < ch->numchan; i++) {
            MIX_play(ch->voices[i] - (sndgs.sso.set.voicesspu + sndgs.sso.set.voicesiopcpu));
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("snd/ps2/snddrv", SNDPLATFORM_download);
#ifdef SKIP_ASM
int SNDPLATFORM_download(int type, void* src, void* dst, int size)
{
    return SNDDRV_queuedownload(type, (int)src, (int)dst, size, 10);
}
#endif

INCLUDE_ASM("snd/ps2/snddrv", SNDPLATFORM_downloadcomplete);
#ifdef SKIP_ASM
int SNDPLATFORM_downloadcomplete(int id)
{
    return SNDDRV_waittransfer(id);
}
#endif

INCLUDE_ASM("snd/ps2/snddrv", SNDPLATFORM_getcurframe__Fi);
#ifdef SKIP_ASM
// The frame a voice has reached: the rendermode picks which kind of voice it is (SPU, IOP CPU or main CPU). The
// IOP's positions (SndDrvPs2.Unknown83C and Unknown9BC) are reached from SndDrvPs2.UnknownE8C.Unknown0C back, as the retail code does.
int SNDPLATFORM_getcurframe(int voice)
{
    CHANPUB* channel = &sndgs.chan[voice];
    SNDDRVVOICE* rec = &SndDrvPs2.UnknownE8C.Unknown0C[voice];
    unsigned int mode = channel->rendermode;
    if (mode & 0x8) {
        return (unsigned int)((((SNDDRVKEY*)SndDrvPs2.UnknownE8C.Unknown0C)[voice - 0xCB].Unknown0 - rec->Unknown18) * 0x1C) >> 4;
    }
    if (mode & 0x100) {
        return ((SNDDRVKEY*)SndDrvPs2.UnknownE8C.Unknown0C)[voice - sndgs.sso.set.voicesspu - 0x9B].Unknown0;
    }
    return MIX_getframe(voice - (sndgs.sso.set.voicesspu + sndgs.sso.set.voicesiopcpu));
}
#endif

INCLUDE_ASM("snd/ps2/snddrv", SNDDRV_sendblock);
#ifdef SKIP_ASM
// Sends a block to the IOP once the last transfer is done.
void SNDDRV_sendblock(void* data, void* addr, int size, int fromInterrupt)
{
    struct sceSifDmaData transfer;
    transfer.data = (unsigned int)data;
    transfer.size = size;
    transfer.addr = (unsigned int)addr;
    transfer.mode = 0;
    if (fromInterrupt) {
        iFlushCache(0);
        while (isceSifDmaStat(snddrvlastdma) >= 0) {
        }
        snddrvlastdma = isceSifSetDma(&transfer, 1);
    } else {
        FlushCache(0);
        while (sceSifDmaStat(snddrvlastdma) >= 0) {
        }
        snddrvlastdma = sceSifSetDma(&transfer, 1);
    }
}
#endif

INCLUDE_ASM("snd/ps2/snddrv", SNDDRV_startnexttransfer);
#ifdef SKIP_ASM
// Starts the next queued sound-memory transfer (SNDDRV_startNextTransfer in DevvyDont's decomp): picks the queued
// entry with the highest priority, the lowest id among equals, hands its data to the IOP and sends the IOP a request
// for it (from an interrupt through the i-variant of the send).
void SNDDRV_startnexttransfer(int inInterrupt)
{
    int count = 0;
    unsigned int best = 0xFFFFFFFF;
    unsigned char priority = 0;
    int i;
    SNDDRVTRANSFER* chosen;
    for (i = 0; i < 28; i++) {
        SNDDRVTRANSFER* entry = &SndDrvPs2.transfers[i];
        if (entry->id != 0) {
            count++;
            if (priority < entry->priority) {
                SndDrvPs2.nexttransfer = i;
                best = entry->id;
                priority = entry->priority;
            } else if (entry->priority == priority && entry->id < best) {
                SndDrvPs2.nexttransfer = i;
                best = entry->id;
            }
            if (count >= (signed char)SndDrvPs2.numtransfers) {
                break;
            }
        }
    }
    chosen = &SndDrvPs2.transfers[(signed char)SndDrvPs2.nexttransfer];
    SndDrvPs2.transferstart = sndgs.audiotick;
    SNDDRV_sendblock((void*)chosen->src, SndDrvPs2.Unknown0E8C[0].Unknown0, chosen->size, inInterrupt);
    SndDrvPs2.transferactive = 1;
    snddrvrequest.Command = 0x30;
    snddrvrequest.Unknown10 = 1;
    snddrvrequest.Key = chosen->id;
    snddrvrequest.Staging = (int)SndDrvPs2.Unknown0E8C[0].Unknown0;
    snddrvrequest.Size = chosen->dst;
    snddrvrequest.Length = chosen->size;
    snddrvrequest.Priority = chosen->priority;
    if (inInterrupt != 0) {
        isceSifSendCmd(0, &snddrvrequest, 0x30, 0, 0, 0);
        return;
    }
    sceSifSendCmd(0, &snddrvrequest, 0x30, 0, 0, 0);
}
#endif

INCLUDE_ASM("snd/ps2/snddrv", SNDDRV_kicktransfers);
#ifdef SKIP_ASM
// Starts the pending transfers (SNDDRV_kickTransfers in DevvyDont's decomp): unless called from an interrupt (arg
// set), disables interrupts first and re-enables them after.
void SNDDRV_kicktransfers(int arg)
{
    if (arg == 0) {
        unsigned int status;
        do {
            __asm__ volatile("di");
            __asm__ volatile("sync.p");
            __asm__ volatile("mfc0 %0, $12" : "=r"(status));
        } while (status & 0x10000);
    }
    if (SndDrvPs2.transferactive == 0 && ((int)SndDrvPs2.numtransfers << 24) > 0) {
        SNDDRV_startnexttransfer(arg);
    }
    if (arg == 0) {
        __asm__ volatile("ei");
    }
}
#endif

INCLUDE_ASM("snd/ps2/snddrv", SNDDRV_queuetransfer);
#ifdef SKIP_ASM
// Queues one transfer to sound memory and returns its id (devvy SNDDRV_queueTransfer). The size is rounded up to 64
// bytes; play location 0x100 copies straight to IOP memory. Returns 0 when all 28 slots are taken.
int SNDDRV_queuetransfer(int location, int source, int dest, int size, int priority)
{
    int status;
    int i;
    SNDDRVTRANSFER* slot;
    if (size & 0x3F) {
        size += 0x40;
        size &= 0xFFFFFFC0;
    }
    do {
        asm volatile("di");
        asm volatile("sync.p");
        asm volatile("mfc0 %0, $12" : "=r"(status));
    } while (status & 0x10000);
    SndDrvPs2.lasttransferid++;
    if (SndDrvPs2.lasttransferid == 0) {
        SndDrvPs2.lasttransferid = 1;
    }
    if (location == 0x100) {
        SNDDRV_sendblock((void*)source, (void*)dest, size, 0);
        asm volatile("ei");
        return SndDrvPs2.lasttransferid;
    }
    for (i = 0; i < 28; i++) {
        slot = &SndDrvPs2.transfers[i];
        if (slot->id == 0) {
            SndDrvPs2.numtransfers++;
            slot->id = SndDrvPs2.lasttransferid;
            slot->src = source;
            slot->dst = dest;
            slot->size = size;
            slot->priority = priority;
            asm volatile("ei");
            SNDDRV_kicktransfers(0);
            return SndDrvPs2.lasttransferid;
        }
    }
    asm volatile("ei");
    return 0;
}
#endif

INCLUDE_ASM("snd/ps2/snddrv", SNDDRV_queuedownload);
#ifdef SKIP_ASM
// Queues a transfer to sound memory in pieces of up to 4 KB (devvy SNDDRV_queueUpload). Before each piece it waits
// until at least 5 of the 28 queue slots are free. Returns the last piece's id, 0 for a size of 0.
int SNDDRV_queuedownload(int playLoc, int source, int dest, int size, int priority)
{
    int id = 0;
    int chunk;
    while (size > 0) {
        chunk = 0x1000;
        if (!(size > 0xFFF)) {
            chunk = size;
        }
        while (0x1C - (signed char)SndDrvPs2.numtransfers < 5) {
            SNDDRV_kicktransfers(0);
        }
        id = SNDDRV_queuetransfer(playLoc, source, dest, chunk, priority);
        source += chunk;
        dest += chunk;
        size -= chunk;
    }
    return id;
}
#endif

INCLUDE_ASM("snd/ps2/snddrv", SNDDRV_waittransfer);
#ifdef SKIP_ASM
// Returns 1 once the transfer is no longer queued; restarts the queue when the running transfer has taken more than
// 500 ticks.
int SNDDRV_waittransfer(int id)
{
    if ((signed char)SndDrvPs2.numtransfers > 0) {
        int i;
        for (i = 0; i < 28; i++) {
            if (SndDrvPs2.transfers[i].id == id) {
                if (SndDrvPs2.transferstart + 500 < sndgs.audiotick) {
                    SNDDRV_startnexttransfer(0);
                }
                return 0;
            }
        }
    }
    return 1;
}
#endif

INCLUDE_ASM("snd/ps2/snddrv", SNDDRV_transferdone);
#ifdef SKIP_ASM
// Frees the queue slot of a finished transfer and starts the next one.
void SNDDRV_transferdone(int id)
{
    int i;
    for (i = 0; i < 0x1C; i++) {
        if (SndDrvPs2.transfers[i].id == id) {
            *(volatile unsigned char*)&SndDrvPs2.transferactive = 0; // stored before the count, as retail
            SndDrvPs2.numtransfers--;
            SndDrvPs2.transfers[i].id = 0;
            SNDDRV_kicktransfers(1);
            return;
        }
    }
}
#endif

INCLUDE_ASM("snd/ps2/snddrv", SNDDRV_dmatospr);
#ifdef SKIP_ASM
void SNDDRV_dmatospr(int a, int b, int count, int flags)
{
    if (*(volatile int*)0x1000D400 & 0x100) {
        do {
        } while (*(volatile int*)0x1000D400 & 0x100);
    }
    *(volatile int*)0x1000D410 = a;
    *(volatile int*)0x1000D480 = b;
    *(volatile int*)0x1000D420 = count;
    *(volatile int*)0x1000D400 = 0x100;
    if (flags & 0x10000) {
        if (*(volatile int*)0x1000D400 & 0x100) {
            do {
            } while (*(volatile int*)0x1000D400 & 0x100);
        }
    }
}
#endif

INCLUDE_ASM("snd/ps2/snddrv", SNDDRV_dmafromspr);
#ifdef SKIP_ASM
void SNDDRV_dmafromspr(int a, int b, int count, int flags)
{
    if (*(volatile int*)0x1000D000 & 0x100) {
        do {
        } while (*(volatile int*)0x1000D000 & 0x100);
    }
    *(volatile int*)0x1000D010 = b;
    *(volatile int*)0x1000D080 = a;
    *(volatile int*)0x1000D020 = count;
    *(volatile int*)0x1000D000 = 0x100;
    if (flags & 0x10000) {
        if (*(volatile int*)0x1000D000 & 0x100) {
            do {
            } while (*(volatile int*)0x1000D000 & 0x100);
        }
    }
}
#endif

INCLUDE_ASM("snd/ps2/snddrv", SNDDRV_clipsegment);
#ifdef SKIP_ASM
// Clips a start and count to the SPU memory limits.
void SNDDRV_clipsegment(int* start, int* count)
{
    {
        int lowest = SndDrvPs2.memlimitlow;
        int value = *start;
        if (value < lowest) {
            *start = lowest;
            *count -= lowest - value;
        }
    }
    if (SndDrvPs2.memlimithigh < *start + *count) {
        *count = SndDrvPs2.memlimithigh - *start;
    }
    if (SndDrvPs2.Unknown1A9E < *start + *count) {
        *count = SndDrvPs2.Unknown1A9E - *start;
    }
}
#endif

INCLUDE_ASM("snd/ps2/snddrv", SNDPLATFORM_memalloc);
#ifdef SKIP_ASM

// 94.19% with different %hi copy and insert registers. See docs/problematic_functions.md.
// Allocates sound memory (SNDPLATFORM_memalloc in DevvyDont's decomp): play location 0x100 takes size + 0x40 bytes
// of IOP heap; otherwise it finds the first gap of the sorted segment table, clipped by SNDDRV_clipsegment, that holds
// the size in 64-byte units, inserts the segment there and returns its byte address, or 0 when nothing fits.
char* SNDPLATFORM_memalloc(int type, int size)
{
    int start;
    int length;
    int i;
    int j;
    int gapStart;
    SNDDRVSEGMENT* segment;
    SNDDRVSEGMENT* prev;

    i = 0;
    if (type == 0x100) {
        return (char*)sceSifAllocIopHeap(size + 0x40);
    }
    if (SndDrvPs2.numsegments >= sndgs.sso.set.maxbanks) {
        return 0;
    }
    size += 0x3F;
    size >>= 6;
    if (SndDrvPs2.numsegments == 0) {
        start = SndDrvPs2.memlimitlow;
        length = SndDrvPs2.memlimithigh - SndDrvPs2.memlimitlow;
        SNDDRV_clipsegment(&start, &length);
        if (length < size) {
            return 0;
        }
    } else {
        for (i = 0; i < SndDrvPs2.numsegments; i++) {
            segment = &SndDrvPs2.psegments[i];
            if (i == 0) {
                gapStart = SndDrvPs2.memlimitlow;
            } else {
                prev = &SndDrvPs2.psegments[i - 1];
                gapStart = prev->start;
                gapStart += prev->size;
            }
            start = gapStart;
            length = segment->start - gapStart;
            SNDDRV_clipsegment(&start, &length);
            if (length >= size) {
                for (j = SndDrvPs2.numsegments; i < j; j--) {
                    SndDrvPs2.psegments[j] = SndDrvPs2.psegments[j - 1];
                }
                goto insert;
            }
        }
        prev = &SndDrvPs2.psegments[i - 1];
        start = prev->start + prev->size;
        length = SndDrvPs2.memlimithigh - start;
        SNDDRV_clipsegment(&start, &length);
        if (length >= size) {
            goto insert;
        }
        return 0;
    }
insert:
    // A new pointer here: reusing the loop's segment makes it prefer v1 and pushes gapStart off v1.
    SNDDRVSEGMENT* slot = &SndDrvPs2.psegments[i];
    slot->start = start;
    slot->size = size;
    SndDrvPs2.numsegments++;
    return (char*)(start << 6);
}
#endif

INCLUDE_ASM("snd/ps2/snddrv", SNDPLATFORM_memfree);
#ifdef SKIP_ASM
// Frees sound memory: IOP heap for play location 0x100, else the SPU memory segment starting at the address.
// Returns 0, or -8 when no segment starts there.
int SNDPLATFORM_memfree(int type, void* mem)
{
    unsigned int address;
    int i;
    if (type == 0x100) {
        return sceSifFreeIopHeap(mem);
    }
    address = (unsigned int)mem >> 6;
    for (i = 0; i < SndDrvPs2.numsegments; i++) {
        int offset = i * 4;
        if (*(unsigned short*)((char*)SndDrvPs2.psegments + offset) == address) {
            SndDrvPs2.numsegments--;
            for (; i < SndDrvPs2.numsegments; i++) {
                SndDrvPs2.psegments[i] = SndDrvPs2.psegments[i + 1];
            }
            return 0;
        }
    }
    return -8;
}
#endif

INCLUDE_ASM("snd/ps2/snddrv", SNDPLATFORM_memlimits__Fii);
#ifdef SKIP_ASM
// Sets the SPU memory limits (64-byte units, so a size rounds up to 64): the lower one starts at 0x141 units
// (-1 picks that), the upper one is at most 0x8000 (-1 picks that). Returns 0, or -8 if one is out of range.
int SNDPLATFORM_memlimits(int low, int high)
{
    if (low == -1) {
        SndDrvPs2.memlimitlow = 0x141;
    } else {
        low = (low + 0x3F) >> 6;
        if (low < 0x141) return -8;
        SndDrvPs2.memlimitlow = low;
    }
    if (high == -1) {
        SndDrvPs2.memlimithigh = 0x8000;
    } else {
        high = (high + 0x3F) >> 6;
        if (high > 0x8000) return -8;
        SndDrvPs2.memlimithigh = high;
    }
    return 0;
}
#endif

INCLUDE_ASM("snd/ps2/snddrv", SNDDRV_memlargest);
#ifdef SKIP_ASM
// Finds the largest free block of SPU RAM (SNDPLATFORM_memlargestunused in DevvyDont's decomp): checks the gaps
// before, between and after the allocated segments, stores the block's byte address in *out and returns its size in
// bytes.
int SNDDRV_memlargest(int* out)
{
    int start;
    int length;
    int best = 0;
    int i;
    SNDDRVSEGMENT* seg;
    SNDDRVSEGMENT* prev;

    if (SndDrvPs2.numsegments == 0) {
        start = SndDrvPs2.memlimitlow;
        length = SndDrvPs2.memlimithigh - SndDrvPs2.memlimitlow;
        SNDDRV_clipsegment(&start, &length);
        best = length;
        *out = start;
    } else {
        for (i = 0; i < SndDrvPs2.numsegments; i++) {
            seg = &SndDrvPs2.psegments[i];
            if (i == 0) {
                start = seg->start;
                length = seg->start - 321;
                SNDDRV_clipsegment(&start, &length);
                if (best < length) {
                    best = length;
                    *out = start;
                }
            } else {
                prev = &SndDrvPs2.psegments[i - 1];
                start = prev->start + prev->size;
                length = seg->start - start;
                SNDDRV_clipsegment(&start, &length);
                if (best < length) {
                    best = length;
                    *out = start;
                }
            }
        }
        prev = &SndDrvPs2.psegments[i - 1];
        start = prev->start + prev->size;
        length = SndDrvPs2.Unknown1A9E - start;
        SNDDRV_clipsegment(&start, &length);
        if (best < length) {
            best = length;
            *out = start;
        }
    }
    *out <<= 6;
    return best << 6;
}
#endif

INCLUDE_ASM("snd/ps2/snddrv", SNDPLATFORM_filteradd);
#ifdef SKIP_ASM
// Adds a custom filter to each of a channel's software-mixer voices; -7 for other render kinds.
int SNDPLATFORM_filteradd(int index, SNDFILTERDEF* filter)
{
    CHANPUB* entry = &sndgs.chan[index];
    if (entry->rendermode & 4) {
        int i;
        for (i = 0; i < entry->numchan; i++) {
            MIX_filteradd(entry->voices[i] - (sndgs.sso.set.voicesspu + sndgs.sso.set.voicesiopcpu), i, filter);
        }
        return 0;
    }
    return -7;
}
#endif

INCLUDE_ASM("snd/ps2/snddrv", SNDPLATFORM_filterremove);
#ifdef SKIP_ASM
// Removes a custom filter from each of a channel's software-mixer voices. Returns 0.
int SNDPLATFORM_filterremove(int index, int order)
{
    CHANPUB* entry = &sndgs.chan[index];
    if (entry->rendermode & 4) {
        int i;
        for (i = 0; i < entry->numchan; i++) {
            MIX_filterremove(entry->voices[i] - (sndgs.sso.set.voicesspu + sndgs.sso.set.voicesiopcpu), order);
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("snd/ps2/snddrv", SNDPLATFORM_outputlatency);
#ifdef SKIP_ASM
int SNDPLATFORM_outputlatency(void)
{
    return 0;
}
#endif

INCLUDE_RODATA("snd/ps2/snddrv", D_00495830);

INCLUDE_RODATA("snd/ps2/snddrv", D_00495840);

INCLUDE_RODATA("snd/ps2/snddrv", D_00495870);

INCLUDE_RODATA("snd/ps2/snddrv", D_00495880);

