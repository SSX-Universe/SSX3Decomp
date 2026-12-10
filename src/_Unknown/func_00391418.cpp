#include "common.h"
#include "vector.h"
#include "_Unknown/tUnknownVu0Patch.h"

INCLUDE_ASM("_Unknown/func_00391418", func_00391418__16tUnknownVu0PatchPC8t4Matrix);
#ifdef SKIP_ASM
// Ported from DevvyDont's vu0_runProgramWithMatrices: the 16 basis rows go to vf1-vf16, then VU0 runs its
// microprogram from address 0 (vcallmsr through vi27).
void tUnknownVu0Patch::func_00391418(const t4Matrix* basis)
{
    asm volatile(".set push\n"
                 ".set noreorder\n"
                 "lqc2 $vf1, 0x0(%0)\n"
                 "lqc2 $vf2, 0x10(%0)\n"
                 "lqc2 $vf3, 0x20(%0)\n"
                 "lqc2 $vf4, 0x30(%0)\n"
                 "lqc2 $vf5, 0x40(%0)\n"
                 "lqc2 $vf6, 0x50(%0)\n"
                 "lqc2 $vf7, 0x60(%0)\n"
                 "lqc2 $vf8, 0x70(%0)\n"
                 "lqc2 $vf9, 0x80(%0)\n"
                 "lqc2 $vf10, 0x90(%0)\n"
                 "lqc2 $vf11, 0xA0(%0)\n"
                 "lqc2 $vf12, 0xB0(%0)\n"
                 "lqc2 $vf13, 0xC0(%0)\n"
                 "lqc2 $vf14, 0xD0(%0)\n"
                 "lqc2 $vf15, 0xE0(%0)\n"
                 "lqc2 $vf16, 0xF0(%0)\n"
                 "lui $2, 0\n"
                 "addiu $2, $2, 0\n"
                 "srl $2, $2, 3\n"
                 "ctc2.ni $2, $vi27\n"
                 "vnop\n"
                 "vnop\n"
                 "vcallmsr $vi27\n"
                 ".set pop\n"
                 :
                 : "r"(basis)
                 : "$2", "memory");
}
#endif
