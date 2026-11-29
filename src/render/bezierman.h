#ifndef RENDER_BEZIERMAN_H
#define RENDER_BEZIERMAN_H

#include "common.h"

// Draws the terrain patches. PSP names; only what decompiled code uses is declared. The virtuals are named from
// their PS2 vtable slots (_vt$13cPS2BezierMan), whose bodies follow the PSP declaration order; the PS2 table
// goes on past GetPatchDist (slots 21 and 22, not identified).
class cBezierMan {
public:
    cBezierMan();
    static cBezierMan* getBezierMan() { return TheBezierMan; }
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

    static cBezierMan* TheBezierMan;
};


#endif /* RENDER_BEZIERMAN_H */
