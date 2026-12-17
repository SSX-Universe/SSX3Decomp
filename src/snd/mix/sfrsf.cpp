#include "common.h"
#include "sndfilter.h"

INCLUDE_ASM("snd/mix/sfrsf", SFILTER_rsfsetpitch__FP8RSFSTATEi);
#ifdef SKIP_ASM
void SFILTER_rsfsetpitch(RSFSTATE* prss, int incrementor)
{
    prss->incr16_16 = incrementor;
}
#endif

// The source had nothing: clears the history and passes its result on.
static inline int SFILTER_rsfsilent(RSFSTATE* self, int n)
{
    if (!self->firstdone) {
        self->firstdone = 1;
    }
    *(int*)&self->history[0] = 0;
    *(int*)&self->history[1] = 0;
    *(int*)&self->history[2] = 0;
    *(int*)&self->history[3] = 0;
    return n;
}

INCLUDE_ASM("snd/mix/sfrsf", SFILTER_rsf__FPviT0T0i);
#ifdef SKIP_ASM
// EA sound library (C, hand-written MMI/VU0).
// Produces count samples into out, resampling the source linearly (four vectors a pass with VU0) when the step
// is not 1.0. work is scratch for the input. Returns count, or what the source returned when it had nothing.
int SFILTER_rsf(void* pstate, int outputframes, void* psrcp, void* pdstp, int requester)
{
    RSFSTATE* self = (RSFSTATE*)pstate;
    float* work = (float*)psrcp;
    float* out = (float*)pdstp;
    float* last;
    int n = outputframes;
    int need;
    int i;

    if (self->incr16_16 == 0x10000) {
        need = outputframes;
        if (!self->firstdone) {
            need = outputframes + (4 - self->centersample);
        } else {
            for (i = 0; i < 4 - self->centersample; i++) {
                *out++ = self->history[i + self->centersample];
            }
        }
        if (self->sfn.pfnnext) {
            n = self->sfn.pfnnext->filterfn(self->sfn.pfnnext, need, work, out, self->sfn.requester);
        }
        if (n <= 0) {
            return SFILTER_rsfsilent(self, n);
        }
        if (!self->firstdone) {
            self->firstdone = 1;
            last = out + (outputframes - self->centersample);
        } else {
            last = out + (outputframes - 4);
        }
        self->history[0] = last[0];
        self->history[1] = last[1];
        self->history[2] = last[2];
        self->history[3] = last[3];
        return outputframes;
    }

    need = (unsigned int)(self->incr16_16 * outputframes + self->acc16_16) >> 16;
    if (!self->firstdone) {
        need = need + (4 - self->centersample);
        for (i = 0; i < self->centersample; i++) {
            *(int*)work = 0;
            work++;
        }
    } else {
        work[0] = self->history[0];
        work[1] = self->history[1];
        work[2] = self->history[2];
        work[3] = self->history[3];
        work += 4;
    }
    if (need > 0 && self->sfn.pfnnext) {
        n = self->sfn.pfnnext->filterfn(self->sfn.pfnnext, need, out, work, self->sfn.requester);
        if (n <= 0) {
            return SFILTER_rsfsilent(self, n);
        }
    }
    if (self->firstdone) {
        work -= 4 - self->centersample;
    } else {
        self->firstdone = 1;
    }
    __asm__ __volatile__(
        ".set noreorder\n\t"
        "daddu $4, %0, $0\n\t"
        "daddu $5, %1, $0\n\t"
        "daddu $6, %2, $0\n\t"
        "daddu $7, %3, $0\n\t"
        "lw $10, 0x1C($4)\n\t"
        "sll $8, $10, 2\n\t"
        "pextlw $8, $8, $8\n\t"
        "pextlw $8, $8, $8\n\t"
        "sll $11, $10, 1\n\t"
        "add $12, $11, $10\n\t"
        "pextlw $9, $11, $0\n\t"
        "pextlw $14, $12, $10\n\t"
        "pextlw $9, $14, $9\n\t"
        "paddw $10, $9, $8\n\t"
        "paddw $11, $10, $8\n\t"
        "paddw $12, $11, $8\n\t"
        "psllw $8, $8, 2\n\t"
        "lw $13, 0x20($4)\n\t"
        "pextlw $13, $13, $13\n\t"
        "pextlw $13, $13, $13\n\t"
        "lui $14, 0x3780\n\t"
        "qmtc2.ni $14, $vf1\n\t"
        "sll $5, $5, 2\n\t"
        "add $5, $5, $7\n\t"
        "mtsab $0, 0x4\n\t"
        "1:\n\t"
        "paddw $14, $13, $9\n\t"
        "paddw $15, $13, $10\n\t"
        "paddw $16, $13, $11\n\t"
        "paddw $17, $13, $12\n\t"
        "paddw $13, $13, $8\n\t"
        "pinteh $18, $0, $14\n\t"
        "pinteh $19, $0, $15\n\t"
        "pinteh $20, $0, $16\n\t"
        "pinteh $21, $0, $17\n\t"
        "qmtc2.ni $18, $vf2\n\t"
        "qmtc2.ni $19, $vf3\n\t"
        "qmtc2.ni $20, $vf4\n\t"
        "qmtc2.ni $21, $vf5\n\t"
        "vitof0.xyzw $vf2, $vf2\n\t"
        "vitof0.xyzw $vf3, $vf3\n\t"
        "pextlw $18, $6, $6\n\t"
        "vitof0.xyzw $vf4, $vf4\n\t"
        "vitof0.xyzw $vf5, $vf5\n\t"
        "vmulx.xyzw $vf2, $vf2, $vf1x\n\t"
        "vmulx.xyzw $vf3, $vf3, $vf1x\n\t"
        "pextlw $18, $18, $18\n\t"
        "vmulx.xyzw $vf4, $vf4, $vf1x\n\t"
        "vmulx.xyzw $vf5, $vf5, $vf1x\n\t"
        "psrlw $14, $14, 16\n\t"
        "psrlw $15, $15, 16\n\t"
        "psrlw $16, $16, 16\n\t"
        "psrlw $17, $17, 16\n\t"
        "psllw $14, $14, 2\n\t"
        "psllw $15, $15, 2\n\t"
        "psllw $16, $16, 2\n\t"
        "psllw $17, $17, 2\n\t"
        "paddw $14, $14, $18\n\t"
        "paddw $15, $15, $18\n\t"
        "paddw $16, $16, $18\n\t"
        "paddw $17, $17, $18\n\t"
        "qfsrv $18, $0, $14\n\t"
        "lw $19, 0x0($14)\n\t"
        "lw $20, 0x4($14)\n\t"
        "qfsrv $14, $0, $18\n\t"
        "lw $21, 0x0($18)\n\t"
        "lw $22, 0x4($18)\n\t"
        "dsrl32 $18, $14, 0\n\t"
        "lw $23, 0x0($14)\n\t"
        "lw $24, 0x4($14)\n\t"
        "pextlw $19, $23, $19\n\t"
        "lw $23, 0x0($18)\n\t"
        "lw $14, 0x4($18)\n\t"
        "pextlw $20, $24, $20\n\t"
        "pextlw $21, $23, $21\n\t"
        "pextlw $22, $14, $22\n\t"
        "pextlw $19, $21, $19\n\t"
        "pextlw $20, $22, $20\n\t"
        "qmtc2.ni $19, $vf6\n\t"
        "qmtc2.ni $20, $vf10\n\t"
        "qfsrv $18, $0, $15\n\t"
        "lw $19, 0x0($15)\n\t"
        "lw $20, 0x4($15)\n\t"
        "qfsrv $15, $0, $18\n\t"
        "lw $21, 0x0($18)\n\t"
        "lw $22, 0x4($18)\n\t"
        "dsrl32 $18, $15, 0\n\t"
        "lw $23, 0x0($15)\n\t"
        "lw $24, 0x4($15)\n\t"
        "pextlw $19, $23, $19\n\t"
        "lw $23, 0x0($18)\n\t"
        "lw $14, 0x4($18)\n\t"
        "pextlw $20, $24, $20\n\t"
        "pextlw $21, $23, $21\n\t"
        "pextlw $22, $14, $22\n\t"
        "pextlw $19, $21, $19\n\t"
        "pextlw $20, $22, $20\n\t"
        "qmtc2.ni $19, $vf7\n\t"
        "qmtc2.ni $20, $vf11\n\t"
        "qfsrv $18, $0, $16\n\t"
        "lw $19, 0x0($16)\n\t"
        "lw $20, 0x4($16)\n\t"
        "qfsrv $16, $0, $18\n\t"
        "lw $21, 0x0($18)\n\t"
        "lw $22, 0x4($18)\n\t"
        "dsrl32 $18, $16, 0\n\t"
        "lw $23, 0x0($16)\n\t"
        "lw $24, 0x4($16)\n\t"
        "pextlw $19, $23, $19\n\t"
        "lw $23, 0x0($18)\n\t"
        "lw $14, 0x4($18)\n\t"
        "pextlw $20, $24, $20\n\t"
        "pextlw $21, $23, $21\n\t"
        "pextlw $22, $14, $22\n\t"
        "pextlw $19, $21, $19\n\t"
        "pextlw $20, $22, $20\n\t"
        "qmtc2.ni $19, $vf8\n\t"
        "qmtc2.ni $20, $vf12\n\t"
        "qfsrv $18, $0, $17\n\t"
        "lw $19, 0x0($17)\n\t"
        "lw $20, 0x4($17)\n\t"
        "qfsrv $17, $0, $18\n\t"
        "lw $21, 0x0($18)\n\t"
        "lw $22, 0x4($18)\n\t"
        "dsrl32 $18, $17, 0\n\t"
        "lw $23, 0x0($17)\n\t"
        "lw $24, 0x4($17)\n\t"
        "pextlw $19, $23, $19\n\t"
        "lw $23, 0x0($18)\n\t"
        "lw $14, 0x4($18)\n\t"
        "pextlw $20, $24, $20\n\t"
        "pextlw $21, $23, $21\n\t"
        "pextlw $22, $14, $22\n\t"
        "pextlw $19, $21, $19\n\t"
        "pextlw $20, $22, $20\n\t"
        "qmtc2.ni $19, $vf9\n\t"
        "qmtc2.ni $20, $vf13\n\t"
        "addi $7, $7, 0x40\n\t"
        "vsub.xyzw $vf10, $vf10, $vf6\n\t"
        "vsub.xyzw $vf11, $vf11, $vf7\n\t"
        "vsub.xyzw $vf12, $vf12, $vf8\n\t"
        "vsub.xyzw $vf13, $vf13, $vf9\n\t"
        "vmul.xyzw $vf10, $vf10, $vf2\n\t"
        "vmul.xyzw $vf11, $vf11, $vf3\n\t"
        "vmul.xyzw $vf12, $vf12, $vf4\n\t"
        "vmul.xyzw $vf13, $vf13, $vf5\n\t"
        "vadd.xyzw $vf10, $vf10, $vf6\n\t"
        "vadd.xyzw $vf11, $vf11, $vf7\n\t"
        "vadd.xyzw $vf12, $vf12, $vf8\n\t"
        "vadd.xyzw $vf13, $vf13, $vf9\n\t"
        "sqc2 $vf10, -0x40($7)\n\t"
        "sqc2 $vf11, -0x30($7)\n\t"
        "sqc2 $vf12, -0x20($7)\n\t"
        "bne $5, $7, 1b\n\t"
        "sqc2 $vf13, -0x10($7)\n\t"
        "sw $13, 0x20($4)\n\t"
        ".set reorder"
        // No "memory" clobber: retail returns count from the register the asm got it in (reload_cse only knows
        // that register still equals count's stack slot when the asm doesn't clobber memory).
        :
        : "r"(self), "r"(outputframes), "r"(work), "r"(out)
        : "$4", "$5", "$6", "$7", "$8", "$9", "$10", "$11", "$12", "$13", "$14", "$15", "$16", "$17", "$18",
          "$19", "$20", "$21", "$22", "$23", "$24");
    last = work + (((unsigned int)self->acc16_16 >> 16) - self->centersample);
    self->history[0] = last[0];
    self->history[1] = last[1];
    self->history[2] = last[2];
    self->history[3] = last[3];
    self->acc16_16 &= 0xFFFF;
    return outputframes;
}
#endif

INCLUDE_ASM("snd/mix/sfrsf", SFILTER_rsfinit__FP8RSFSTATEii);
#ifdef SKIP_ASM
// cpu and method are unused on the PS2.
void SFILTER_rsfinit(RSFSTATE* prss, int cpu, int method)
{
    int i;
    prss->sfn.filterfn = SFILTER_rsf;
    prss->sfn.restorefn = 0;
    prss->acc16_16 = 0;
    prss->firstdone = 0;
    prss->centersample = 0;
    for (i = 3; i >= 0; i--) {
        *(int*)&prss->history[i] = 0;
    }
}
#endif
