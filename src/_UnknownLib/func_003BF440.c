#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003BF440", DTSENC_s16tofloat);
#ifdef SKIP_ASM
/* Converts count 16-bit PCM samples to floats scaled by 256, 16 per pass (count >> 4 passes, at least one; both
   16-byte aligned; DevvyDont: DTSENC_convertPcmToFloat). Each pass widens the samples to 32-bit lanes as
   sample << 8 with MMI (pextlh, psraw), moves them to vf1-vf4, converts them to float and stores four quadwords.
   The DTS encoder filterbank reads a channel input with it. The whole loop is one asm block: retail counts in
   v0, which no C variable here is given. */
void DTSENC_s16tofloat(void* source, void* dest, int count)
{
    __asm__ volatile(".set push\n"
                     ".set noreorder\n"
                     "srl $2, %2, 4\n"
                     "1:\n"
                     "ld $7, 0x0(%0)\n"
                     "ld $8, 0x8(%0)\n"
                     "ld $9, 0x10(%0)\n"
                     "ld $10, 0x18(%0)\n"
                     "pextlh $7, $7, $0\n"
                     "pextlh $8, $8, $0\n"
                     "pextlh $9, $9, $0\n"
                     "pextlh $10, $10, $0\n"
                     "psraw $7, $7, 8\n"
                     "psraw $8, $8, 8\n"
                     "psraw $9, $9, 8\n"
                     "psraw $10, $10, 8\n"
                     "qmtc2.ni $7, $vf1\n"
                     "qmtc2.ni $8, $vf2\n"
                     "qmtc2.ni $9, $vf3\n"
                     "qmtc2.ni $10, $vf4\n"
                     "vitof0.xyzw $vf1, $vf1\n"
                     "vitof0.xyzw $vf2, $vf2\n"
                     "vitof0.xyzw $vf3, $vf3\n"
                     "vitof0.xyzw $vf4, $vf4\n"
                     "sqc2 $vf1, 0x0(%1)\n"
                     "sqc2 $vf2, 0x10(%1)\n"
                     "addiu $2, $2, -1\n"
                     "sqc2 $vf3, 0x20(%1)\n"
                     "addiu %0, %0, 0x20\n"
                     "sqc2 $vf4, 0x30(%1)\n"
                     "bnez $2, 1b\n"
                     "addiu %1, %1, 0x40\n"
                     ".set pop\n"
                     : "+r"(source), "+r"(dest)
                     : "r"(count)
                     : "$2", "$7", "$8", "$9", "$10", "memory");
}
#endif
