#ifndef RENDER_PS2GRIDMESH_H
#define RENDER_PS2GRIDMESH_H

#include "common.h"
#include "object/flagnode.h"

// The PS2 grid mesh (cPSPGridMesh in the PSP build). Only what decompiled code uses is declared.
class cPS2GridMesh : public cGridMesh {
public:
    void SetScale(float scale);

    /* 0x008 */ char Unknown008[0x18C];
    /* 0x194 */ float Scale;
    /* 0x198 */ float PackScale; // 32767 / Scale: the factor to 16-bit fixed point
};

#endif /* RENDER_PS2GRIDMESH_H */
