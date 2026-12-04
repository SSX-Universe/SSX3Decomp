#ifndef RENDER_SCREENTINT_H
#define RENDER_SCREENTINT_H

#include "common.h"

// Unnamed small-data floats used by the lightning colour getters. The three per-channel values are consecutive
// and probably the PSP build's static members m_LightningColourR/G/B; D_004A469C is the factor they share.
extern float D_004A469C;
extern float D_004A46A0;
extern float D_004A46A4;
extern float D_004A46A8;

// Screen tint and lightning flashes. Only the members decompiled so far are declared.
class cScreenTint {
public:
    static bool PlayThunder(); // PSP name (doubtful; see cSSXAudio::Update)
    static unsigned int Colour();
    static float LightningRedColour();
    static float LightningGreenColour();
    static float LightningBlueColour();
    static void Fill(float value);
    static int& Enable() { return m_Enable; }
    static float& LightningChance() { return m_LightningChance; } // PSP name
    static int& LightningEnable() { return m_LightningEnable; }   // PSP name

    static int m_Enable;

    static float m_ColourR;
    static float m_ColourG;
    static float m_ColourB;
    static float m_FillR;
    static float m_FillG;
    static float m_FillB;
    static int m_OverrideWP;
    static int m_DisplayValues;
    static float m_XNColourR;
    static float m_XNColourG;
    static float m_XNColourB;
    static float m_XNLerp;
    static int m_LightningEnable;
    static int m_FrameId;
    static float m_LightningChance;
    static int m_LightningFadeIn;
    static int m_LightningFadeOut;
    static int m_LightningFadeIn2;
    static int m_LightningFadeIn3;
    static float m_LightningScale;
    static float m_LightningScale2;
    static float m_LightningScale3;
    static float m_LightningColourR;
    static float m_LightningColourG;
    static float m_LightningColourB;
    static float m_LightningColour2R;
    static float m_LightningColour2G;
    static float m_LightningColour2B;
    static float m_LightningColour3R;
    static float m_LightningColour3G;
    static float m_LightningColour3B;
    static int m_GammaEnable;
    static float m_GammaPower;
    static float m_GammaColourR;
    static float m_GammaColourG;
    static float m_GammaColourB;
    static float m_GammaFillR;
    static float m_GammaFillG;
    static float m_GammaFillB;
};

#endif /* RENDER_SCREENTINT_H */
