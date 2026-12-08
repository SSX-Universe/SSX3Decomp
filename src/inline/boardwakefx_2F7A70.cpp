// Out-of-line copies of the inlines in boardwakefx.h (see docs/decomp_workflow.md, "Inline copies"). In retail they
// follow _Unknown/tParticleEmitter_ctor.
#ifdef SKIP_ASM
#pragma implementation "boardwakefx.h"
#endif
#include "common.h"
#include "visualfx/boardwakefx.h"

INCLUDE_ASM("inline/boardwakefx_2F7A70", IsWakeActive__12cBoardWakeFX);

INCLUDE_ASM("inline/boardwakefx_2F7A70", GetChunkySprayVelocity__12cBoardWakeFX);

INCLUDE_ASM("inline/boardwakefx_2F7A70", writeToReplayFrame__12cBoardWakeFXP15cReplayFramePtr);

INCLUDE_ASM("inline/boardwakefx_2F7A70", readFromReplayFrame__12cBoardWakeFXP15cReplayFramePtr);
