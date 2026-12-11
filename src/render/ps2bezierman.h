#ifndef RENDER_PS2BEZIERMAN_H
#define RENDER_PS2BEZIERMAN_H

#pragma interface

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

    float Unknown0; // Init sets the first to 8.0f
};

// An entry of the three patch lists.
struct tUnknownPatchEntry {
    /* 0x0 */ tPatchRecord* Patch;
    /* 0x4 */ int Flag; // the bool AddPatch is given
    /* 0x8 */ int Type; // which list: 0, 1 or 2
    /* 0xC */ short Unknown0C; // the patch's cache entry at its level; -1 until DrawPatches gets one
    /* 0xE */ char Unknown0E[0x2];
};

// An entry of the list for patches whose four lod bytes do not agree on one of those three levels. Type is 2 if
// any lod byte is 8, else 0. DrawPatches passes it to QueueMixedPatch as a tUnknownPatchEntry.
struct tUnknownMixedPatchEntry : public tUnknownPatchEntry {
    /* 0x10 */ unsigned char Lod[4];
};

// A patch QueuePatches queued without a pass (no source name).
struct tUnknownQueuedPatch {
    /* 0x0 */ short Textures[2]; // the patch's m_sTextures[0] and [1]
    /* 0x4 */ int Level;
    /* 0x8 */ tUnknownVifCacheEntry* Vif;
    /* 0xC */ const tUnknownPatchEntry* Entry;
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
    virtual void DrawPatches();
    virtual void AddPatch(tPatchRecord* patch, const unsigned char* lod, const int* indices, bool flag);
    virtual void AddPatch(tPatchRecord* patch, const unsigned char* lod, const int* indices, bool flag,
                          tLightMats* lights);
    // The cache's first basis table and first derivative table.
    t4Vector* GetBezST() { return mCache.Unknown190[0]; }
    t4Vector* GetBezdST() { return mCache.Unknown310[0]; }
    // Unnamed; Init calls it. It only clears the patch lists.
    void ClearPatchLists();
    // Unnamed: CheckProjectiveTexturesHits for the bounding box of the patch.
    unsigned int GetProjTexMask(tPatchRecord* patch); // descriptive name
    tUnknownVifCacheEntry* GetVifCache(int entry, int buffer);
    // Unnamed: queues the snow sparkles of a patch, as many as its size and the sparkle settings ask for.
    void DrawSparkles(const tPatchRecord* patch, const tUnknownPatchEntry* entry, unsigned long*& packet); // descriptive name
    // Unnamed: sets up the sparkle draw state and queues the sparkles of patch list 3 and of the mixed list's
    // entries with a type above 0 (DrawPatches).
    void QueueSparkles(unsigned long*& packet);
    // Unnamed: queues a patch whose cache entry is ready: a call of its cached VIF data and the passes the patch
    // asks for, or, with none, records it in Unknown5368 (DrawPatches).
    void QueuePatches(int level, int index, const tUnknownPatchEntry* entry, unsigned long*& packet);
    // Unnamed: QueuePatches for a level 2 patch, with an optional upload of the patch's four lod bytes and
    // control points first (DrawPatches passes the mixed list's).
    void QueueMixedPatch(int index, const tUnknownPatchEntry* entry, const unsigned char* lod, unsigned long*& packet);
    // Unnamed: writes a cache entry's VIF packet (DrawPatches).
    void BuildVifCache(int level, int index); // descriptive name
    // Unnamed: queues the reflection pass, which uploads the cache entry's normals and Unknown360, then starts a
    // VU1 program from programs (kBezierVUProgramsByLevel[level]) (DrawPatches).
    void DrawSpecularPass(const tUnknownBezierCacheEntry* cacheEntry, const tPatchRecord* patch, int level,
                       const int* programs, const tUnknownPatchEntry* entry, unsigned long*& packet);
    // Unnamed: adds a pass for each projective texture in mask, each starting a VU1 program from programs.
    void DrawProjTexPasses(int type, const int* programs, const tUnknownPatchEntry* entry, int mask,
                       unsigned long*& packet);

    /* 0x0008 */ char Unknown008[0x8];
    /* 0x0010 */ tUnknownBezierCache mCache;
    /* 0x0330 */ char Unknown330[0xC];
    /* 0x033C */ float mNearLODcm;
    /* 0x0340 */ float mFarLODcm;
    /* 0x0344 */ bool mWireModeEnabled;
    /* 0x0348 */ bool mBasePassEnabled;
    /* 0x034C */ bool mLightMapsEnabled;
    /* 0x0350 */ bool mShadowsEnabled;
    /* 0x0354 */ int mLmapStart;
    /* 0x0358 */ tUnknownBezierElement Unknown358[2];
    /* 0x0360 */ t4Matrix Unknown360; // loaded into VU1 for the normal pass (DrawSpecularPass)
    /* 0x03A0 */ char Unknown3A0[0x40];
    // VU1 parameters that DrawSparkles copies into the sparkle packet.
    /* 0x03E0 */ t4Matrix Unknown3E0;
    /* 0x0420 */ t4Vector Unknown420;
    // cDetailSystem::m_PS2SparkleSize, m_PS2MinSparkleSize and m_PS2MaxSparkleSize (DrawPatches).
    /* 0x0430 */ float Unknown430[3];
    /* 0x043C */ int Unknown43C; // the sparkle count, sent with Unknown420's quadword pair
    // Three buffers that Purge frees; their element types aren't known.
    /* 0x0440 */ tUnknownVifCacheEntry* Unknown440; // 900 entries
    /* 0x0444 */ tUnknownVifCacheEntry* Unknown444; // 220 entries
    /* 0x0448 */ tUnknownVifCacheEntry* Unknown448; // 140 entries
    /* 0x044C */ tUnknownVifCacheEntry* VifCache[3]; // the same three buffers
    // Four patch lists, each a count and its entries; ClearPatches empties them.
    /* 0x0458 */ int Unknown458;
    /* 0x045C */ tUnknownPatchEntry Unknown45C[900];
    /* 0x3C9C */ int Unknown3C9C;
    /* 0x3CA0 */ tUnknownPatchEntry Unknown3CA0[220];
    /* 0x4A60 */ int Unknown4A60;
    /* 0x4A64 */ tUnknownPatchEntry Unknown4A64[50];
    /* 0x4D84 */ int Unknown4D84;
    /* 0x4D88 */ tUnknownMixedPatchEntry Unknown4D88[75];
    /* 0x5364 */ int Unknown5364;
    // Patches QueuePatches queued without a pass (the count isn't known; the array is sized to fill the class).
    /* 0x5368 */ tUnknownQueuedPatch Unknown5368[1170];
    char Unknown9C88[0x8];
};

// Per level, the VU1 program addresses the patch passes start (filled by func_00393048; pairs of words, of which
// the passes read the first).
extern int* kBezierVUProgramsByLevel[4];
// The fourth of those tables (kBezierVUProgramsByLevel[3]), which QueueMixedPatch uses directly.
extern int kBezierVUProgramsLevel3[24];
// The matrix DrawPatches multiplies its camera-driven rotation by for Unknown360 (bss).
extern t4Matrix gPatchBaseMatrix;
// The scale DrawPatches gives the camera position for the angles of that rotation (-0.0005).
extern float kBezierDepthBias;

// Unnamed: see docs/unnamed_symbols.md.
void drawWireGrid(const t3Vector* points, const t2Vector* uvs, int n);
void vuRandom(float* value);

// Unnamed, empty; Purge calls it (render/ps2bezierman).
void func_0038D660();

// Inline bodies (their out-of-line copies are in inline/ps2bezierman_394BC0).
inline void cPS2BezierMan::SetNearLOD(float lod)
{
    mNearLODcm = lod;
}

inline void cPS2BezierMan::SetFarLOD(float lod)
{
    mFarLODcm = lod;
}

inline float cPS2BezierMan::GetNearLOD()
{
    return mNearLODcm;
}

inline float cPS2BezierMan::GetFarLOD()
{
    return mFarLODcm;
}

inline void cPS2BezierMan::SetLmapStart(int start)
{
    mLmapStart = start;
}

inline void cPS2BezierMan::EnableWireMode(bool enable)
{
    mWireModeEnabled = enable;
}

inline void cPS2BezierMan::EnableLightMaps(bool enable)
{
    mLightMapsEnabled = enable;
}

inline void cPS2BezierMan::EnableShadows(bool enable)
{
    mShadowsEnabled = enable;
}

inline bool cPS2BezierMan::IsWireModeEnabled()
{
    return mWireModeEnabled;
}

inline bool cPS2BezierMan::IsLightMapsEnabled()
{
    return mLightMapsEnabled;
}

inline bool cPS2BezierMan::IsShadowsEnabled()
{
    return mShadowsEnabled;
}

inline tUnknownVifCacheEntry* cPS2BezierMan::GetVifCache(int entry, int buffer)
{
    return &VifCache[buffer][entry];
}

#endif /* RENDER_PS2BEZIERMAN_H */
