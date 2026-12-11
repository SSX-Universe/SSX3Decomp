#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003BF800", DTSENC_transform1);
#ifdef SKIP_ASM
// First transform stage of the DTS filterbank on VU0 (DTSENC_transformStage1 in DevvyDont's decomp; name kept func_):
// four passes of a butterfly over mirrored rows (rows 0..3 / 32..35 against the back rows 28..31 / 60..63 of the
// 64-row block), the sums and differences stored back in place. One hand-written block with its own back pointer ($5)
// and counter ($2), as the retail loop keeps them in a1 and v0.
void DTSENC_transform1(void* src)
{
    __asm__ volatile(".set noreorder
"
                     "addiu      $2, $0, 4
"
                     "addiu      $5, %0, 0x1F0
"
                     "1:
"
                     "lqc2       $vf9, 0x200(%0)
"
                     "lqc2       $vf10, 0x210(%0)
"
                     "lqc2       $vf11, 0x220(%0)
"
                     "lqc2       $vf12, 0x230(%0)
"
                     "lqc2       $vf13, 0x1d0($5)
"
                     "lqc2       $vf14, 0x1e0($5)
"
                     "lqc2       $vf15, 0x1f0($5)
"
                     "lqc2       $vf16, 0x200($5)
"
                     "lqc2       $vf1, 0x0(%0)
"
                     "lqc2       $vf2, 0x10(%0)
"
                     "lqc2       $vf3, 0x20(%0)
"
                     "lqc2       $vf4, 0x30(%0)
"
                     "lqc2       $vf5, -0x30($5)
"
                     "lqc2       $vf6, -0x20($5)
"
                     "lqc2       $vf7, -0x10($5)
"
                     "lqc2       $vf8, 0x0($5)
"
                     "vadd.xyzw  $vf16, $vf9, $vf16
"
                     "vadd.xyzw  $vf15, $vf10, $vf15
"
                     "vadd.xyzw  $vf14, $vf11, $vf14
"
                     "vadd.xyzw  $vf13, $vf12, $vf13
"
                     "vsub.xyzw  $vf9, $vf1, $vf8
"
                     "vsub.xyzw  $vf10, $vf2, $vf7
"
                     "vsub.xyzw  $vf11, $vf3, $vf6
"
                     "vsub.xyzw  $vf12, $vf4, $vf5
"
                     "vsub.xyzw  $vf8, $vf8, $vf1
"
                     "vsub.xyzw  $vf7, $vf7, $vf2
"
                     "vsub.xyzw  $vf6, $vf6, $vf3
"
                     "vsub.xyzw  $vf5, $vf5, $vf4
"
                     "vsub.xyzw  $vf1, $vf9, $vf16
"
                     "vsub.xyzw  $vf2, $vf10, $vf15
"
                     "vsub.xyzw  $vf3, $vf11, $vf14
"
                     "vsub.xyzw  $vf4, $vf12, $vf13
"
                     "vsub.xyzw  $vf8, $vf8, $vf16
"
                     "vsub.xyzw  $vf7, $vf7, $vf15
"
                     "vsub.xyzw  $vf6, $vf6, $vf14
"
                     "vsub.xyzw  $vf5, $vf5, $vf13
"
                     "sqc2       $vf1, 0x0(%0)
"
                     "sqc2       $vf2, 0x10(%0)
"
                     "sqc2       $vf3, 0x20(%0)
"
                     "sqc2       $vf4, 0x30(%0)
"
                     "sqc2       $vf5, -0x30($5)
"
                     "sqc2       $vf6, -0x20($5)
"
                     "addiu      $2, $2, -1
"
                     "sqc2       $vf7, -0x10($5)
"
                     "addiu      %0, %0, 0x40
"
                     "sqc2       $vf8, 0x0($5)
"
                     "bnez       $2, 1b
"
                     "addiu      $5, $5, -0x40
"
                     ".set reorder
"
                     : "+r"(src)
                     :
                     : "$2", "$5", "memory");
}
#endif
