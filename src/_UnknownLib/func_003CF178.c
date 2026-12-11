#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003CF178", SFILTER_mixer);
#ifdef SKIP_ASM
// Only what this function uses is declared (no source names): a mixer node and its two input nodes.
struct tUnknownMixNode;
typedef int (*tUnknownMixFn)(struct tUnknownMixNode* node, int frames, void* src, float* dst, int requester);
typedef struct tUnknownMixNode {
    tUnknownMixFn Process;            // 0x00
    char Unknown04[4];
    struct tUnknownMixNode* Input1;   // 0x08
    struct tUnknownMixNode* Input2;   // 0x0C
    char Unknown10[0xC];
    float* Scratch;                   // 0x1C
    int ScratchFrames;                // 0x20
} tUnknownMixNode;

void SNDMEMI_free__FPv(void* memory);
void* SNDMEMI_allocz__Fi(int size);

// Filter-graph callback of the mixer node (SFILTER_mixer in DevvyDont's decomp; name kept func_): grows the scratch
// buffer to n floats, pulls n frames from the first input into dst and from the second into the scratch buffer (a
// result of 0 or less from either is returned as is), then a hand-written VU0 loop adds the scratch buffer into dst,
// 16 floats per pass.
int SFILTER_mixer(tUnknownMixNode* self, int n, void* src, float* dst)
{
    int inputResult;
    if (self->ScratchFrames < n) {
        if (self->Scratch)
            SNDMEMI_free__FPv(self->Scratch);
        self->ScratchFrames = n;
        self->Scratch = SNDMEMI_allocz__Fi(n << 2);
    }
    inputResult = self->Input1->Process(self->Input1, n, src, dst, 1);
    if (inputResult <= 0)
        return inputResult;
    inputResult = self->Input2->Process(self->Input2, n, src, self->Scratch, 2);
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
