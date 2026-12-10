#ifndef RENDER_BEZIERCACHE_H
#define RENDER_BEZIERCACHE_H

#include "common.h"
#include "vector.h"

struct tPatchRecord;
struct tUnknownPatchEntry;
struct tUnknownMixedPatchEntry;

// One 12-byte entry of the cache's per-level tables (no source name).
struct tUnknownBezierCacheEntry {
    /* 0x0 */ tPatchRecord* Patch;
    /* 0x4 */ unsigned int Unknown4;
    /* 0x8 */ int Unknown8; // -1 when unused
};

// One square grid of n x n vectors, as the cache allocates them per entry or block (no source name). The empty
// constructor matters: retail runs the nested constructor loops for each grid.
template <class T, int n>
struct tUnknownBezierGrid {
    tUnknownBezierGrid() {}

    T V[n][n];
};

// The cache that cPS2BezierMan holds at 0x10 (render/beziercache; no source name). Size 0x320, 16-byte aligned
// (Init stores its parameter tables with sq). Its arrays have one element per detail level; the levels'
// grids are 4, 6 and 8 vertices square. Init allocates everything and fills the tables.
struct tUnknownBezierCache {
    tUnknownBezierCache();
    // Unnamed (see docs/unnamed_symbols.md).
    void Init(int a, int b, int c, int d, int e, int f); // descriptive name
    void Purge(); // descriptive name
    void Reset(); // descriptive name
    void func_00373C28(const t3Vector& u, const float (*m)[4][4], const t3Vector& v, t3Vector& out);
    void func_00373EA8(const t4Vector& u, const float (*m)[4][4], const t4Vector& v, t3Vector& out);
    // Unnamed (not decompiled yet): fills the positions of an entry's grid (CachePatch).
    void BuildPositions(const tPatchRecord* patch, t3Vector* out, int level); // descriptive name
    void BuildUVs(const tPatchRecord* patch, t2Vector* out, int level); // descriptive name
    void BuildLightmapUVs(const tPatchRecord* patch, t2Vector* out, int level); // descriptive name
    // Unnamed (not decompiled yet): fills the normals of a block's grid (CachePatch).
    void BuildNormals(const tPatchRecord* patch, t3Vector* out, int level); // descriptive name
    // Unnamed (cPS2BezierMan::DrawPatches): gets the patch a cache entry at level and returns its index (-1 if
    // none is free).
    int CachePatch(const tPatchRecord* patch, int level, int view, bool flag); // descriptive name
    // Unnamed: marks the cache entries of count list entries as used in this view (bit view, and 0xC).
    void func_00374A88(int count, const tUnknownPatchEntry* entries, int level, int view);
    void func_00374AE0(int count, const tUnknownMixedPatchEntry* entries, int level, int view);
    void Age(); // unnamed; DrawPatches calls it in view 0

    /* 0x000 */ int mCacheSize[3];                     // entries per level
    /* 0x00C */ char* Unknown00C[3];                   // the entry buffers ("4x4CacheRecord" etc.), 12 bytes per entry
    /* 0x018 */ tUnknownBezierCacheEntry* Unknown018[3]; // the same buffers as entries
    /* 0x024 */ int* Unknown024[3];                    // "4x4FreeList" etc.
    /* 0x030 */ int* Unknown030[3];                    // the same: free entry indices
    /* 0x03C */ int mFreeListSP[3];                     // number of free entry indices
    /* 0x048 */ t3Vector* Unknown048[3];               // "4x4PosCache" etc.: a 4x4/6x6/8x8 grid per entry
    /* 0x054 */ t2Vector* Unknown054[3];               // "4x4UVCache" etc.: a grid per entry
    /* 0x060 */ t2Vector* Unknown060[3];               // "4x4LMUVCache" etc.: a grid per entry
    // Per level, one (u^3, u^2, u, 1) row for each grid step u = i / (n - 1).
    /* 0x070 */ t4Vector Unknown070[4];
    /* 0x0B0 */ t4Vector Unknown0B0[6];
    /* 0x110 */ t4Vector Unknown110[8];
    /* 0x190 */ t4Vector* Unknown190[3];               // Unknown070, Unknown0B0 and Unknown110
    /* 0x19C */ int Unknown19C[3];                     // grid vertices along one side: 4, 6 and 8
    /* 0x1A8 */ int mNrmCacheSize[3];                     // blocks per level
    /* 0x1B4 */ t3Vector* Unknown1B4[3];               // "4x4NrmCache" etc.: a grid per block
    /* 0x1C0 */ int* Unknown1C0[3];                    // "4x4FreeNrmList" etc.
    /* 0x1CC */ int* Unknown1CC[3];                    // the same: free block indices
    /* 0x1D8 */ int mFreeNrmListSP[3];                     // number of free block indices
    // Per level, the derivative rows (3u^2, 2u, 1, 0).
    /* 0x1F0 */ t4Vector Unknown1F0[4];
    /* 0x230 */ t4Vector Unknown230[6];
    /* 0x290 */ t4Vector Unknown290[8];
    /* 0x310 */ t4Vector* Unknown310[3];               // Unknown1F0, Unknown230 and Unknown290
};

#endif /* RENDER_BEZIERCACHE_H */
