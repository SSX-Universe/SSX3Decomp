// Out-of-line copies of the inlines in ps2gridmesh.h (see docs/decomp_workflow.md, "Inline copies"). In retail they
// follow inline/ps2graphicsman_3950C0.
#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "ps2gridmesh.h"
#endif
#ifdef SKIP_ASM
#pragma implementation "cVisualEffect.h"
#endif
#include "render/ps2gridmesh.h"

INCLUDE_ASM("inline/ps2gridmesh_396108", IsOk__12cPS2GridMesh);

INCLUDE_ASM("inline/ps2gridmesh_396108", SetScale__12cPS2GridMeshf);

#include "render/bxps2tex.h"

INCLUDE_ASM("inline/ps2gridmesh_396108", ClearActiveTextures__10cPS2TexMan);
#ifdef SKIP_ASM
// Clears the two slots at 0x1F4C and the one at 0x1F54 (cPS2TexMan::Init does the same inline).
void cPS2TexMan::ClearActiveTextures()
{
    int i;
    for (i = 0; i < 2; i++) {
        Unknown1F4C[i] = -1;
    }
    Unknown1F54 = -1;
}
#endif

// A second out-of-line copy of cVisualEffect's inline destructor (the first carries the name); config/copy_names.txt
// gives this copy the retail placeholder name.
#include "_Unknown/cVisualEffect.h"

INCLUDE_ASM("inline/ps2gridmesh_396108", func_00396160);

INCLUDE_ASM("inline/ps2gridmesh_396108", func_00396190__Fv);
#ifdef SKIP_ASM
void func_00396190() {}
#endif

INCLUDE_ASM("inline/ps2gridmesh_396108", func_00396198__Fv);
#ifdef SKIP_ASM
void func_00396198() {}
#endif

INCLUDE_ASM("inline/ps2gridmesh_396108", func_003961A0__Fv);
#ifdef SKIP_ASM
void func_003961A0() {}
#endif
