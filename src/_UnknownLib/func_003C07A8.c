#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003C07A8", SNDDRV_vu0setmacflags);
#ifdef SKIP_ASM
// Recreates saved VU0 MAC flags by performing one vector multiply that sets them (SNDDRV_setVu0MacFlags in
// DevvyDont's decomp; name kept func_). For each of four lanes (flags shifted left each time) it picks a pair of
// operands: 0 for the zero bit, 1 otherwise, or 1e-30 / 1e30 when the underflow / overflow bits (0x8800) are set,
// the second operand negated for the sign bit (0x80); vf1 and vf2 are preserved around the vmul.
void SNDDRV_vu0setmacflags(int flags)
{
    float lhs[4] __attribute__((aligned(16)));
    float rhs[4] __attribute__((aligned(16)));
    int i;
    for (i = 0; i < 4; i++) {
        float laneValue;
        if ((flags & 0x8800) == 0) {
            laneValue = 0.0f;
            if (!(flags & 8)) {
                laneValue = 1.0f;
            }
        } else {
            laneValue = 1.0000000031710769e-30f;
            if (!(flags & 8)) {
                laneValue = 1.0000000150474662e+30f;
            }
        }
        lhs[i] = laneValue;
        if (flags & 0x80) {
            laneValue = -laneValue;
        }
        rhs[i] = laneValue;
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
