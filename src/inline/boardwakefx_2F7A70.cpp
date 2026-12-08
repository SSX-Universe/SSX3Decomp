// Out-of-line copies of the inlines in boardwakefx.h (see docs/decomp_workflow.md, "Inline copies"). In retail they
// follow _Unknown/tParticleEmitter_ctor.
#include "common.h"
#include "visualfx/boardwakefx.h"

INCLUDE_ASM("inline/boardwakefx_2F7A70", IsWakeActive__12cBoardWakeFX);
#ifdef SKIP_ASM
bool cBoardWakeFX::IsWakeActive() {
    return mNumWakeLines > 0;
}
#endif

INCLUDE_ASM("inline/boardwakefx_2F7A70", GetChunkySprayVelocity__12cBoardWakeFX);
#ifdef SKIP_ASM
// The current wake line's last segment velocity.
t4Vector cBoardWakeFX::GetChunkySprayVelocity()
{
    return mWakeLines[mCurrentWakeLine].mVel[mWakeLineSegs - 1];
}
#endif

INCLUDE_ASM("inline/boardwakefx_2F7A70", writeToReplayFrame__12cBoardWakeFXP15cReplayFramePtr);
#ifdef SKIP_ASM
void cBoardWakeFX::writeToReplayFrame(cReplayFramePtr* frame)
{
}
#endif

INCLUDE_ASM("inline/boardwakefx_2F7A70", readFromReplayFrame__12cBoardWakeFXP15cReplayFramePtr);
#ifdef SKIP_ASM
void cBoardWakeFX::readFromReplayFrame(cReplayFramePtr* frame)
{
    reset();
}
#endif
