#include "common.h"
#include "snd.h"
#include <string.h>

INCLUDE_ASM("snd/mix/sfamplf", SFILTER_amplf__FPviT0T0i);
#ifdef SKIP_ASM
// Filter-graph callback of the gain node (FIFA 2005 sfamplf.o): pulls n frames from
// its input node and scales them by the node's gain. A result of 0 or less from the input is returned as is;
// otherwise a hand-written VU0 loop writes dst[k] = src[k] * gain, 16 floats per pass (it scales all n frames, which
// must be a multiple of 16).
int SFILTER_amplf(void* pstate, int n, void* psrc, void* pdst, int requester)
{
    AMPLFSTATE* self = (AMPLFSTATE*)pstate;
    float* src = (float*)psrc;
    float* dst = (float*)pdst;
    if (self->sfn.pfnnext) {
        int inputResult = self->sfn.pfnnext->filterfn(self->sfn.pfnnext, n, dst, src, self->sfn.requester);
        if (inputResult <= 0) {
            return inputResult;
        }
    }
    __asm__ volatile(".set push\n\t"
                     ".set noreorder\n\t"
                     ".set noat\n\t"
                     "mfc1 $2, %3\n\t"
                     "move $4, %0\n\t"
                     "qmtc2.ni $2, $vf1\n\t"
                     "sll $4, $4, 2\n\t"
                     "move $6, %1\n\t"
                     "move $7, %2\n\t"
                     "add $4, $4, $6\n"
                     "1:\n\t"
                     "lqc2 $vf2, 0x0($6)\n\t"
                     "lqc2 $vf3, 0x10($6)\n\t"
                     "lqc2 $vf4, 0x20($6)\n\t"
                     "lqc2 $vf5, 0x30($6)\n\t"
                     "addi $6, $6, 0x40\n\t"
                     "vmulx.xyzw $vf2, $vf2, $vf1x\n\t"
                     "vmulx.xyzw $vf3, $vf3, $vf1x\n\t"
                     "vmulx.xyzw $vf4, $vf4, $vf1x\n\t"
                     "vmulx.xyzw $vf5, $vf5, $vf1x\n\t"
                     "sqc2 $vf2, 0x0($7)\n\t"
                     "sqc2 $vf3, 0x10($7)\n\t"
                     "sqc2 $vf4, 0x20($7)\n\t"
                     "sqc2 $vf5, 0x30($7)\n\t"
                     "bne $4, $6, 1b\n\t"
                     "addi $7, $7, 0x40\n\t"
                     ".set pop\n"
                     :
                     : "r"(n), "r"(src), "r"(dst), "f"(self->gain)
                     : "$2", "$4", "$6", "$7", "memory");
    return n;
}
#endif

INCLUDE_ASM("snd/mix/sfamplf", SFILTER_createAMPLF__FP10AMPLFSTATE);
#ifdef SKIP_ASM
int SFILTER_createAMPLF(AMPLFSTATE* obj) {
    obj->sfn.pfnnext = 0;
    obj->sfn.filterfn = SFILTER_amplf;
    obj->sfn.pfnnext2 = 0;
    obj->sfn.pfnprev1 = 0;
    obj->sfn.pfnprev2 = 0;
    obj->sfn.clean = 0;
    obj->sfn.restorefn = 0;
    obj->gain = 0.0f;
    return 0;
}
#endif

INCLUDE_ASM("snd/mix/sfamplf", SFILTER_modifyAMPLF__FP10AMPLFSTATEPi);
#ifdef SKIP_ASM
void SFILTER_modifyAMPLF(AMPLFSTATE* obj, int* value) {
    obj->gain = *value * (1.0f / 256.0f);
}
#endif
