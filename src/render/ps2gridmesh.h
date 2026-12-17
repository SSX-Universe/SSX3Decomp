#ifndef RENDER_PS2GRIDMESH_H
#define RENDER_PS2GRIDMESH_H

#pragma interface

#include "common.h"
#include "object/flagnode.h"

// The PS2 grid mesh (cPSPGridMesh in the PSP build). Only what decompiled code uses is declared.
class cPS2GraphicsMan;

// One strip of a grid mesh's packed vertex data (unnamed). Size 0x10.
struct tGridStrip {
    /* 0x0 */ int cnt;     // the strip length (July 17 assert "pAStrip->cnt == m_StripLen")
    /* 0x4 */ short* Verts;   // 16-bit fixed point (PackVertex)
    /* 0x8 */ short* Uvs;     // 4.12 fixed point (PackUv)
    /* 0xC */ short* Colours; // RGBA 5551 (PackColour)
};

class cPS2GridMesh : public cGridMesh {
public:
    cPS2GridMesh(int width, int height, cPS2GraphicsMan* gfxMan, int flags); // cPSPGridMesh's has the PSP name
    virtual ~cPS2GridMesh();
    virtual bool IsOk();
    virtual void Update(t3Vector* verts); // descriptive name
    virtual void Update(t2Vector* uvs); // descriptive name
    virtual void Update(t3Vector* verts, tARGB* colours); // descriptive name
    virtual void Render(const t4Matrix* instanceMatrix, const tMaterialBlockRecord* materials, t4Matrix* textureMatrix);
    virtual void Render(const t4Matrix* instanceMatrix, int texture, t4Matrix* textureMatrix);
    virtual void SetScale(float scale);
    // Unnamed; see docs/unnamed_symbols.md.
    void Update(t3Vector* verts, tARGB* colours, t2Vector* uvs); // updates all three
    void PackVertex(short* verts, int index, const t3Vector& pos); // packs a vertex to 16-bit fixed point
    void PackColour(short* colours, int index, const tARGB& colour); // packs a colour to 16-bit (RGBA 5551)
    void PackUv(short* uvs, int index, const t2Vector& uv);    // packs a UV to 4.12 fixed point
    int GetPacketSize(int numStrip, int stripLen); // sets up the strips' DMA tags; returns one buffer's size
    void BuildPacket(int numStrip, int stripLen, tGridStrip* strips, char* mem); // points the strips into mem

    /* 0x008 */ char Unknown008[0x4];
    // The strips are split into chunks that fit one DMA buffer (GetPacketSize fills these): a running size and
    // the number of strips and of vertices in each chunk.
    /* 0x00C */ struct tGridChunk {
        int Size;
        int NumStrips;
        int NumVertices;
    } Chunks[32]; // descriptive name
    /* 0x18C */ int NumChunks; // descriptive name
    /* 0x190 */ unsigned short m_iWidth;  // PSP name (an int there)
    /* 0x192 */ unsigned short m_iHeight; // PSP name (an int there)
    /* 0x194 */ float Scale;
    /* 0x198 */ float PackScale; // 32767 / Scale: the factor to 16-bit fixed point
    /* 0x19C */ char* m_pMem; // PSP name; freed by the destructor
    /* 0x1A0 */ int m_ActiveHandle; // descriptive name: the strip buffer last handed to the GS (-1 at first); the other one is updated
    /* 0x1A4 */ int m_bUpdate;   // PSP name: set once a buffer has new data
    /* 0x1A8 */ int m_iDMASize; // descriptive name: the quadwords of one buffer
    /* 0x1AC */ char* Packets[2]; // descriptive name: the two packed vertex buffers in m_pMem
    /* 0x1B4 */ tGridStrip* Strips[2]; // descriptive name: the two strip buffers
    /* 0x1BC */ int m_iNumStrip; // PSP name: height - 1
    /* 0x1C0 */ int m_iStripLen; // PSP name: width * 2
    /* 0x1C4 */ cPS2GraphicsMan* m_pGfxMan; // PSP name
    /* 0x1C8 */ bool mbOK; // PSP name; the object is 0x1CC bytes (CreateGridMesh)
};

// Inline bodies (their out-of-line copies are in inline/ps2gridmesh_396108).
inline bool cPS2GridMesh::IsOk()
{
    return mbOK;
}

inline void cPS2GridMesh::SetScale(float scale)
{
    Scale = scale;
    PackScale = 32767.0f / scale;
}

#endif /* RENDER_PS2GRIDMESH_H */
