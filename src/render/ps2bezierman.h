#ifndef RENDER_PS2BEZIERMAN_H
#define RENDER_PS2BEZIERMAN_H

#include "render/bezierman.h"
#include "render/beziercache.h"

// One 256-byte entry of the VIF packet cache.
struct tUnknownVifCacheEntry {
    char Unknown00[0x100];
};

// An element with an empty constructor: retail keeps the set-up of a two-element constructor loop in
// cPS2BezierMan's constructor. Which member holds the pair isn't known.
struct tUnknownBezierElement {
    tUnknownBezierElement() {}

    char Unknown0[0x4];
};

// The PS2 patch renderer (the PSP's cPSPBezierMan). Size 0x9C90. Only the members used by decompiled code are
// declared.
class cPS2BezierMan : public cBezierMan {
public:
    cPS2BezierMan();
    virtual ~cPS2BezierMan();
    virtual void Init();
    virtual void Purge();
    virtual void Reset();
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
    tUnknownVifCacheEntry* GetVifCache(int entry, int buffer);

    /* 0x0008 */ char Unknown008[0x8];
    /* 0x0010 */ tUnknownBezierCache mCache;
    /* 0x033C */ float mNearLODcm;
    /* 0x0340 */ float mFarLODcm;
    /* 0x0344 */ bool mWireModeEnabled;
    /* 0x0348 */ char Unknown348[0x4]; // the PSP's mBasePassEnabled would sit here
    /* 0x034C */ bool mLightMapsEnabled;
    /* 0x0350 */ bool mShadowsEnabled;
    /* 0x0354 */ int mLmapStart;
    /* 0x0358 */ tUnknownBezierElement Unknown358[2];
    /* 0x0360 */ char Unknown360[0xE0];
    // Three buffers that Purge frees; their element types aren't known.
    /* 0x0440 */ char* Unknown440;
    /* 0x0444 */ char* Unknown444;
    /* 0x0448 */ char* Unknown448;
    /* 0x044C */ tUnknownVifCacheEntry* VifCache[2]; // the array length is not confirmed
    /* 0x0454 */ char Unknown454[0x4];
    // Four patch lists, each a count and its entries; ClearPatches empties them.
    /* 0x0458 */ int Unknown458;
    /* 0x045C */ char Unknown45C[0x3840];
    /* 0x3C9C */ int Unknown3C9C;
    /* 0x3CA0 */ char Unknown3CA0[0xDC0];
    /* 0x4A60 */ int Unknown4A60;
    /* 0x4A64 */ char Unknown4A64[0x320];
    /* 0x4D84 */ int Unknown4D84;
    /* 0x4D88 */ char Unknown4D88[0x4F08];
};

// Unnamed, empty; Purge calls it (render/ps2bezierman).
void func_0038D660();

#endif /* RENDER_PS2BEZIERMAN_H */
