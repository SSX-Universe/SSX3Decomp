#ifndef RENDER_SCREENTINT_H
#define RENDER_SCREENTINT_H

#include "common.h"

// Screen tint and lightning flashes. Only the members decompiled so far are declared.
class cScreenTint {
public:
    static float& ColourB() { return m_ColourB; }
    static float& ColourG() { return m_ColourG; }
    static float& ColourR() { return m_ColourR; }
    static int& DisplayValues() { return m_DisplayValues; }
    static float& FillB() { return m_FillB; }
    static float& FillG() { return m_FillG; }
    static float& FillR() { return m_FillR; }
    static int& FrameId() { return m_FrameId; }
    static float& LightningColour2B() { return m_LightningColour2B; }
    static float& LightningColour2G() { return m_LightningColour2G; }
    static float& LightningColour2R() { return m_LightningColour2R; }
    static float& LightningColour3B() { return m_LightningColour3B; }
    static float& LightningColour3G() { return m_LightningColour3G; }
    static float& LightningColour3R() { return m_LightningColour3R; }
    static float& LightningColourB() { return m_LightningColourB; }
    static float& LightningColourG() { return m_LightningColourG; }
    static float& LightningColourR() { return m_LightningColourR; }
    static int& LightningFadeIn() { return m_LightningFadeIn; }
    static int& LightningFadeIn2() { return m_LightningFadeIn2; }
    static int& LightningFadeIn3() { return m_LightningFadeIn3; }
    static int& LightningFadeOut() { return m_LightningFadeOut; }
    static float& LightningScale() { return m_LightningScale; }
    static float& LightningScale2() { return m_LightningScale2; }
    static float& LightningScale3() { return m_LightningScale3; }
    static int& OverrideWP() { return m_OverrideWP; }
    void update();                              // PSP name; cVisualEffect's second virtual
    static void DoLightningFlash(float distance); // PSP name
    static bool PlayThunder();                  // PSP name (doubtful; see cSSXAudio::Update)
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
    static int m_OldGammaEnable;
    static float m_OldGammaPower;
    static float m_OldGammaColourR;
    static float m_OldGammaColourG;
    static float m_OldGammaColourB;
    static float m_OldGammaFillR;
    static float m_OldGammaFillG;
    static float m_OldGammaFillB;
    // The current flash (PSP names). The colour getters return m_lightningBrightness times a channel.
    static int m_lightningFrame;
    static float m_lightningBrightness;
    static float m_redColour;
    static float m_greenColour;
    static float m_blueColour;
    static int m_blendMode;
    static float m_flashDistance;
    static int m_timeTillThunder;
};

#endif /* RENDER_SCREENTINT_H */
