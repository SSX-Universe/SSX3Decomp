#include "common.h"
#include "render/screentint.h"

INCLUDE_ASM("_Unknown/func_00397048", LightningGreenColour__11cScreenTint);
#ifdef SKIP_ASM
float cScreenTint::LightningGreenColour()
{
    return m_lightningBrightness * m_greenColour;
}
#endif
