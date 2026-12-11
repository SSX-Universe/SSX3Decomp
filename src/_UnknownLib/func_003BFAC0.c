#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003BFAC0", DTSENC_transform4);
#ifdef SKIP_ASM
// Transform stage of the DTS filterbank on VU0 (DTSENC_transformStage4 in DevvyDont's decomp; name kept func_): the
// first block of eight vec4 rows adds each row to its successor, the next three blocks add the even rows pairwise
// (vf2+vf4, vf4+vf6, vf6+vf8), the odd rows passing through. One hand-written block (same style as DTSENC_transform5).
void DTSENC_transform4(void* src, void* dst)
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
                     "sqc2       $vf1, 0x40(%2)
"
                     "vadd.xyzw  $vf1, $vf1, $vf2
"
                     "vadd.xyzw  $vf2, $vf2, $vf3
"
                     "vadd.xyzw  $vf3, $vf3, $vf4
"
                     "vadd.xyzw  $vf4, $vf4, $vf5
"
                     "vadd.xyzw  $vf5, $vf5, $vf6
"
                     "vadd.xyzw  $vf6, $vf6, $vf7
"
                     "vadd.xyzw  $vf7, $vf7, $vf8
"
                     "sqc2       $vf1, 0x0(%2)
"
                     "sqc2       $vf3, 0x10(%2)
"
                     "sqc2       $vf5, 0x20(%2)
"
                     "sqc2       $vf7, 0x30(%2)
"
                     "sqc2       $vf2, 0x50(%2)
"
                     "addiu      %0, $0, 3
"
                     "sqc2       $vf4, 0x60(%2)
"
                     "addiu      %1, %1, 0x80
"
                     "sqc2       $vf6, 0x70(%2)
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
                     "sqc2       $vf1, 0x0(%2)
"
                     "sqc2       $vf3, 0x10(%2)
"
                     "sqc2       $vf5, 0x20(%2)
"
                     "sqc2       $vf7, 0x30(%2)
"
                     "vadd.xyzw  $vf3, $vf2, $vf4
"
                     "vadd.xyzw  $vf4, $vf4, $vf6
"
                     "vadd.xyzw  $vf5, $vf6, $vf8
"
                     "sqc2       $vf2, 0x40(%2)
"
                     "sqc2       $vf3, 0x50(%2)
"
                     "addiu      %0, %0, -1
"
                     "sqc2       $vf4, 0x60(%2)
"
                     "addiu      %1, %1, 0x80
"
                     "sqc2       $vf5, 0x70(%2)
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
