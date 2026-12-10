#include "common.h"
#ifdef SKIP_ASM
#include "realmem.h"
#include "render/beziercache.h"
#include "eamath.h"
#include "render/ps2bezierman.h"
#include "world/worldcache.h"
#endif

INCLUDE_ASM("render/beziercache", __19tUnknownBezierCache);
#ifdef SKIP_ASM
tUnknownBezierCache::tUnknownBezierCache()
{
    Unknown00C[0] = 0;
    Unknown00C[1] = 0;
    Unknown00C[2] = 0;
}
#endif

INCLUDE_ASM("render/beziercache", func_00372B78__19tUnknownBezierCacheiiiiii);
#ifdef SKIP_ASM
// Allocates the tables for numN entries and blocksN normal blocks per level (4x4, 6x6 and 8x8 grids), frees every
// entry and block, and fills the curve parameter rows.
void tUnknownBezierCache::func_00372B78(int num0, int num1, int num2, int blocks0, int blocks1, int blocks2)
{
    float u;
    mCacheSize[0] = num0;
    mCacheSize[1] = num1;
    mCacheSize[2] = num2;
    Unknown00C[0] = new ("4x4CacheRecord", 0, 0) char[num0 * sizeof(tUnknownBezierCacheEntry)];
    Unknown00C[1] = new ("6x6CacheRecord", 0, 0) char[num1 * sizeof(tUnknownBezierCacheEntry)];
    Unknown00C[2] = new ("8x8CacheRecord", 0, 0) char[num2 * sizeof(tUnknownBezierCacheEntry)];
    Unknown018[0] = reinterpret_cast<tUnknownBezierCacheEntry*>(Unknown00C[0]);
    Unknown018[1] = reinterpret_cast<tUnknownBezierCacheEntry*>(Unknown00C[1]);
    Unknown018[2] = reinterpret_cast<tUnknownBezierCacheEntry*>(Unknown00C[2]);
    MEM_fill(Unknown00C[0], 0, num0 * sizeof(tUnknownBezierCacheEntry));
    MEM_fill(Unknown00C[1], 0, num1 * sizeof(tUnknownBezierCacheEntry));
    MEM_fill(Unknown00C[2], 0, num2 * sizeof(tUnknownBezierCacheEntry));

    Unknown024[0] = new ("4x4FreeList", 0, 0) int[num0];
    Unknown024[1] = new ("6x6FreeList", 0, 0) int[num1];
    Unknown024[2] = new ("8x8FreeList", 0, 0) int[num2];
    Unknown030[0] = Unknown024[0];
    Unknown030[1] = Unknown024[1];
    Unknown030[2] = Unknown024[2];
    mFreeListSP[0] = 0;
    mFreeListSP[1] = 0;
    mFreeListSP[2] = 0;
    for (int i = 0; i < num0; i++) {
        Unknown030[0][mFreeListSP[0]++] = i;
    }
    for (int i = 0; i < num1; i++) {
        Unknown030[1][mFreeListSP[1]++] = i;
    }
    for (int i = 0; i < num2; i++) {
        Unknown030[2][mFreeListSP[2]++] = i;
    }

    Unknown048[0] = (new ("4x4PosCache", 0, 0) tUnknownBezierGrid<t3Vector, 4>[num0])->V[0];
    Unknown048[1] = (new ("6x6PosCache", 0, 0) tUnknownBezierGrid<t3Vector, 6>[num1])->V[0];
    Unknown048[2] = (new ("8x8PosCache", 0, 0) tUnknownBezierGrid<t3Vector, 8>[num2])->V[0];
    Unknown054[0] = (new ("4x4UVCache", 0, 0) tUnknownBezierGrid<t2Vector, 4>[num0])->V[0];
    Unknown054[1] = (new ("6x6UVCache", 0, 0) tUnknownBezierGrid<t2Vector, 6>[num1])->V[0];
    Unknown054[2] = (new ("8x8UVCache", 0, 0) tUnknownBezierGrid<t2Vector, 8>[num2])->V[0];
    Unknown060[0] = (new ("4x4LMUVCache", 0, 0) tUnknownBezierGrid<t2Vector, 4>[num0])->V[0];
    Unknown060[1] = (new ("6x6LMUVCache", 0, 0) tUnknownBezierGrid<t2Vector, 6>[num1])->V[0];
    Unknown060[2] = (new ("8x8LMUVCache", 0, 0) tUnknownBezierGrid<t2Vector, 8>[num2])->V[0];

    for (int i = 0; i < 4; i++) {
        u = i * (1.0f / 3.0f);
        Unknown070[i] = t4Vector(u * u * u, u * u, u, 1.0f);
    }
    for (int i = 0; i < 6; i++) {
        u = i * (1.0f / 5.0f);
        Unknown0B0[i] = t4Vector(u * u * u, u * u, u, 1.0f);
    }
    for (int i = 0; i < 8; i++) {
        u = i * (1.0f / 7.0f);
        Unknown110[i] = t4Vector(u * u * u, u * u, u, 1.0f);
    }
    Unknown190[0] = Unknown070;
    Unknown190[1] = Unknown0B0;
    Unknown190[2] = Unknown110;
    Unknown19C[0] = 4;
    Unknown19C[1] = 6;
    Unknown19C[2] = 8;
    mNrmCacheSize[0] = blocks0;
    mNrmCacheSize[1] = blocks1;
    mNrmCacheSize[2] = blocks2;

    for (int level = 0; level < 3; level++) {
        for (int i = 0; i < mCacheSize[level]; i++) {
            Unknown018[level][i].Unknown8 = -1;
        }
    }

    if (blocks0 > 0) {
        Unknown1B4[0] = (new ("4x4NrmCache", 0, 0) tUnknownBezierGrid<t3Vector, 4>[blocks0])->V[0];
    }
    if (blocks1 > 0) {
        Unknown1B4[1] = (new ("6x6NrmCache", 0, 0) tUnknownBezierGrid<t3Vector, 6>[blocks1])->V[0];
    }
    if (blocks2 > 0) {
        Unknown1B4[2] = (new ("8x8NrmCache", 0, 0) tUnknownBezierGrid<t3Vector, 8>[blocks2])->V[0];
    }
    if (blocks0 > 0) {
        Unknown1C0[0] = new ("4x4FreeNrmList", 0, 0) int[blocks0];
    }
    if (blocks1 > 0) {
        Unknown1C0[1] = new ("6x6FreeNrmList", 0, 0) int[blocks1];
    }
    if (blocks2 > 0) {
        Unknown1C0[2] = new ("8x8FreeNrmList", 0, 0) int[blocks2];
    }
    Unknown1CC[0] = Unknown1C0[0];
    Unknown1CC[1] = Unknown1C0[1];
    Unknown1CC[2] = Unknown1C0[2];
    mFreeNrmListSP[0] = 0;
    mFreeNrmListSP[1] = 0;
    mFreeNrmListSP[2] = 0;
    for (int i = 0; i < blocks0; i++) {
        Unknown1CC[0][mFreeNrmListSP[0]++] = i;
    }
    for (int i = 0; i < blocks1; i++) {
        Unknown1CC[1][mFreeNrmListSP[1]++] = i;
    }
    for (int i = 0; i < blocks2; i++) {
        Unknown1CC[2][mFreeNrmListSP[2]++] = i;
    }

    for (int i = 0; i < 4; i++) {
        u = i * (1.0f / 3.0f);
        Unknown1F0[i] = t4Vector(u * (3.0f * u), 2.0f * u, 1.0f, 0.0f);
    }
    for (int i = 0; i < 6; i++) {
        u = i * (1.0f / 5.0f);
        Unknown230[i] = t4Vector(u * (3.0f * u), 2.0f * u, 1.0f, 0.0f);
    }
    for (int i = 0; i < 8; i++) {
        u = i * (1.0f / 7.0f);
        Unknown290[i] = t4Vector(u * (3.0f * u), 2.0f * u, 1.0f, 0.0f);
    }
    Unknown310[0] = Unknown1F0;
    Unknown310[1] = Unknown230;
    Unknown310[2] = Unknown290;
}
#endif

INCLUDE_ASM("render/beziercache", func_003737D0__19tUnknownBezierCache);
#ifdef SKIP_ASM
// Frees the buffers.
void tUnknownBezierCache::func_003737D0()
{
    if (Unknown00C[0]) {
        delete[] Unknown00C[0];
    }
    if (Unknown00C[1]) {
        delete[] Unknown00C[1];
    }
    if (Unknown00C[2]) {
        delete[] Unknown00C[2];
    }
    Unknown00C[0] = 0;
    Unknown00C[1] = 0;
    Unknown00C[2] = 0;
    if (Unknown024[0]) {
        delete[] Unknown024[0];
    }
    if (Unknown024[1]) {
        delete[] Unknown024[1];
    }
    if (Unknown024[2]) {
        delete[] Unknown024[2];
    }
    Unknown024[0] = 0;
    Unknown024[1] = 0;
    Unknown024[2] = 0;
    if (Unknown048[0]) {
        delete[] Unknown048[0];
    }
    if (Unknown048[1]) {
        delete[] Unknown048[1];
    }
    if (Unknown048[2]) {
        delete[] Unknown048[2];
    }
    Unknown048[0] = 0;
    Unknown048[1] = 0;
    Unknown048[2] = 0;
    if (Unknown054[0]) {
        delete[] Unknown054[0];
    }
    if (Unknown054[1]) {
        delete[] Unknown054[1];
    }
    if (Unknown054[2]) {
        delete[] Unknown054[2];
    }
    Unknown054[0] = 0;
    Unknown054[1] = 0;
    Unknown054[2] = 0;
    if (Unknown060[0]) {
        delete[] Unknown060[0];
    }
    if (Unknown060[1]) {
        delete[] Unknown060[1];
    }
    if (Unknown060[2]) {
        delete[] Unknown060[2];
    }
    Unknown060[0] = 0;
    Unknown060[1] = 0;
    Unknown060[2] = 0;
    if (Unknown1B4[0]) {
        delete[] Unknown1B4[0];
    }
    if (Unknown1B4[1]) {
        delete[] Unknown1B4[1];
    }
    if (Unknown1B4[2]) {
        delete[] Unknown1B4[2];
    }
    Unknown1B4[0] = 0;
    Unknown1B4[1] = 0;
    Unknown1B4[2] = 0;
    if (Unknown1C0[0]) {
        delete[] Unknown1C0[0];
    }
    if (Unknown1C0[1]) {
        delete[] Unknown1C0[1];
    }
    if (Unknown1C0[2]) {
        delete[] Unknown1C0[2];
    }
    Unknown1C0[0] = 0;
    Unknown1C0[1] = 0;
    Unknown1C0[2] = 0;
}
#endif

INCLUDE_ASM("render/beziercache", func_003739D0__19tUnknownBezierCache);
#ifdef SKIP_ASM
// Empties every level's tables and refills the free lists.
void tUnknownBezierCache::func_003739D0()
{
    int num0 = mCacheSize[0];
    int num1 = mCacheSize[1];
    int num2 = mCacheSize[2];
    MEM_fill(Unknown00C[0], 0, num0 * 12);
    MEM_fill(Unknown00C[1], 0, num1 * 12);
    MEM_fill(Unknown00C[2], 0, num2 * 12);
    mFreeListSP[0] = 0;
    mFreeListSP[1] = 0;
    mFreeListSP[2] = 0;
    for (int i = 0; i < num0; i++) {
        Unknown030[0][mFreeListSP[0]++] = i;
    }
    for (int i = 0; i < num1; i++) {
        Unknown030[1][mFreeListSP[1]++] = i;
    }
    for (int i = 0; i < num2; i++) {
        Unknown030[2][mFreeListSP[2]++] = i;
    }
    int blocks0 = mNrmCacheSize[0];
    int blocks1 = mNrmCacheSize[1];
    int blocks2 = mNrmCacheSize[2];
    for (int level = 0; level < 3; level++) {
        for (int i = 0; i < mCacheSize[level]; i++) {
            Unknown018[level][i].Unknown8 = -1;
            Unknown018[level][i].Unknown4 = 0;
            Unknown018[level][i].Patch = 0;
        }
    }
    mFreeNrmListSP[0] = 0;
    mFreeNrmListSP[1] = 0;
    mFreeNrmListSP[2] = 0;
    for (int i = 0; i < blocks0; i++) {
        Unknown1CC[0][mFreeNrmListSP[0]++] = i;
    }
    for (int i = 0; i < blocks1; i++) {
        Unknown1CC[1][mFreeNrmListSP[1]++] = i;
    }
    for (int i = 0; i < blocks2; i++) {
        Unknown1CC[2][mFreeNrmListSP[2]++] = i;
    }
}
#endif

INCLUDE_ASM("render/beziercache", func_00373C28__19tUnknownBezierCacheRC8t3VectorPA3_A3_CfT1R8t3Vector);
#ifdef SKIP_ASM
// A bicubic patch point from (u^3, u^2, u) and (v^3, v^2, v); the constant terms are 1.
void tUnknownBezierCache::func_00373C28(const t3Vector& u, const float (*m)[4][4], const t3Vector& v, t3Vector& out)
{
    out.x = (m[0][0][0] * u.x + m[0][1][0] * u.y + m[0][2][0] * u.z + m[0][3][0]) * v.x
        + (m[1][0][0] * u.x + m[1][1][0] * u.y + m[1][2][0] * u.z + m[1][3][0]) * v.y
        + (m[2][0][0] * u.x + m[2][1][0] * u.y + m[2][2][0] * u.z + m[2][3][0]) * v.z
        + (m[3][0][0] * u.x + m[3][1][0] * u.y + m[3][2][0] * u.z + m[3][3][0]);
    out.y = (m[0][0][1] * u.x + m[0][1][1] * u.y + m[0][2][1] * u.z + m[0][3][1]) * v.x
        + (m[1][0][1] * u.x + m[1][1][1] * u.y + m[1][2][1] * u.z + m[1][3][1]) * v.y
        + (m[2][0][1] * u.x + m[2][1][1] * u.y + m[2][2][1] * u.z + m[2][3][1]) * v.z
        + (m[3][0][1] * u.x + m[3][1][1] * u.y + m[3][2][1] * u.z + m[3][3][1]);
    out.z = (m[0][0][2] * u.x + m[0][1][2] * u.y + m[0][2][2] * u.z + m[0][3][2]) * v.x
        + (m[1][0][2] * u.x + m[1][1][2] * u.y + m[1][2][2] * u.z + m[1][3][2]) * v.y
        + (m[2][0][2] * u.x + m[2][1][2] * u.y + m[2][2][2] * u.z + m[2][3][2]) * v.z
        + (m[3][0][2] * u.x + m[3][1][2] * u.y + m[3][2][2] * u.z + m[3][3][2]);
}
#endif

INCLUDE_ASM("render/beziercache", func_00373EA8__19tUnknownBezierCacheRC8t4VectorPA3_A3_CfT1R8t3Vector);
#ifdef SKIP_ASM
// A bicubic patch point from two four-term parameter vectors.
void tUnknownBezierCache::func_00373EA8(const t4Vector& u, const float (*m)[4][4], const t4Vector& v, t3Vector& out)
{
    out.x = (m[0][0][0] * u.x + m[0][1][0] * u.y + m[0][2][0] * u.z + m[0][3][0] * u.w) * v.x
        + (m[1][0][0] * u.x + m[1][1][0] * u.y + m[1][2][0] * u.z + m[1][3][0] * u.w) * v.y
        + (m[2][0][0] * u.x + m[2][1][0] * u.y + m[2][2][0] * u.z + m[2][3][0] * u.w) * v.z
        + (m[3][0][0] * u.x + m[3][1][0] * u.y + m[3][2][0] * u.z + m[3][3][0] * u.w) * v.w;
    out.y = (m[0][0][1] * u.x + m[0][1][1] * u.y + m[0][2][1] * u.z + m[0][3][1] * u.w) * v.x
        + (m[1][0][1] * u.x + m[1][1][1] * u.y + m[1][2][1] * u.z + m[1][3][1] * u.w) * v.y
        + (m[2][0][1] * u.x + m[2][1][1] * u.y + m[2][2][1] * u.z + m[2][3][1] * u.w) * v.z
        + (m[3][0][1] * u.x + m[3][1][1] * u.y + m[3][2][1] * u.z + m[3][3][1] * u.w) * v.w;
    out.z = (m[0][0][2] * u.x + m[0][1][2] * u.y + m[0][2][2] * u.z + m[0][3][2] * u.w) * v.x
        + (m[1][0][2] * u.x + m[1][1][2] * u.y + m[1][2][2] * u.z + m[1][3][2] * u.w) * v.y
        + (m[2][0][2] * u.x + m[2][1][2] * u.y + m[2][2][2] * u.z + m[2][3][2] * u.w) * v.z
        + (m[3][0][2] * u.x + m[3][1][2] * u.y + m[3][2][2] * u.z + m[3][3][2] * u.w) * v.w;
}
#endif

INCLUDE_ASM("render/beziercache", func_00374180__19tUnknownBezierCachePC12tPatchRecordP8t3Vectori);
#ifdef SKIP_ASM
// Writes the level's grid of positions: VU0 evaluates the patch's coefficient rows (m_fBm0 to m_fBm3) with the
// level's basis rows in both directions (devvy: evalPatchPositions; the normals are func_00374518).
void tUnknownBezierCache::func_00374180(const tPatchRecord* patch, t3Vector* out, int level)
{
    int num = Unknown19C[level];
    t4Vector* rows = Unknown190[level];
    int i;
    asm volatile("lqc2 $vf1, 0x0(%0)\n"
                 "lqc2 $vf2, 0x10(%0)\n"
                 "lqc2 $vf3, 0x20(%0)\n"
                 "lqc2 $vf4, 0x30(%0)\n"
                 "lqc2 $vf5, 0x40(%0)\n"
                 "lqc2 $vf6, 0x50(%0)\n"
                 "lqc2 $vf7, 0x60(%0)\n"
                 "lqc2 $vf8, 0x70(%0)\n"
                 "lqc2 $vf9, 0x80(%0)\n"
                 "lqc2 $vf10, 0x90(%0)\n"
                 "lqc2 $vf11, 0xA0(%0)\n"
                 "lqc2 $vf12, 0xB0(%0)\n"
                 "lqc2 $vf13, 0xC0(%0)\n"
                 "lqc2 $vf14, 0xD0(%0)\n"
                 "lqc2 $vf15, 0xE0(%0)\n"
                 "lqc2 $vf16, 0xF0(%0)"
                 :
                 : "r"(&patch->m_fBm0));
    for (i = 0; i < num; i++) {
        asm volatile("lqc2 $vf17, 0x0(%0)\n"
                     "vmulax.xyzw ACC, $vf1, $vf17x\n"
                     "vmadday.xyzw ACC, $vf2, $vf17y\n"
                     "vmaddaz.xyzw ACC, $vf3, $vf17z\n"
                     "vmaddw.xyzw $vf18, $vf4, $vf17w\n"
                     "vmulax.xyzw ACC, $vf5, $vf17x\n"
                     "vmadday.xyzw ACC, $vf6, $vf17y\n"
                     "vmaddaz.xyzw ACC, $vf7, $vf17z\n"
                     "vmaddw.xyzw $vf19, $vf8, $vf17w\n"
                     "vmulax.xyzw ACC, $vf9, $vf17x\n"
                     "vmadday.xyzw ACC, $vf10, $vf17y\n"
                     "vmaddaz.xyzw ACC, $vf11, $vf17z\n"
                     "vmaddw.xyzw $vf20, $vf12, $vf17w\n"
                     "vmulax.xyzw ACC, $vf13, $vf17x\n"
                     "vmadday.xyzw ACC, $vf14, $vf17y\n"
                     "vmaddaz.xyzw ACC, $vf15, $vf17z\n"
                     "vmaddw.xyzw $vf21, $vf16, $vf17w"
                     :
                     : "r"(&rows[i]));
        for (int j = 0; j < num; j++) {
            t4Vector point;
            asm("lqc2 $vf22, 0x0(%1)\n"
                "vmulax.xyzw ACC, $vf18, $vf22x\n"
                "vmadday.xyzw ACC, $vf19, $vf22y\n"
                "vmaddaz.xyzw ACC, $vf20, $vf22z\n"
                "vmaddw.xyzw $vf23, $vf21, $vf22w\n"
                "sqc2 $vf23, %0"
                : "=m"(point)
                : "r"(&rows[j]));
            *out++ = reinterpret_cast<const t3Vector&>(point);
        }
    }
}
#endif

INCLUDE_ASM("render/beziercache", func_00374298__19tUnknownBezierCachePC12tPatchRecordP8t2Vectori);
#ifdef SKIP_ASM
// Writes the level's grid of texture coordinates, interpolated between the patch's four corners.
void tUnknownBezierCache::func_00374298(const tPatchRecord* patch, t2Vector* out, int level)
{
    int num = Unknown19C[level];
    t2Vector left = patch->m_fUV0[0];
    t2Vector right = patch->m_fUV0[1];
    t2Vector leftEnd = patch->m_fUV0[2];
    t2Vector rightEnd = patch->m_fUV0[3];
    float scale = 1.0f / (num - 1);
    t2Vector leftStep = (leftEnd - left) * scale;
    t2Vector rightStep = (rightEnd - right) * scale;
    for (int i = 0; i < num; i++) {
        t2Vector uv = left;
        t2Vector step = (right - left) * scale;
        for (int j = 0; j < num; j++) {
            *out++ = uv;
            uv += step;
        }
        left += leftStep;
        right += rightStep;
    }
}
#endif

INCLUDE_ASM("render/beziercache", func_00374440__19tUnknownBezierCachePC12tPatchRecordP8t2Vectori);
#ifdef SKIP_ASM
// Writes the level's grid of light map coordinates over the patch's rectangle.
void tUnknownBezierCache::func_00374440(const tPatchRecord* patch, t2Vector* out, int level)
{
    int num = Unknown19C[level];
    t2Vector start = patch->m_fMapScale[0];
    t2Vector step = patch->m_fMapScale[1];
    float scale = 1.0f / (num - 1);
    step.x *= scale;
    step.y *= scale;
    for (int i = 0; i < num; i++) {
        t2Vector uv = start;
        for (int j = 0; j < num; j++) {
            *out++ = uv;
            uv.y += step.y;
        }
        start.x += step.x;
    }
}
#endif

INCLUDE_ASM("render/beziercache", func_00374518__19tUnknownBezierCachePC12tPatchRecordP8t3Vectori);
#ifdef SKIP_ASM
// Writes the level's grid of unit normals: VU0 evaluates the patch's coefficient rows (m_fBm0 to m_fBm3) with the derivative
// rows in one direction and the plain rows in the other, then again the other way round; each normal is the cross
// product of the two tangents, scaled to unit length (left as it is when its length is 0).
void tUnknownBezierCache::func_00374518(const tPatchRecord* patch, t3Vector* out, int level)
{
    int num = Unknown19C[level];
    t4Vector* rows = Unknown190[level];
    t4Vector* derivatives = Unknown310[level];
    t3Vector* normal = out;
    int i;
    asm volatile("lqc2 $vf1, 0x0(%0)\n"
                 "lqc2 $vf2, 0x10(%0)\n"
                 "lqc2 $vf3, 0x20(%0)\n"
                 "lqc2 $vf4, 0x30(%0)\n"
                 "lqc2 $vf5, 0x40(%0)\n"
                 "lqc2 $vf6, 0x50(%0)\n"
                 "lqc2 $vf7, 0x60(%0)\n"
                 "lqc2 $vf8, 0x70(%0)\n"
                 "lqc2 $vf9, 0x80(%0)\n"
                 "lqc2 $vf10, 0x90(%0)\n"
                 "lqc2 $vf11, 0xA0(%0)\n"
                 "lqc2 $vf12, 0xB0(%0)\n"
                 "lqc2 $vf13, 0xC0(%0)\n"
                 "lqc2 $vf14, 0xD0(%0)\n"
                 "lqc2 $vf15, 0xE0(%0)\n"
                 "lqc2 $vf16, 0xF0(%0)"
                 :
                 : "r"(&patch->m_fBm0));
    for (i = 0; i < num; i++) {
        asm volatile("lqc2 $vf17, 0x0(%0)\n"
                     "vmulax.xyzw ACC, $vf1, $vf17x\n"
                     "vmadday.xyzw ACC, $vf2, $vf17y\n"
                     "vmaddaz.xyzw ACC, $vf3, $vf17z\n"
                     "vmaddw.xyzw $vf18, $vf4, $vf17w\n"
                     "vmulax.xyzw ACC, $vf5, $vf17x\n"
                     "vmadday.xyzw ACC, $vf6, $vf17y\n"
                     "vmaddaz.xyzw ACC, $vf7, $vf17z\n"
                     "vmaddw.xyzw $vf19, $vf8, $vf17w\n"
                     "vmulax.xyzw ACC, $vf9, $vf17x\n"
                     "vmadday.xyzw ACC, $vf10, $vf17y\n"
                     "vmaddaz.xyzw ACC, $vf11, $vf17z\n"
                     "vmaddw.xyzw $vf20, $vf12, $vf17w\n"
                     "vmulax.xyzw ACC, $vf13, $vf17x\n"
                     "vmadday.xyzw ACC, $vf14, $vf17y\n"
                     "vmaddaz.xyzw ACC, $vf15, $vf17z\n"
                     "vmaddw.xyzw $vf21, $vf16, $vf17w"
                     :
                     : "r"(&derivatives[i]));
        for (int j = 0; j < num; j++) {
            t4Vector point;
            asm("lqc2 $vf22, 0x0(%1)\n"
                "vmulax.xyzw ACC, $vf18, $vf22x\n"
                "vmadday.xyzw ACC, $vf19, $vf22y\n"
                "vmaddaz.xyzw ACC, $vf20, $vf22z\n"
                "vmaddw.xyzw $vf23, $vf21, $vf22w\n"
                "sqc2 $vf23, %0"
                : "=m"(point)
                : "r"(&rows[j]));
            *normal++ = reinterpret_cast<const t3Vector&>(point);
        }
    }
    normal = out;
    for (i = 0; i < num; i++) {
        asm volatile("lqc2 $vf17, 0x0(%0)\n"
                     "vmulax.xyzw ACC, $vf1, $vf17x\n"
                     "vmadday.xyzw ACC, $vf2, $vf17y\n"
                     "vmaddaz.xyzw ACC, $vf3, $vf17z\n"
                     "vmaddw.xyzw $vf18, $vf4, $vf17w\n"
                     "vmulax.xyzw ACC, $vf5, $vf17x\n"
                     "vmadday.xyzw ACC, $vf6, $vf17y\n"
                     "vmaddaz.xyzw ACC, $vf7, $vf17z\n"
                     "vmaddw.xyzw $vf19, $vf8, $vf17w\n"
                     "vmulax.xyzw ACC, $vf9, $vf17x\n"
                     "vmadday.xyzw ACC, $vf10, $vf17y\n"
                     "vmaddaz.xyzw ACC, $vf11, $vf17z\n"
                     "vmaddw.xyzw $vf20, $vf12, $vf17w\n"
                     "vmulax.xyzw ACC, $vf13, $vf17x\n"
                     "vmadday.xyzw ACC, $vf14, $vf17y\n"
                     "vmaddaz.xyzw ACC, $vf15, $vf17z\n"
                     "vmaddw.xyzw $vf21, $vf16, $vf17w"
                     :
                     : "r"(&rows[i]));
        for (int j = 0; j < num; j++) {
            t4Vector point;
            asm("lqc2 $vf22, 0x0(%1)\n"
                "vmulax.xyzw ACC, $vf18, $vf22x\n"
                "vmadday.xyzw ACC, $vf19, $vf22y\n"
                "vmaddaz.xyzw ACC, $vf20, $vf22z\n"
                "vmaddw.xyzw $vf23, $vf21, $vf22w\n"
                "sqc2 $vf23, %0"
                : "=m"(point)
                : "r"(&derivatives[j]));
            *normal = !(reinterpret_cast<const t3Vector&>(point) % *normal);
            normal++;
        }
    }
}
#endif

INCLUDE_RODATA("render/beziercache", D_00492728);

INCLUDE_RODATA("render/beziercache", D_00492738);

INCLUDE_RODATA("render/beziercache", D_00492748);

INCLUDE_RODATA("render/beziercache", D_00492758);

INCLUDE_RODATA("render/beziercache", D_00492768);

INCLUDE_RODATA("render/beziercache", D_00492778);

INCLUDE_RODATA("render/beziercache", D_00492788);

INCLUDE_RODATA("render/beziercache", D_00492798);

INCLUDE_RODATA("render/beziercache", D_004927A8);

INCLUDE_RODATA("render/beziercache", D_004927B8);

INCLUDE_RODATA("render/beziercache", D_004927C8);

INCLUDE_RODATA("render/beziercache", D_004927D8);

INCLUDE_RODATA("render/beziercache", D_004927E8);

INCLUDE_RODATA("render/beziercache", D_004927F8);

INCLUDE_RODATA("render/beziercache", D_00492808);

INCLUDE_RODATA("render/beziercache", D_00492818);

INCLUDE_RODATA("render/beziercache", D_00492828);

INCLUDE_RODATA("render/beziercache", D_00492838);

INCLUDE_RODATA("render/beziercache", D_00492848);

INCLUDE_RODATA("render/beziercache", D_00492858);

INCLUDE_RODATA("render/beziercache", D_00492868);

INCLUDE_ASM("render/beziercache", func_003747A0__19tUnknownBezierCachePC12tPatchRecordiib);
#ifdef SKIP_ASM
int tUnknownBezierCache::func_003747A0(const tPatchRecord* patch, int level, int view, bool flag)
{
    int index;
    if (mFreeListSP[level] > 0) {
        index = Unknown030[level][--mFreeListSP[level]];
    } else {
        index = -1;
    }
    int slot = index;
    t3Vector* pos;
    switch (level) {
    case 0:
        pos = Unknown048[0] + index * 16;
        break;
    case 1:
        pos = Unknown048[1] + slot * 36;
        break;
    case 2:
        pos = Unknown048[2] + index * 64;
        break;
    default:
        pos = 0;
        break;
    }
    t2Vector* uv;
    switch (level) {
    case 0:
        uv = Unknown054[0] + index * 16;
        break;
    case 1:
        uv = Unknown054[1] + slot * 36;
        break;
    case 2:
        uv = Unknown054[2] + index * 64;
        break;
    default:
        uv = 0;
        break;
    }
    t2Vector* lightMap;
    switch (level) {
    case 0:
        lightMap = Unknown060[0] + index * 16;
        break;
    case 1:
        lightMap = Unknown060[1] + slot * 36;
        break;
    case 2:
        lightMap = Unknown060[2] + index * 64;
        break;
    default:
        lightMap = 0;
        break;
    }
    func_00374180(patch, pos, level);
    func_00374298(patch, uv, level);
    func_00374440(patch, lightMap, level);
    tUnknownBezierCacheEntry* entry = Unknown018[level] + slot;
    tPatchRecord* record = const_cast<tPatchRecord*>(patch);
    entry->Patch = record;
    short* patchSlots = reinterpret_cast<short*>(&record->Unknown1A6);
    patchSlots[level] = index;
    entry->Unknown4 |= 0xC;
    entry->Unknown4 |= 1 << view;
    if (flag) {
        int block = Unknown1CC[level][--mFreeNrmListSP[level]];
        t3Vector* normals;
        switch (level) {
        case 0:
            normals = Unknown1B4[0] + block * 16;
            break;
        case 1:
            normals = Unknown1B4[1] + block * 36;
            break;
        case 2:
            normals = Unknown1B4[2] + block * 64;
            break;
        default:
            normals = 0;
            break;
        }
        func_00374518(patch, normals, level);
        entry->Unknown8 = block;
    }
    return index;
}
#endif

INCLUDE_ASM("render/beziercache", func_00374A88__19tUnknownBezierCacheiPC18tUnknownPatchEntryii);
#ifdef SKIP_ASM
void tUnknownBezierCache::func_00374A88(int count, const tUnknownPatchEntry* entries, int level, int view)
{
    unsigned int mask = (1 << view) | 0xC;
    for (int i = 0; i < count; i++) {
        int index = entries[i].Unknown0C;
        if (index >= 0) {
            tUnknownBezierCacheEntry* entry = Unknown018[level] + index;
            entry->Unknown4 |= mask;
        }
    }
}
#endif

INCLUDE_ASM("render/beziercache", func_00374AE0__19tUnknownBezierCacheiPC23tUnknownMixedPatchEntryii);
#ifdef SKIP_ASM
void tUnknownBezierCache::func_00374AE0(int count, const tUnknownMixedPatchEntry* entries, int level, int view)
{
    unsigned int mask = (1 << view) | 0xC;
    for (int i = 0; i < count; i++) {
        int index = entries[i].Unknown0C;
        if (index >= 0) {
            tUnknownBezierCacheEntry* entry = Unknown018[level] + index;
            entry->Unknown4 |= mask;
        }
    }
}
#endif

INCLUDE_ASM("render/beziercache", func_00374B38__19tUnknownBezierCache);
#ifdef SKIP_ASM
// Ages the cache entries: an entry flagged 4 or 8 loses that flag, an entry with other flags set is released (its
// patch forgets it and its indices go back to the free lists).
void tUnknownBezierCache::func_00374B38()
{
    int level;
    for (level = 0; level < 3; level++) {
        int i;
        int count = mCacheSize[level];
        tUnknownBezierCacheEntry* list = Unknown018[level];
        for (i = 0; i < count; i++) {
            tUnknownBezierCacheEntry* entry = &list[i];
            int flags = entry->Unknown4;
            if (flags & 4) {
                entry->Unknown4 = flags & ~4;
            } else if (flags & 8) {
                entry->Unknown4 = flags & ~8;
            } else if (flags != 0) {
                entry->Unknown4 = 0;
                short* patchSlots = reinterpret_cast<short*>(&entry->Patch->Unknown1A6);
                patchSlots[level] = -1;
                if (entry->Unknown8 >= 0) {
                    Unknown1CC[level][mFreeNrmListSP[level]++] = entry->Unknown8;
                    entry->Unknown8 = -1;
                }
                Unknown030[level][mFreeListSP[level]++] = i;
            }
        }
    }
}
#endif

