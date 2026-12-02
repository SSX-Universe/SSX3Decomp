//Known file in project
#ifndef RENDER_BEZIERCACHE_H
#define RENDER_BEZIERCACHE_H

#include "common.h"
#include "vector.h"

struct tPatchRecord;

// One 12-byte entry of the cache's per-level tables (no source name).
struct tUnknownBezierCacheEntry {
    /* 0x0 */ tPatchRecord* Patch;
    /* 0x4 */ unsigned int Unknown4;
    /* 0x8 */ int Unknown8; // -1 when unused
};

// A 16-byte element with an empty constructor (no source name): retail keeps the set-up of its array
// constructor loops in the cache's constructor. What it holds isn't known.
struct tUnknownBezierCacheElement {
    tUnknownBezierCacheElement() {}

    char Unknown0[0x10];
};

// The cache that cPS2BezierMan holds at 0x10 (render/beziercache; no source name). Size 0x32C as far as the
// holder's layout shows. Its arrays have one element per detail level; the levels' grids are 4, 6 and 8
// vertices square.
struct tUnknownBezierCache {
    tUnknownBezierCache();
    // Unnamed (see docs/unnamed_symbols.md).
    void func_00372B78(int a, int b, int c, int d, int e, int f);
    void func_003737D0();
    void func_003739D0();
    void func_00373C28(const t3Vector& u, const float (*m)[4][4], const t3Vector& v, t3Vector& out);
    void func_00373EA8(const t4Vector& u, const float (*m)[4][4], const t4Vector& v, t3Vector& out);
    void func_00374298(const tPatchRecord* patch, t2Vector* out, int level);
    void func_00374440(const tPatchRecord* patch, t2Vector* out, int level);

    /* 0x000 */ int Unknown000[3];                     // entries per level
    /* 0x00C */ char* Unknown00C[3];                   // zeroed and freed buffers, 12 bytes per entry
    /* 0x018 */ tUnknownBezierCacheEntry* Unknown018[3];
    /* 0x024 */ char* Unknown024[3];
    /* 0x030 */ int* Unknown030[3];                    // free entry indices
    /* 0x03C */ int Unknown03C[3];                     // number of free entry indices
    /* 0x048 */ char* Unknown048[3];
    /* 0x054 */ char* Unknown054[3];
    /* 0x060 */ char* Unknown060[3];
    // The constructor shows six empty array-constructor loops (4, 6 and 8 elements, twice). The offsets of
    // those six arrays are inferred, not shown by any code.
    /* 0x06C */ tUnknownBezierCacheElement Unknown06C[4];
    /* 0x0AC */ tUnknownBezierCacheElement Unknown0AC[6];
    /* 0x10C */ tUnknownBezierCacheElement Unknown10C[8];
    /* 0x18C */ char Unknown18C[0x10];
    /* 0x19C */ int Unknown19C[3];                     // grid vertices along one side
    /* 0x1A8 */ int Unknown1A8[3];                     // blocks per level
    /* 0x1B4 */ char* Unknown1B4[3];
    /* 0x1C0 */ char* Unknown1C0[3];
    /* 0x1CC */ int* Unknown1CC[3];                    // free block indices
    /* 0x1D8 */ int Unknown1D8[3];                     // number of free block indices
    /* 0x1E4 */ tUnknownBezierCacheElement Unknown1E4[4];
    /* 0x224 */ tUnknownBezierCacheElement Unknown224[6];
    /* 0x284 */ tUnknownBezierCacheElement Unknown284[8];
    /* 0x304 */ char Unknown304[0x28];
};

#endif /* RENDER_BEZIERCACHE_H */
