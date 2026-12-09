#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003CA6A8", func_003CA6A8);
#ifdef SKIP_ASM
// A filter node: its process function is at +0x0 (only what this function uses is declared).
typedef struct tUnknownFilterNode {
    int (*Process)(struct tUnknownFilterNode* node, int frames, short* dst, float* src, int requester);
} tUnknownFilterNode;

typedef struct {
    char Unknown00[8];
    tUnknownFilterNode* Next; // the node feeding it
    char Unknown0C[0xE];
    unsigned char Requester;
} tUnknownFt16State;

// Converts a mixer output from floats to 16-bit samples (SFILTER_ft16 in DevvyDont's decomp; name kept func_): pulls the
// frames from the input node first (passing on a result of 0 or less), then one hand-written VU0 + MMI block clamps the
// floats to -32768..32767 and packs them, 16 per pass (ppach and the trapping addi have no gcc pattern). Returns n.
int func_003CA6A8(tUnknownFt16State* self, int n, float* src, short* dst)
{
    if (self->Next) {
        int framesIn = self->Next->Process(self->Next, n, dst, src, self->Requester);
        if (framesIn <= 0) {
            return framesIn;
        }
    }
    __asm__ volatile(".set noreorder
"
                     ".set noat
"
                     "move $4, %0
"
                     "move $5, %1
"
                     "move $6, %2
"
                     "addiu $8, $0, -0x8000
"
                     "addiu $9, $0, 0x7FFF
"
                     "qmtc2.ni $8, $vf1
"
                     "qmtc2.ni $9, $vf2
"
                     "vitof0.xyzw $vf1, $vf1
"
                     "vitof0.xyzw $vf2, $vf2
"
                     "1:
"
                     "lqc2 $vf3, 0x0($5)
"
                     "lqc2 $vf4, 0x10($5)
"
                     "lqc2 $vf5, 0x20($5)
"
                     "lqc2 $vf6, 0x30($5)
"
                     "vmaxx.xyzw $vf3, $vf3, $vf1x
"
                     "vmaxx.xyzw $vf4, $vf4, $vf1x
"
                     "vmaxx.xyzw $vf5, $vf5, $vf1x
"
                     "vmaxx.xyzw $vf6, $vf6, $vf1x
"
                     "vminix.xyzw $vf3, $vf3, $vf2x
"
                     "vminix.xyzw $vf4, $vf4, $vf2x
"
                     "vminix.xyzw $vf5, $vf5, $vf2x
"
                     "vminix.xyzw $vf6, $vf6, $vf2x
"
                     "vftoi0.xyzw $vf3, $vf3
"
                     "vftoi0.xyzw $vf4, $vf4
"
                     "vftoi0.xyzw $vf5, $vf5
"
                     "vftoi0.xyzw $vf6, $vf6
"
                     "addi $4, $4, -0x10
"
                     "addi $5, $5, 0x40
"
                     "qmfc2.ni $7, $vf3
"
                     "qmfc2.ni $8, $vf4
"
                     "qmfc2.ni $9, $vf5
"
                     "qmfc2.ni $10, $vf6
"
                     "ppach $7, $8, $7
"
                     "ppach $9, $10, $9
"
                     "sq $7, 0x0($6)
"
                     "sq $9, 0x10($6)
"
                     "bgtzl $4, 1b
"
                     "addi $6, $6, 0x20
"
                     ".set reorder
"
                     :
                     : "r"(n), "r"(src), "r"(dst)
                     : "$4", "$5", "$6", "$7", "$8", "$9", "$10", "memory");
    return n;
}
#endif
