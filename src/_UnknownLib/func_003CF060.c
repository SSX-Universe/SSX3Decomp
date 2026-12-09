#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003CF060", func_003CF060);
#ifdef SKIP_ASM
// Only what this function uses is declared (no source names): a filter node and its input node.
struct tUnknownFilterNode;
typedef int (*tUnknownFilterFn)(struct tUnknownFilterNode* node, int frames, float* dst, float* src, int requester);
typedef struct tUnknownFilterNode {
    tUnknownFilterFn Process;       // 0x00
    char Unknown04[4];
    struct tUnknownFilterNode* Input; // 0x08
    char Unknown0C[0xE];
    unsigned char Requester;        // 0x1A
    char Unknown1B;
    float Gain;                     // 0x1C
} tUnknownFilterNode;

// Filter-graph callback of the gain node (SFILTER_amplf in DevvyDont's decomp; name kept func_): pulls n frames from
// its input node and scales them by the node's gain. A result of 0 or less from the input is returned as is;
// otherwise a hand-written VU0 loop writes dst[k] = src[k] * gain, 16 floats per pass (it scales all n frames, which
// must be a multiple of 16).
int func_003CF060(tUnknownFilterNode* self, int n, float* src, float* dst)
{
    if (self->Input) {
        int inputResult = self->Input->Process(self->Input, n, dst, src, self->Requester);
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
                     : "r"(n), "r"(src), "r"(dst), "f"(self->Gain)
                     : "$2", "$4", "$6", "$7", "memory");
    return n;
}
#endif
