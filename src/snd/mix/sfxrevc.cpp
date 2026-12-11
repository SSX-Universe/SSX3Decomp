#include "common.h"
#include "snd.h"
#include <string.h>

// The software effect's header (0x38 bytes, copied from the effect data).
typedef struct {
    /* 0x00 */ char Unknown00[2];
    /* 0x02 */ unsigned char Unknown02; // the version
    /* 0x03 */ char Unknown03[5];
    /* 0x08 */ int Counts[12];          // the node and link counts, by channel layout
} tFxHeader;

// The effect send buffer, and the count of slices since it last had input.
typedef struct {
    /* 0x0000 */ float Samples[0x600];
    /* 0x1800 */ int Idle;
} tFxSend;

extern int D_00515B54[];                    // (first word) where the effect send goes (the IOP's buffer)
extern tFxSend sndfxsend;
extern tFxHeader sndfxheader;
extern int sndfxheaderdata[];
extern tFxHeader* sndfxdesc;                // the effect description
extern SFILTERNODE** sndfxnodes;            // its nodes
extern SFILTERNODE** sndfxoutputs;          // the output nodes, from 1
extern unsigned char* sndfxbufa;            // the current layout's node records
extern unsigned char* sndfxbufb;            // and its links
extern unsigned char* sndfxwork;
extern unsigned char* sndfxtables;
extern int sndfxcount;
extern int sndfxlayout;                     // the channel layout
extern int sndfxnumrecords;                 // the node fed by the send
extern signed char sndoutputcover[][6][6][6]; // which other outputs an output covers

// Which other outputs an output covers, by layout and number of outputs: [layout - 1][outputs - 1][output][other],
// -1 for none. Its users index it from sndoutputcover, a label 252 bytes before it (inside sndanglegains), as
// retail's code folds the two -1s into the address.
signed char D_0044E260[6][6][6][6] = {
    {
        { { -1, -1, -1, -1, -1, -1 }, { -1, -1, -1, -1, -1, -1 }, { -1, -1, -1, -1, -1, -1 }, { -1, -1, -1, -1, -1, -1 }, { -1, -1, -1, -1, -1, -1 }, { -1, -1, -1, -1, -1, -1 } },
        { { 1, -1, -1, -1, -1, -1 }, { -1, -1, -1, -1, -1, -1 }, { -1, -1, -1, -1, -1, -1 }, { -1, -1, -1, -1, -1, -1 }, { -1, -1, -1, -1, -1, -1 }, { -1, -1, -1, -1, -1, -1 } },
        { { 1, 2, -1, -1, -1, -1 }, { -1, -1, -1, -1, -1, -1 }, { -1, -1, -1, -1, -1, -1 }, { -1, -1, -1, -1, -1, -1 }, { -1, -1, -1, -1, -1, -1 }, { -1, -1, -1, -1, -1, -1 } },
        { { 1, 2, 3, -1, -1, -1 }, { -1, -1, -1, -1, -1, -1 }, { -1, -1, -1, -1, -1, -1 }, { -1, -1, -1, -1, -1, -1 }, { -1, -1, -1, -1, -1, -1 }, { -1, -1, -1, -1, -1, -1 } },
        { { 1, 2, 3, 4, -1, -1 }, { -1, -1, -1, -1, -1, -1 }, { -1, -1, -1, -1, -1, -1 }, { -1, -1, -1, -1, -1, -1 }, { -1, -1, -1, -1, -1, -1 }, { -1, -1, -1, -1, -1, -1 } },
        { { 1, 2, 3, 4, 5, -1 }, { -1, -1, -1, -1, -1, -1 }, { -1, -1, -1, -1, -1, -1 }, { -1, -1, -1, -1, -1, -1 }, { -1, -1, -1, -1, -1, -1 }, { -1, -1, -1, -1, -1, -1 } },
    },
    {
        { { -1, -1, -1, -1, -1, -1 }, { -1, -1, -1, -1, -1, -1 }, { -1, -1, -1, -1, -1, -1 }, { -1, -1, -1, -1, -1, -1 }, { -1, -1, -1, -1, -1, -1 }, { -1, -1, -1, -1, -1, -1 } },
        { { -1, -1, -1, -1, -1, -1 }, { -1, -1, -1, -1, -1, -1 }, { -1, -1, -1, -1, -1, -1 }, { -1, -1, -1, -1, -1, -1 }, { -1, -1, -1, -1, -1, -1 }, { -1, -1, -1, -1, -1, -1 } },
        { { 1, -1, -1, -1, -1, -1 }, { -1, -1, -1, -1, -1, -1 }, { -1, -1, -1, -1, -1, -1 }, { -1, -1, -1, -1, -1, -1 }, { -1, -1, -1, -1, -1, -1 }, { -1, -1, -1, -1, -1, -1 } },
        { { 1, -1, -1, -1, -1, -1 }, { -1, -1, -1, -1, -1, -1 }, { 3, -1, -1, -1, -1, -1 }, { -1, -1, -1, -1, -1, -1 }, { -1, -1, -1, -1, -1, -1 }, { -1, -1, -1, -1, -1, -1 } },
        { { 1, 2, -1, -1, -1, -1 }, { -1, -1, -1, -1, -1, -1 }, { -1, -1, -1, -1, -1, -1 }, { 4, -1, -1, -1, -1, -1 }, { -1, -1, -1, -1, -1, -1 }, { -1, -1, -1, -1, -1, -1 } },
        { { 1, 2, -1, -1, -1, -1 }, { -1, -1, -1, -1, -1, -1 }, { -1, -1, -1, -1, -1, -1 }, { 4, -1, -1, -1, -1, -1 }, { -1, -1, -1, -1, -1, -1 }, { -1, -1, -1, -1, -1, -1 } },
    },
    {
        { { -1, -1, -1, -1, -1, -1 }, { -1, -1, -1, -1, -1, -1 }, { -1, -1, -1, -1, -1, -1 }, { -1, -1, -1, -1, -1, -1 }, { -1, -1, -1, -1, -1, -1 }, { -1, -1, -1, -1, -1, -1 } },
        { { -1, -1, -1, -1, -1, -1 }, { -1, -1, -1, -1, -1, -1 }, { -1, -1, -1, -1, -1, -1 }, { -1, -1, -1, -1, -1, -1 }, { -1, -1, -1, -1, -1, -1 }, { -1, -1, -1, -1, -1, -1 } },
        { { -1, -1, -1, -1, -1, -1 }, { -1, -1, -1, -1, -1, -1 }, { -1, -1, -1, -1, -1, -1 }, { -1, -1, -1, -1, -1, -1 }, { -1, -1, -1, -1, -1, -1 }, { -1, -1, -1, -1, -1, -1 } },
        { { 1, -1, -1, -1, -1, -1 }, { -1, -1, -1, -1, -1, -1 }, { 3, -1, -1, -1, -1, -1 }, { -1, -1, -1, -1, -1, -1 }, { -1, -1, -1, -1, -1, -1 }, { -1, -1, -1, -1, -1, -1 } },
        { { -1, -1, -1, -1, -1, -1 }, { 2, -1, -1, -1, -1, -1 }, { -1, -1, -1, -1, -1, -1 }, { 4, -1, -1, -1, -1, -1 }, { -1, -1, -1, -1, -1, -1 }, { -1, -1, -1, -1, -1, -1 } },
        { { -1, -1, -1, -1, -1, -1 }, { 2, -1, -1, -1, -1, -1 }, { -1, -1, -1, -1, -1, -1 }, { 4, -1, -1, -1, -1, -1 }, { -1, -1, -1, -1, -1, -1 }, { -1, -1, -1, -1, -1, -1 } },
    },
    {
        { { -1, -1, -1, -1, -1, -1 }, { -1, -1, -1, -1, -1, -1 }, { -1, -1, -1, -1, -1, -1 }, { -1, -1, -1, -1, -1, -1 }, { -1, -1, -1, -1, -1, -1 }, { -1, -1, -1, -1, -1, -1 } },
        { { -1, -1, -1, -1, -1, -1 }, { -1, -1, -1, -1, -1, -1 }, { -1, -1, -1, -1, -1, -1 }, { -1, -1, -1, -1, -1, -1 }, { -1, -1, -1, -1, -1, -1 }, { -1, -1, -1, -1, -1, -1 } },
        { { -1, -1, -1, -1, -1, -1 }, { -1, -1, -1, -1, -1, -1 }, { -1, -1, -1, -1, -1, -1 }, { -1, -1, -1, -1, -1, -1 }, { -1, -1, -1, -1, -1, -1 }, { -1, -1, -1, -1, -1, -1 } },
        { { -1, -1, -1, -1, -1, -1 }, { -1, -1, -1, -1, -1, -1 }, { -1, -1, -1, -1, -1, -1 }, { -1, -1, -1, -1, -1, -1 }, { -1, -1, -1, -1, -1, -1 }, { -1, -1, -1, -1, -1, -1 } },
        { { 1, -1, -1, -1, -1, -1 }, { -1, -1, -1, -1, -1, -1 }, { -1, -1, -1, -1, -1, -1 }, { -1, -1, -1, -1, -1, -1 }, { -1, -1, -1, -1, -1, -1 }, { -1, -1, -1, -1, -1, -1 } },
        { { 1, -1, -1, -1, -1, -1 }, { -1, -1, -1, -1, -1, -1 }, { -1, -1, -1, -1, -1, -1 }, { -1, -1, -1, -1, -1, -1 }, { -1, -1, -1, -1, -1, -1 }, { -1, -1, -1, -1, -1, -1 } },
    },
    {
        { { -1, -1, -1, -1, -1, -1 }, { -1, -1, -1, -1, -1, -1 }, { -1, -1, -1, -1, -1, -1 }, { -1, -1, -1, -1, -1, -1 }, { -1, -1, -1, -1, -1, -1 }, { -1, -1, -1, -1, -1, -1 } },
        { { -1, -1, -1, -1, -1, -1 }, { -1, -1, -1, -1, -1, -1 }, { -1, -1, -1, -1, -1, -1 }, { -1, -1, -1, -1, -1, -1 }, { -1, -1, -1, -1, -1, -1 }, { -1, -1, -1, -1, -1, -1 } },
        { { -1, -1, -1, -1, -1, -1 }, { -1, -1, -1, -1, -1, -1 }, { -1, -1, -1, -1, -1, -1 }, { -1, -1, -1, -1, -1, -1 }, { -1, -1, -1, -1, -1, -1 }, { -1, -1, -1, -1, -1, -1 } },
        { { -1, -1, -1, -1, -1, -1 }, { -1, -1, -1, -1, -1, -1 }, { -1, -1, -1, -1, -1, -1 }, { -1, -1, -1, -1, -1, -1 }, { -1, -1, -1, -1, -1, -1 }, { -1, -1, -1, -1, -1, -1 } },
        { { -1, -1, -1, -1, -1, -1 }, { -1, -1, -1, -1, -1, -1 }, { -1, -1, -1, -1, -1, -1 }, { -1, -1, -1, -1, -1, -1 }, { -1, -1, -1, -1, -1, -1 }, { -1, -1, -1, -1, -1, -1 } },
        { { -1, -1, -1, -1, -1, -1 }, { -1, -1, -1, -1, -1, -1 }, { -1, -1, -1, -1, -1, -1 }, { -1, -1, -1, -1, -1, -1 }, { -1, -1, -1, -1, -1, -1 }, { -1, -1, -1, -1, -1, -1 } },
    },
    {
        { { -1, -1, -1, -1, -1, -1 }, { -1, -1, -1, -1, -1, -1 }, { -1, -1, -1, -1, -1, -1 }, { -1, -1, -1, -1, -1, -1 }, { -1, -1, -1, -1, -1, -1 }, { -1, -1, -1, -1, -1, -1 } },
        { { -1, -1, -1, -1, -1, -1 }, { -1, -1, -1, -1, -1, -1 }, { -1, -1, -1, -1, -1, -1 }, { -1, -1, -1, -1, -1, -1 }, { -1, -1, -1, -1, -1, -1 }, { -1, -1, -1, -1, -1, -1 } },
        { { -1, -1, -1, -1, -1, -1 }, { -1, -1, -1, -1, -1, -1 }, { -1, -1, -1, -1, -1, -1 }, { -1, -1, -1, -1, -1, -1 }, { -1, -1, -1, -1, -1, -1 }, { -1, -1, -1, -1, -1, -1 } },
        { { -1, -1, -1, -1, -1, -1 }, { -1, -1, -1, -1, -1, -1 }, { -1, -1, -1, -1, -1, -1 }, { -1, -1, -1, -1, -1, -1 }, { -1, -1, -1, -1, -1, -1 }, { -1, -1, -1, -1, -1, -1 } },
        { { -1, -1, -1, -1, -1, -1 }, { -1, -1, -1, -1, -1, -1 }, { -1, -1, -1, -1, -1, -1 }, { -1, -1, -1, -1, -1, -1 }, { -1, -1, -1, -1, -1, -1 }, { -1, -1, -1, -1, -1, -1 } },
        { { -1, -1, -1, -1, -1, -1 }, { -1, -1, -1, -1, -1, -1 }, { -1, -1, -1, -1, -1, -1 }, { -1, -1, -1, -1, -1, -1 }, { -1, -1, -1, -1, -1, -1 }, { -1, -1, -1, -1, -1, -1 } },
    },
};
// The channel map (sndchannelmap[a - 1][b - 1][c - 1]).
unsigned char sndchannelmap[6][6][6] = {
    { { 1, 0, 0, 0, 0, 0 }, { 1, 0, 0, 0, 0, 0 }, { 1, 0, 0, 0, 0, 0 }, { 1, 0, 0, 0, 0, 0 }, { 1, 0, 0, 0, 0, 0 }, { 1, 0, 0, 0, 0, 0 } },
    { { 0, 0, 0, 0, 0, 0 }, { 1, 2, 0, 0, 0, 0 }, { 1, 3, 0, 0, 0, 0 }, { 1, 3, 0, 0, 0, 0 }, { 1, 4, 0, 0, 0, 0 }, { 1, 4, 0, 0, 0, 0 } },
    { { 0, 0, 0, 0, 0, 0 }, { 0, 0, 0, 0, 0, 0 }, { 1, 2, 3, 0, 0, 0 }, { 1, 0, 3, 0, 0, 0 }, { 2, 1, 4, 0, 0, 0 }, { 2, 1, 4, 0, 0, 0 } },
    { { 0, 0, 0, 0, 0, 0 }, { 0, 0, 0, 0, 0, 0 }, { 0, 0, 0, 0, 0, 0 }, { 1, 2, 3, 4, 0, 0 }, { 1, 3, 4, 5, 0, 0 }, { 1, 3, 4, 5, 0, 0 } },
    { { 0, 0, 0, 0, 0, 0 }, { 0, 0, 0, 0, 0, 0 }, { 0, 0, 0, 0, 0, 0 }, { 0, 0, 0, 0, 0, 0 }, { 1, 2, 3, 4, 5, 0 }, { 1, 2, 3, 4, 5, 0 } },
    { { 0, 0, 0, 0, 0, 0 }, { 0, 0, 0, 0, 0, 0 }, { 0, 0, 0, 0, 0, 0 }, { 0, 0, 0, 0, 0, 0 }, { 0, 0, 0, 0, 0, 0 }, { 1, 2, 3, 4, 5, 6 } },
};
// Each effect type's size and record size.
int sndfxtypesize[10] = { 32, 40, 288, 288, 288, 64, 32, 64, 36, 40 };
int sndfxrecordsize[10] = { 4, 8, 4, 4, 8, 8, 4, 8, 4, 4 };
int sndfxinited = 0;

INCLUDE_ASM("snd/mix/sfxrevc", MIXI_mixscaled__FiPfT1f);
#ifdef SKIP_ASM
// Adds a block of float samples, scaled, into another: dst[k] += src[k] * scale, 16 floats per pass on VU0 (PSP
// MIXI_mixscaled; the mixer installs it as its mix function). Retail is a hand-written loop (trapping
// add/addi), so the whole routine is one __asm__ volatile block; the block moves its operands into fixed $4/$6/$7 itself.
void MIXI_mixscaled(int n, float* src, float* dst, float scale)
{
    __asm__ volatile(".set noreorder
"
                     "mfc1 $8, %3
"
                     "move $4, %0
"
                     "qmtc2.ni $8, $vf1
"
                     "sll $4, $4, 2
"
                     "move $6, %1
"
                     "move $7, %2
"
                     "add $4, $4, $6
"
                     "1:
"
                     "lqc2 $vf2, 0x0($6)
"
                     "lqc2 $vf3, 0x10($6)
"
                     "lqc2 $vf4, 0x20($6)
"
                     "lqc2 $vf5, 0x30($6)
"
                     "lqc2 $vf6, 0x0($7)
"
                     "lqc2 $vf7, 0x10($7)
"
                     "lqc2 $vf8, 0x20($7)
"
                     "lqc2 $vf9, 0x30($7)
"
                     "vmulx.xyzw $vf2, $vf2, $vf1x
"
                     "vmulx.xyzw $vf3, $vf3, $vf1x
"
                     "vmulx.xyzw $vf4, $vf4, $vf1x
"
                     "vmulx.xyzw $vf5, $vf5, $vf1x
"
                     "vadd.xyzw $vf6, $vf6, $vf2
"
                     "vadd.xyzw $vf7, $vf7, $vf3
"
                     "addi $6, $6, 0x40
"
                     "vadd.xyzw $vf8, $vf8, $vf4
"
                     "vadd.xyzw $vf9, $vf9, $vf5
"
                     "sqc2 $vf6, 0x0($7)
"
                     "sqc2 $vf7, 0x10($7)
"
                     "sqc2 $vf8, 0x20($7)
"
                     "sqc2 $vf9, 0x30($7)
"
                     "bne $4, $6, 1b
"
                     "addi $7, $7, 0x40
"
                     ".set reorder
"
                     :
                     : "r"(n), "r"(src), "r"(dst), "f"(scale)
                     : "$4", "$6", "$7", "$8", "memory");
}
#endif

INCLUDE_ASM("snd/mix/sfxrevc", MIX_setfxdest);
#ifdef SKIP_ASM
void MIX_setfxdest(int value) {
    D_00515B54[0] = value;
}
#endif

INCLUDE_ASM("snd/mix/sfxrevc", MIX_getwetbuffer);
#ifdef SKIP_ASM
void* MIX_getwetbuffer(void) {
    return &sndfxsend;
}
#endif

INCLUDE_ASM("snd/mix/sfxrevc", remap__Fiii);
#ifdef SKIP_ASM
// A table lookup with 1-based indices.
int remap(int first, int second, int third)
{
    return sndchannelmap[first - 1][second - 1][third - 1];
}
#endif

INCLUDE_ASM("snd/mix/sfxrevc", SNDMIXI_modlapifxadd);
#ifdef SKIP_ASM
// Runs the software effect after a mix slice: with a send
// destination the send buffer is copied there; otherwise, until 3000 slices pass without input, the send feeds the
// effect graph and each output node is mixed into its output and the others it covers. The send buffer is cleared.
void SNDMIXI_modlapifxadd(int frames)
{
    int done[6];
    float* scratch;
    float* wet;
    int i, j;
    SFILTERNODE* node;
    signed char* route;
    signed char* table;
    char* buffer;

    memset(done, 0, 0x18);
    if (sndmix.Unknown14 != 0) {
        func_003C51E8((void*)sndmix.Unknown14, &sndfxsend, frames * 4);
        memset(&sndfxsend, 0, frames * 4);
        return;
    }
    buffer = (char*)&sndfxsend;
    scratch = sndmix.ptempbuf[0];
    wet = sndmix.ptempbuf[1];
    if (++*(int*)(buffer + 0x1800) >= 3000) {
        return;
    }
    if (SNDI_getb((char*)sndfxdesc + (sndfxlayout * 4 + 4), 4) != 0) {
        SFILTER_initSOURCE((SRCSTATE*)sndfxnodes[sndfxnumrecords], buffer);
        for (i = 0; i < sndmix.mc.Unknown5; i++) {
            if (done[i] != 0)
                continue;
            node = sndfxoutputs[i + 1];
            if (node == 0)
                continue;
            node->filterfn(node, frames, scratch, wet, i + 1);
            sndmix.mix(frames, wet, sndmix.pmixbuf[i], 1.0f);
            done[i] = 1;
            table = (signed char*)sndoutputcover[sndfxlayout];
            route = table + sndmix.mc.Unknown5 * 36 + i * 6;
            for (j = 0; j < sndmix.mc.Unknown5; j++, route++) {
                if (*route >= 0) {
                    sndmix.mix(frames, wet, sndmix.pmixbuf[*route], 1.0f);
                    done[*route] = 1;
                }
            }
        }
    }
    memset(&sndfxsend, 0, frames * 4);
}
#endif

INCLUDE_ASM("snd/mix/sfxrevc", SNDMIXI_restorefx2__Fv);
#ifdef SKIP_ASM
// Shuts the sound effects down: runs and frees every effect's record, the tables and the working memory, and clears
// the state (the init flag last).
void SNDMIXI_restorefx2(void)
{
    int count;
    int i;

    if (sndfxinited == 0) {
        return;
    }
    count = SNDI_getb((char*)sndfxdesc + (sndfxcount * 4 + 4), 4);
    if (count != 0) {
        for (i = 0; i < count; i++) {
            if (sndfxnodes[i]->restorefn != 0) {
                sndfxnodes[i]->restorefn(sndfxnodes[i]);
                sndfxnodes[i]->restorefn = 0;
            }
            if (sndfxnodes[i] != 0) {
                SNDMEMI_free(sndfxnodes[i]);
                sndfxnodes[i] = 0;
            }
        }
    }
    if (sndfxnodes != 0) {
        SNDMEMI_free(sndfxnodes);
        sndfxnodes = 0;
    }
    for (i = 0; i < 6; i++) {
        if (sndfxoutputs[i] != 0) {
            sndfxoutputs[i] = 0;
        }
    }
    if (sndfxoutputs != 0) {
        SNDMEMI_free(sndfxoutputs);
        sndfxoutputs = 0;
    }
    sndfxbufb = 0;
    sndfxwork = 0;
    sndfxbufa = 0;
    sndfxtables = 0;
    sndfxinited = 0;
    memset(&sndfxsend, 0, 0x800);
}
#endif

INCLUDE_ASM("snd/mix/sfxrevc", SNDMIXI_initfx__FiPv);
#ifdef SKIP_ASM
// Builds the effects of the current patch from its records, then connects them (no source names).
void SNDMIXI_initfx(int rate, void* pdata)
{
    unsigned char* data = (unsigned char*)pdata;
    int i;
    int count;
    int last;
    unsigned char* record;
    sndfxdesc = &sndfxheader;
    sndfxoutputs = (SFILTERNODE**)SNDMEMI_allocz(0x1C);
    memset(sndfxoutputs, 0, 0x1C);
    last = sndfxlayout - 1;
    sndfxwork = sndfxbufa;
    sndfxtables = sndfxbufb;
    {
        SFILTERNODE*** effects = &sndfxnodes;
        count = SNDI_getb((char*)sndfxdesc + (last * 4 + 8), 4);
        *effects = (SFILTERNODE**)SNDMEMI_allocz(count * 4);
    }
    record = sndfxwork;
    for (i = 0; i < count; i++) {
        int values[4];
        sndfxnodes[i] = (SFILTERNODE*)SNDMEMI_allocz(sndfxtypesize[record[0]]);
        memset(sndfxnodes[i], 0, sndfxtypesize[record[0]]);
        memset(values, 0, sizeof(values));
        switch (record[0]) {
        case 0:
            SFILTER_createSOURCE((SRCSTATE*)sndfxnodes[i]);
            break;
        case 1: {
            void* effect = sndfxnodes[i];
            values[0] = SNDI_getb(record + 4, 2) << 8;
            values[1] = rate << 8;
            values[2] = SNDI_getb(record + 6, 2);
            SFILTER_createLPFRC((LPFRCSTATE*)effect);
            SFILTER_modifyLPFRC((LPFRCSTATE*)effect, values);
            break;
        }
        case 2: {
            void* effect = sndfxnodes[i];
            values[0] = SNDI_getb(record + 2, 2) << 8;
            values[1] = rate << 8;
            SFILTER_createLPFFIR8((LPFSTATE*)effect);
            SFILTER_modifyLPFFIR8((LPFSTATE*)effect, values);
            break;
        }
        case 3: {
            void* effect = sndfxnodes[i];
            values[0] = SNDI_getb(record + 2, 2) << 8;
            values[1] = rate << 8;
            SFILTER_createHPFFIR8(effect);
            SFILTER_modifyHPFFIR8(effect, values);
            break;
        }
        case 4: {
            void* effect = sndfxnodes[i];
            values[0] = SNDI_getb(record + 4, 2) << 8;
            values[1] = SNDI_getb(record + 6, 2) << 8;
            values[2] = rate << 8;
            SFILTER_createBPFFIR8((BPFSTATE*)effect);
            SFILTER_modifyBPFFIR8((BPFSTATE*)effect, values);
            break;
        }
        case 5: {
            void* effect = sndfxnodes[i];
            values[0] = SNDI_getb(record + 2, 2) << 8;
            values[1] = rate << 8;
            values[2] = SNDI_getb(record + 4, 2) << 8;
            values[3] = SNDI_getb(record + 6, 2);
            SFILTER_createRESON((RESONSTATE*)effect);
            SFILTER_modifyRESON((RESONSTATE*)effect, values);
            break;
        }
        case 6: {
            void* effect = sndfxnodes[i];
            values[0] = SNDI_getb(record + 2, 2);
            SFILTER_createAMPLF((AMPLFSTATE*)effect);
            SFILTER_modifyAMPLF((AMPLFSTATE*)effect, values);
            break;
        }
        case 7: {
            void* effect = sndfxnodes[i];
            values[0] = SNDI_getb(record + 2, 2);
            values[1] = rate << 8;
            values[2] = SNDI_getb(record + 4, 2) << 8;
            SFILTER_createECHO((ECHOSTATE*)effect);
            SFILTER_modifyECHO((ECHOSTATE*)effect, values);
            break;
        }
        case 8:
            SFILTER_createMIX((MIXERSTATE*)sndfxnodes[i]);
            break;
        case 9:
            SFILTER_createSPLIT((SPLITSTATE*)sndfxnodes[i]);
            break;
        }
        if (record[1]) {
            if (record[0] == 9 && sndfxdesc->Unknown02 > 10) {
                unsigned char channels = record[1];
                sndfxoutputs[remap(sndfxlayout, sndmix.mc.Unknown5, channels & 0xF)] = sndfxnodes[i];
                sndfxoutputs[remap(sndfxlayout, sndmix.mc.Unknown5, channels >> 4)] = sndfxnodes[i];
            } else {
                sndfxoutputs[remap(sndfxlayout, sndmix.mc.Unknown5, record[1])] = sndfxnodes[i];
            }
        }
        record += sndfxrecordsize[record[0]];
    }
    {
        unsigned char* link = sndfxtables;
        for (i = 0; i < SNDI_getb((char*)sndfxdesc + (last * 4 + 0x20), 4); i++) {
            SFILTER_connect(sndfxnodes[SNDI_getb(link, 4)], sndfxnodes[SNDI_getb(link + 4, 4)], link[8],
                          link[9]);
            link += 0xC;
        }
    }
    sndfxsend.Idle = 3000;
    memset(&sndfxsend, 0, 0x800);
    sndfxnumrecords = 0;
    record = sndfxwork;
    while (record[0]) {
        record += sndfxrecordsize[record[0]];
        sndfxnumrecords++;
    }
}
#endif

INCLUDE_ASM("snd/mix/sfxrevc", MIX_initreverb);
#ifdef SKIP_ASM
// Loads a software effect (reverb) and starts it:
// removes the current one, copies the 0x38-byte header, picks the largest channel layout the effect has nodes for up
// to the mixer's output count, finds that layout's node and link lists, builds the graph and installs the effect as
// the mixer's output hook.
void MIX_initreverb(int outputRate, unsigned char* data)
{
    unsigned char* nodeCursor = data + 0x38;
    int n;
    int i;
    int j;
    int k;

    MIX_restorereverb();
    sndfxinited = 1;
    func_003C51E8(&sndfxheader, data, 0x38);
    n = sndmix.mc.Unknown5 - 1;
    if (SNDI_getb(&sndfxheader.Counts[n], 4) != 0) {
        sndfxlayout = sndmix.mc.Unknown5;
    } else {
        while (SNDI_getb(&sndfxheaderdata[n], 4) == 0) {
            n--;
        }
        sndfxlayout = n + 1;
    }
    sndfxcount = sndfxlayout;
    for (i = 0; i < n; i++) {
        k = SNDI_getb(&sndfxheaderdata[i], 4);
        for (j = 0; j < k; j++) {
            nodeCursor += sndfxrecordsize[*nodeCursor];
        }
        nodeCursor += SNDI_getb(&sndfxheaderdata[i + 6], 4) * 12;
    }
    sndfxbufa = nodeCursor;
    k = SNDI_getb(&sndfxheaderdata[n], 4);
    for (j = 0; j < k; j++) {
        nodeCursor += sndfxrecordsize[*nodeCursor];
    }
    sndfxbufb = nodeCursor;
    SNDMIXI_initfx(outputRate, data);
    sndmix.fxadd = SNDMIXI_modlapifxadd;
    sndmix.wetbusactive[0] = 1;
}
#endif

INCLUDE_ASM("snd/mix/sfxrevc", MIX_restorereverb);
#ifdef SKIP_ASM
void MIX_restorereverb(void)
{
    sndmix.fxadd = 0;
    SNDMIXI_restorefx2();
    sndmix.wetbusactive[0] = 0;
}
#endif

INCLUDE_ASM("snd/mix/sfxrevc", SNDMIXI_sendfxtoiop);
#ifdef SKIP_ASM
// Delivers the effect send to the IOP: scales the send
// buffer's floats by 127, converts them to integers into the destination and clears the buffer, 16 per pass. It is
// hand-written VU0 code in retail, so it is one inline asm block here.
void SNDMIXI_sendfxtoiop(int n)
{
    int* dst = (int*)D_00515B54[0];
    if (dst != 0) {
        __asm__ volatile(".set push\n\t"
                         ".set noreorder\n\t"
                         ".set noat\n\t"
                         "move $4, %0\n\t"
                         "move $5, %1\n\t"
                         "move $6, %2\n\t"
                         "addiu $8, $0, 0x7F\n\t"
                         "sll $4, $4, 2\n\t"
                         "qmtc2.ni $8, $vf1\n\t"
                         "add $4, $4, $5\n\t"
                         "vitof0.xyzw $vf1, $vf1\n"
                         "1:\n\t"
                         "lqc2 $vf2, 0x0($5)\n\t"
                         "lqc2 $vf3, 0x10($5)\n\t"
                         "lqc2 $vf4, 0x20($5)\n\t"
                         "lqc2 $vf5, 0x30($5)\n\t"
                         "vmulx.xyzw $vf2, $vf2, $vf1x\n\t"
                         "sq $0, 0x0($5)\n\t"
                         "vmulx.xyzw $vf3, $vf3, $vf1x\n\t"
                         "sq $0, 0x10($5)\n\t"
                         "vmulx.xyzw $vf4, $vf4, $vf1x\n\t"
                         "sq $0, 0x20($5)\n\t"
                         "vmulx.xyzw $vf5, $vf5, $vf1x\n\t"
                         "sq $0, 0x30($5)\n\t"
                         "addi $5, $5, 0x40\n\t"
                         "addi $6, $6, 0x40\n\t"
                         "vftoi0.xyzw $vf2, $vf2\n\t"
                         "vftoi0.xyzw $vf3, $vf3\n\t"
                         "vftoi0.xyzw $vf4, $vf4\n\t"
                         "vftoi0.xyzw $vf5, $vf5\n\t"
                         "sqc2 $vf2, -0x40($6)\n\t"
                         "sqc2 $vf3, -0x30($6)\n\t"
                         "sqc2 $vf4, -0x20($6)\n\t"
                         "bne $4, $5, 1b\n\t"
                         "sqc2 $vf5, -0x10($6)\n\t"
                         ".set pop\n"
                         :
                         : "r"(n), "r"(sndfxsend.Samples), "r"(dst)
                         : "$4", "$5", "$6", "$8", "memory");
    }
}
#endif
