#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "screentint.h"
#endif
#include "render/screentint.h"

// Out-of-line copies of the inlines in render/screentint.h (#pragma implementation).
INCLUDE_ASM("_Unknown/cScreenTint", Enable__11cScreenTint);

INCLUDE_ASM("_Unknown/cScreenTint", OverrideWP__11cScreenTint);

INCLUDE_ASM("_Unknown/cScreenTint", DisplayValues__11cScreenTint);

INCLUDE_ASM("_Unknown/cScreenTint", ColourR__11cScreenTint);

INCLUDE_ASM("_Unknown/cScreenTint", ColourG__11cScreenTint);

INCLUDE_ASM("_Unknown/cScreenTint", ColourB__11cScreenTint);

INCLUDE_ASM("_Unknown/cScreenTint", FillR__11cScreenTint);

INCLUDE_ASM("_Unknown/cScreenTint", FillG__11cScreenTint);

INCLUDE_ASM("_Unknown/cScreenTint", FillB__11cScreenTint);

INCLUDE_ASM("_Unknown/cScreenTint", XNColourR__11cScreenTint);

INCLUDE_ASM("_Unknown/cScreenTint", XNColourG__11cScreenTint);

INCLUDE_ASM("_Unknown/cScreenTint", XNColourB__11cScreenTint);

INCLUDE_ASM("_Unknown/cScreenTint", XNLerp__11cScreenTint);

INCLUDE_ASM("_Unknown/cScreenTint", LightningEnable__11cScreenTint);

INCLUDE_ASM("_Unknown/cScreenTint", FrameId__11cScreenTint);

INCLUDE_ASM("_Unknown/cScreenTint", LightningChance__11cScreenTint);

INCLUDE_ASM("_Unknown/cScreenTint", LightningFadeIn__11cScreenTint);

INCLUDE_ASM("_Unknown/cScreenTint", LightningFadeOut__11cScreenTint);

INCLUDE_ASM("_Unknown/cScreenTint", LightningFadeIn2__11cScreenTint);

INCLUDE_ASM("_Unknown/cScreenTint", LightningFadeIn3__11cScreenTint);

INCLUDE_ASM("_Unknown/cScreenTint", LightningScale__11cScreenTint);

INCLUDE_ASM("_Unknown/cScreenTint", LightningScale2__11cScreenTint);

INCLUDE_ASM("_Unknown/cScreenTint", LightningScale3__11cScreenTint);

INCLUDE_ASM("_Unknown/cScreenTint", LightningColourR__11cScreenTint);

INCLUDE_ASM("_Unknown/cScreenTint", LightningColourG__11cScreenTint);

INCLUDE_ASM("_Unknown/cScreenTint", LightningColourB__11cScreenTint);

INCLUDE_ASM("_Unknown/cScreenTint", LightningColour2R__11cScreenTint);

INCLUDE_ASM("_Unknown/cScreenTint", LightningColour2G__11cScreenTint);

INCLUDE_ASM("_Unknown/cScreenTint", LightningColour2B__11cScreenTint);

INCLUDE_ASM("_Unknown/cScreenTint", LightningColour3R__11cScreenTint);

INCLUDE_ASM("_Unknown/cScreenTint", LightningColour3G__11cScreenTint);

INCLUDE_ASM("_Unknown/cScreenTint", LightningColour3B__11cScreenTint);

INCLUDE_ASM("_Unknown/cScreenTint", GammaEnable__11cScreenTint);

INCLUDE_ASM("_Unknown/cScreenTint", GammaPower__11cScreenTint);

INCLUDE_ASM("_Unknown/cScreenTint", GammaColourR__11cScreenTint);

INCLUDE_ASM("_Unknown/cScreenTint", GammaColourG__11cScreenTint);

INCLUDE_ASM("_Unknown/cScreenTint", GammaColourB__11cScreenTint);

INCLUDE_ASM("_Unknown/cScreenTint", GammaFillR__11cScreenTint);

INCLUDE_ASM("_Unknown/cScreenTint", GammaFillG__11cScreenTint);

INCLUDE_ASM("_Unknown/cScreenTint", GammaFillB__11cScreenTint);

INCLUDE_ASM("_Unknown/cScreenTint", Colour__11cScreenTint);
#ifdef SKIP_ASM
// The tint colour as opaque 0xAARRGGBB.
unsigned int cScreenTint::Colour()
{
    int r = (int)(m_ColourR * 255.0f);
    int g = (int)(m_ColourG * 255.0f);
    int b = (int)(m_ColourB * 255.0f);
    return 0xFF000000 | (r << 16) | (g << 8) | b;
}
#endif

INCLUDE_ASM("_Unknown/cScreenTint", LightningRedColour__11cScreenTint);
#ifdef SKIP_ASM
float cScreenTint::LightningRedColour()
{
    return m_lightningBrightness * m_redColour;
}
#endif

INCLUDE_ASM("_Unknown/cScreenTint", LightningGreenColour__11cScreenTint);
#ifdef SKIP_ASM
float cScreenTint::LightningGreenColour()
{
    return m_lightningBrightness * m_greenColour;
}
#endif

INCLUDE_ASM("_Unknown/cScreenTint", LightningBlueColour__11cScreenTint);
#ifdef SKIP_ASM
float cScreenTint::LightningBlueColour()
{
    return m_lightningBrightness * m_blueColour;
}
#endif

INCLUDE_ASM("_Unknown/cScreenTint", Fill__11cScreenTintf);
#ifdef SKIP_ASM
// Sets the fill colour to a grey level.
void cScreenTint::Fill(float value)
{
    m_FillB = value;
    m_FillG = value;
    m_FillR = value;
}
#endif

INCLUDE_ASM("_Unknown/cScreenTint", OldGammaEnable__11cScreenTint);

INCLUDE_ASM("_Unknown/cScreenTint", OldGammaPower__11cScreenTint);

INCLUDE_ASM("_Unknown/cScreenTint", OldGammaColourR__11cScreenTint);

INCLUDE_ASM("_Unknown/cScreenTint", OldGammaColourG__11cScreenTint);

INCLUDE_ASM("_Unknown/cScreenTint", OldGammaColourB__11cScreenTint);

INCLUDE_ASM("_Unknown/cScreenTint", OldGammaFillR__11cScreenTint);

INCLUDE_ASM("_Unknown/cScreenTint", OldGammaFillG__11cScreenTint);

INCLUDE_ASM("_Unknown/cScreenTint", OldGammaFillB__11cScreenTint);
