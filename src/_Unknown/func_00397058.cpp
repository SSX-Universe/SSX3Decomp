#include "common.h"
#include "render/screentint.h"

INCLUDE_ASM("_Unknown/func_00397058", LightningBlueColour__11cScreenTint);
#ifdef SKIP_ASM
float cScreenTint::LightningBlueColour()
{
    return m_lightningBrightness * m_blueColour;
}
#endif
