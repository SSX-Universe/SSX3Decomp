#ifndef RENDER_POWERUPFXTOGGLES_H
#define RENDER_POWERUPFXTOGGLES_H

#include "common.h"

// Debug-menu settings of the power-up effects (PSP names).
class cPowerUpFXToggles {
public:
    static int m_EnableSpeedBoostStreamers;
    static int m_EnableSpeedBoostScreenBlur;
    static float m_SpeedBoostScreenBlurMaxPercent;
    static float m_SpeedBoostScreenBlurIncreaseRate;
    static float m_SpeedBoostScreenBlurDecreaseRate;
    static float m_SpeedBoostMinSpeed;
    static float m_SpeedBoostMaxSpeed;
    static int m_MinSpeedBoostTimeBeforeBlur;
    static int m_TestTrickBoost;
    static int m_EnableSpeedBoostFX;
    static int m_UberStateTest;
    static int m_SuperUberStateTest;
    static int m_TestSpeedBoostRibbon;
    static int m_TestRedRibbon;
    static int m_TestOrangeRibbon;
};

#endif /* RENDER_POWERUPFXTOGGLES_H */
