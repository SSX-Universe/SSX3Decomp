#include "common.h"
#ifdef SKIP_ASM
#include "realmem.h"
#include "render/beziercache.h"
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
    int num0 = Unknown000[0];
    int num1 = Unknown000[1];
    int num2 = Unknown000[2];
    MEM_fill(Unknown00C[0], 0, num0 * 12);
    MEM_fill(Unknown00C[1], 0, num1 * 12);
    MEM_fill(Unknown00C[2], 0, num2 * 12);
    Unknown03C[0] = 0;
    Unknown03C[1] = 0;
    Unknown03C[2] = 0;
    for (int i = 0; i < num0; i++) {
        Unknown030[0][Unknown03C[0]++] = i;
    }
    for (int i = 0; i < num1; i++) {
        Unknown030[1][Unknown03C[1]++] = i;
    }
    for (int i = 0; i < num2; i++) {
        Unknown030[2][Unknown03C[2]++] = i;
    }
    int blocks0 = Unknown1A8[0];
    int blocks1 = Unknown1A8[1];
    int blocks2 = Unknown1A8[2];
    for (int level = 0; level < 3; level++) {
        for (int i = 0; i < Unknown000[level]; i++) {
            Unknown018[level][i].Unknown8 = -1;
            Unknown018[level][i].Unknown4 = 0;
            Unknown018[level][i].Patch = 0;
        }
    }
    Unknown1D8[0] = 0;
    Unknown1D8[1] = 0;
    Unknown1D8[2] = 0;
    for (int i = 0; i < blocks0; i++) {
        Unknown1CC[0][Unknown1D8[0]++] = i;
    }
    for (int i = 0; i < blocks1; i++) {
        Unknown1CC[1][Unknown1D8[1]++] = i;
    }
    for (int i = 0; i < blocks2; i++) {
        Unknown1CC[2][Unknown1D8[2]++] = i;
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

INCLUDE_ASM("render/beziercache", func_00374180);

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

INCLUDE_ASM("render/beziercache", func_00374518);

