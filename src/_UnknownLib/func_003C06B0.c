#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003C06B0", DTSENC_decimatelfe);
#ifdef SKIP_ASM
// Low-pass filters and decimates the LFE input into 8 samples for a DTS frame (DTSENC_decimateLfe in DevvyDont's decomp;
// name kept func_): for each of 8 outputs it runs 64 input samples through a three-stage filter with the coefficients in
// coef, keeping the filter state in state[0..5] across calls. Retail is hand-written FPU code (mula.s/madda.s/madd.s and
// trapping addi) that uses $f20..$f25 and $f31 without saving them, so the whole routine is one __asm__ volatile block
// and those registers are deliberately left out of the clobber list.
void DTSENC_decimatelfe(short* in, float* out, float* state, const float* coef)
{
    __asm__ volatile(".set noreorder
"
                     "addi       $8, %1, 0x20
"
                     "mtc1       $0, $f0
"
                     "lwc1       $f1, 0x0(%3)
"
                     "lwc1       $f2, 0x4(%3)
"
                     "lwc1       $f3, 0x8(%3)
"
                     "lwc1       $f4, 0xC(%3)
"
                     "lwc1       $f5, 0x10(%3)
"
                     "lwc1       $f6, 0x14(%3)
"
                     "lwc1       $f7, 0x18(%3)
"
                     "lwc1       $f8, 0x1C(%3)
"
                     "lwc1       $f9, 0x20(%3)
"
                     "lwc1       $f10, 0x24(%3)
"
                     "lwc1       $f11, 0x28(%3)
"
                     "lwc1       $f12, 0x2C(%3)
"
                     "lwc1       $f13, 0x30(%3)
"
                     "lwc1       $f20, 0x0(%2)
"
                     "lwc1       $f21, 0x4(%2)
"
                     "lwc1       $f22, 0x8(%2)
"
                     "lwc1       $f23, 0xC(%2)
"
                     "lwc1       $f24, 0x10(%2)
"
                     "lwc1       $f25, 0x14(%2)
"
                     "1:
"
                     "addi       $9, %0, 0x80
"
                     "2:
"
                     "lh         $12, 0x0(%0)
"
                     "mtc1       $12, $f31
"
                     "cvt.s.w    $f31, $f31
"
                     "mula.s     $f1, $f31
"
                     "madda.s    $f20, $f2
"
                     "madda.s    $f21, $f3
"
                     "addi       %0, %0, 0x2
"
                     "madd.s     $f31, $f0, $f0
"
                     "madda.s    $f20, $f4
"
                     "madda.s    $f21, $f5
"
                     "mov.s      $f20, $f21
"
                     "mov.s      $f21, $f31
"
                     "madda.s    $f22, $f6
"
                     "madda.s    $f23, $f7
"
                     "madd.s     $f31, $f0, $f0
"
                     "madda.s    $f22, $f8
"
                     "madda.s    $f23, $f9
"
                     "mov.s      $f22, $f23
"
                     "mov.s      $f23, $f31
"
                     "madda.s    $f24, $f10
"
                     "madda.s    $f25, $f11
"
                     "madd.s     $f31, $f0, $f0
"
                     "madda.s    $f24, $f12
"
                     "madda.s    $f25, $f13
"
                     "mov.s      $f24, $f25
"
                     "bne        $9, %0, 2b
"
                     "mov.s      $f25, $f31
"
                     "addi       %1, %1, 0x4
"
                     "madd.s     $f31, $f0, $f0
"
                     "bne        $8, %1, 1b
"
                     "swc1       $f31, -0x4(%1)
"
                     "swc1       $f20, 0x0(%2)
"
                     "swc1       $f21, 0x4(%2)
"
                     "swc1       $f22, 0x8(%2)
"
                     "swc1       $f23, 0xC(%2)
"
                     "swc1       $f24, 0x10(%2)
"
                     "swc1       $f25, 0x14(%2)
"
                     ".set reorder
"
                     : "+r"(in), "+r"(out)
                     : "r"(state), "r"(coef)
                     : "$8", "$9", "$12", "$f0", "$f1", "$f2", "$f3", "$f4", "$f5", "$f6", "$f7", "$f8", "$f9", "$f10", "$f11", "$f12", "$f13", "memory");
}
#endif
