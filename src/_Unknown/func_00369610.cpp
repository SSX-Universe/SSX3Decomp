#include "common.h"
#include "render/graphicsman.h"

INCLUDE_ASM("_Unknown/func_00369610", ForceActiveDrawState__12cGraphicsManRC10sDrawState);
#ifdef SKIP_ASM
void cGraphicsMan::ForceActiveDrawState(const sDrawState& state)
{
    // Every bit of the active state is made different from the new one, so all of it is sent.
    const int* bits = reinterpret_cast<const int*>(&state);
    for (int i = 0; i < 4; i++) {
        m_activeDrawState[i] = ~bits[i];
    }
    for (unsigned int i = 0; i < 2; i++) {
        reinterpret_cast<sDrawState*>(m_activeDrawState)->m_textureState.m_texid[i] = 0x7FFF;
    }
    SetActiveDrawState(state);
}
#endif
