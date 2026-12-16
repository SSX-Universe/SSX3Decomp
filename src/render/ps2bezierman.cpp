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
    Unknown440 = new ("4x4VifCache", 0, 0) tVifCacheEntry[900];
    Unknown444 = new ("6x6VifCache", 0, 0) tVifCacheEntry[220];
    Unknown448 = new ("8x8VifCache", 0, 0) tVifCacheEntry[140];
    VifCache[0] = Unknown440;
    mLmapStart = 0;
    VifCache[1] = Unknown444;
    mNearLODcm = 3000.0f;
    VifCache[2] = Unknown448;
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
    if (Unknown440) {
        delete[] Unknown440;
    }
    if (Unknown444) {
        delete[] Unknown444;
    }
    if (Unknown448) {
        delete[] Unknown448;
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
    Unknown458 = 0;
    Unknown3C9C = 0;
    Unknown4A60 = 0;
    Unknown4D84 = 0;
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
            if (Unknown458 < 900) {
                tPatchEntry* entry = &Unknown45C[Unknown458++];
                entry->Flag = flag;
                entry->Patch = patch;
                entry->Type = 0;
                entry->Unknown0C = patch->Unknown1A6;
            }
            break;
        case 6:
            if (Unknown3C9C < 220) {
                tPatchEntry* entry = &Unknown3CA0[Unknown3C9C++];
                entry->Flag = flag;
                entry->Type = 1;
                entry->Patch = patch;
                entry->Unknown0C = patch->Unknown1A8;
            }
            break;
        case 8:
            if (Unknown4A60 < 50) {
                tPatchEntry* entry = &Unknown4A64[Unknown4A60++];
                entry->Flag = flag;
                entry->Type = 2;
                entry->Patch = patch;
                entry->Unknown0C = patch->Unknown1AA;
            }
            break;
        }
    } else if (Unknown4D84 < 75) {
        tMixedPatchEntry* entry = &Unknown4D88[Unknown4D84++];
        entry->Flag = flag;
        entry->Patch = patch;
        entry->Type = (lod[0] == 8 || lod[1] == 8 || lod[2] == 8 || lod[3] == 8) ? 2 : 0;
        entry->Unknown0C = patch->Unknown1AA;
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
    tDeferEntry* newEntry = &deferMan->Unknown57498[deferMan->Unknown57494++];
    newEntry->DrawStateList = list;
    newEntry->TexKey = key;
    newEntry->Unknown08 = unknown;
    newEntry->Unknown0C = 0;
    newEntry->Unknown14 = 0;
    newEntry->SortNext = 0;
    entry = newEntry;
    int sortKey = getSortKey(list, key);
    entry->Next = deferMan->Buckets[hash];
    deferMan->Buckets[hash] = entry;
    deferMan->SortSlots[deferMan->NumSortSlots].Unknown0 = sortKey;
    deferMan->SortSlots[deferMan->NumSortSlots++].Head = entry;
    return entry;
}

// 99.94% (same behaviour): two spill slots and the two matrix addresses of `b * a` (v0/v1) differ. See
// docs/problematic_functions.md. Each cache loop has its own counter (one function-scope `i` swapped s1/s2 in the
// mixed-patch loop).
void cPS2BezierMan::DrawPatches()
{
    cPS2GraphicsMan* graphics = static_cast<cPS2GraphicsMan*>(GrMan);
    unsigned long*& packet = graphics->VifPtr;
    Unknown5364 = 0;
    graphics->SetTextureClamp(0);
    graphics->m_pCurrentDrawState->Unknown0[0] |= 0x30;
    cPS2DeferManager* deferMan = graphics->mpDeferMan;
    if (graphics->Unknown6B90 == 0) {
        graphics->ComputeNetMatrix();
    }
    int unknown = deferMan->Unknown69CC0;
    t4Matrix view = graphics->GetView();
    int viewIndex = graphics->mViewIndex;
    t4Matrix camera = view;
    camera.transposeInverse();
    t4Vector position = camera.getOffset();

    float angleA = position.y * kBezierDepthBias;
    float angleB = position.x * kBezierDepthBias;
    angleA = DrawPatches_frac(angleA * 0.15915494f) * 6.2831855f;
    angleB = DrawPatches_frac(angleB * 0.15915494f) * 6.2831855f;
    float sinA, cosA, sinB, cosB;
    EA::Math::fSinCos(angleA, sinA, cosA);
    EA::Math::fSinCos(angleB, sinB, cosB);
    {
        t4Matrix a(1.0f, 0.0f, 0.0f, 0.0f, 0.0f, sinA, -cosA, 0.0f, 0.0f, cosA, sinA, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f);
        t4Matrix b(sinB, 0.0f, cosB, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, -cosB, 0.0f, sinB, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f);
        t4Matrix rotation = b * a;
        Unknown360 = rotation * gPatchBaseMatrix;
    }

    float spinX = position.y * cDetailSystem::m_SpinScale;
    float spinY = position.x * cDetailSystem::m_SpinScale;
    float spinZ = position.z * cDetailSystem::m_SpinScale;
    spinX = DrawPatches_frac(spinX * 0.15915494f) * 6.2831855f;
    spinY = DrawPatches_frac(spinY * 0.15915494f) * 6.2831855f;
    spinZ = DrawPatches_frac(spinZ * 0.15915494f) * 6.2831855f;
    float sinX, cosX, sinY, cosY, sinZ, cosZ;
    EA::Math::fSinCos(spinX, sinX, cosX);
    EA::Math::fSinCos(spinY, sinY, cosY);
    EA::Math::fSinCos(spinZ, sinZ, cosZ);
    Unknown3E0.setIdentity();
    Unknown3E0.rotate(t4Vector::XAxis, spinX);
    Unknown3E0.rotate(t4Vector::YAxis, spinY);
    Unknown3E0.rotate(t4Vector::ZAxis, spinZ);
    // The sizes are read through the cDetailSystem reference accessors, which keeps the loads below the
    // Unknown420 store.
    Unknown420 = t4Vector(128.0f, 128.0f, 128.0f, 128.0f);
    Unknown430[0] = cDetailSystem::PS2SparkleSize();
    Unknown430[1] = cDetailSystem::PS2MinSparkleSize();
    Unknown430[2] = cDetailSystem::PS2MaxSparkleSize();

    graphics->PushDrawState();
    graphics->SetDrawLayer(2);
    graphics->SetAlphaSort(0, 0);
    graphics->SetPixelTest(1, 0, 0x14);
    graphics->SetBlendMode(1);
    graphics->m_pCurrentDrawState->Unknown0[1] = (graphics->m_pCurrentDrawState->Unknown0[1] & ~0xF80) | 0x400;
    mCache.markUsed(Unknown458, Unknown45C, 0, viewIndex);
    mCache.markUsed(Unknown3C9C, Unknown3CA0, 1, viewIndex);
    mCache.markUsed(Unknown4A60, Unknown4A64, 2, viewIndex);
    mCache.markUsed(Unknown4D84, Unknown4D88, 2, viewIndex);
    if (viewIndex == 0) {
        mCache.Age();
    }
    graphics->m_pCurrentDrawState->Unknown0[0] = (graphics->m_pCurrentDrawState->Unknown0[0] & ~0x3C0) | 0x40;
    graphics->m_pCurrentDrawState->UnknownC &= 0xC0000000;
    graphics->m_pCurrentDrawState->Unknown8 =
        (graphics->m_pCurrentDrawState->Unknown8 & ~0x1F) | (deferMan->mActivePortIndex & 0x1F);
    sDrawState* state = graphics->m_pCurrentDrawState;
    const cDrawStateList* list = deferMan->Find(
        state, DrawPatches_hash(state->Unknown0[0] ^ state->Unknown0[1] ^ state->Unknown8 ^ state->UnknownC));

    for (int i = 0; i < Unknown4A60; i++) {
        tPatchEntry* entry = &Unknown4A64[i];
        tPatchRecord* patch = entry->Patch;
        if (entry->Unknown0C < 0) {
            entry->Unknown0C = mCache.CachePatch(patch, 2, viewIndex, (patch->m_iFlags & 0x600000) != 0);
            if (entry->Unknown0C >= 0) {
                BuildVifCache(2, entry->Unknown0C);
            }
        }
        QueuePatches(2, entry->Unknown0C, entry, packet);
    }
    for (int i = 0; i < Unknown3C9C; i++) {
        tPatchEntry* entry = &Unknown3CA0[i];
        tPatchRecord* patch = entry->Patch;
        if (entry->Unknown0C < 0) {
            entry->Unknown0C = mCache.CachePatch(patch, 1, viewIndex, (patch->m_iFlags & 0x600000) != 0);
            if (entry->Unknown0C >= 0) {
                BuildVifCache(1, entry->Unknown0C);
            }
        }
        QueuePatches(1, entry->Unknown0C, entry, packet);
    }
    for (int i = 0; i < Unknown458; i++) {
        tPatchEntry* entry = &Unknown45C[i];
        tPatchRecord* patch = entry->Patch;
        if (entry->Unknown0C < 0) {
            entry->Unknown0C = mCache.CachePatch(patch, 0, viewIndex, false);
            if (entry->Unknown0C >= 0) {
                BuildVifCache(0, entry->Unknown0C);
            }
        }
        QueuePatches(0, entry->Unknown0C, entry, packet);
    }
    graphics->m_pCurrentDrawState->Unknown0[0] = (graphics->m_pCurrentDrawState->Unknown0[0] & ~0x3C0) | 0x80;
    graphics->m_pCurrentDrawState->UnknownC &= 0xC0000000;
    for (int i = 0; i < Unknown4D84; i++) {
        tMixedPatchEntry* entry = &Unknown4D88[i];
        tPatchRecord* patch = entry->Patch;
        if (entry->Unknown0C < 0) {
            entry->Unknown0C = mCache.CachePatch(patch, 2, viewIndex, (patch->m_iFlags & 0x600000) != 0);
            if (entry->Unknown0C >= 0) {
                BuildVifCache(2, entry->Unknown0C);
            }
        }
        QueueMixedPatch(entry->Unknown0C, entry, entry->Lod, packet);
    }

    if (Unknown5364 != 0) {
        cTexKey key = *reinterpret_cast<const cTexKey*>(Unknown5368[0].Textures);
        graphics->SetTexture(Unknown5368[0].Textures[0], 0);
        graphics->SetTexture(Unknown5368[0].Textures[1], 1);
        graphics->SetTextureClamp(0);
        graphics->m_pCurrentDrawState->Unknown0[0] |= 0x30;
        tDeferEntry* deferEntry = DrawPatches_find(deferMan, list, key, DrawPatches_texHash(list, key), unknown);
        unsigned long* start = packet;
        unsigned long* p = reinterpret_cast<unsigned long*>(reinterpret_cast<unsigned int>(start) | 0x30000000);
        for (int n = 0; n < Unknown5364; n++) {
            tQueuedPatch* queued = &Unknown5368[n];
            cTexKey textures = *reinterpret_cast<const cTexKey*>(queued->Textures);
            if (!(textures == key)) {
                unsigned long* end = reinterpret_cast<unsigned long*>(reinterpret_cast<unsigned int>(p) & 0x0FFFFFFF);
                packet = end;
                reinterpret_cast<tDMAChainer*>(deferEntry)
                    ->append(reinterpret_cast<unsigned int>(start), reinterpret_cast<unsigned int>(end));
                packet += 2;
                start = packet;
                p = reinterpret_cast<unsigned long*>(reinterpret_cast<unsigned int>(start) | 0x30000000);
                graphics->SetTexture(queued->Textures[0], 0);
                graphics->SetTexture(queued->Textures[1], 1);
                deferEntry = DrawPatches_find(deferMan, list, textures, DrawPatches_texHash(list, textures), unknown);
                key = textures;
            }
            p[0] = static_cast<unsigned long>(reinterpret_cast<unsigned int>(queued->Vif)) << 32 | 0x50000000; // DMA call
            p[1] = 0;
            p[2] = 0x10000001;
            p[3] = 0;
            const int* programs = kBezierVUProgramsByLevel[queued->Level];
            int flag = queued->Entry->Flag;
            p[4] = 0;
            p[5] = static_cast<unsigned long>(programs[(flag + 2) * 2] | 0x14000000) << 32; // VIF MSCAL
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
    graphics->m_pCurrentDrawState->Unknown0[0] &= ~0x3C0;
    graphics->m_pCurrentDrawState->UnknownC &= 0xC0000000;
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
            verts[i].u = uvs[index].x;
            verts[i].v = uvs[index].y;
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
            verts[i].u = uvs[index].x;
            verts[i].v = uvs[index].y;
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
// lightmap UV grids (mCache.Unknown048/054/060) into VU memory, then a DMA return.
void cPS2BezierMan::BuildVifCache(int level, int index)
{
    int n = level * 2 + 4;
    t3Vector* pos;
    switch (level) {
    case 0:
        pos = mCache.Unknown048[0] + index * 16;
        break;
    case 1:
        pos = mCache.Unknown048[1] + index * 36;
        break;
    case 2:
        pos = mCache.Unknown048[2] + index * 64;
        break;
    default:
        pos = 0;
        break;
    }
    t2Vector* uv;
    switch (level) {
    case 0:
        uv = mCache.Unknown054[0] + index * 16;
        break;
    case 1:
        uv = mCache.Unknown054[1] + index * 36;
        break;
    case 2:
        uv = mCache.Unknown054[2] + index * 64;
        break;
    default:
        uv = 0;
        break;
    }
    t2Vector* lmuv;
    switch (level) {
    case 0:
        lmuv = mCache.Unknown060[0] + index * 16;
        break;
    case 1:
        lmuv = mCache.Unknown060[1] + index * 36;
        break;
    case 2:
        lmuv = mCache.Unknown060[2] + index * 64;
        break;
    default:
        lmuv = 0;
        break;
    }
    int count = n * n;
    unsigned long* p =
        reinterpret_cast<unsigned long*>(reinterpret_cast<unsigned int>(&VifCache[level][index]) | 0x30000000);
    p[0] = 0x10000003; // DMA cnt
    p[1] = 0;
    p[2] = 0x3000000005000000;
    p[3] = 0;
    p[4] = 0x3F8000003F800000;
    p[5] = 0x4040404020000000;
    p[6] = 0;
    p[7] = static_cast<unsigned long>(count << 16 | 0x78008000) << 32;
    p[8] = ((count * 3) >> 2 | 0x30000000) | static_cast<unsigned long>(reinterpret_cast<unsigned int>(pos)) << 32; // DMA ref
    p[9] = 0;
    p[10] = 0x10000001;
    p[11] = 0;
    p[12] = 0x5050505020000000;
    p[13] = static_cast<unsigned long>(count << 16 | 0x74008040) << 32;
    p[14] = (count >> 1 | 0x30000000) | static_cast<unsigned long>(reinterpret_cast<unsigned int>(uv)) << 32;
    p[15] = 0;
    p += 16;
    p[0] = 0x10000001;
    p[1] = 0;
    p[2] = 0x5050505020000000;
    p[3] = static_cast<unsigned long>(count << 16 | 0x74008080) << 32;
    p[4] = (count >> 1 | 0x30000000) | static_cast<unsigned long>(reinterpret_cast<unsigned int>(lmuv)) << 32;
    p[5] = 0;
    p += 6;
    p[0] = 0x60000000; // DMA ret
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
        state->Unknown8 = (state->Unknown8 & ~0x1F) | port;
        int unknown = deferMan->Unknown69CC0;
        tDeferPacket* deferPacket = reinterpret_cast<tDeferPacket*>(
            (deferMan->mNumSubmitDMA++ << 7) + (reinterpret_cast<unsigned int>(deferMan->Packets) | 0x30000000));
        deferPacket->DrawState = *state;
        deferPacket->Start = start;
        deferPacket->End = end;
        deferPacket->Unknown1C = unknown;
        deferPacket->Flag = flag;
    }
}
#endif

INCLUDE_ASM("render/ps2bezierman", QueuePatches__13cPS2BezierManiiPC11tPatchEntryRPUl);
#ifdef SKIP_ASM
void cPS2BezierMan::QueuePatches(int level, int index, const tPatchEntry* entry, unsigned long*& packet)
{
    bool queued = false;
    tBezierCacheEntry* cacheEntry = &mCache.Unknown018[level][index];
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
        graphics->SetTextureClamp(2);
        queued = true;
        break;
    case 0x100000:
        graphics->SetTextureClamp(1);
        queued = true;
        break;
    case 0x180000:
        graphics->SetTextureClamp(3);
        queued = true;
        break;
    default:
        graphics->SetTextureClamp(0);
        break;
    }
    if (queued) {
        graphics->SetTexture(patch->m_sTextures[0], 0);
        graphics->SetTexture(patch->m_sTextures[1], 1);
        unsigned long* start = packet;
        unsigned long* p = reinterpret_cast<unsigned long*>(reinterpret_cast<unsigned int>(start) | 0x30000000);
        unsigned long call = static_cast<unsigned long>(reinterpret_cast<unsigned int>(vif)) << 32 | 0x50000000;
        p[0] = call; // DMA call
        p[1] = 0;
        p[2] = 0x10000001;
        p[3] = 0;
        const int* programs = kBezierVUProgramsByLevel[level];
        int extra = entry->Flag;
        p[4] = 0;
        p[5] = (unsigned long)(programs[(extra + 2) * 2] | 0x14000000) << 32; // VIF MSCAL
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
        Unknown5368[Unknown5364].Textures[0] = patch->m_sTextures[0];
        Unknown5368[Unknown5364].Textures[1] = patch->m_sTextures[1];
        Unknown5368[Unknown5364].Level = level;
        Unknown5368[Unknown5364].Vif = vif;
        Unknown5368[Unknown5364].Entry = entry;
        Unknown5364++;
    }
}
#endif

INCLUDE_ASM("render/ps2bezierman", QueueMixedPatch__13cPS2BezierManiPC11tPatchEntryPCUcRPUl);
#ifdef SKIP_ASM
void cPS2BezierMan::QueueMixedPatch(int index, const tPatchEntry* entry, const unsigned char* lod,
                                  unsigned long*& packet)
{
    tBezierCacheEntry* cacheEntry = &mCache.Unknown018[2][index];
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
        graphics->SetTextureClamp(2);
        break;
    case 0x100000:
        graphics->SetTextureClamp(1);
        break;
    case 0x180000:
        graphics->SetTextureClamp(3);
        break;
    default:
        graphics->SetTextureClamp(0);
        break;
    }
    unsigned long* start = packet;
    unsigned long* p = reinterpret_cast<unsigned long*>(reinterpret_cast<unsigned int>(start) | 0x30000000);
    if (lod != 0) {
        p[0] = 0x10000002;
        p[1] = 0;
        p[2] = static_cast<unsigned long>(*reinterpret_cast<const int*>(lod)) << 32 | 0x6E0180D0;
        p[3] = 0;
        p[4] = 0;
        p[5] = (unsigned long)0x6C1080C0 << 32;
        p[6] = static_cast<unsigned long>(reinterpret_cast<unsigned int>(&entry->Patch->m_fBm0)) << 32 | 0x30000010;
        p[7] = 0;
        p += 8;
    }
    unsigned long call = static_cast<unsigned long>(reinterpret_cast<unsigned int>(vif)) << 32 | 0x50000000;
    p[0] = call; // DMA call
    p[1] = 0;
    p[2] = 0x10000001;
    p[3] = 0;
    int extra = entry->Flag;
    p[4] = 0;
    p[5] = (unsigned long)(kBezierVUProgramsLevel3[(extra + 2) * 2] | 0x14000000) << 32; // VIF MSCAL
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
// entry's normal grid (mCache.Unknown1B4), loads Unknown360 and calls the cached VIF data.
// 99.75%: the 0x20000000 tag and the Unknown360 address swap registers (see docs/problematic_functions.md).
void cPS2BezierMan::DrawSpecularPass(const tBezierCacheEntry* cacheEntry, const tPatchRecord* patch, int level,
                                  const int* programs, const tPatchEntry* entry,
                                  unsigned long*& packet)
{
    cPS2GraphicsMan* graphics = static_cast<cPS2GraphicsMan*>(GrMan);
    graphics->PushDrawState();
    int index = cacheEntry->Unknown8;
    t3Vector* normals;
    switch (level) {
    case 0:
        normals = mCache.Unknown1B4[0] + index * 16;
        break;
    case 1:
        normals = mCache.Unknown1B4[1] + index * 36;
        break;
    case 2:
        normals = mCache.Unknown1B4[2] + index * 64;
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
    graphics->SetTextureClamp(3, 1);
    if (patch->m_iFlags & 0x400000) {
        graphics->SetBlendMode(17, 1);
    } else {
        graphics->SetBlendMode(2, 1);
    }
    int n = level * 2 + 4;
    int count = n * n;
    unsigned long* start = packet;
    unsigned long* p = reinterpret_cast<unsigned long*>(reinterpret_cast<unsigned int>(start) | 0x30000000);
    p[0] = 0x10000001;
    p[1] = 0;
    p[2] = 0x4040404020000000;
    p[3] = static_cast<unsigned long>(static_cast<unsigned int>(count << 16 | 0x78008040)) << 32;
    p[4] = ((count * 3) >> 2 | 0x30000000) | static_cast<unsigned long>(reinterpret_cast<unsigned int>(normals)) << 32;
    p[5] = 0;
    p[6] = 0x10000006;
    p[7] = 0;
    p[8] = 0x20000000;
    p[9] = (unsigned long)0x6C048080 << 32;
    *reinterpret_cast<t4Matrix*>(&p[10]) = Unknown360;
    int extra = entry->Flag;
    p[18] = 0;
    p[19] = (unsigned long)(programs[(extra + 8) * 2] | 0x14000000) << 32;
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
    for (unsigned int i = 0; i < (unsigned int)graphics->NumProjTextures; i++) {
        if ((mask >> i) & 1) {
            tShdwRend* info = &graphics->ProjTextures[i];
            unsigned long* start = packet;
            graphics->SetTexture(info->TextureId, 1);
            unsigned long* p = reinterpret_cast<unsigned long*>(reinterpret_cast<unsigned int>(start) | 0x30000000);
            sDrawState* drawState = graphics->m_pCurrentDrawState;
            drawState->Unknown0[0] = (drawState->Unknown0[0] & ~0x30) | 0x30;
            p[0] = 0x10000006;
            p[1] = 0;
            p[2] = 0x20000000;
            p[3] = (unsigned long)0x6C048080 << 32;
            *reinterpret_cast<t4Matrix*>(&p[4]) = info->Matrix2;
            p[12] = 0;
            p[13] = (unsigned long)(programs[(extra + 6) * 2] | 0x14000000) << 32;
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
            q[0] = 0x10000018;
            q[1] = 0;
            q[2] = 0;
            q[3] = 0x6C16800000000000;
            Unknown43C = count;
            q += 4;
            func_0038D690_copy(q, &patch->m_fBm0, 16);
            func_0038D690_copy(q, &Unknown3E0, 4);
            func_0038D690_copy(q, &Unknown420, 2);
            q[0] = (unsigned long)((reinterpret_cast<unsigned int>(D_1460) >> 3) | 0x14000000) << 32; // VIF MSCAL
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
        graphics->SetBlendMode(0x15);
        graphics->SetDrawLayer(4);
        graphics->SetPixelTest(1, 3, 0x5C);
        graphics->SetDepthMask(1);
        if (graphics->Unknown6B90 == 0) {
            graphics->ComputeNetMatrix();
        }
        graphics->m_pCurrentDrawState->Unknown0[0] = (graphics->m_pCurrentDrawState->Unknown0[0] & ~0x3C0) | 0x100;
        graphics->m_pCurrentDrawState->UnknownC &= 0xC0000000;
        graphics->SetAlphaSort(2, 0);
        for (int i = 0; i < Unknown4A60; i++) {
            const tPatchEntry* entry = &Unknown4A64[i];
            tPatchRecord* patch = static_cast<tPatchRecord*>(loadScratchpad(entry->Patch, 0x1B0, 2));
            DrawSparkles(patch, entry, packet);
        }
        for (int i = 0; i < Unknown4D84; i++) {
            const tMixedPatchEntry* entry = &Unknown4D88[i];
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
