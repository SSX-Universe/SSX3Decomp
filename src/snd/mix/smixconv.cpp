// descriptive file name: the mixer's 16-bit to float conversion (MIXI_convert16tofloat*, used by the supf/suplf/suppf
// decoders). It sits between suppf and supxaf; no FIFA/MOH/NASCAR/GoldenEye/PSP entry names it.
#include "common.h"
#include "snd.h"

INCLUDE_ASM("snd/mix/smixconv", MIXI_convert16tofloatunaligned__FiPsPf);
#ifdef SKIP_ASM
// Converts 16-bit samples to floats without alignment requirements: the first n % 4 samples one at a time, then four per pass in a hand-written loop.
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


INCLUDE_ASM("snd/mix/smixconv", MIXI_convert16tofloat__FiPsPf);
#ifdef SKIP_ASM
// Converts 16-bit samples to floats: sixteen per pass
// through the VU0 when the source is 8-byte and the destination 16-byte aligned, with the rest (or everything, when
// unaligned) done by MIXI_convert16tofloatunaligned.
void MIXI_convert16tofloat(int n, short* src, float* dst)
{
    int rem;
    if (((int)src & 7) != 0 || ((int)dst & 0xF) != 0) {
        MIXI_convert16tofloatunaligned(n, src, dst);
        return;
    }
    rem = n & 0xF;
    if (rem != 0) {
        n &= 0x7FF0;
        MIXI_convert16tofloatunaligned(rem, src + n, dst + n);
        if (n <= 0)
            return;
    }
    __asm__ volatile(".set noreorder\n\t"
                     "move $4, %0\n\t"
                     "move $5, %1\n\t"
                     "move $6, %2\n"
                     "1:\n\t"
                     "ld $8, 0x0($5)\n\t"
                     "ld $9, 0x8($5)\n\t"
                     "ld $10, 0x10($5)\n\t"
                     "ld $11, 0x18($5)\n\t"
                     "pextlh $8, $8, $0\n\t"
                     "pextlh $9, $9, $0\n\t"
                     "pextlh $10, $10, $0\n\t"
                     "pextlh $11, $11, $0\n\t"
                     "psraw $8, $8, 16\n\t"
                     "psraw $9, $9, 16\n\t"
                     "psraw $10, $10, 16\n\t"
                     "psraw $11, $11, 16\n\t"
                     "qmtc2.ni $8, $vf1\n\t"
                     "qmtc2.ni $9, $vf2\n\t"
                     "qmtc2.ni $10, $vf3\n\t"
                     "qmtc2.ni $11, $vf4\n\t"
                     "vitof0.xyzw $vf1, $vf1\n\t"
                     "vitof0.xyzw $vf2, $vf2\n\t"
                     "vitof0.xyzw $vf3, $vf3\n\t"
                     "vitof0.xyzw $vf4, $vf4\n\t"
                     "sqc2 $vf1, 0x0($6)\n\t"
                     "sqc2 $vf2, 0x10($6)\n\t"
                     "addiu $4, $4, -0x10\n\t"
                     "sqc2 $vf3, 0x20($6)\n\t"
                     "addiu $5, $5, 0x20\n\t"
                     "sqc2 $vf4, 0x30($6)\n\t"
                     "bgtzl $4, 1b\n\t"
                     "addiu $6, $6, 0x40\n\t"
                     ".set reorder\n"
                     :
                     : "r"(n), "r"(src), "r"(dst)
                     : "$4", "$5", "$6", "$8", "$9", "$10", "$11", "memory");
}
#endif
