#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003C0564", DTSENC_quantize10bit);
#ifdef SKIP_ASM
// Quantizes 16 floats to 10-bit codes: scales them, truncates and packs them as halfwords masked with 0x3FF (VU0 +
// MMI; DTSENC_quantize10Bit in DevvyDont's decomp, name kept func_). The same as DTSENC_quantize12bit with another mask.
void DTSENC_quantize10bit(void* in, void* out, float scale)
{
    __asm__ volatile("mfc1      $6, %2\n"
                     "qmtc2.ni  $6, $vf5\n"
                     "lqc2      $vf1, 0x0(%0)\n"
                     "addiu     $10, $0, 0x3FF\n"
                     "lqc2      $vf2, 0x10(%0)\n"
                     "pcpyh     $10, $10\n"
                     "lqc2      $vf3, 0x20(%0)\n"
                     "pcpyld    $10, $10, $10\n"
                     "lqc2      $vf4, 0x30(%0)\n"
                     "vmulx.xyzw $vf1, $vf1, $vf5x\n"
                     "vmulx.xyzw $vf2, $vf2, $vf5x\n"
                     "vmulx.xyzw $vf3, $vf3, $vf5x\n"
                     "vmulx.xyzw $vf4, $vf4, $vf5x\n"
                     "vftoi0.xyzw $vf1, $vf1\n"
                     "vftoi0.xyzw $vf2, $vf2\n"
                     "vftoi0.xyzw $vf3, $vf3\n"
                     "vftoi0.xyzw $vf4, $vf4\n"
                     "qmfc2.ni  $6, $vf1\n"
                     "qmfc2.ni  $7, $vf2\n"
                     "qmfc2.ni  $8, $vf3\n"
                     "qmfc2.ni  $9, $vf4\n"
                     "ppach     $6, $7, $6\n"
                     "ppach     $8, $9, $8\n"
                     "pand      $6, $6, $10\n"
                     "pand      $8, $8, $10\n"
                     "sq        $6, 0x0(%1)\n"
                     "sq        $8, 0x10(%1)\n"
                     :
                     : "r"(in), "r"(out), "f"(scale)
                     : "$6", "$7", "$8", "$9", "$10", "memory");
}
#endif
