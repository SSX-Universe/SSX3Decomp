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
    static void PlayThunder(); // PSP name
    static unsigned int Colour();
    static float LightningRedColour();
    static float LightningGreenColour();
    static float LightningBlueColour();
    static void Fill(float value);
    static int& Enable() { return m_Enable; }

    static int m_Enable;

    static float m_ColourR;
    static float m_ColourG;
    static float m_ColourB;
    static float m_FillR;
    static float m_FillG;
    static float m_FillB;
};

#endif /* RENDER_SCREENTINT_H */
