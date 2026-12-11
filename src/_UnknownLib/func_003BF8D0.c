#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003BF8D0", DTSENC_transform2);
#ifdef SKIP_ASM
// Four passes of eight vec4 rows on VU0 (DTSENC_transformStage2 in DevvyDont's decomp; name kept func_): each row is
// added to its successor, the last row carried into the next pass; the sums go out as dst[0..3] and dst[0x10..0x13]
// (in vec4s). One hand-written block, as the retail loop interleaves the counter and pointer updates.
void DTSENC_transform2(void* src, void* dst)
{
    int i = 4;
    __asm__ volatile(".set noreorder\n"
                     "vsub.xyzw  $vf1, $vf0, $vf0\n"
                     "1:\n"
                     "lqc2       $vf2, 0x0(%1)\n"
                     "lqc2       $vf3, 0x10(%1)\n"
                     "lqc2       $vf4, 0x20(%1)\n"
                     "lqc2       $vf5, 0x30(%1)\n"
                     "lqc2       $vf6, 0x40(%1)\n"
                     "lqc2       $vf7, 0x50(%1)\n"
                     "lqc2       $vf8, 0x60(%1)\n"
                     "lqc2       $vf9, 0x70(%1)\n"
                     "vadd.xyzw  $vf1, $vf1, $vf2\n"
                     "vadd.xyzw  $vf2, $vf2, $vf3\n"
                     "vadd.xyzw  $vf3, $vf3, $vf4\n"
                     "vadd.xyzw  $vf4, $vf4, $vf5\n"
                     "vadd.xyzw  $vf5, $vf5, $vf6\n"
                     "vadd.xyzw  $vf6, $vf6, $vf7\n"
                     "vadd.xyzw  $vf7, $vf7, $vf8\n"
                     "vadd.xyzw  $vf8, $vf8, $vf9\n"
                     "sqc2       $vf2, 0x0(%2)\n"
                     "sqc2       $vf4, 0x10(%2)\n"
                     "sqc2       $vf6, 0x20(%2)\n"
                     "sqc2       $vf8, 0x30(%2)\n"
                     "sqc2       $vf1, 0x100(%2)\n"
                     "sqc2       $vf3, 0x110(%2)\n"
                     "addiu      %0, %0, -1\n"
                     "sqc2       $vf5, 0x120(%2)\n"
                     "addiu      %1, %1, 0x80\n"
                     "sqc2       $vf7, 0x130(%2)\n"
                     "vmove.xyzw $vf1, $vf9\n"
                     "bnez       %0, 1b\n"
                     "addiu      %2, %2, 0x40\n"
                     ".set reorder\n"
                     : "+r"(i), "+r"(src), "+r"(dst)
                     :
                     : "memory");
}
#endif
