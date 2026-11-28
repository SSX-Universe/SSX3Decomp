#include "common.h"
#include "visualfx/boardwakefx.h"

INCLUDE_ASM("_Unknown/cBoardWakeFX_GetChunkySprayVelocity", GetChunkySprayVelocity__12cBoardWakeFX);
#ifdef SKIP_ASM
// The current wake line's last segment velocity.
t4Vector cBoardWakeFX::GetChunkySprayVelocity()
{
    return mWakeLines[mCurrentWakeLine].mVel[mWakeLineSegs - 1];
}
#endif
