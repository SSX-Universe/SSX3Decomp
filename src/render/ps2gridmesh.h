#ifndef RENDER_PS2GRIDMESH_H
#define RENDER_PS2GRIDMESH_H

#include "common.h"
#include "object/flagnode.h"

// The PS2 grid mesh (cPSPGridMesh in the PSP build). Only what decompiled code uses is declared.
class cPS2GraphicsMan;

class cPS2GridMesh : public cGridMesh {
public:
    cPS2GridMesh(int width, int height, cPS2GraphicsMan* gfxMan, int flags); // cPSPGridMesh's has the PSP name
    virtual ~cPS2GridMesh();
    void SetScale(float scale);
    // Unnamed; see docs/unnamed_symbols.md.
    void func_00385A38(short* verts, int index, const t3Vector& pos); // packs a vertex to 16-bit fixed point
    void func_00385BA0(short* uvs, int index, const t2Vector& uv);    // packs a UV to 4.12 fixed point

    /* 0x008 */ char Unknown008[0x18C];
    /* 0x194 */ float Scale;
    /* 0x198 */ float PackScale; // 32767 / Scale: the factor to 16-bit fixed point
    /* 0x19C */ char* Unknown19C; // freed by the destructor
    /* 0x1A0 */ char Unknown1A0[0x2C]; // the object is 0x1CC bytes (CreateGridMesh)
};

#endif /* RENDER_PS2GRIDMESH_H */
