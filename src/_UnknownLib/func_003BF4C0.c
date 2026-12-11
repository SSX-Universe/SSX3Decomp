#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003BF4C0", DTSENC_window4);
#ifdef SKIP_ASM
// Windows one block for the DTS analysis filterbank with the 4-tap prototype filter (DTSENC_windowBlock4Tap in
// DevvyDont's decomp; name kept func_): sixteen passes, each forming four outputs out_j = sum over t < 4 of
// weights[t] * input[j + 2t] on VU0 (vmula/vmadda), moved out with qmfc2, transposed with MMI (pextlw/pextuw/pcpyld/pcpyud)
// and stored with sq. One hand-written block: the counter and pointer steps are scheduled between the stores.
void DTSENC_window4(void* input, void* weights, void* out)
{
    int i = 16;
    __asm__ volatile(".set noreorder
"
                     "1:
"
                     "lqc2       $vf1, 0x0(%2)
"
                     "lqc2       $vf2, 0x100(%2)
"
                     "lqc2       $vf3, 0x200(%2)
"
                     "lqc2       $vf4, 0x300(%2)
"
                     "lqc2       $vf5, 0x0(%1)
"
                     "lqc2       $vf6, 0x80(%1)
"
                     "lqc2       $vf7, 0x100(%1)
"
                     "lqc2       $vf8, 0x180(%1)
"
                     "lqc2       $vf9, 0x200(%1)
"
                     "lqc2       $vf10, 0x280(%1)
"
                     "lqc2       $vf11, 0x300(%1)
"
                     "lqc2       $vf12, 0x380(%1)
"
                     "lqc2       $vf13, 0x400(%1)
"
                     "lqc2       $vf14, 0x480(%1)
"
                     "vmula.xyzw ACC, $vf1, $vf5
"
                     "vmadda.xyzw ACC, $vf2, $vf7
"
                     "vmadda.xyzw ACC, $vf3, $vf9
"
                     "vmadd.xyzw $vf5, $vf4, $vf11
"
                     "vmula.xyzw ACC, $vf1, $vf6
"
                     "vmadda.xyzw ACC, $vf2, $vf8
"
                     "vmadda.xyzw ACC, $vf3, $vf10
"
                     "vmadd.xyzw $vf6, $vf4, $vf12
"
                     "vmula.xyzw ACC, $vf1, $vf7
"
                     "vmadda.xyzw ACC, $vf2, $vf9
"
                     "vmadda.xyzw ACC, $vf3, $vf11
"
                     "vmadd.xyzw $vf7, $vf4, $vf13
"
                     "vmula.xyzw ACC, $vf1, $vf8
"
                     "vmadda.xyzw ACC, $vf2, $vf10
"
                     "vmadda.xyzw ACC, $vf3, $vf12
"
                     "vmadd.xyzw $vf8, $vf4, $vf14
"
                     "qmfc2.ni   $7, $vf5
"
                     "qmfc2.ni   $8, $vf6
"
                     "qmfc2.ni   $9, $vf7
"
                     "qmfc2.ni   $10, $vf8
"
                     "pextlw     $11, $8, $7
"
                     "pextuw     $8, $8, $7
"
                     "pextlw     $12, $10, $9
"
                     "pextuw     $10, $10, $9
"
                     "pcpyld     $7, $12, $11
"
                     "pcpyud     $9, $11, $12
"
                     "pcpyld     $11, $10, $8
"
                     "pcpyud     $12, $8, $10
"
                     "sq         $7, 0x0(%3)
"
                     "addiu      %0, %0, -0x1
"
                     "sq         $9, 0x10(%3)
"
                     "addiu      %1, %1, 0x10
"
                     "sq         $11, 0x20(%3)
"
                     "addiu      %2, %2, 0x10
"
                     "sq         $12, 0x30(%3)
"
                     "bnez       %0, 1b
"
                     "addiu      %3, %3, 0x40
"
                     ".set reorder
"
                     : "+r"(i), "+r"(input), "+r"(weights), "+r"(out)
                     :
                     : "$7", "$8", "$9", "$10", "$11", "$12", "memory");
}
#endif
