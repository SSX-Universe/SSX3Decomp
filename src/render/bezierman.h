#ifndef RENDER_BEZIERMAN_H
#define RENDER_BEZIERMAN_H

#pragma interface

#include "common.h"

struct tPatchRecord;
struct tLightMats;

// Draws the terrain patches. PSP names; only what decompiled code uses is declared. The virtuals are named from
// their PS2 vtable slots (_vt$13cPS2BezierMan), whose bodies follow the PSP declaration order; the PS2 table
// goes on past GetPatchDist with the two AddPatch overloads (slots 21 and 22).
class cBezierMan {
public:
    cBezierMan();
    static cBezierMan* getBezierMan() { return TheBezierMan; } // out-of-line copy in inline/bezierman_394B78
    // Creates the platform's patch manager.
    static cBezierMan* construct();

    /* 0x0 */ float m_currPatchDist;
    // vtable pointer at 0x4
    virtual ~cBezierMan();
    virtual void Init();
    virtual void Purge();
    virtual void Reset();
    virtual void UpdatePatchesCache();
    virtual void SetNearLOD(float lod);
    virtual void SetFarLOD(float lod);
    virtual float GetNearLOD();
    virtual float GetFarLOD();
    virtual void SetLmapStart(int start);
    virtual void EnableWireMode(bool enable);
    virtual void EnableLightMaps(bool enable);
    virtual void EnableShadows(bool enable);
    virtual bool IsWireModeEnabled();
    virtual bool IsLightMapsEnabled();
    virtual bool IsShadowsEnabled();
    virtual void ClearPatches();
    virtual void DrawPatches();
    virtual void SetPatchDist(float dist);
    virtual float GetPatchDist();
    virtual void AddPatch(tPatchRecord* patch, const unsigned char* lod, const int* indices, bool flag) = 0;
    virtual void AddPatch(tPatchRecord* patch, const unsigned char* lod, const int* indices, bool flag,
                          tLightMats* lights);

    static cBezierMan* TheBezierMan;
};


// Inline bodies (out-of-line copies in inline/bezierman_394B78).
inline void cBezierMan::Reset() {}

inline void cBezierMan::UpdatePatchesCache() {}

inline void cBezierMan::SetPatchDist(float dist)
{
    m_currPatchDist = dist;
}

inline float cBezierMan::GetPatchDist()
{
    return m_currPatchDist;
}

inline void cBezierMan::AddPatch(tPatchRecord* patch, const unsigned char* lod, const int* indices, bool flag,
                          tLightMats* lights)
{
    // Retail calls this same virtual again through the vtable (slot 22); cPS2BezierMan overrides it.
    AddPatch(patch, lod, indices, flag, lights);
}

#endif /* RENDER_BEZIERMAN_H */
