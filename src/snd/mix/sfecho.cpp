#include "common.h"
#include "snd.h"
#include <string.h>


INCLUDE_ASM("snd/mix/sfecho", SFILTER_echo__FPviT0T0i);
#ifdef SKIP_ASM

// Filter-graph callback of the echo node (FIFA 2005 sfecho.o): pulls frames from its
// input, then in chunks that stop at the end of the circular delay line a VU0 loop computes per sample
// d' = d * k.x + in, out = d' * k.y + d, writing d' back into the line and out to dst. It processes the full n even
// when the input produced fewer frames; chunks must be multiples of 16.
int SFILTER_echo(void* pstate, int n, void* psrc, void* pdst, int requester)
{
    ECHOSTATE* self = (ECHOSTATE*)pstate;
    float* srcBuf = (float*)psrc;
    float* dstBuf = (float*)pdst;
    float* src;
    float* dst;
    int rem;
    int chunk;
    if (self->sfn.pfnnext) {
        chunk = self->sfn.pfnnext->filterfn(self->sfn.pfnnext, n, dstBuf, srcBuf, self->sfn.requester);
        if (chunk <= 0)
            return chunk;
    }
    src = srcBuf;
    dst = dstBuf;
    rem = n;
    if (rem > 0) {
        int size = self->bufsamples;
        do {
            int pos;
            if (!(self->sampleindex < size))
                self->sampleindex = 0;
            pos = self->sampleindex;
            chunk = self->bufsamples - pos;
            if (rem < chunk)
                chunk = rem;
            __asm__ volatile(
                ".set push\n\t"
                ".set noreorder\n\t"
                ".set noat\n\t"
                "move $6, %0\n\t"
                "move $4, %1\n\t"
                "move $5, %2\n\t"
                "sll $6, $6, 2\n\t"
                "move $7, %3\n\t"
                "move $8, %4\n\t"
                "add $6, $6, $7\n\t"
                "lqc2 $vf1, 0x0($4)\n"
                "1:\n\t"
                "lqc2 $vf4, 0x0($5)\n\t"
                "lqc2 $vf5, 0x10($5)\n\t"
                "lqc2 $vf6, 0x20($5)\n\t"
                "lqc2 $vf7, 0x30($5)\n\t"
                "lqc2 $vf8, 0x0($7)\n\t"
                "lqc2 $vf9, 0x10($7)\n\t"
                "lqc2 $vf10, 0x20($7)\n\t"
                "lqc2 $vf11, 0x30($7)\n\t"
                "vmulx.xyzw $vf12, $vf4, $vf1x\n\t"
                "vmulx.xyzw $vf13, $vf5, $vf1x\n\t"
                "vmulx.xyzw $vf14, $vf6, $vf1x\n\t"
                "vmulx.xyzw $vf15, $vf7, $vf1x\n\t"
                "vadd.xyzw $vf12, $vf12, $vf8\n\t"
                "vadd.xyzw $vf13, $vf13, $vf9\n\t"
                "vadd.xyzw $vf14, $vf14, $vf10\n\t"
                "vadd.xyzw $vf15, $vf15, $vf11\n\t"
                "vmuly.xyzw $vf8, $vf12, $vf1y\n\t"
                "vmuly.xyzw $vf9, $vf13, $vf1y\n\t"
                "vmuly.xyzw $vf10, $vf14, $vf1y\n\t"
                "vmuly.xyzw $vf11, $vf15, $vf1y\n\t"
                "vadd.xyzw $vf8, $vf8, $vf4\n\t"
                "vadd.xyzw $vf9, $vf9, $vf5\n\t"
                "vadd.xyzw $vf10, $vf10, $vf6\n\t"
                "vadd.xyzw $vf11, $vf11, $vf7\n\t"
                "addi $7, $7, 0x40\n\t"
                "addi $8, $8, 0x40\n\t"
                "sqc2 $vf12, 0x0($5)\n\t"
                "sqc2 $vf13, 0x10($5)\n\t"
                "sqc2 $vf14, 0x20($5)\n\t"
                "sqc2 $vf15, 0x30($5)\n\t"
                "sqc2 $vf8, -0x40($8)\n\t"
                "sqc2 $vf9, -0x30($8)\n\t"
                "sqc2 $vf10, -0x20($8)\n\t"
                "sqc2 $vf11, -0x10($8)\n\t"
                "bne $6, $7, 1b\n\t"
                "addi $5, $5, 0x40\n\t"
                ".set pop\n"
                : : "r"(chunk), "r"(&self->fblevels), "r"(self->pdelaybuf + pos), "r"(src), "r"(dst)
                : "$4", "$5", "$6", "$7", "$8", "memory");
            self->sampleindex = pos + chunk;
            rem -= chunk;
            src += chunk;
            dst += chunk;
        } while (rem > 0);
    }
    return n;
}
#endif

INCLUDE_ASM("snd/mix/sfecho", SFILTER_echorestore__FPv);
#ifdef SKIP_ASM
// Frees the delay line, if there is one.
void SFILTER_echorestore(void* pstate)
{
    ECHOSTATE* self = (ECHOSTATE*)pstate;
    if (self->punaligneddelaybuf) {
        SNDMEMI_free(self->punaligneddelaybuf);
        self->punaligneddelaybuf = 0;
        self->pdelaybuf = 0;
    }
}
#endif

INCLUDE_ASM("snd/mix/sfecho", SFILTER_createECHO__FP9ECHOSTATE);
#ifdef SKIP_ASM
int SFILTER_createECHO(ECHOSTATE* self)
{
    self->sfn.restorefn = SFILTER_echorestore;
    self->sfn.filterfn = SFILTER_echo;
    self->sfn.pfnnext = 0;
    self->sfn.pfnnext2 = 0;
    self->sfn.pfnprev1 = 0;
    self->sfn.pfnprev2 = 0;
    self->sfn.clean = 0;
    self->punaligneddelaybuf = 0;
    self->pdelaybuf = 0;
    return 0;
}
#endif

INCLUDE_ASM("snd/mix/sfecho", SFILTER_modifyECHO__FP9ECHOSTATEPi);
#ifdef SKIP_ASM
typedef struct {
    int Unknown00;
    int Unknown04;
    int Unknown08;
} tEchoParams;

void SFILTER_modifyECHO(ECHOSTATE* self, int* pparams)
{
    tEchoParams* params = (tEchoParams*)pparams;
    int first = params->Unknown00 >> 1;
    int second = params->Unknown04 >> 8;
    int third = params->Unknown08 >> 8;
    int words;
    int bytes;
    unsigned int aligned;
    SFILTER_echorestore(self);
    self->fblevels = (float)first * 0.00787401572f;
    self->fbneglevels = -self->fblevels;
    words = SNDI_findmult16(second, third);
    bytes = words << 2;
    self->bufsamples = words;
    self->punaligneddelaybuf = SNDMEMI_allocz(bytes + 0x10);
    aligned = ((unsigned int)self->punaligneddelaybuf + 0xF) >> 4 << 4;
    self->pdelaybuf = (float*)aligned;
    memset((void*)aligned, 0, bytes);
    self->sampleindex = 0;
}
#endif
