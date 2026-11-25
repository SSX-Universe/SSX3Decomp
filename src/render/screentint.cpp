#include "common.h"
#include "render/screentint.h"

INCLUDE_ASM("render/screentint", Colour__11cScreenTint);

INCLUDE_ASM("render/screentint", LightningRedColour__11cScreenTint);
#ifdef SKIP_ASM
float cScreenTint::LightningRedColour()
{
    return D_004A469C * D_004A46A0;
}
#endif

INCLUDE_ASM("render/screentint", LightningGreenColour__11cScreenTint);
#ifdef SKIP_ASM
float cScreenTint::LightningGreenColour()
{
    return D_004A469C * D_004A46A4;
}
#endif

INCLUDE_ASM("render/screentint", LightningBlueColour__11cScreenTint);
#ifdef SKIP_ASM
float cScreenTint::LightningBlueColour()
{
    return D_004A469C * D_004A46A8;
}
#endif

INCLUDE_ASM("render/screentint", Fill__11cScreenTintf);
#ifdef SKIP_ASM
// Sets the fill colour to a grey level.
void cScreenTint::Fill(float value)
{
    m_FillB = value;
    m_FillG = value;
    m_FillR = value;
}
#endif

