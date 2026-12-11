#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003C0858", SNDDRV_vu0save);
#ifdef SKIP_ASM
// Saves the VU0 register file (vf1-vf31, the accumulator and the MAC flags) into a 0x208-byte buffer before the
// sound thread uses VU0 (SNDDRV_saveVu0 in DevvyDont's decomp; name kept func_). Hand-written in retail, so one
// inline asm block. Kept from retail: the flags are written back with ctc2 to $vi16 and stored a second time at 0x204.
void SNDDRV_vu0save(void* buf)
{
    __asm__ volatile(".set push
"
                     ".set noreorder
"
                     "daddu      $8, %0, $0
"
                     "cfc2.i     $9, $vi17
"
                     "sqc2       $vf1, 0x0($8)
"
                     "sqc2       $vf2, 0x10($8)
"
                     "sw         $9, 0x200($8)
"
                     "sqc2       $vf3, 0x20($8)
"
                     "sqc2       $vf4, 0x30($8)
"
                     "ctc2.ni    $9, $vi16
"
                     "sqc2       $vf5, 0x40($8)
"
                     "sqc2       $vf6, 0x50($8)
"
                     "sw         $9, 0x204($8)
"
                     "sqc2       $vf7, 0x60($8)
"
                     "sqc2       $vf8, 0x70($8)
"
                     "vmaddx.xyzw $vf1, $vf0, $vf0x
"
                     "sqc2       $vf9, 0x80($8)
"
                     "sqc2       $vf10, 0x90($8)
"
                     "sqc2       $vf11, 0xA0($8)
"
                     "sqc2       $vf12, 0xB0($8)
"
                     "sqc2       $vf13, 0xC0($8)
"
                     "sqc2       $vf14, 0xD0($8)
"
                     "sqc2       $vf15, 0xE0($8)
"
                     "sqc2       $vf16, 0xF0($8)
"
                     "sqc2       $vf17, 0x100($8)
"
                     "sqc2       $vf18, 0x110($8)
"
                     "sqc2       $vf19, 0x120($8)
"
                     "sqc2       $vf20, 0x130($8)
"
                     "sqc2       $vf21, 0x140($8)
"
                     "sqc2       $vf22, 0x150($8)
"
                     "sqc2       $vf23, 0x160($8)
"
                     "sqc2       $vf24, 0x170($8)
"
                     "sqc2       $vf25, 0x180($8)
"
                     "sqc2       $vf26, 0x190($8)
"
                     "sqc2       $vf27, 0x1A0($8)
"
                     "sqc2       $vf28, 0x1B0($8)
"
                     "sqc2       $vf29, 0x1C0($8)
"
                     "sqc2       $vf30, 0x1D0($8)
"
                     "sqc2       $vf31, 0x1E0($8)
"
                     "sqc2       $vf1, 0x1F0($8)
"
                     ".set pop
"
                     :
                     : "r"(buf)
                     : "$8", "$9", "memory");
}
#endif
