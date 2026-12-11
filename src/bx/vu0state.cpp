#include "common.h"
#include "bx/ps2main.h"

INCLUDE_ASM("bx/vu0state", RestoreVu0MacFlags);
#ifdef SKIP_ASM
// Recreates a saved VU0 MAC flag value by running a multiply that raises the same flags (vu0_restoreMacFlags in
// DevvyDont's decomp; name kept func_; the same code as SNDDRV_vu0setmacflags). Per component (flags shifted left once per
// component): no overflow/underflow bits (0x8800) gives 0 if the zero bit (8) is set else 1, otherwise 1e-30 or 1e30;
// the second vector is the same value negated when the sign bit (0x80) is set. VF1/VF2 are kept in $8/$9.
void RestoreVu0MacFlags(int flags)
{
    float lhs[4] __attribute__((aligned(16)));
    float rhs[4] __attribute__((aligned(16)));
    int i;
    for (i = 0; i < 4; i++) {
        float component;
        if ((flags & 0x8800) == 0) {
            component = 0.0f;
            if (!(flags & 8)) {
                component = 1.0f;
            }
        } else {
            component = 1.0000000031710769e-30f;
            if (!(flags & 8)) {
                component = 1.0000000150474662e+30f;
            }
        }
        lhs[i] = component;
        if (flags & 0x80) {
            component = -component;
        }
        rhs[i] = component;
        flags <<= 1;
    }
    __asm__ __volatile__("qmfc2.ni   $8, $vf1\n"
                         "qmfc2.ni   $9, $vf2\n"
                         "lqc2       $vf1, %0\n"
                         "lqc2       $vf2, %1\n"
                         "vmul.xyzw  $vf1, $vf1, $vf2\n"
                         "qmtc2.ni   $8, $vf1\n"
                         "qmtc2.ni   $9, $vf2\n"
                         "vnop\n"
                         :
                         : "m"(lhs[0]), "m"(rhs[0])
                         : "$8", "$9");
}
#endif

INCLUDE_ASM("bx/vu0state", save__9tVu0State);
#ifdef SKIP_ASM
// Saves the VU0 state to this 0x210-byte buffer: VF1-VF31 at +0x0..+0x1E0, the accumulator at +0x1F0 (read out through
// VF1 with vmaddx once VF1 is saved), the MAC flags at +0x200, the status flags at +0x204, Q (after vwaitq) at +0x208
// and the clip flags at +0x20C. restore restores it.
void tVu0State::save()
{
    asm volatile(".set push\n"
        ".set noreorder\n"
        "daddu $8, %0, $0\n"
        "cfc2.i $9, $vi17\n"
        "sqc2 $vf1, 0x0($8)\n"
        "sqc2 $vf2, 0x10($8)\n"
        "sw $9, 0x200($8)\n"
        "sqc2 $vf3, 0x20($8)\n"
        "sqc2 $vf4, 0x30($8)\n"
        "cfc2.ni $9, $vi16\n"
        "sqc2 $vf5, 0x40($8)\n"
        "sqc2 $vf6, 0x50($8)\n"
        "sw $9, 0x204($8)\n"
        "vwaitq\n"
        "cfc2.ni $9, $vi22\n"
        "sw $9, 0x208($8)\n"
        "cfc2.ni $9, $vi18\n"
        "sw $9, 0x20C($8)\n"
        "sqc2 $vf7, 0x60($8)\n"
        "sqc2 $vf8, 0x70($8)\n"
        "vmaddx.xyzw $vf1, $vf0, $vf0x\n"
        "sqc2 $vf9, 0x80($8)\n"
        "sqc2 $vf10, 0x90($8)\n"
        "sqc2 $vf11, 0xA0($8)\n"
        "sqc2 $vf12, 0xB0($8)\n"
        "sqc2 $vf13, 0xC0($8)\n"
        "sqc2 $vf14, 0xD0($8)\n"
        "sqc2 $vf15, 0xE0($8)\n"
        "sqc2 $vf16, 0xF0($8)\n"
        "sqc2 $vf17, 0x100($8)\n"
        "sqc2 $vf18, 0x110($8)\n"
        "sqc2 $vf19, 0x120($8)\n"
        "sqc2 $vf20, 0x130($8)\n"
        "sqc2 $vf21, 0x140($8)\n"
        "sqc2 $vf22, 0x150($8)\n"
        "sqc2 $vf23, 0x160($8)\n"
        "sqc2 $vf24, 0x170($8)\n"
        "sqc2 $vf25, 0x180($8)\n"
        "sqc2 $vf26, 0x190($8)\n"
        "sqc2 $vf27, 0x1A0($8)\n"
        "sqc2 $vf28, 0x1B0($8)\n"
        "sqc2 $vf29, 0x1C0($8)\n"
        "sqc2 $vf30, 0x1D0($8)\n"
        "sqc2 $vf31, 0x1E0($8)\n"
        "sqc2 $vf1, 0x1F0($8)\n"
        ".set pop\n"
        :
        : "r"(this)
        : "$8", "$9", "memory");
}
#endif

INCLUDE_ASM("bx/vu0state", restore__9tVu0State);
#ifdef SKIP_ASM
// Restores the VU0 registers the matching save wrote (vu0_restoreState in DevvyDont's decomp; name kept func_):
// Q (+0x208) and the clip flags (+0x20C), the accumulator (+0x1F0 through vf1), vf1..vf6, then the MAC flags from
// +0x200 with RestoreVu0MacFlags (which keeps vf1/vf2), then vf7..vf31 and the status flags (+0x204). Two hand-written
// blocks around the call.
void tVu0State::restore()
{
    __asm__ __volatile__(".set push
"
                         ".set noreorder
"
                         "daddu      $8, %0, $0
"
                         "lw         $9, 0x208($8)
"
                         "ctc2.ni    $9, $vi22
"
                         "lw         $9, 0x20C($8)
"
                         "ctc2.ni    $9, $vi18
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
                         : "r"(this)
                         : "$8", "$9", "memory");
    RestoreVu0MacFlags(*(int*)((char*)this + 0x200));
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
                         : "r"(this)
                         : "$8", "$9", "memory");
}
#endif
