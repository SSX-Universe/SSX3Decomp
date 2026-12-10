#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003CF7D0", func_003CF7D0);
#ifdef SKIP_ASM
// The echo node and its input node; only what this function uses is declared.
struct tUnknownEchoNode;
typedef int (*tUnknownEchoFn)(struct tUnknownEchoNode* node, int frames, float* dst, float* src, int requester);
typedef struct tUnknownEchoNode {
    tUnknownEchoFn Process;           // 0x00
    char Unknown04[4];
    struct tUnknownEchoNode* Input;   // 0x08: the node feeding it
    char Unknown0C[0xE];
    unsigned char Requester;          // 0x1A
    char Unknown1B;
    float* Delay;                     // 0x1C: the circular delay line
    char Unknown20[4];
    int Position;                     // 0x24
    int Length;                       // 0x28: its length in samples
    char Unknown2C[4];
    float Levels[4];                  // 0x30: feedback, and its negative
} tUnknownEchoNode;

// Filter-graph callback of the echo node (SFILTER_echo in the DevvyDont decomp; name kept func_): pulls frames from its
// input, then in chunks that stop at the end of the circular delay line a VU0 loop computes per sample
// d' = d * k.x + in, out = d' * k.y + d, writing d' back into the line and out to dst. It processes the full n even
// when the input produced fewer frames; chunks must be multiples of 16.
int func_003CF7D0(tUnknownEchoNode* self, int n, float* srcBuf, float* dstBuf)
{
    float* src;
    float* dst;
    int rem;
    int chunk;
    if (self->Input) {
        chunk = self->Input->Process(self->Input, n, dstBuf, srcBuf, self->Requester);
        if (chunk <= 0)
            return chunk;
    }
    src = srcBuf;
    dst = dstBuf;
    rem = n;
    if (rem > 0) {
        int size = self->Length;
        do {
            int pos;
            if (!(self->Position < size))
                self->Position = 0;
            pos = self->Position;
            chunk = self->Length - pos;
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
                : : "r"(chunk), "r"(&self->Levels[0]), "r"(self->Delay + pos), "r"(src), "r"(dst)
                : "$4", "$5", "$6", "$7", "$8", "memory");
            self->Position = pos + chunk;
            rem -= chunk;
            src += chunk;
            dst += chunk;
        } while (rem > 0);
    }
    return n;
}
#endif
