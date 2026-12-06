#include "common.h"
#include "render/screentint.h"

INCLUDE_ASM("_Unknown/func_00397038", LightningRedColour__11cScreenTint);
#ifdef SKIP_ASM
float cScreenTint::LightningRedColour()
{
    return m_lightningBrightness * m_redColour;
}
#endif
