#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003C9DA0", MIXI_convert16tofloatunaligned);
#ifdef SKIP_ASM
// Converts 16-bit samples to floats without alignment requirements (MIXI_convert16ToFloatUnaligned in DevvyDont's
// decomp; name kept func_): the first n % 4 samples one at a time, then four per pass in a hand-written loop.
void MIXI_convert16tofloatunaligned(int n, short* src, float* dst)
{
    float* out = dst;
    int remainder = n & 3;
    float* end = out + n;
    short* in = src;
    if (remainder != 0) {
        int count = remainder;
        do {
            *out++ = (float)*in++;
        } while (--count != 0);
    }
    if (n >= 4) {
        __asm__ volatile(".set noreorder\n\t"
                         "move $4, %0\n\t"
                         "move $5, %1\n\t"
                         "move $6, %2\n"
                         "1:\n\t"
                         "lh $8, 0x0($4)\n\t"
                         "lh $9, 0x2($4)\n\t"
                         "lh $10, 0x4($4)\n\t"
                         "lh $11, 0x6($4)\n\t"
                         "mtc1 $8, $f0\n\t"
                         "mtc1 $9, $f1\n\t"
                         "mtc1 $10, $f2\n\t"
                         "mtc1 $11, $f3\n\t"
                         "addi $5, $5, 0x10\n\t"
                         "cvt.s.w $f0, $f0\n\t"
                         "cvt.s.w $f1, $f1\n\t"
                         "cvt.s.w $f2, $f2\n\t"
                         "cvt.s.w $f3, $f3\n\t"
                         "swc1 $f0, -0x10($5)\n\t"
                         "swc1 $f1, -0xC($5)\n\t"
                         "swc1 $f2, -0x8($5)\n\t"
                         "swc1 $f3, -0x4($5)\n\t"
                         "bne $5, $6, 1b\n\t"
                         "addi $4, $4, 0x8\n\t"
                         ".set reorder\n"
                         :
                         : "r"(in), "r"(out), "r"(end)
                         : "$4", "$5", "$6", "$8", "$9", "$10", "$11", "$f0", "$f1", "$f2", "$f3", "memory");
    }
}
#endif
