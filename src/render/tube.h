#ifndef RENDER_TUBE_H
#define RENDER_TUBE_H

#include "common.h"
#include "ui/uivector.h"
#include "_Unknown/cVisualEffect.h"

struct t4Vector;

// The tube effect. Only the settings used by decompiled code are declared (PSP names).
class cTube : public cVisualEffect {
public:
    static int& B() { return m_B; }
    static int& Enable() { return m_Enable; }
    static int& G() { return m_G; }
    static int& R() { return m_R; }
    static float& ScaleHeight() { return m_ScaleHeight; }
    static float& ScaleWidth() { return m_ScaleWidth; }
    virtual void update(); // PSP name; refreshes the shared tube colours

    static int m_Enable;
    static float m_ScaleWidth;
    static float m_ScaleHeight;
    static int m_R;
    static int m_G;
    static int m_B;
};

// A tube along a run of segments (PSP name). Size 0xC.
class cSimpleTube : public cTube {
public:
    cSimpleTube(int numSegments);
    virtual ~cSimpleTube();
    static void updateColours();
    void setPosition(int index, t4Vector& position);

    static tBxVertex m_vertices[262];
    static int m_initialized;
    static float m_lastR; // colours updateColours last wrote into m_vertices (no PSP name)
    static float m_lastG;
    static float m_lastB;

    /* 0x4 */ int m_numSegments;
    /* 0x8 */ t4Vector* m_positions;
};

#endif /* RENDER_TUBE_H */
