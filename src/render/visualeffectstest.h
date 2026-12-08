#ifndef RENDER_VISUALEFFECTSTEST_H
#define RENDER_VISUALEFFECTSTEST_H

#pragma interface
#include "common.h"
#include "_Unknown/cVisualEffect.h"

// The HUD test and world painter display settings that cVisualEffectsTestMenu edits (PSP names, in the PSP
// order; the PSP's m_lastElementId has no PS2 counterpart in this block). Retail vtable 0x00492FD0.
class cVisualEffectsTest : public cVisualEffect {
public:
    virtual ~cVisualEffectsTest() {}
    virtual void update();
    virtual void render();
    static int& HUDEnable() { return m_HUDEnable; }
    static int& ShowCurrentElement() { return m_ShowCurrentElement; }
    static int& HUDPrint() { return m_HUDPrint; }
    static int& CurrElement() { return m_CurrElement; }
    static int& PositionX() { return m_PositionX; }
    static int& PositionY() { return m_PositionY; }
    static int& SizeX() { return m_SizeX; }
    static int& SizeY() { return m_SizeY; }
    static int& ScaleX() { return m_ScaleX; }
    static int& ScaleY() { return m_ScaleY; }
    static int& Alpha() { return m_Alpha; }
    static int& Red() { return m_Red; }
    static int& Green() { return m_Green; }
    static int& Blue() { return m_Blue; }
    static int& LayerOffset() { return m_LayerOffset; }
    static int& Enable() { return m_Enable; }
    static int& LayerId() { return m_LayerId; }

    static int m_HUDEnable;
    static int m_ShowCurrentElement;
    static int m_HUDPrint;
    static int m_CurrElement;
    static int m_PositionX;
    static int m_PositionY;
    static int m_SizeX;
    static int m_SizeY;
    static int m_ScaleX;
    static int m_ScaleY;
    static int m_Alpha;
    static int m_Red;
    static int m_Green;
    static int m_Blue;
    static int m_LayerOffset;
    static int m_Enable;
    static int m_LayerId;
};

#endif /* RENDER_VISUALEFFECTSTEST_H */
