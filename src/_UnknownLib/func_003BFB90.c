#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003BFB90", DTSENC_transform5);
#ifdef SKIP_ASM
// Transform stage of the DTS filterbank: pairwise row sums over four blocks of eight vec4 rows on VU0 (DTSENC_transformStage5
// in DevvyDont's decomp; name kept func_). The first block forms vf1+vf2, vf3+vf4, vf2+vf3 and vf6+vf8, the next three
// vf2+vf4 and vf6+vf8, the other rows passing through. One hand-written block, as the retail loop interleaves the
// counter and pointer updates with the stores (the same style as DTSENC_transform2).
void DTSENC_transform5(void* src, void* dst)
{
    int i;
    __asm__ volatile(".set noreorder
"
                     "lqc2       $vf1, 0x0(%1)
"
                     "lqc2       $vf2, 0x10(%1)
"
                     "lqc2       $vf3, 0x20(%1)
"
                     "lqc2       $vf4, 0x30(%1)
"
                     "lqc2       $vf5, 0x40(%1)
"
                     "lqc2       $vf6, 0x50(%1)
"
                     "lqc2       $vf7, 0x60(%1)
"
                     "lqc2       $vf8, 0x70(%1)
"
                     "vadd.xyzw  $vf9, $vf1, $vf2
"
                     "vadd.xyzw  $vf10, $vf3, $vf4
"
                     "vadd.xyzw  $vf11, $vf2, $vf3
"
                     "vadd.xyzw  $vf12, $vf6, $vf8
"
                     "sqc2       $vf9, 0x0(%2)
"
                     "sqc2       $vf10, 0x10(%2)
"
                     "sqc2       $vf1, 0x20(%2)
"
                     "sqc2       $vf11, 0x30(%2)
"
                     "sqc2       $vf5, 0x40(%2)
"
                     "sqc2       $vf7, 0x50(%2)
"
                     "addiu      %0, $0, 3
"
                     "sqc2       $vf6, 0x60(%2)
"
                     "addiu      %1, %1, 0x80
"
                     "sqc2       $vf12, 0x70(%2)
"
                     "addiu      %2, %2, 0x80
"
                     "1:
"
                     "lqc2       $vf1, 0x0(%1)
"
                     "lqc2       $vf2, 0x10(%1)
"
                     "lqc2       $vf3, 0x20(%1)
"
                     "lqc2       $vf4, 0x30(%1)
"
                     "lqc2       $vf5, 0x40(%1)
"
                     "lqc2       $vf6, 0x50(%1)
"
                     "lqc2       $vf7, 0x60(%1)
"
                     "lqc2       $vf8, 0x70(%1)
"
                     "vadd.xyzw  $vf9, $vf2, $vf4
"
                     "vadd.xyzw  $vf10, $vf6, $vf8
"
                     "sqc2       $vf1, 0x0(%2)
"
                     "sqc2       $vf3, 0x10(%2)
"
                     "sqc2       $vf2, 0x20(%2)
"
                     "sqc2       $vf9, 0x30(%2)
"
                     "sqc2       $vf5, 0x40(%2)
"
                     "sqc2       $vf7, 0x50(%2)
"
                     "addiu      %0, %0, -1
"
                     "sqc2       $vf6, 0x60(%2)
"
                     "addiu      %1, %1, 0x80
"
                     "sqc2       $vf10, 0x70(%2)
"
                     "bnez       %0, 1b
"
                     "addiu      %2, %2, 0x80
"
                     ".set reorder
"
                     : "=&r"(i), "+r"(src), "+r"(dst)
                     :
                     : "memory");
}
#endif
