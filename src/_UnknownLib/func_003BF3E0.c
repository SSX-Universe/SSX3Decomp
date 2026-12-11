#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003BF3E0", DTSENC_copyblock);
#ifdef SKIP_ASM
/* Copies count words (count >> 5 passes of 128 bytes, at least one; both 16-byte aligned) through VU0 vf1-vf8
   (DevvyDont: DTSENC_copyBlock). The DTS encoder filterbank copies a channel history with it. The whole loop is
   one asm block: retail counts in v0, which no C variable here is given. */
void DTSENC_copyblock(void* source, void* dest, int count)
{
    __asm__ volatile(".set push\n"
                     ".set noreorder\n"
                     "srl $2, %2, 5\n"
                     "1:\n"
                     "lqc2 $vf1, 0x0(%0)\n"
                     "lqc2 $vf2, 0x10(%0)\n"
                     "lqc2 $vf3, 0x20(%0)\n"
                     "lqc2 $vf4, 0x30(%0)\n"
                     "lqc2 $vf5, 0x40(%0)\n"
                     "lqc2 $vf6, 0x50(%0)\n"
                     "lqc2 $vf7, 0x60(%0)\n"
                     "lqc2 $vf8, 0x70(%0)\n"
                     "sqc2 $vf1, 0x0(%1)\n"
                     "sqc2 $vf2, 0x10(%1)\n"
                     "sqc2 $vf3, 0x20(%1)\n"
                     "sqc2 $vf4, 0x30(%1)\n"
                     "sqc2 $vf5, 0x40(%1)\n"
                     "sqc2 $vf6, 0x50(%1)\n"
                     "addiu $2, $2, -1\n"
                     "sqc2 $vf7, 0x60(%1)\n"
                     "addiu %0, %0, 0x80\n"
                     "sqc2 $vf8, 0x70(%1)\n"
                     "bnez $2, 1b\n"
                     "addiu %1, %1, 0x80\n"
                     ".set pop\n"
                     : "+r"(source), "+r"(dest)
                     : "r"(count)
                     : "$2", "memory");
}
#endif
