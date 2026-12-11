#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003CBB78", MIXI_mixscaled__FiPfT1f);
#ifdef SKIP_ASM
// Adds a block of float samples, scaled, into another: dst[k] += src[k] * scale, 16 floats per pass on VU0 (MIXI_mixScaled
// in DevvyDont's decomp; name kept func_; the mixer installs it as its mix function). Retail is a hand-written loop (trapping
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
