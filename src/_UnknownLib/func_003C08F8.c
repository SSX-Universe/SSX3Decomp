#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003C08F8", SNDDRV_vu0restore);
#ifdef SKIP_ASM
void SNDDRV_vu0setmacflags(int flags); // recreates the VU0 MAC flags

// Restores the VU0 register file that the matching save wrote at buf (SNDDRV_restoreVu0 in DevvyDont's decomp; name
// kept func_): the accumulator from 0x1F0, vf1..vf6, the MAC flags from 0x200 (SNDDRV_vu0setmacflags keeps vf1/vf2), then
// vf7..vf31 and the control register vi16 from 0x204. The same as the full restore without its vi22/vi18 part.
void SNDDRV_vu0restore(void* buf)
{
    __asm__ __volatile__(".set push
"
                         ".set noreorder
"
                         "daddu      $8, %0, $0
"
                         "lqc2       $vf1, 0x1F0($8)
"
                         "vaddax.xyzw ACC, $vf1, $vf0x
"
                         "lqc2       $vf1, 0x0($8)
"
                         "lqc2       $vf2, 0x10($8)
"
                         "lqc2       $vf3, 0x20($8)
"
                         "lqc2       $vf4, 0x30($8)
"
                         "lqc2       $vf5, 0x40($8)
"
                         "lqc2       $vf6, 0x50($8)
"
                         ".set pop
"
                         :
                         : "r"(buf)
                         : "$8", "$9", "memory");
    SNDDRV_vu0setmacflags(*(int*)((char*)buf + 0x200));
    __asm__ __volatile__(".set push
"
                         ".set noreorder
"
                         "daddu      $8, %0, $0
"
                         "lqc2       $vf7, 0x60($8)
"
                         "lqc2       $vf8, 0x70($8)
"
                         "lqc2       $vf9, 0x80($8)
"
                         "lqc2       $vf10, 0x90($8)
"
                         "lqc2       $vf11, 0xA0($8)
"
                         "lqc2       $vf12, 0xB0($8)
"
                         "lw         $9, 0x204($8)
"
                         "lqc2       $vf13, 0xC0($8)
"
                         "lqc2       $vf14, 0xD0($8)
"
                         "ctc2.ni    $9, $vi16
"
                         "lqc2       $vf15, 0xE0($8)
"
                         "lqc2       $vf16, 0xF0($8)
"
                         "lqc2       $vf17, 0x100($8)
"
                         "lqc2       $vf18, 0x110($8)
"
                         "lqc2       $vf19, 0x120($8)
"
                         "lqc2       $vf20, 0x130($8)
"
                         "lqc2       $vf21, 0x140($8)
"
                         "lqc2       $vf22, 0x150($8)
"
                         "lqc2       $vf23, 0x160($8)
"
                         "lqc2       $vf24, 0x170($8)
"
                         "lqc2       $vf25, 0x180($8)
"
                         "lqc2       $vf26, 0x190($8)
"
                         "lqc2       $vf27, 0x1A0($8)
"
                         "lqc2       $vf28, 0x1B0($8)
"
                         "lqc2       $vf29, 0x1C0($8)
"
                         "lqc2       $vf30, 0x1D0($8)
"
                         "lqc2       $vf31, 0x1E0($8)
"
                         ".set pop
"
                         :
                         : "r"(buf)
                         : "$8", "$9", "memory");
}
#endif
