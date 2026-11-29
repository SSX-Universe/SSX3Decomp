#include "common.h"
#include "object/crowdman3d.h"

INCLUDE_ASM("object/crowdman3d", func_00343B28);

INCLUDE_ASM("object/crowdman3d", func_00343BC0__FPv);
#ifdef SKIP_ASM
// Restarts each of the five blocks.
void func_00343BC0(void* crowd)
{
    tUnknownCrowd3DSections* sections = static_cast<tUnknownCrowd3DSections*>(crowd);
    for (int i = 0; i < 5; i++) {
        func_00344348(&sections->Sections[i]);
        func_003442E0(&sections->Sections[i]);
    }
}
#endif

INCLUDE_ASM("object/crowdman3d", func_00343C08__FPvUi);

INCLUDE_ASM("object/crowdman3d", func_00343C60);

INCLUDE_ASM("object/crowdman3d", func_00343F38);

INCLUDE_ASM("object/crowdman3d", func_003440C8);

INCLUDE_ASM("object/crowdman3d", func_00344138);

INCLUDE_ASM("object/crowdman3d", func_003441A8__FPvP15cReplayFramePtr);

INCLUDE_ASM("object/crowdman3d", func_00344240__FPvP15cReplayFramePtr);

INCLUDE_ASM("object/crowdman3d", func_003442E0__FP22tUnknownCrowd3DSection);

INCLUDE_ASM("object/crowdman3d", func_00344348__FP22tUnknownCrowd3DSection);

INCLUDE_ASM("object/crowdman3d", func_00344368);

INCLUDE_ASM("object/crowdman3d", func_003443A8);

INCLUDE_ASM("object/crowdman3d", func_00344730);

INCLUDE_ASM("object/crowdman3d", func_00344800);

INCLUDE_ASM("object/crowdman3d", func_00344898);

INCLUDE_ASM("object/crowdman3d", func_003449F0);

INCLUDE_ASM("object/crowdman3d", func_00344AA0);

INCLUDE_ASM("object/crowdman3d", func_00344E18);

INCLUDE_ASM("object/crowdman3d", func_00344FC0);

INCLUDE_ASM("object/crowdman3d", func_00344FF8);

INCLUDE_RODATA("object/crowdman3d", D_0048E768);

