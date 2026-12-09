// Out-of-line copies of the inlines in bezierman.h (see docs/decomp_workflow.md, "Inline copies"). In retail they
// follow the code of the unit before 0x394B70 (the July 17 prototype has getBezierMan as a linkonce copy).
#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "bezierman.h"
#endif
#include "render/bezierman.h"
#include "render/ps2bezierman.h"

INCLUDE_ASM("inline/bezierman_394B78", getBezierMan__10cBezierMan);
#ifdef SKIP_ASM
// Emitted by #pragma implementation "bezierman.h".
#endif

INCLUDE_ASM("inline/bezierman_394B78", Reset__10cBezierMan);

INCLUDE_ASM("inline/bezierman_394B78", UpdatePatchesCache__10cBezierMan);

INCLUDE_ASM("inline/bezierman_394B78", SetPatchDist__10cBezierManf);

INCLUDE_ASM("inline/bezierman_394B78", GetPatchDist__10cBezierMan);

INCLUDE_ASM("inline/bezierman_394B78", AddPatch__10cBezierManP12tPatchRecordPCUcPCibP10tLightMats);
