#include "common.h"
#include "render/screentint.h"

INCLUDE_ASM("_Unknown/func_00390EF8", PlayThunder__11cScreenTint);
#ifdef SKIP_ASM
extern int D_004A46B4; // a file static of render/screentint (PSP 0x4ED214); -1 once a thunder clap has been queued

// True once per lightning: a thunder clap is queued when lightning is on and none is pending.
bool cScreenTint::PlayThunder()
{
    if (m_LightningEnable && D_004A46B4 == 0) {
        D_004A46B4 = -1;
        return true;
    }
    return false;
}
#endif
