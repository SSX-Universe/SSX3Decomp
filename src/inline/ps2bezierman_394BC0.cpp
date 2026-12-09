// Out-of-line copies of the inlines in ps2bezierman.h (see docs/decomp_workflow.md, "Inline copies"). In retail they
// follow inline/bezierman_394B78.
#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "ps2bezierman.h"
#endif
#include "render/ps2bezierman.h"

INCLUDE_ASM("inline/ps2bezierman_394BC0", SetNearLOD__13cPS2BezierManf);

INCLUDE_ASM("inline/ps2bezierman_394BC0", SetFarLOD__13cPS2BezierManf);

INCLUDE_ASM("inline/ps2bezierman_394BC0", GetNearLOD__13cPS2BezierMan);

INCLUDE_ASM("inline/ps2bezierman_394BC0", GetFarLOD__13cPS2BezierMan);

INCLUDE_ASM("inline/ps2bezierman_394BC0", SetLmapStart__13cPS2BezierMani);

INCLUDE_ASM("inline/ps2bezierman_394BC0", EnableWireMode__13cPS2BezierManb);

INCLUDE_ASM("inline/ps2bezierman_394BC0", EnableLightMaps__13cPS2BezierManb);

INCLUDE_ASM("inline/ps2bezierman_394BC0", EnableShadows__13cPS2BezierManb);

INCLUDE_ASM("inline/ps2bezierman_394BC0", IsWireModeEnabled__13cPS2BezierMan);

INCLUDE_ASM("inline/ps2bezierman_394BC0", IsLightMapsEnabled__13cPS2BezierMan);

INCLUDE_ASM("inline/ps2bezierman_394BC0", IsShadowsEnabled__13cPS2BezierMan);

INCLUDE_ASM("inline/ps2bezierman_394BC0", GetVifCache__13cPS2BezierManii);

INCLUDE_ASM("inline/ps2bezierman_394BC0", GetBezST__13cPS2BezierMan);

INCLUDE_ASM("inline/ps2bezierman_394BC0", GetBezdST__13cPS2BezierMan);
