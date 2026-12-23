#include "common.h"
#include "render/ps2bezierman.h"
#include "render/ps2graphicsman.h"
#include "render/rendertoggles.h"
#include "util/menu.h"
#include "eamath.h"
#include "world/worldcache.h"
#include "render/detailsystem.h"
#include "render/ps2scratchpad.h"
#include "render/bxps2tex.h"
#include "render/bxps2ds.h"
#include "bx/memman.h"

extern int kBezierVUProgramsLevel0[];
extern int kBezierVUProgramsLevel1[];
extern int kBezierVUProgramsLevel2[];
extern int kBezierVUProgramsLevel3[];
int* kBezierVUProgramsByLevel[4] = {kBezierVUProgramsLevel0, kBezierVUProgramsLevel1, kBezierVUProgramsLevel2, kBezierVUProgramsLevel3};

INCLUDE_ASM("render/ps2bezierman", __13cPS2BezierMan);
#ifdef SKIP_ASM
cPS2BezierMan::cPS2BezierMan()
{
    Init();
}
#endif

INCLUDE_ASM("render/ps2bezierman", _$_13cPS2BezierMan);
#ifdef SKIP_ASM
cPS2BezierMan::~cPS2BezierMan()
{
    Purge();
}
#endif

INCLUDE_ASM("render/ps2bezierman", construct__10cBezierMan);
#ifdef SKIP_ASM
cBezierMan* cBezierMan::construct()
{
    return new ("PS2BezierMan", 0, 0) cPS2BezierMan;
}
#endif

INCLUDE_ASM("render/ps2bezierman", Init__13cPS2BezierMan);
#ifdef SKIP_ASM
// Texture coordinates for the 6x6 and 8x8 patch grids, in the block after the base matrix gPatchBaseMatrix (the 6x6 table
// has room for eight columns; see docs/unnamed_symbols.md).
struct tBezierUvTables {
    /* 0x00 */ char Unknown00[0x40]; // gPatchBaseMatrix, the base matrix
    /* 0x40 */ t2Vector Grid6[8][6];
    /* 0x1C0 */ t2Vector Grid8[8][8];
};

void cPS2BezierMan::Init()
{
    mCache.Init(900, 0xDC, 0x8C, 0, 0x92, 0x5D);
    m4x4VifCache = new ("4x4VifCache", 0, 0) tVifCacheEntry[900];
    m6x6VifCache = new ("6x6VifCache", 0, 0) tVifCacheEntry[220];
    m8x8VifCache = new ("8x8VifCache", 0, 0) tVifCacheEntry[140];
    VifCache[0] = m4x4VifCache;
    mLmapStart = 0;
    VifCache[1] = m6x6VifCache;
    mNearLODcm = 3000.0f;
    VifCache[2] = m8x8VifCache;
    mWireModeEnabled = true;
    mBasePassEnabled = true;
    mLightMapsEnabled = true;
    mShadowsEnabled = true;
    mFarLODcm = 15000.0f;
    Unknown358[0].Unknown0 = 8.0f;
    ClearPatchLists();
    for (int i = 0; i < 6; i++) {
        for (int j = 0; j < 6; j++) {
            reinterpret_cast<tBezierUvTables*>(&gPatchBaseMatrix)->Grid6[j][i] = t2Vector(j * 0.2f, i * 0.2f);
        }
    }
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            reinterpret_cast<tBezierUvTables*>(&gPatchBaseMatrix)->Grid8[j][i] =
                t2Vector(j * (1.0f / 7.0f), i * (1.0f / 7.0f));
        }
    }
}
#endif

INCLUDE_ASM("render/ps2bezierman", Purge__13cPS2BezierMan);
#ifdef SKIP_ASM
void cPS2BezierMan::Purge()
{
    func_0038D660();
    if (m4x4VifCache) {
        delete[] m4x4VifCache;
    }
    if (m6x6VifCache) {
        delete[] m6x6VifCache;
    }
    if (m8x8VifCache) {
        delete[] m8x8VifCache;
    }
}
#endif

INCLUDE_ASM("render/ps2bezierman", Reset__13cPS2BezierMan);
#ifdef SKIP_ASM
void cPS2BezierMan::Reset()
{
    mCache.Reset();
}
#endif

INCLUDE_ASM("render/ps2bezierman", ClearPatches__13cPS2BezierMan);
#ifdef SKIP_ASM
void cPS2BezierMan::ClearPatches()
{
    mNum4x4Patches = 0;
    mNum6x6Patches = 0;
    mNum8x8Patches = 0;
    mNumMixedPatches = 0;
}
#endif

INCLUDE_ASM("render/ps2bezierman", AddPatch__13cPS2BezierManP12tPatchRecordPCUcPCibP10tLightMats);
#ifdef SKIP_ASM
// Puts the patch on the list for its lod level when all four lod bytes agree, else on the mixed list. A full
// list drops the patch.
void cPS2BezierMan::AddPatch(tPatchRecord* patch, const unsigned char* lod, const int* indices, bool flag,
                             tLightMats* lights)
{
    if (lod[0] == lod[2] && lod[1] == lod[3] && lod[0] == lod[1]) {
        switch (lod[0]) {
        case 4:
            if (mNum4x4Patches < 900) {
                tPatchEntry* entry = &m4x4Patches[mNum4x4Patches++];
                entry->Flag = flag;
                entry->Patch = patch;
                entry->Type = 0;
                entry->mCache = patch->m_sCacheRecord[0];
            }
            break;
        case 6:
            if (mNum6x6Patches < 220) {
                tPatchEntry* entry = &m6x6Patches[mNum6x6Patches++];
                entry->Flag = flag;
                entry->Type = 1;
                entry->Patch = patch;
                entry->mCache = patch->m_sCacheRecord[1];
            }
            break;
        case 8:
            if (mNum8x8Patches < 50) {
                tPatchEntry* entry = &m8x8Patches[mNum8x8Patches++];
                entry->Flag = flag;
                entry->Type = 2;
                entry->Patch = patch;
                entry->mCache = patch->m_sCacheRecord[2];
            }
            break;
        }
    } else if (mNumMixedPatches < 75) {
        tMixedPatchEntry* entry = &mMixedPatches[mNumMixedPatches++];
        entry->Flag = flag;
        entry->Patch = patch;
        entry->Type = (lod[0] == 8 || lod[1] == 8 || lod[2] == 8 || lod[3] == 8) ? 2 : 0;
        entry->mCache = patch->m_sCacheRecord[2];
        for (int i = 0; i < 4; i++) {
            entry->Lod[i] = lod[i];
        }
    }
}
#endif

INCLUDE_ASM("render/ps2bezierman", AddPatch__13cPS2BezierManP12tPatchRecordPCUcPCib);
#ifdef SKIP_ASM
void cPS2BezierMan::AddPatch(tPatchRecord* patch, const unsigned char* lod, const int* indices, bool flag)
{
    if (!cRenderToggles::m_DisablePatches) {
        AddPatch(patch, lod, indices, flag, 0);
    }
}
#endif

INCLUDE_ASM("render/ps2bezierman", DrawPatches__13cPS2BezierMan);
#ifdef SKIP_ASM
// The fractional part of x (DrawPatches wraps its angles to [0, 2 pi) with it).
static inline float DrawPatches_frac(float x) { return x - static_cast<int>(x); }

// The byte hash of a key that the defer manager's tables use.
static inline unsigned char DrawPatches_hash(int key)
{
    return ((key << 5) + key) ^ ((((key >> 8) << 5) + key) >> 8) ^ ((((key >> 16) << 5) + key) >> 16) ^
           ((((key >> 24) << 5) + key) >> 24);
}

static inline unsigned char DrawPatches_texHash(const cDrawStateList* list, cTexKey key)
{
    int texHash = static_cast<short>(key.Value) | (((static_cast<int>(key.Value) >> 16) + 2) << 16);
    return DrawPatches_hash(reinterpret_cast<int>(list) ^ texHash);
}

// Finds the defer entry for the draw state list and textures, or adds it.
static inline tDeferEntry* DrawPatches_find(cPS2DeferManager* deferMan, const cDrawStateList* list,
                                                   cTexKey key, unsigned char hash, int unknown)
{
    tDeferEntry* entry = deferMan->Find(list, key, hash, unknown);
    if (entry != 0) {
        return entry;
    }
    tDeferEntry* newEntry = &deferMan->mStates[deferMan->mUsedStates++];
    newEntry->DrawStateList = list;
    newEntry->TexKey = key;
    newEntry->ViewState = unknown;
    newEntry->ChainHead = 0;
    newEntry->Unknown14 = 0;
    newEntry->mImmState = 0;
    entry = newEntry;
    int sortKey = getSortKey(list, key);
    entry->Next = deferMan->Buckets[hash];
    deferMan->Buckets[hash] = entry;
    deferMan->SortSlots[deferMan->NumSortSlots].Key = sortKey;
    deferMan->SortSlots[deferMan->NumSortSlots++].Head = entry;
    return entry;
}

// 99.97% (same behaviour): only the order of the two addiu setting &rotation and &a before `b * a` differs (a
// file-local `mul(a, b)` returning `b * a` matches; see docs/problematic_functions.md). Each cache loop has its own counter (one function-scope `i` swapped s1/s2 in the
// mixed-patch loop).
void cPS2BezierMan::DrawPatches()
{
    cPS2GraphicsMan* graphics = static_cast<cPS2GraphicsMan*>(GrMan);
    unsigned long*& packet = graphics->VifPtr;
    mNumQueuedPatches = 0;
    graphics->SetTextureClamp(GM_CLAMP_WRAPU_WRAPV);
    graphics->m_pCurrentDrawState->m_bitGroups[0] |= GM_CLAMP_CLAMPU_CLAMPV << (DS_CLAMP_SHIFT + 2); // context 1
    cPS2DeferManager* deferMan = graphics->mpDeferMan;
    if (graphics->NetMatrixValid == 0) {
        graphics->ComputeNetMatrix();
    }
    int curViewState = deferMan->mCurViewState;
    int unknown = curViewState;
    t4Matrix view = graphics->GetView();
    int viewIndex = graphics->mViewIndex;
    t4Matrix camera = view;
    camera.transposeInverse();
    t4Vector position = camera.getOffset();

    float angleA = position.Vector.Y * kBezierDepthBias;
    float angleB = position.Vector.X * kBezierDepthBias;
    angleA = DrawPatches_frac(angleA * 0.15915494f) * 6.2831855f;
    angleB = DrawPatches_frac(angleB * 0.15915494f) * 6.2831855f;
    float sinA, cosA, sinB, cosB;
    EA::Math::fSinCos(angleA, sinA, cosA);
    EA::Math::fSinCos(angleB, sinB, cosB);
    {
        t4Matrix a(1.0f, 0.0f, 0.0f, 0.0f, 0.0f, sinA, -cosA, 0.0f, 0.0f, cosA, sinA, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f);
        t4Matrix b(sinB, 0.0f, cosB, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, -cosB, 0.0f, sinB, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f);
        const t4Matrix* pa = &a;
        t4Matrix rotation = b * *pa;
        mSpecularMatrix = rotation * gPatchBaseMatrix;
    }

    float spinX = position.Vector.Y * cDetailSystem::m_SpinScale;
    float spinY = position.Vector.X * cDetailSystem::m_SpinScale;
    float spinZ = position.Vector.Z * cDetailSystem::m_SpinScale;
    spinX = DrawPatches_frac(spinX * 0.15915494f) * 6.2831855f;
    spinY = DrawPatches_frac(spinY * 0.15915494f) * 6.2831855f;
    spinZ = DrawPatches_frac(spinZ * 0.15915494f) * 6.2831855f;
    float sinX, cosX, sinY, cosY, sinZ, cosZ;
    EA::Math::fSinCos(spinX, sinX, cosX);
    EA::Math::fSinCos(spinY, sinY, cosY);
    EA::Math::fSinCos(spinZ, sinZ, cosZ);
    mSparkleRotation.setIdentity();
    mSparkleRotation.rotate(t4Vector::XAxis, spinX);
    mSparkleRotation.rotate(t4Vector::YAxis, spinY);
    mSparkleRotation.rotate(t4Vector::ZAxis, spinZ);
    // The sizes are read through the cDetailSystem reference accessors, which keeps the loads below the
    // mSparkleColour store.
    mSparkleColour = t4Vector(128.0f, 128.0f, 128.0f, 128.0f);
    mSparkleSize[0] = cDetailSystem::PS2SparkleSize();
    mSparkleSize[1] = cDetailSystem::PS2MinSparkleSize();
    mSparkleSize[2] = cDetailSystem::PS2MaxSparkleSize();

    graphics->PushDrawState();
    graphics->SetDrawLayer(2);
    graphics->SetAlphaSort(GM_SORT_OPAQUE, 0);
    graphics->SetPixelTest(GM_DEPTH_GREATER_EQUAL, GM_ATEST_NONE, 0x14);
    graphics->SetBlendMode(GM_SRCxONE__DSTxZERO);
    graphics->m_pCurrentDrawState->m_bitGroups[1] =
        (graphics->m_pCurrentDrawState->m_bitGroups[1] & ~(DS_ABLEND_BITS << 5)) | (GM_SRCxMINUS_SRC_ALPHA__DSTxSRC_ALPHA << (DS_ABLEND_SHIFT + 5));
    mCache.markUsed(mNum4x4Patches, m4x4Patches, 0, viewIndex);
    mCache.markUsed(mNum6x6Patches, m6x6Patches, 1, viewIndex);
    mCache.markUsed(mNum8x8Patches, m8x8Patches, 2, viewIndex);
    mCache.markUsed(mNumMixedPatches, mMixedPatches, 2, viewIndex);
    if (viewIndex == 0) {
        mCache.Age();
    }
    graphics->m_pCurrentDrawState->m_bitGroups[0] =
        (graphics->m_pCurrentDrawState->m_bitGroups[0] & ~DS_VIFCODESTATE_BITS) | (VIFCODE_BEZ << DS_VIFCODESTATE_SHIFT);
    graphics->m_pCurrentDrawState->m_bitGroups[3] &= ~DS_DMADATAPTR_BITS;
    graphics->m_pCurrentDrawState->m_bitGroups[2] =
        (graphics->m_pCurrentDrawState->m_bitGroups[2] & ~DS_VIEWPORT_BITS) | (deferMan->mActivePortIndex & DS_VIEWPORT_BITS);
    sDrawState* state = graphics->m_pCurrentDrawState;
    const cDrawStateList* list = deferMan->Find(
        state, DrawPatches_hash(state->m_bitGroups[0] ^ state->m_bitGroups[1] ^ state->m_bitGroups[2] ^ state->m_bitGroups[3]));

    for (int i = 0; i < mNum8x8Patches; i++) {
        tPatchEntry* entry = &m8x8Patches[i];
        tPatchRecord* patch = entry->Patch;
        if (entry->mCache < 0) {
            entry->mCache = mCache.CachePatch(patch, 2, viewIndex, (patch->m_iFlags & 0x600000) != 0);
            if (entry->mCache >= 0) {
                BuildVifCache(2, entry->mCache);
            }
        }
        QueuePatches(2, entry->mCache, entry, packet);
    }
    for (int i = 0; i < mNum6x6Patches; i++) {
        tPatchEntry* entry = &m6x6Patches[i];
        tPatchRecord* patch = entry->Patch;
        if (entry->mCache < 0) {
            entry->mCache = mCache.CachePatch(patch, 1, viewIndex, (patch->m_iFlags & 0x600000) != 0);
            if (entry->mCache >= 0) {
                BuildVifCache(1, entry->mCache);
            }
        }
        QueuePatches(1, entry->mCache, entry, packet);
    }
    for (int i = 0; i < mNum4x4Patches; i++) {
        tPatchEntry* entry = &m4x4Patches[i];
        tPatchRecord* patch = entry->Patch;
        if (entry->mCache < 0) {
            entry->mCache = mCache.CachePatch(patch, 0, viewIndex, false);
            if (entry->mCache >= 0) {
                BuildVifCache(0, entry->mCache);
            }
        }
        QueuePatches(0, entry->mCache, entry, packet);
    }
    graphics->m_pCurrentDrawState->m_bitGroups[0] =
        (graphics->m_pCurrentDrawState->m_bitGroups[0] & ~DS_VIFCODESTATE_BITS) | (VIFCODE_BEZ_MxN << DS_VIFCODESTATE_SHIFT);
    graphics->m_pCurrentDrawState->m_bitGroups[3] &= ~DS_DMADATAPTR_BITS;
    for (int i = 0; i < mNumMixedPatches; i++) {
        tMixedPatchEntry* entry = &mMixedPatches[i];
        tPatchRecord* patch = entry->Patch;
        if (entry->mCache < 0) {
            entry->mCache = mCache.CachePatch(patch, 2, viewIndex, (patch->m_iFlags & 0x600000) != 0);
            if (entry->mCache >= 0) {
                BuildVifCache(2, entry->mCache);
            }
        }
        QueueMixedPatch(entry->mCache, entry, entry->Lod, packet);
    }

    if (mNumQueuedPatches != 0) {
        cTexKey key = *reinterpret_cast<const cTexKey*>(mQueuedPatches[0].Textures);
        graphics->SetTexture(mQueuedPatches[0].Textures[0], 0);
        graphics->SetTexture(mQueuedPatches[0].Textures[1], 1);
        graphics->SetTextureClamp(GM_CLAMP_WRAPU_WRAPV);
        graphics->m_pCurrentDrawState->m_bitGroups[0] |= GM_CLAMP_CLAMPU_CLAMPV << (DS_CLAMP_SHIFT + 2); // context 1
        tDeferEntry* deferEntry = DrawPatches_find(deferMan, list, key, DrawPatches_texHash(list, key), unknown);
        unsigned long* start = packet;
        unsigned long* p = UNCACHED_ACCEL(unsigned long*, start);
        for (int n = 0; n < mNumQueuedPatches; n++) {
            tQueuedPatch* queued = &mQueuedPatches[n];
            cTexKey textures = *reinterpret_cast<const cTexKey*>(queued->Textures);
            if (!(textures == key)) {
                unsigned long* end = reinterpret_cast<unsigned long*>(reinterpret_cast<unsigned int>(p) & 0x0FFFFFFF);
                packet = end;
                reinterpret_cast<tDMAChainer*>(deferEntry)
                    ->append(reinterpret_cast<unsigned int>(start), reinterpret_cast<unsigned int>(end));
                packet += 2;
                start = packet;
                p = UNCACHED_ACCEL(unsigned long*, start);
                graphics->SetTexture(queued->Textures[0], 0);
                graphics->SetTexture(queued->Textures[1], 1);
                deferEntry = DrawPatches_find(deferMan, list, textures, DrawPatches_texHash(list, textures), unknown);
                key = textures;
            }
            p[0] = static_cast<unsigned long>(reinterpret_cast<unsigned int>(queued->Vif)) << 32 | DMA_TAG_CALL;
            p[1] = 0;
            p[2] = DMA_TAG_CNT | 1;
            p[3] = 0;
            const int* programs = kBezierVUProgramsByLevel[queued->Level];
            int flag = queued->Entry->Flag;
            p[4] = 0;
            p[5] = static_cast<unsigned long>(programs[(flag + 2) * 2] | VIF_MSCAL) << 32;
            p += 6;
        }
        unsigned long* end = reinterpret_cast<unsigned long*>(reinterpret_cast<unsigned int>(p) & 0x0FFFFFFF);
        packet = end;
        reinterpret_cast<tDMAChainer*>(deferEntry)
            ->append(reinterpret_cast<unsigned int>(start), reinterpret_cast<unsigned int>(end));
        packet += 2;
    }
    graphics->PopDrawState();
    graphics->SetTexture(-1, 0);
    graphics->SetTexture(-1, 1);
    graphics->m_pCurrentDrawState->m_bitGroups[0] &= ~DS_VIFCODESTATE_BITS;
    graphics->m_pCurrentDrawState->m_bitGroups[3] &= ~DS_DMADATAPTR_BITS;
    QueueSparkles(packet);
}
#endif

INCLUDE_ASM("render/ps2bezierman", drawWireGrid__FPC8t3VectorPC8t2Vectori);
#ifdef SKIP_ASM
// Draws a square grid of n x n points as n strips along its rows, then n strips along its columns, with
// texture coordinates from uvs and a flat grey colour.
void drawWireGrid(const t3Vector* points, const t2Vector* uvs, int n)
{
    cGraphicsMan* graphics = GrMan;
    tBxVertex verts[64];
    for (int row = 0; row < n; row++) {
        for (int i = 0; i < n; i++) {
            int index = row * n + i;
            t4Vector position(points[index], 1.0f);
            verts[i].p = position;
            verts[i].u = uvs[index].Vector.X;
            verts[i].v = uvs[index].Vector.Y;
            verts[i].one = 1.0f;
            verts[i].b = 0x80;
            verts[i].g = 0x80;
            verts[i].r = 0x80;
            verts[i].a = 0x80;
        }
        graphics->RenderLineStrip(n, verts, 0);
    }
    for (int column = 0; column < n; column++) {
        for (int i = 0; i < n; i++) {
            int index = i * n + column;
            t4Vector position(points[index], 1.0f);
            verts[i].p = position;
            verts[i].u = uvs[index].Vector.X;
            verts[i].v = uvs[index].Vector.Y;
            verts[i].one = 1.0f;
            verts[i].b = 0x80;
            verts[i].g = 0x80;
            verts[i].r = 0x80;
            verts[i].a = 0x80;
        }
        graphics->RenderLineStrip(n, verts, 0);
    }
}
#endif

INCLUDE_ASM("render/ps2bezierman", BuildVifCache__13cPS2BezierManii);
#ifdef SKIP_ASM
// Writes cache entry index's VIF packet for a level: DMA references that unpack the entry's position, UV and
// lightmap UV grids (mCache.m4x4PosCache etc.) into VU memory, then a DMA return.
void cPS2BezierMan::BuildVifCache(int level, int index)
{
    int n = level * 2 + 4;
    t3Vector* pos;
    switch (level) {
    case 0:
        pos = mCache.m4x4PosCache + index * 16;
        break;
    case 1:
        pos = mCache.m6x6PosCache + index * 36;
        break;
    case 2:
        pos = mCache.m8x8PosCache + index * 64;
        break;
    default:
        pos = 0;
        break;
    }
    t2Vector* uv;
    switch (level) {
    case 0:
        uv = mCache.m4x4UVCache + index * 16;
        break;
    case 1:
        uv = mCache.m6x6UVCache + index * 36;
        break;
    case 2:
        uv = mCache.m8x8UVCache + index * 64;
        break;
    default:
        uv = 0;
        break;
    }
    t2Vector* lmuv;
    switch (level) {
    case 0:
        lmuv = mCache.m4x4LMUVCache + index * 16;
        break;
    case 1:
        lmuv = mCache.m6x6LMUVCache + index * 36;
        break;
    case 2:
        lmuv = mCache.m8x8LMUVCache + index * 64;
        break;
    default:
        lmuv = 0;
        break;
    }
    int count = n * n;
    unsigned long* p =
        UNCACHED_ACCEL(unsigned long*, &VifCache[level][index]);
    p[0] = DMA_TAG_CNT | 3;
    p[1] = 0;
    p[2] = 0x3000000005000000;
    p[3] = 0;
    p[4] = 0x3F8000003F800000;
    p[5] = 0x4040404020000000;
    p[6] = 0;
    p[7] = static_cast<unsigned long>(count << 16 | 0x78008000) << 32;
    p[8] = ((count * 3) >> 2 | DMA_TAG_REF) | static_cast<unsigned long>(reinterpret_cast<unsigned int>(pos)) << 32;
    p[9] = 0;
    p[10] = DMA_TAG_CNT | 1;
    p[11] = 0;
    p[12] = 0x5050505020000000;
    p[13] = static_cast<unsigned long>(count << 16 | 0x74008040) << 32;
    p[14] = (count >> 1 | DMA_TAG_REF) | static_cast<unsigned long>(reinterpret_cast<unsigned int>(uv)) << 32;
    p[15] = 0;
    p += 16;
    p[0] = DMA_TAG_CNT | 1;
    p[1] = 0;
    p[2] = 0x5050505020000000;
    p[3] = static_cast<unsigned long>(count << 16 | 0x74008080) << 32;
    p[4] = (count >> 1 | DMA_TAG_REF) | static_cast<unsigned long>(reinterpret_cast<unsigned int>(lmuv)) << 32;
    p[5] = 0;
    p += 6;
    p[0] = DMA_TAG_RET;
    p[1] = 0;
}
#endif

INCLUDE_ASM("render/ps2bezierman", GetProjTexMask__13cPS2BezierManP12tPatchRecord);
#ifdef SKIP_ASM
unsigned int cPS2BezierMan::GetProjTexMask(tPatchRecord* patch)
{
    return static_cast<cPS2GraphicsMan*>(GrMan)
        ->CheckProjectiveTexturesHits(t4Vector(patch->m_fvMin, 1.0f), t4Vector(patch->m_fvMax, 1.0f));
}
#endif

#ifdef SKIP_ASM
// Queues the DMA data from start to end with the current draw state on the defer manager (no source name; retail
// has it inlined in these passes).
static inline void queueDeferPacket(cPS2GraphicsMan* graphics, unsigned long* start, unsigned long* end, int flag)
{
    cPS2DeferManager* deferMan = graphics->mpDeferMan;
    sDrawState* state = graphics->m_pCurrentDrawState;
    if (deferMan->mNumSubmitDMA < 0xA28) {
        int port = deferMan->mActivePortIndex & 0x1F;
        state->m_bitGroups[2] = (state->m_bitGroups[2] & ~DS_VIEWPORT_BITS) | port;
        int unknown = deferMan->mCurViewState;
        tDeferPacket* deferPacket = reinterpret_cast<tDeferPacket*>(
            (deferMan->mNumSubmitDMA++ << 7) + (reinterpret_cast<unsigned int>(deferMan->Packets) | 0x30000000));
        deferPacket->DrawState = *state;
        deferPacket->Start = start;
        deferPacket->End = end;
        deferPacket->ViewState = unknown;
        deferPacket->Flag = flag;
    }
}
#endif

INCLUDE_ASM("render/ps2bezierman", QueuePatches__13cPS2BezierManiiPC11tPatchEntryRPUl);
#ifdef SKIP_ASM
void cPS2BezierMan::QueuePatches(int level, int index, const tPatchEntry* entry, unsigned long*& packet)
{
    bool queued = false;
    tBezierCacheEntry* cacheEntry = &mCache.mCacheRecord[level][index];
    tPatchRecord* patch = static_cast<tPatchRecord*>(loadScratchpad(entry->Patch, 0x1B0, 2));
    tVifCacheEntry* vif = &VifCache[level][index];
    int n = level * 2 + 4;
    cPS2GraphicsMan* graphics = static_cast<cPS2GraphicsMan*>(GrMan);
    bool reflection = (patch->m_iFlags & 0x600000) && n;
    if (reflection) {
        if (cRenderToggles::m_DisablePatchReflection != 0) {
            reflection = false;
        } else {
            queued |= reflection;
        }
    }
    unsigned int shadowMask = 0;
    if (level == 2) {
        shadowMask = GetProjTexMask(patch);
    }
    bool shadows = shadowMask != 0;
    if (shadows) {
        if (cRenderToggles::m_DisablePatchShadow != 0) {
            shadows = false;
        } else {
            queued |= shadows;
        }
    }
    switch (patch->m_iFlags & 0x180000) {
    case 0x80000:
        graphics->SetTextureClamp(GM_CLAMP_CLAMPU_WRAPV);
        queued = true;
        break;
    case 0x100000:
        graphics->SetTextureClamp(GM_CLAMP_WRAPU_CLAMPV);
        queued = true;
        break;
    case 0x180000:
        graphics->SetTextureClamp(GM_CLAMP_CLAMPU_CLAMPV);
        queued = true;
        break;
    default:
        graphics->SetTextureClamp(GM_CLAMP_WRAPU_WRAPV);
        break;
    }
    if (queued) {
        graphics->SetTexture(patch->m_sTextures[0], 0);
        graphics->SetTexture(patch->m_sTextures[1], 1);
        unsigned long* start = packet;
        unsigned long* p = UNCACHED_ACCEL(unsigned long*, start);
        unsigned long call = static_cast<unsigned long>(reinterpret_cast<unsigned int>(vif)) << 32 | DMA_TAG_CALL;
        p[0] = call; // DMA call
        p[1] = 0;
        p[2] = DMA_TAG_CNT | 1;
        p[3] = 0;
        const int* programs = kBezierVUProgramsByLevel[level];
        int extra = entry->Flag;
        p[4] = 0;
        p[5] = (unsigned long)(programs[(extra + 2) * 2] | VIF_MSCAL) << 32;
        p += 6;
        unsigned long* end = reinterpret_cast<unsigned long*>(reinterpret_cast<unsigned int>(p) & 0x0FFFFFFF);
        packet = end;
        queueDeferPacket(graphics, start, end, 0);
        packet += 2;
        if (reflection) {
            DrawSpecularPass(cacheEntry, patch, level, programs, entry, packet);
        }
        if (shadows) {
            DrawProjTexPasses(level, programs, entry, shadowMask, packet);
        }
    } else {
        mQueuedPatches[mNumQueuedPatches].Textures[0] = patch->m_sTextures[0];
        mQueuedPatches[mNumQueuedPatches].Textures[1] = patch->m_sTextures[1];
        mQueuedPatches[mNumQueuedPatches].Level = level;
        mQueuedPatches[mNumQueuedPatches].Vif = vif;
        mQueuedPatches[mNumQueuedPatches].Entry = entry;
        mNumQueuedPatches++;
    }
}
#endif

INCLUDE_ASM("render/ps2bezierman", QueueMixedPatch__13cPS2BezierManiPC11tPatchEntryPCUcRPUl);
#ifdef SKIP_ASM
void cPS2BezierMan::QueueMixedPatch(int index, const tPatchEntry* entry, const unsigned char* lod,
                                  unsigned long*& packet)
{
    tBezierCacheEntry* cacheEntry = &mCache.mCacheRecord[2][index];
    tPatchRecord* patch = static_cast<tPatchRecord*>(loadScratchpad(entry->Patch, 0x1B0, 2));
    tVifCacheEntry* vif = &VifCache[2][index];
    cPS2GraphicsMan* graphics = static_cast<cPS2GraphicsMan*>(GrMan);
    bool reflection = (patch->m_iFlags & 0x600000) != 0;
    if (reflection) {
        if (cRenderToggles::m_DisablePatchReflection != 0) {
            reflection = false;
        }
    }
    unsigned int shadowMask = GetProjTexMask(patch);
    bool shadows = shadowMask != 0;
    if (cRenderToggles::m_DisablePatchShadow != 0) {
        shadows = false;
    }
    graphics->SetTexture(patch->m_sTextures[0], 0);
    graphics->SetTexture(patch->m_sTextures[1], 1);
    switch (patch->m_iFlags & 0x180000) {
    case 0x80000:
        graphics->SetTextureClamp(GM_CLAMP_CLAMPU_WRAPV);
        break;
    case 0x100000:
        graphics->SetTextureClamp(GM_CLAMP_WRAPU_CLAMPV);
        break;
    case 0x180000:
        graphics->SetTextureClamp(GM_CLAMP_CLAMPU_CLAMPV);
        break;
    default:
        graphics->SetTextureClamp(GM_CLAMP_WRAPU_WRAPV);
        break;
    }
    unsigned long* start = packet;
    unsigned long* p = UNCACHED_ACCEL(unsigned long*, start);
    if (lod != 0) {
        p[0] = DMA_TAG_CNT | 2;
        p[1] = 0;
        p[2] = static_cast<unsigned long>(*reinterpret_cast<const int*>(lod)) << 32 | 0x6E0180D0;
        p[3] = 0;
        p[4] = 0;
        p[5] = (unsigned long)0x6C1080C0 << 32;
        p[6] = static_cast<unsigned long>(reinterpret_cast<unsigned int>(&entry->Patch->m_fBm0)) << 32 | (DMA_TAG_REF | 16);
        p[7] = 0;
        p += 8;
    }
    unsigned long call = static_cast<unsigned long>(reinterpret_cast<unsigned int>(vif)) << 32 | DMA_TAG_CALL;
    p[0] = call; // DMA call
    p[1] = 0;
    p[2] = DMA_TAG_CNT | 1;
    p[3] = 0;
    int extra = entry->Flag;
    p[4] = 0;
    p[5] = (unsigned long)(kBezierVUProgramsLevel3[(extra + 2) * 2] | VIF_MSCAL) << 32;
    p += 6;
    unsigned long* end = reinterpret_cast<unsigned long*>(reinterpret_cast<unsigned int>(p) & 0x0FFFFFFF);
    packet = end;
    queueDeferPacket(graphics, start, end, 0);
    packet += 2;
    if (reflection) {
        DrawSpecularPass(cacheEntry, patch, 2, kBezierVUProgramsLevel3, entry, packet);
    }
    if (shadows) {
        DrawProjTexPasses(2, kBezierVUProgramsLevel3, entry, shadowMask, packet);
    }
}
#endif

INCLUDE_ASM("render/ps2bezierman", DrawSpecularPass__13cPS2BezierManPC17tBezierCacheEntryPC12tPatchRecordiPCiPC11tPatchEntryRPUl);
#ifdef SKIP_ASM
// Queues a pass over the patch with its texture 2 (or the specular texture): a packet that unpacks the cache
// entry's normal grid (mCache.m4x4NrmCache etc.), loads mSpecularMatrix and calls the cached VIF data.
// 99.75%: the 0x20000000 tag and the mSpecularMatrix address swap registers (see docs/problematic_functions.md).
void cPS2BezierMan::DrawSpecularPass(const tBezierCacheEntry* cacheEntry, const tPatchRecord* patch, int level,
                                  const int* programs, const tPatchEntry* entry,
                                  unsigned long*& packet)
{
    cPS2GraphicsMan* graphics = static_cast<cPS2GraphicsMan*>(GrMan);
    graphics->PushDrawState();
    int index = cacheEntry->NrmBlock;
    t3Vector* normals;
    switch (level) {
    case 0:
        normals = mCache.m4x4NrmCache + index * 16;
        break;
    case 1:
        normals = mCache.m6x6NrmCache + index * 36;
        break;
    case 2:
        normals = mCache.m8x8NrmCache + index * 64;
        break;
    default:
        normals = 0;
        break;
    }
    graphics->SetTexture(-1, 0);
    int textureId = patch->m_sTextures[2];
    if (textureId < 0) {
        textureId = graphics->mSpecTexID;
    }
    graphics->SetTexture(textureId, 1);
    graphics->SetTextureClamp(GM_CLAMP_CLAMPU_CLAMPV, 1);
    if (patch->m_iFlags & 0x400000) {
        graphics->SetBlendMode(GM_SRCxDST_ALPHA__DSTxONE, DS_CONTEXT_1);
    } else {
        graphics->SetBlendMode(GM_SRCxONE__DSTxONE, DS_CONTEXT_1);
    }
    int n = level * 2 + 4;
    int count = n * n;
    unsigned long* start = packet;
    unsigned long* p = UNCACHED_ACCEL(unsigned long*, start);
    p[0] = DMA_TAG_CNT | 1;
    p[1] = 0;
    p[2] = 0x4040404020000000;
    p[3] = static_cast<unsigned long>(static_cast<unsigned int>(count << 16 | 0x78008040)) << 32;
    p[4] = ((count * 3) >> 2 | DMA_TAG_REF) | static_cast<unsigned long>(reinterpret_cast<unsigned int>(normals)) << 32;
    p[5] = 0;
    p[6] = DMA_TAG_CNT | 6;
    p[7] = 0;
    p[8] = DMA_TAG_NEXT;
    p[9] = (unsigned long)0x6C048080 << 32;
    *reinterpret_cast<t4Matrix*>(&p[10]) = mSpecularMatrix;
    int extra = entry->Flag;
    p[18] = 0;
    p[19] = (unsigned long)(programs[(extra + 8) * 2] | VIF_MSCAL) << 32;
    p += 20;
    unsigned long* end = reinterpret_cast<unsigned long*>(reinterpret_cast<unsigned int>(p) & 0x0FFFFFFF);
    packet = end;
    queueDeferPacket(graphics, start, end, 1);
    packet += 2;
    graphics->PopDrawState();
}
#endif

INCLUDE_ASM("render/ps2bezierman", DrawProjTexPasses__13cPS2BezierManiPCiPC11tPatchEntryiRPUl);
#ifdef SKIP_ASM
// Adds one pass over the patch for each projective texture in mask: a packet that loads the texture's matrix and
// calls the cached VIF data, queued with the defer manager like cPS2GraphicsMan::AddDMAToWorld (the callers pass 2
// as type).
void cPS2BezierMan::DrawProjTexPasses(int type, const int* programs, const tPatchEntry* entry,
                                  int mask, unsigned long*& packet)
{
    cPS2GraphicsMan* graphics = static_cast<cPS2GraphicsMan*>(GrMan);
    int extra = entry->Flag;
    for (unsigned int i = 0; i < (unsigned int)graphics->mNumShdw; i++) {
        if ((mask >> i) & 1) {
            tShdwRend* info = &graphics->mShdwRend[i];
            unsigned long* start = packet;
            graphics->SetTexture(info->mShdwTexID, 1);
            unsigned long* p = UNCACHED_ACCEL(unsigned long*, start);
            sDrawState* drawState = graphics->m_pCurrentDrawState;
            drawState->m_bitGroups[0] =
                (drawState->m_bitGroups[0] & ~(DS_CLAMP_BITS << 2)) | (GM_CLAMP_CLAMPU_CLAMPV << (DS_CLAMP_SHIFT + 2));
            p[0] = DMA_TAG_CNT | 6;
            p[1] = 0;
            p[2] = DMA_TAG_NEXT;
            p[3] = (unsigned long)0x6C048080 << 32;
            *reinterpret_cast<t4Matrix*>(&p[4]) = info->mShdwProjMat;
            p[12] = 0;
            p[13] = (unsigned long)(programs[(extra + 6) * 2] | VIF_MSCAL) << 32;
            p += 14;
            unsigned long* end = reinterpret_cast<unsigned long*>(reinterpret_cast<unsigned int>(p) & 0x0FFFFFFF);
            packet = end;
            queueDeferPacket(graphics, start, end, 1);
            packet += 2;
        }
    }
}
#endif

INCLUDE_ASM("render/ps2bezierman", ClearPatchLists__13cPS2BezierMan);
#ifdef SKIP_ASM
void cPS2BezierMan::ClearPatchLists()
{
    ClearPatches();
}
#endif

INCLUDE_ASM("render/ps2bezierman", func_0038D660__Fv);
#ifdef SKIP_ASM
void func_0038D660() {}
#endif

INCLUDE_ASM("render/ps2bezierman", vuRandom__FPf);
#ifdef SKIP_ASM
// Replaces *value with the next number of the VU0 random sequence, seeded by its old bits.
void vuRandom(float* value)
{
    *value = EA::Math::fVURandom(*value);
}
#endif

INCLUDE_ASM("render/ps2bezierman", DrawSparkles__13cPS2BezierManPC12tPatchRecordPC11tPatchEntryRPUl);
#ifdef SKIP_ASM
// The VU1 microprogram the sparkle packet starts (an address in VU1 micro memory).
extern char D_1460[];

// Copies n quadwords from source to p and moves p past them.
static inline void func_0038D690_copy(unsigned long*& p, const void* source, int n)
{
    tQuadWord* dest = reinterpret_cast<tQuadWord*>(p);
    tQuadWord* end = dest + n;
    const tQuadWord* src = static_cast<const tQuadWord*>(source);
    while (dest != end) {
        *dest++ = *src++;
    }
    p = reinterpret_cast<unsigned long*>(dest);
}

// Queues a packet that runs the sparkle microprogram over the patch's control points (built in the scratchpad
// ring), with a sparkle count from the patch's diagonal and the snow sparkle settings (half for the 4x4 and 6x6
// levels).
void cPS2BezierMan::DrawSparkles(const tPatchRecord* patch, const tPatchEntry* entry,
                                  unsigned long*& packet)
{
    if (patch->m_iFlags & 0x800000) {
        cPS2GraphicsMan* graphics = static_cast<cPS2GraphicsMan*>(GrMan);
        t3Vector diagonal = patch->m_fvMin - patch->m_fvMax;
        int count = (int)(diagonal * diagonal * (cDetailSystem::m_PS2SparkleCount * 3.3333333e-7f) *
                          graphics->m_SnowSparkleDensity[eRSCamera0]);
        if (entry->Type < 2) {
            count /= 2;
        }
        if (count > 0) {
            unsigned long* start = packet;
            unsigned long* q = reinterpret_cast<unsigned long*>(
                SPRMan->GetBuffer(reinterpret_cast<char*>(start), -1, 0));
            q[0] = DMA_TAG_CNT | 24;
            q[1] = 0;
            q[2] = 0;
            q[3] = 0x6C16800000000000;
            mNumSparkles = count;
            q += 4;
            func_0038D690_copy(q, &patch->m_fBm0, 16);
            func_0038D690_copy(q, &mSparkleRotation, 4);
            func_0038D690_copy(q, &mSparkleColour, 2);
            q[0] = (unsigned long)(VU_ADDR(D_1460) | VIF_MSCAL) << 32;
            q[1] = 0x1100000000000000;
            q += 2;
            unsigned long* end =
                reinterpret_cast<unsigned long*>(SPRMan->FlushTo(reinterpret_cast<char*>(q), 4));
            packet = end;
            queueDeferPacket(graphics, start, end, 0);
            packet += 2;
        }
    }
}
#endif

INCLUDE_ASM("render/ps2bezierman", QueueSparkles__13cPS2BezierManRPUl);
#ifdef SKIP_ASM
void cPS2BezierMan::QueueSparkles(unsigned long*& packet)
{
    if (cRenderToggles::m_DisableSparkles == 0) {
        cPS2GraphicsMan* graphics = static_cast<cPS2GraphicsMan*>(GrMan);
        graphics->PushDrawState();
        graphics->SetTexture(graphics->getEffectTexMap(graphics->m_SnowSparkleTextureId[eRSCamera0]), 0);
        graphics->SetBlendMode(GM_DSTxSRC_ALPHA__DSTxONE);
        graphics->SetDrawLayer(4);
        graphics->SetPixelTest(GM_DEPTH_GREATER_EQUAL, GM_ATEST_GREATER, 0x5C);
        graphics->SetDepthMask(GM_ZMASK_ON);
        if (graphics->NetMatrixValid == 0) {
            graphics->ComputeNetMatrix();
        }
        graphics->m_pCurrentDrawState->m_bitGroups[0] =
            (graphics->m_pCurrentDrawState->m_bitGroups[0] & ~DS_VIFCODESTATE_BITS) | (VIFCODE_PARTICLE << DS_VIFCODESTATE_SHIFT);
        graphics->m_pCurrentDrawState->m_bitGroups[3] &= ~DS_DMADATAPTR_BITS;
        graphics->SetAlphaSort(GM_SORT_TRANSLUCENT, 0);
        for (int i = 0; i < mNum8x8Patches; i++) {
            const tPatchEntry* entry = &m8x8Patches[i];
            tPatchRecord* patch = static_cast<tPatchRecord*>(loadScratchpad(entry->Patch, 0x1B0, 2));
            DrawSparkles(patch, entry, packet);
        }
        for (int i = 0; i < mNumMixedPatches; i++) {
            const tMixedPatchEntry* entry = &mMixedPatches[i];
            if (entry->Type > 0) {
                tPatchRecord* patch = static_cast<tPatchRecord*>(loadScratchpad(entry->Patch, 0x1B0, 2));
                // The mixed entries begin like tPatchEntry.
                DrawSparkles(patch, reinterpret_cast<const tPatchEntry*>(entry), packet);
            }
        }
        graphics->PopDrawState();
    }
}
#endif

INCLUDE_RODATA("render/ps2bezierman", D_00492EA0);

INCLUDE_RODATA("render/ps2bezierman", D_00492EB0);

INCLUDE_RODATA("render/ps2bezierman", D_00492EC0);

INCLUDE_RODATA("render/ps2bezierman", D_00492ED0);

#ifdef SKIP_ASM
// .data/.sdata/.rodata at this point of the file in retail (the linked build takes it from the asm piece).
float kBezierDepthBias = -0.0005f;
#endif
