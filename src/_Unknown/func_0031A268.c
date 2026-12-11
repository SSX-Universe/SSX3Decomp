#include "common.h"

INCLUDE_ASM("_Unknown/func_0031A268", RestoreVu0MacFlags);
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
