#include "common.h"
#include "snd.h"
#include <string.h>

// The software effect file's header (0x38 bytes; TW07's MIXFXFILTHEADER).
typedef struct {
    /* 0x00 */ char id[2];           // PSP field names up to Counts
    /* 0x02 */ unsigned char ver;
    /* 0x03 */ char pad1;
    /* 0x04 */ char totalfilesize[4];
    /* 0x08 */ int Counts[12];          // the node and link counts, by channel layout
} MIXFXFILTHEADER;

// The effect send buffer, and the count of slices since it last had input.
typedef struct {
    /* 0x0000 */ float Samples[0x600];
    /* 0x1800 */ int Idle;
} tFxSend;

// The effect's globals, in retail's address order. Names from FIFA 2005's sfxrevc.o (GC map) and MOH Frontline;
// SSX 3 has them at the same relative addresses (pheaderinfo..validstructoutputs, sndfx; filehead, modlist, conlist).
MIXFXFILTHEADER* pheaderinfo;              // the header in use (&filehead)
SFILTERNODE** pfilterlist;                 // the filters
SFILTERNODE** phead;                       // the output filters, from 1
unsigned char* plisthead;                  // the modules in use (modlist)
unsigned char* pconhead;                   // the connections in use (conlist)
int lastoutputchannels;                    // the layout the filters were built for
int validstructoutputs;                    // the channel layout
tFxSend sndfx __attribute__((aligned(64))); // the effect send buffer (64-aligned in retail)
MIXFXFILTHEADER filehead __attribute__((aligned(64))); // the effect file's header (copied; 64-aligned in retail)
unsigned char* modlist;                    // the chosen layout's filter modules, in the file
unsigned char* conlist;                    // and its connections
int sndfxnumrecords;                       // the node fed by the send

// Which other outputs an output covers, by layout and number of outputs: [layout - 1][outputs - 1][output][other],
// -1 for none. Retail's code folds the two -1s into the table's address.
signed char tablecopyto[6][6][6][6] = {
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
// The channel map (mapchannel[a - 1][b - 1][c - 1]).
unsigned char mapchannel[6][6][6] = {
    { { 1, 0, 0, 0, 0, 0 }, { 1, 0, 0, 0, 0, 0 }, { 1, 0, 0, 0, 0, 0 }, { 1, 0, 0, 0, 0, 0 }, { 1, 0, 0, 0, 0, 0 }, { 1, 0, 0, 0, 0, 0 } },
    { { 0, 0, 0, 0, 0, 0 }, { 1, 2, 0, 0, 0, 0 }, { 1, 3, 0, 0, 0, 0 }, { 1, 3, 0, 0, 0, 0 }, { 1, 4, 0, 0, 0, 0 }, { 1, 4, 0, 0, 0, 0 } },
    { { 0, 0, 0, 0, 0, 0 }, { 0, 0, 0, 0, 0, 0 }, { 1, 2, 3, 0, 0, 0 }, { 1, 0, 3, 0, 0, 0 }, { 2, 1, 4, 0, 0, 0 }, { 2, 1, 4, 0, 0, 0 } },
    { { 0, 0, 0, 0, 0, 0 }, { 0, 0, 0, 0, 0, 0 }, { 0, 0, 0, 0, 0, 0 }, { 1, 2, 3, 4, 0, 0 }, { 1, 3, 4, 5, 0, 0 }, { 1, 3, 4, 5, 0, 0 } },
    { { 0, 0, 0, 0, 0, 0 }, { 0, 0, 0, 0, 0, 0 }, { 0, 0, 0, 0, 0, 0 }, { 0, 0, 0, 0, 0, 0 }, { 1, 2, 3, 4, 5, 0 }, { 1, 2, 3, 4, 5, 0 } },
    { { 0, 0, 0, 0, 0, 0 }, { 0, 0, 0, 0, 0, 0 }, { 0, 0, 0, 0, 0, 0 }, { 0, 0, 0, 0, 0, 0 }, { 0, 0, 0, 0, 0, 0 }, { 1, 2, 3, 4, 5, 6 } },
};
// Each effect type's size and record size.
int filtersizetable[10] = { 32, 40, 288, 288, 288, 64, 32, 64, 36, 40 };
int filtermodsizetable[10] = { 4, 8, 4, 4, 8, 8, 4, 8, 4, 4 };
int SNDMIXfxv2inited = 0;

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
    sndmix.Unknown14 = value; // where the effect send goes (the IOP's buffer)
}
#endif

INCLUDE_ASM("snd/mix/sfxrevc", MIX_getwetbuffer);
#ifdef SKIP_ASM
void* MIX_getwetbuffer(void) {
    return &sndfx;
}
#endif

INCLUDE_ASM("snd/mix/sfxrevc", remap__Fiii);
#ifdef SKIP_ASM
// A table lookup with 1-based indices.
int remap(int first, int second, int third)
{
    return mapchannel[first - 1][second - 1][third - 1];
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
    char* buffer;

    memset(done, 0, 0x18);
    if (sndmix.Unknown14 != 0) {
        SNDI_memcpy((void*)sndmix.Unknown14, &sndfx, frames * 4);
        memset(&sndfx, 0, frames * 4);
        return;
    }
    buffer = (char*)&sndfx;
    scratch = sndmix.ptempbuf[0];
    wet = sndmix.ptempbuf[1];
    if (++*(int*)(buffer + 0x1800) >= 3000) {
        return;
    }
    if (SNDI_getb((char*)pheaderinfo + (validstructoutputs * 4 + 4), 4) != 0) {
        SFILTER_initSOURCE((SRCSTATE*)pfilterlist[sndfxnumrecords], buffer);
        for (i = 0; i < sndmix.mc.outputchannels; i++) {
            if (done[i] != 0)
                continue;
            node = phead[i + 1];
            if (node == 0)
                continue;
            node->filterfn(node, frames, scratch, wet, i + 1);
            sndmix.mix(frames, wet, sndmix.pmixbuf[i], 1.0f);
            done[i] = 1;
            route = &tablecopyto[validstructoutputs - 1][sndmix.mc.outputchannels - 1][i][0];
            for (j = 0; j < sndmix.mc.outputchannels; j++, route++) {
                if (*route >= 0) {
                    sndmix.mix(frames, wet, sndmix.pmixbuf[*route], 1.0f);
                    done[*route] = 1;
                }
            }
        }
    }
    memset(&sndfx, 0, frames * 4);
}
#endif

INCLUDE_ASM("snd/mix/sfxrevc", SNDMIXI_restorefx2__Fv);
#ifdef SKIP_ASM
// Shuts the sound effects down (MOH Frontline's SNDMIXI_restorefx2, same body): runs each filter's restore
// callback and frees it, frees the filter list and the output heads, and clears the module and connection lists,
// the init flag and the send buffer. The hoisted %hi registers depend on the globals' real names (PRE hashes the
// symbol string) and on the hash table size, which the byte-cast count address sets; see
// docs/problematic_functions.md.
void SNDMIXI_restorefx2(void)
{
    int count;
    int i;

    if (SNDMIXfxv2inited == 0) {
        return;
    }
    count = SNDI_getb((char*)pheaderinfo->Counts + (lastoutputchannels - 1) * 4, 4);
    if (count != 0) {
        for (i = 0; i < count; i++) {
            if (pfilterlist[i]->restorefn != 0) {
                pfilterlist[i]->restorefn(pfilterlist[i]);
                pfilterlist[i]->restorefn = 0;
            }
            if (pfilterlist[i] != 0) {
                SNDMEMI_free(pfilterlist[i]);
                pfilterlist[i] = 0;
            }
        }
    }
    if (pfilterlist != 0) {
        SNDMEMI_free(pfilterlist);
        pfilterlist = 0;
    }
    for (i = 0; i < 6; i++) {
        if (phead[i] != 0) {
            phead[i] = 0;
        }
    }
    if (phead != 0) {
        SNDMEMI_free(phead);
        phead = 0;
    }
    modlist = 0;
    conlist = 0;
    pconhead = 0;
    plisthead = 0;
    SNDMIXfxv2inited = 0;
    memset(&sndfx, 0, 0x800);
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
    pheaderinfo = &filehead;
    phead = (SFILTERNODE**)SNDMEMI_allocz(0x1C);
    memset(phead, 0, 0x1C);
    last = validstructoutputs - 1;
    plisthead = modlist;
    pconhead = conlist;
    {
        SFILTERNODE*** effects = &pfilterlist;
        count = SNDI_getb((char*)pheaderinfo + (last * 4 + 8), 4);
        *effects = (SFILTERNODE**)SNDMEMI_allocz(count * 4);
    }
    record = plisthead;
    for (i = 0; i < count; i++) {
        int values[4];
        pfilterlist[i] = (SFILTERNODE*)SNDMEMI_allocz(filtersizetable[record[0]]);
        memset(pfilterlist[i], 0, filtersizetable[record[0]]);
        memset(values, 0, sizeof(values));
        switch (record[0]) {
        case 0:
            SFILTER_createSOURCE((SRCSTATE*)pfilterlist[i]);
            break;
        case 1: {
            void* effect = pfilterlist[i];
            values[0] = SNDI_getb(record + 4, 2) << 8;
            values[1] = rate << 8;
            values[2] = SNDI_getb(record + 6, 2);
            SFILTER_createLPFRC((LPFRCSTATE*)effect);
            SFILTER_modifyLPFRC((LPFRCSTATE*)effect, values);
            break;
        }
        case 2: {
            void* effect = pfilterlist[i];
            values[0] = SNDI_getb(record + 2, 2) << 8;
            values[1] = rate << 8;
            SFILTER_createLPFFIR8((LPFSTATE*)effect);
            SFILTER_modifyLPFFIR8((LPFSTATE*)effect, values);
            break;
        }
        case 3: {
            void* effect = pfilterlist[i];
            values[0] = SNDI_getb(record + 2, 2) << 8;
            values[1] = rate << 8;
            SFILTER_createHPFFIR8(effect);
            SFILTER_modifyHPFFIR8(effect, values);
            break;
        }
        case 4: {
            void* effect = pfilterlist[i];
            values[0] = SNDI_getb(record + 4, 2) << 8;
            values[1] = SNDI_getb(record + 6, 2) << 8;
            values[2] = rate << 8;
            SFILTER_createBPFFIR8((BPFSTATE*)effect);
            SFILTER_modifyBPFFIR8((BPFSTATE*)effect, values);
            break;
        }
        case 5: {
            void* effect = pfilterlist[i];
            values[0] = SNDI_getb(record + 2, 2) << 8;
            values[1] = rate << 8;
            values[2] = SNDI_getb(record + 4, 2) << 8;
            values[3] = SNDI_getb(record + 6, 2);
            SFILTER_createRESON((RESONSTATE*)effect);
            SFILTER_modifyRESON((RESONSTATE*)effect, values);
            break;
        }
        case 6: {
            void* effect = pfilterlist[i];
            values[0] = SNDI_getb(record + 2, 2);
            SFILTER_createAMPLF((AMPLFSTATE*)effect);
            SFILTER_modifyAMPLF((AMPLFSTATE*)effect, values);
            break;
        }
        case 7: {
            void* effect = pfilterlist[i];
            values[0] = SNDI_getb(record + 2, 2);
            values[1] = rate << 8;
            values[2] = SNDI_getb(record + 4, 2) << 8;
            SFILTER_createECHO((ECHOSTATE*)effect);
            SFILTER_modifyECHO((ECHOSTATE*)effect, values);
            break;
        }
        case 8:
            SFILTER_createMIX((MIXERSTATE*)pfilterlist[i]);
            break;
        case 9:
            SFILTER_createSPLIT((SPLITSTATE*)pfilterlist[i]);
            break;
        }
        if (record[1]) {
            if (record[0] == 9 && pheaderinfo->ver > 10) {
                unsigned char channels = record[1];
                phead[remap(validstructoutputs, sndmix.mc.outputchannels, channels & 0xF)] = pfilterlist[i];
                phead[remap(validstructoutputs, sndmix.mc.outputchannels, channels >> 4)] = pfilterlist[i];
            } else {
                phead[remap(validstructoutputs, sndmix.mc.outputchannels, record[1])] = pfilterlist[i];
            }
        }
        record += filtermodsizetable[record[0]];
    }
    {
        unsigned char* link = pconhead;
        for (i = 0; i < SNDI_getb((char*)pheaderinfo + (last * 4 + 0x20), 4); i++) {
            SFILTER_connect(pfilterlist[SNDI_getb(link, 4)], pfilterlist[SNDI_getb(link + 4, 4)], link[8],
                          link[9]);
            link += 0xC;
        }
    }
    sndfx.Idle = 3000;
    memset(&sndfx, 0, 0x800);
    sndfxnumrecords = 0;
    record = plisthead;
    while (record[0]) {
        record += filtermodsizetable[record[0]];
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
    SNDMIXfxv2inited = 1;
    SNDI_memcpy(&filehead, data, 0x38);
    n = sndmix.mc.outputchannels - 1;
    if (SNDI_getb(&filehead.Counts[n], 4) != 0) {
        validstructoutputs = sndmix.mc.outputchannels;
    } else {
        while (SNDI_getb(&filehead.Counts[n], 4) == 0) {
            n--;
        }
        validstructoutputs = n + 1;
    }
    lastoutputchannels = validstructoutputs;
    for (i = 0; i < n; i++) {
        k = SNDI_getb(&filehead.Counts[i], 4);
        for (j = 0; j < k; j++) {
            nodeCursor += filtermodsizetable[*nodeCursor];
        }
        nodeCursor += SNDI_getb(&filehead.Counts[i + 6], 4) * 12;
    }
    modlist = nodeCursor;
    k = SNDI_getb(&filehead.Counts[n], 4);
    for (j = 0; j < k; j++) {
        nodeCursor += filtermodsizetable[*nodeCursor];
    }
    conlist = nodeCursor;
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
    int* dst = (int*)sndmix.Unknown14;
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
                         : "r"(n), "r"(sndfx.Samples), "r"(dst)
                         : "$4", "$5", "$6", "$8", "memory");
    }
}
#endif
