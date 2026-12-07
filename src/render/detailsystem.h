#ifndef RENDER_DETAILSYSTEM_H
#define RENDER_DETAILSYSTEM_H

#include "common.h"

// The sparkling detail system. Only the settings used by decompiled code are declared (PSP names).
class cDetailSystem {
public:
    static int& Enable() { return m_Enable; }
    static int m_Enable;
    static float m_SpinScale;
    static float m_PS2SparkleCount;
    static float m_PS2SparkleSize;
    static float m_PS2MinSparkleSize;
    static float m_PS2MaxSparkleSize;
    static float m_XBoxNumSparkles;
    static float m_XBoxSize;
    static float m_XBoxMinSize;
    static float m_XBoxMaxSize;
};

#endif /* RENDER_DETAILSYSTEM_H */
