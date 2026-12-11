#include "common.h"
#include "snd.h"
#include <string.h>


INCLUDE_ASM("snd/mix/sfmixer", SFILTER_mixer__FPviT0T0i);
#ifdef SKIP_ASM

// Filter-graph callback of the mixer node (FIFA 2005 sfmixer.o): grows the scratch
// buffer to n floats, pulls n frames from the first input into dst and from the second into the scratch buffer (a
// result of 0 or less from either is returned as is), then a hand-written VU0 loop adds the scratch buffer into dst,
// 16 floats per pass.
int SFILTER_mixer(void* pstate, int n, void* src, void* dst, int requester)
{
    MIXERSTATE* self = (MIXERSTATE*)pstate;
    int inputResult;
    if (self->ScratchFrames < n) {
        if (self->Scratch)
            SNDMEMI_free(self->Scratch);
        self->ScratchFrames = n;
        self->Scratch = (float*)SNDMEMI_allocz(n << 2);
    }
    inputResult = self->sfn.pfnnext->filterfn(self->sfn.pfnnext, n, src, dst, 1);
    if (inputResult <= 0)
        return inputResult;
    inputResult = self->sfn.pfnnext2->filterfn(self->sfn.pfnnext2, n, src, self->Scratch, 2);
    if (inputResult <= 0)
        return inputResult;
    {
        __asm__ volatile(".set push\n\t"
                         ".set noreorder\n\t"
                         ".set noat\n\t"
                         "move $4, %0\n\t"
                         "sll $4, $4, 2\n\t"
                         "move $5, %1\n\t"
                         "move $6, %2\n\t"
                         "add $4, $4, $5\n"
                         "1:\n\t"
                         "lqc2 $vf2, 0x0($5)\n\t"
                         "lqc2 $vf3, 0x10($5)\n\t"
                         "lqc2 $vf4, 0x20($5)\n\t"
                         "lqc2 $vf5, 0x30($5)\n\t"
                         "lqc2 $vf6, 0x0($6)\n\t"
                         "lqc2 $vf7, 0x10($6)\n\t"
                         "lqc2 $vf8, 0x20($6)\n\t"
                         "lqc2 $vf9, 0x30($6)\n\t"
                         "addi $5, $5, 0x40\n\t"
                         "vadd.xyzw $vf6, $vf6, $vf2\n\t"
                         "vadd.xyzw $vf7, $vf7, $vf3\n\t"
                         "vadd.xyzw $vf8, $vf8, $vf4\n\t"
                         "vadd.xyzw $vf9, $vf9, $vf5\n\t"
                         "sqc2 $vf6, 0x0($6)\n\t"
                         "sqc2 $vf7, 0x10($6)\n\t"
                         "sqc2 $vf8, 0x20($6)\n\t"
                         "sqc2 $vf9, 0x30($6)\n\t"
                         "bne $4, $5, 1b\n\t"
                         "addi $6, $6, 0x40\n\t"
                         ".set pop\n"
                         :
                         : "r"(n), "r"(self->Scratch), "r"(dst)
                         : "$4", "$5", "$6", "memory");
    }
    return n;
}
#endif

INCLUDE_ASM("snd/mix/sfmixer", SFILTER_mixerrestore__FPv);
#ifdef SKIP_ASM
void SFILTER_mixerrestore(void* pstate) {
    MIXERSTATE* obj = (MIXERSTATE*)pstate;
    if (obj->Scratch != 0) {
        SNDMEMI_free(obj->Scratch);
    }
}
#endif

INCLUDE_ASM("snd/mix/sfmixer", SFILTER_createMIX__FP10MIXERSTATE);
#ifdef SKIP_ASM
int SFILTER_createMIX(MIXERSTATE* object)
{
    object->sfn.restorefn = SFILTER_mixerrestore;
    object->sfn.filterfn = SFILTER_mixer;
    object->sfn.pfnnext = 0;
    object->sfn.pfnnext2 = 0;
    object->sfn.pfnprev1 = 0;
    object->sfn.pfnprev2 = 0;
    object->sfn.clean = 0;
    object->Scratch = 0;
    object->ScratchFrames = 0;
    return 0;
}
#endif
