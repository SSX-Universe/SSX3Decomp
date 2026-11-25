#ifndef RENDER_PS2LIGHTMAN_H
#define RENDER_PS2LIGHTMAN_H

#include "common.h"

class cLightInst;

// The PS2 light manager (the PSP build's cPSPLightMan). Only the members used by decompiled code are declared.
class cPS2LightMan {
public:
    cLightInst** GetLightObj(int index);
    void Purge();

    /* 0x00 */ char Unknown00[0x4]; // vtable pointer
    /* 0x04 */ cLightInst** m_pLights;
};

#endif /* RENDER_PS2LIGHTMAN_H */
