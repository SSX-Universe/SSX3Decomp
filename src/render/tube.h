#ifndef RENDER_TUBE_H
#define RENDER_TUBE_H

#include "common.h"

struct t4Vector;

// The tube effect. Only the settings used by decompiled code are declared (PSP names).
class cTube {
public:
    virtual ~cTube();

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

    /* 0x4 */ int m_numSegments;
    /* 0x8 */ t4Vector* m_positions;
};

#endif /* RENDER_TUBE_H */
