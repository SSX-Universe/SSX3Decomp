#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003C05E0", DTSENC_quantize8bit);
#ifdef SKIP_ASM
/* The DTS encoder's 8-bit quantizer (DevvyDont: DTSENC_quantize8Bit): scales 16 samples by scale on VU0,
   truncates them to integers and packs them to 16 bytes with MMI (ppach, ppacb). */
void DTSENC_quantize8bit(const float* samples, unsigned char* codes, float scale)
{
    __asm__ volatile("mfc1 $6, %2\n"
                     "qmtc2.ni $6, $vf5\n"
                     "lqc2 $vf1, 0x0(%0)\n"
                     "lqc2 $vf2, 0x10(%0)\n"
                     "lqc2 $vf3, 0x20(%0)\n"
                     "lqc2 $vf4, 0x30(%0)\n"
                     "vmulx.xyzw $vf1, $vf1, $vf5x\n"
                     "vmulx.xyzw $vf2, $vf2, $vf5x\n"
                     "vmulx.xyzw $vf3, $vf3, $vf5x\n"
                     "vmulx.xyzw $vf4, $vf4, $vf5x\n"
                     "vftoi0.xyzw $vf1, $vf1\n"
                     "vftoi0.xyzw $vf2, $vf2\n"
                     "vftoi0.xyzw $vf3, $vf3\n"
                     "vftoi0.xyzw $vf4, $vf4\n"
                     "qmfc2.ni $6, $vf1\n"
                     "qmfc2.ni $7, $vf2\n"
                     "qmfc2.ni $8, $vf3\n"
                     "qmfc2.ni $9, $vf4\n"
                     "ppach $6, $7, $6\n"
                     "ppach $8, $9, $8\n"
                     "ppacb $6, $8, $6\n"
                     "sq $6, 0x0(%1)\n"
                     :
                     : "r"(samples), "r"(codes), "f"(scale)
                     : "$6", "$7", "$8", "$9", "memory");
}
#endif
