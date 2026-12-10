#include "common.h"
#include "render/bxps2ds.h"
#include "render/ps2defermanager.h"
#include "render/ps2graphicsman.h"
#include "render/bxps2tex.h"
#include "render/ps2scratchpad.h"
#include "realmem.h"
#include "eekernel.h"


INCLUDE_ASM("render/bxps2ds", func_003623D8__16tUnknownGSPacketiiii);
#ifdef SKIP_ASM
// Sets SCISSOR_1 and SCISSOR_2 to the w by h rectangle at (x, y).
void tUnknownGSPacket::func_003623D8(int x, int w, int y, int h)
{
    int x1 = x + (w - 1);
    int y1 = y + (h - 1);
    unsigned long scissor = (unsigned long)x | ((unsigned long)x1 << 16) | ((unsigned long)y << 32) |
                            ((unsigned long)y1 << 48);
    Unknown4[0] = scissor;
    Unknown4[1] = 0x40;
    Unknown4[2] = scissor;
    Unknown4[3] = 0x41;
    Unknown4 += 4;
    Unknown0 += 2;
}
#endif

INCLUDE_ASM("render/bxps2ds", func_00362448__16tUnknownGSPacket);
#ifdef SKIP_ASM
void tUnknownGSPacket::func_00362448()
{
    Unknown4[0] = 0;
    Unknown4[1] = 0x3F;
    Unknown4 += 2;
    Unknown0++;
}
#endif

INCLUDE_ASM("render/bxps2ds", func_00362478__16tUnknownGSPacketiii);
#ifdef SKIP_ASM
void tUnknownGSPacket::func_00362478(int mode, int fix, int context)
{
    switch (context) {
    case 0:
        Unknown4[1] = 0x42;
        break;
    case 1:
        Unknown4[1] = 0x43;
        break;
    default:
        Unknown4[1] = 0x42;
        break;
    }
    switch (mode) {
    case 0:
        Unknown4[0] = 0xAA;
        break;
    case 1:
        Unknown4[0] = 0x2A;
        break;
    case 5:
        Unknown4[0] = 0x44;
        break;
    case 6:
        Unknown4[0] = 0x46;
        break;
    case 7:
        Unknown4[0] = 0x48;
        break;
    case 8:
        Unknown4[0] = 0x81;
        break;
    case 9:
        Unknown4[0] = 0x42;
        break;
    case 4:
        Unknown4[0] = 0x89;
        break;
    case 3:
        Unknown4[0] = 0x6A;
        break;
    case 11:
        Unknown4[0] = static_cast<unsigned long>(fix) << 32 | 0x64;
        break;
    case 12:
        Unknown4[0] = static_cast<unsigned long>(fix) << 32 | 0x68;
        break;
    case 13:
    case 14:
        Unknown4[0] = static_cast<unsigned long>(fix) << 32 | 0x88;
        break;
    case 2:
        Unknown4[0] = static_cast<unsigned long>(0x80) << 32 | 0x68;
        break;
    case 16:
        Unknown4[0] = 0x98;
        break;
    case 17:
        Unknown4[0] = 0x58;
        break;
    case 10:
    case 21:
        Unknown4[0] = 0x49;
        break;
    }
    Unknown4 += 2;
    Unknown0++;
}
#endif

INCLUDE_ASM("render/bxps2ds", func_003625C0__16tUnknownGSPacketii);
#ifdef SKIP_ASM
void tUnknownGSPacket::func_003625C0(int mode, int context)
{
    int reg;
    switch (context) {
    case 0:
        reg = 8;
        break;
    case 1:
        reg = 9;
        break;
    default:
        reg = 8;
        break;
    }
    switch (mode) {
    case 3:
        Unknown4[0] = 5;
        break;
    case 1:
        Unknown4[0] = 4;
        break;
    case 2:
        Unknown4[0] = 1;
        break;
    default:
        Unknown4[0] = 0;
        break;
    }
    Unknown4[1] = reg;
    Unknown4 += 2;
    Unknown0++;
}
#endif

INCLUDE_ASM("render/bxps2ds", func_00362660__16tUnknownGSPacketiiii);
#ifdef SKIP_ASM
void tUnknownGSPacket::func_00362660(int zbp, int psm, int zmsk, int context)
{
    int reg;
    switch (context) {
    case 0:
        reg = 0x4E;
        break;
    case 1:
        reg = 0x4F;
        break;
    default:
        reg = 0x4E;
        break;
    }
    unsigned long zbuf = (unsigned long)(unsigned int)zbp | ((unsigned long)(unsigned int)(psm - 0x30) << 24);
    Unknown4[0] = zmsk == 1 ? zbuf | (1UL << 32) : zbuf;
    Unknown4[1] = reg;
    Unknown4 += 2;
    Unknown0++;
}
#endif

INCLUDE_ASM("render/bxps2ds", func_003626D8__16tUnknownGSPacketiiii);
#ifdef SKIP_ASM
// Appends a TEST register write (alpha test and depth test) to the packet: context 1 selects TEST_2, else TEST_1.
void tUnknownGSPacket::func_003626D8(int depthTest, int alphaTest, int aref, int context)
{
    int reg;
    switch (context) {
    case 0:
        reg = 0x47;
        break;
    case 1:
        reg = 0x48;
        break;
    default:
        reg = 0x47;
        break;
    }
    int atst;
    switch (alphaTest) {
    case 0:
    case 1:
        atst = 1;
        break;
    case 2:
        atst = 2;
        break;
    case 3:
        atst = 6;
        break;
    default:
        atst = 1;
        break;
    }
    int ztst = 1;
    switch (depthTest) {
    case 1:
        ztst = 2;
        break;
    case 0:
        ztst = 3;
        break;
    case 2:
        break;
    }
    Unknown4[0] = 1 | ((unsigned long)atst << 1) | ((unsigned long)(unsigned int)aref << 4) | (1 << 12) | (1 << 16) |
                  ((unsigned long)ztst << 17);
    Unknown4[1] = reg;
    Unknown4 += 2;
    Unknown0++;
}
#endif

// Where func_003627A8 builds the tags of a list sent as a DMA subroutine (no source name).
extern unsigned long D_00505A80[];

INCLUDE_ASM("render/bxps2ds", func_003627A8__16tUnknownGSPacketRPUli);
#ifdef SKIP_ASM
void tUnknownGSPacket::func_003627A8(unsigned long*& chain, int type)
{
    if (Unknown0 == 0) {
        return;
    }
    switch (type) {
    case 0:
        Unknown4 = D_00505A80;
        Unknown4[0] = (Unknown0 + 2) | 0x60000000; // DMA ret
        Unknown4[1] = 0;
        Unknown4[2] = 0;
        Unknown4[3] = static_cast<unsigned long>(static_cast<unsigned int>((Unknown0 + 1) | 0x50000000)) << 32; // VIF DIRECT
        Unknown4[4] = static_cast<unsigned long>(Unknown0 | 0x8000) | static_cast<unsigned long>(1) << 60; // GIF tag
        Unknown4[5] = 0xE;
        Unknown4 += 6;
        chain[0] = static_cast<unsigned long>(reinterpret_cast<unsigned int>(D_00505A80)) << 32 | 0x50000000; // DMA call
        chain[1] = 0;
        chain += 2;
        break;
    case 1:
        chain = Unknown4;
        Unknown4 = Unknown8;
        Unknown4[0] = (Unknown0 + 2) | 0x10000000; // DMA cnt
        Unknown4[1] = 0;
        Unknown4[2] = 0;
        Unknown4[3] = static_cast<unsigned long>(static_cast<unsigned int>((Unknown0 + 1) | 0x50000000)) << 32; // VIF DIRECT
        Unknown4[4] = static_cast<unsigned long>(Unknown0 | 0x8000) | static_cast<unsigned long>(1) << 60; // GIF tag
        Unknown4[5] = 0xE;
        Unknown4 += 6;
        break;
    case 2:
        chain = Unknown4;
        Unknown4 = Unknown8;
        Unknown4[0] = (Unknown0 + 2) | 0x10000000; // DMA cnt
        Unknown4[1] = 0;
        Unknown4[2] = 0;
        Unknown4[3] = static_cast<unsigned long>(static_cast<unsigned int>(((Unknown0 + 1) << 16) | 0x6C0003F2)) << 32; // VIF UNPACK
        Unknown4[4] = static_cast<unsigned long>(Unknown0 | 0x8000) | static_cast<unsigned long>(1) << 60; // GIF tag
        Unknown4[5] = 0xE;
        Unknown4 += 6;
        break;
    }
}
#endif

INCLUDE_ASM("render/bxps2ds", func_00362978__18tUnknownDMAChainerUiUi);
#ifdef SKIP_ASM
void tUnknownDMAChainer::func_00362978(unsigned int address, unsigned int tail)
{
    if (Unknown0C) {
        unsigned long* tag = reinterpret_cast<unsigned long*>(Unknown10 | 0x30000000);
        tag[0] = ((unsigned long)address << 32) | 0x20000000;
        tag[1] = 0;
        Unknown10 = tail;
        return;
    }
    Unknown0C = address;
    Unknown10 = tail;
}
#endif

INCLUDE_ASM("render/bxps2ds", func_003629B8__16cPS2DeferManager);
#ifdef SKIP_ASM
void cPS2DeferManager::func_003629B8()
{
    Unknown57484 = 0;
    func_00362CC8();
    cPS2GraphicsMan* gfx = static_cast<cPS2GraphicsMan*>(D_004A5B80);
    gfx->SetDefaultDrawState();
    gfx->SetAlphaSort(0, 0);
    gfx->SetPixelTest(1, 0, 0x14);
    gfx->SetTextureClamp(3, 1);
    gfx->CurrentDrawState()->Unknown0[0] = (gfx->CurrentDrawState()->Unknown0[0] & ~0x3C0) | 0xC0;
    gfx->SetBlendMode(1);
    gfx->SetBlendMode(0x11, 1);
    sDrawState* stateUnknown57488 = gfx->CurrentDrawState();
    tUnknownDeferStateSlot* slotUnknown57488 = &StateSlots[Unknown51480++];
    slotUnknown57488->State = *stateUnknown57488;
    Unknown57488 = slotUnknown57488;
    gfx->SetBlendMode(2, 1);
    sDrawState* stateUnknown5748C = gfx->CurrentDrawState();
    tUnknownDeferStateSlot* slotUnknown5748C = &StateSlots[Unknown51480++];
    slotUnknown5748C->State = *stateUnknown5748C;
    Unknown5748C = slotUnknown5748C;
    gfx->SetBlendMode(5);
    gfx->SetBlendMode(3, 1);
    gfx->SetAlphaSort(1, 0);
    gfx->SetPixelTest(1, 3, 0x5C);
    sDrawState* stateUnknown57490 = gfx->CurrentDrawState();
    tUnknownDeferStateSlot* slotUnknown57490 = &StateSlots[Unknown51480++];
    slotUnknown57490->State = *stateUnknown57490;
    Unknown57490 = slotUnknown57490;
    Unknown57484 = Unknown51480;
}
#endif

INCLUDE_ASM("render/bxps2ds", func_00362CC8__16cPS2DeferManager);
#ifdef SKIP_ASM
// Retail takes the destination address first, as an inline copy through references does.
static inline void copyDrawState(sDrawState& to, const sDrawState& from)
{
    to = from;
}

// Unnamed: clears the packet queue and invalidates the hash tables (start of a frame).
void cPS2DeferManager::func_00362CC8()
{
    mNumSubmitDMA = 0;
    Unknown51480 = Unknown57484;
    Unknown57494 = 0;
    InvalidDCache(Unknown674A0, reinterpret_cast<char*>(Unknown674A0) + sizeof(Unknown674A0) - 1);
    InvalidDCache(Buckets, reinterpret_cast<char*>(Buckets) + sizeof(Buckets) - 1);
    MEM_fill(D_004A5B84, 0, 0x400);
    func_0038F738(Unknown674A0, sizeof(Unknown674A0), 2);
    func_0038F738(Buckets, sizeof(Buckets), 2);
    NumSortSlots = 0;
    copyDrawState(Unknown69CA8, sDrawState::s_defaultDrawState);
    Unknown69CC0 = -1;
    mActivePortIndex = -1;
    Unknown69CC8 = 0;
    Unknown6AED0 = 0;
}
#endif

INCLUDE_ASM("render/bxps2ds", func_00362DE8__16cPS2DeferManager);
#ifdef SKIP_ASM
// The byte hash of a key that the defer manager's tables use.
static inline int deferHashPart(int key, int shift)
{
    return (((key >> shift) << 5) + key) >> shift;
}

static inline int deferHash(int key)
{
    return (deferHashPart(key, 0) ^ deferHashPart(key, 8) ^ deferHashPart(key, 16) ^ deferHashPart(key, 24)) & 0xFF;
}

static inline int deferTexHash(const cDrawStateList* list, cTexKey key)
{
    int texHash = static_cast<short>(key.Value) | (((static_cast<int>(key.Value) >> 16) + 2) << 16);
    return deferHash(reinterpret_cast<int>(list) ^ texHash);
}

// The two texture ids packed as the key (no source name).
union tUnknownTexKeyPair {
    unsigned int Value;
    struct {
        short U;
        short V;
    } Ids;
    void set(short u, short v)
    {
        Ids.U = u;
        Ids.V = v;
    }
};

// Takes the next entry of the pool and clears it (no source name).
static inline tUnknownDeferEntry* newEntry(cPS2DeferManager* self, const cDrawStateList* list, cTexKey key, int unknown)
{
    tUnknownDeferEntry* created = &self->Unknown57498[self->Unknown57494++];
    created->DrawStateList = list;
    created->TexKey = key;
    created->Unknown08 = unknown;
    created->Unknown0C = 0;
    created->Unknown14 = 0;
    created->SortNext = 0;
    return created;
}

// Adds one queued packet: finds or makes its draw state list and entry, sorts a new entry in, and chains the
// packet's DMA data to it.
static inline void addPacket(cPS2DeferManager* self, const tUnknownDeferPacket* packet)
{
    const sDrawState* state = &packet->DrawState;
    const cDrawStateList* list = self->func_00394ED0(
        state, deferHash(state->Unknown0[0] ^ state->Unknown0[1] ^ state->Unknown8 ^ state->UnknownC));
    tUnknownTexKeyPair pair;
    pair.set(state->m_textureState.m_texid[0], state->m_textureState.m_texid[1]);
    cTexKey key;
    key.Value = pair.Value;
    tUnknownDeferEntry* entry;
    if (packet->Flag != 0) {
        entry = 0;
    } else {
        entry = self->Find(list, key, deferTexHash(list, key), packet->Unknown1C);
    }
    if (entry == 0) {
        tUnknownDeferEntry* created = newEntry(self, list, key, packet->Unknown1C);
        entry = created;
        if (packet->Flag != 0 && self->Unknown67CA0 != 0) {
            entry->Unknown14 = 1;
        } else {
            int sortKey = func_00364240(list, key);
            int hash = deferTexHash(list, key);
            created->Next = self->Buckets[hash];
            self->Buckets[hash] = created;
            self->SortSlots[self->NumSortSlots].Unknown0 = sortKey;
            self->SortSlots[self->NumSortSlots++].Head = created;
        }
    }
    reinterpret_cast<tUnknownDMAChainer*>(entry)->func_00362978(reinterpret_cast<unsigned int>(packet->Start),
                                                                reinterpret_cast<unsigned int>(packet->End));
    if (packet->Flag != 0) {
        tUnknownDeferEntry* previous = self->Unknown67CA0;
        if (previous != 0) {
            previous->SortNext = entry;
            previous->Unknown14 = 1;
        }
    }
    self->Unknown67CA0 = entry;
}

void cPS2DeferManager::func_00362DE8()
{
    Unknown67CA0 = 0;
    SyncDCache(Packets, reinterpret_cast<char*>(&Packets[mNumSubmitDMA]) - 1);
    tUnknownScratchpadRing* ring = D_004A4474;
    int bytes = ring->DefaultSize << 4;
    int chunk = bytes / sizeof(tUnknownDeferPacket);
    int chunks = mNumSubmitDMA / chunk;
    int chunkBytes = chunk * sizeof(tUnknownDeferPacket);
    tUnknownDeferPacket* buffer = reinterpret_cast<tUnknownDeferPacket*>(
        ring->func_0038F4F8(reinterpret_cast<char*>(Packets), chunkBytes, 4));
    for (int i = 0; i < chunks; i++) {
        tUnknownDeferPacket* next = reinterpret_cast<tUnknownDeferPacket*>(
            ring->func_0038F4F8(reinterpret_cast<char*>(&Packets[(i + 1) * chunk]), chunkBytes, 4));
        for (int j = 0; j < chunk; j++) {
            addPacket(this, &buffer[j]);
        }
        buffer = next;
        ring->func_0038F6A8();
        func_0038F7B0();
    }
    func_0038F7B0();
    for (int j = 0; j < mNumSubmitDMA - chunk * chunks; j++) {
        addPacket(this, &buffer[j]);
    }
    ring->func_0038F6A8();
}
#endif

INCLUDE_ASM("render/bxps2ds", func_00363490__16cPS2DeferManagerPPUlPUiPPcT3);
#ifdef SKIP_ASM
// Puts the manager's current draw state back to the default.
static inline void resetDrawState(sDrawState* state)
{
    *state = sDrawState::s_defaultDrawState;
}

// 99.73%, equivalent: spill slots only; see docs/problematic_functions.md.
void cPS2DeferManager::func_00363490(unsigned long** chain, unsigned int* head, char** upload, char** uploadHead)
{
    func_00362DE8();
    *head = 0;
    *uploadHead = 0;
    unsigned long* p = reinterpret_cast<unsigned long*>(reinterpret_cast<unsigned int>(*chain) | 0x30000000);
    resetDrawState(&Unknown69CA8);
    func_00364360(&p);
    func_00364050();
    func_003666F8();
    tUnknownScratchpadRing* ring = D_004A4474;
    int mode = ring->Unknown00;
    ring->func_0038F300(5);
    cPS2GraphicsMan* gfx = static_cast<cPS2GraphicsMan*>(D_004A5B80);
    cPS2TexMan* texMan = gfx->mpTexMan;
    texMan->func_00396128();
    texMan->mTexMem.func_00365F68();
    if (NumSortSlots != 0) {
        int index = 0;
        for (int i = 0; i < NumSortSlots; i++) {
            for (tUnknownDeferEntry* entry = SortSlots[i].Head; entry != 0; entry = entry->SortNext) {
                short id = reinterpret_cast<short*>(&entry->TexKey)[0];
                if (id >= 0) {
                    gTexUsage[id].Frame = index;
                    gTexUsage[id].Count++;
                }
                id = reinterpret_cast<short*>(&entry->TexKey)[1];
                if (id >= 0) {
                    gTexUsage[id].Frame = index;
                    gTexUsage[id].Count++;
                }
                index++;
            }
        }
        int layers[2] = {6, 9};
        int ends[3];
        for (int k = 0; k < 2; k++) {
            int lo = k != 0 ? ends[k - 1] : 0;
            int hi = NumSortSlots;
            ends[k] = 0;
            while (hi - lo >= 2) {
                int mid = (lo + hi) >> 1;
                ends[k] = mid;
                if (reinterpret_cast<const sDrawState*>(SortSlots[mid].Head->DrawStateList)->getDrawLayer() >=
                    layers[k]) {
                    hi = mid;
                } else {
                    lo = mid;
                }
            }
            ends[k] = hi;
        }
        ends[2] = NumSortSlots;
        mActivePortIndex = -1;
        const cDrawStateList* current = 0;
        index = 0;
        for (int seg = 0; seg < 3; seg++) {
            int start = seg != 0 ? ends[seg - 1] : 0;
            int end = ends[seg];
            for (int i = start; i < end; i++) {
                for (tUnknownDeferEntry* entry = SortSlots[i].Head; entry != 0; entry = entry->SortNext) {
                    const cDrawStateList* drawStateList = entry->DrawStateList;
                    if (drawStateList != current) {
                        func_00363C20(drawStateList, entry->Unknown08, &p);
                        current = drawStateList;
                    }
                    cTexKey key = entry->TexKey;
                    texMan->func_00368660(reinterpret_cast<short*>(&key)[0], reinterpret_cast<short*>(&key)[1],
                                          index++, p, *upload);
                    if (entry->Unknown0C != 0) {
                        p[0] = (static_cast<unsigned long>(entry->Unknown0C) << 32) | 0x50000000; // DMA call
                        p[1] = 0;
                        p += 2;
                        unsigned long* ret = reinterpret_cast<unsigned long*>(
                            reinterpret_cast<unsigned int>(entry->Unknown10) | 0x30000000);
                        ret[0] = 0x60000000; // DMA ret
                        ret[1] = 0;
                    }
                }
            }
            switch (layers[seg]) {
            case 6:
                for (int i = 0; i < gfx->NumPathEventsCur0; i++) {
                    gfx->func_0036AC00(i, &p, upload);
                }
                mActivePortIndex = -1;
                resetDrawState(&Unknown69CA8);
                current = 0;
                func_00364360(&p);
                for (int i = 1; i >= 0; i--) {
                    texMan->Unknown1F4C[i] = -1;
                }
                texMan->Unknown1F54 = -1;
                break;
            case 9: {
                p[0] = 0x70000000; // DMA end
                p[1] = 0;
                p += 2;
                unsigned long* end = reinterpret_cast<unsigned long*>(reinterpret_cast<unsigned int>(*upload) | 0x20000000);
                end[0] = 0x70000000;
                end[1] = 0;
                *upload += 0x10;
                *head = reinterpret_cast<unsigned int>(p) & 0x0FFFFFFF;
                *uploadHead = *upload;
                for (int i = 0; i < gfx->NumPathEventsCur0; i++) {
                    gfx->func_0036C790(i, &p, upload);
                }
                for (int i = 0; i < gfx->NumPathEventsCur0; i++) {
                    gfx->func_003904A0(i, &p, upload);
                }
                mActivePortIndex = -1;
                resetDrawState(&Unknown69CA8);
                current = 0;
                func_00364360(&p);
                for (int i = 1; i >= 0; i--) {
                    texMan->Unknown1F4C[i] = -1;
                }
                texMan->Unknown1F54 = -1;
                break;
            }
            }
        }
    }
    if (*head == 0) {
        p[0] = 0x70000000;
        p[1] = 0;
        p += 2;
        *head = reinterpret_cast<unsigned int>(p) & 0x0FFFFFFF;
    }
    if (*uploadHead == 0) {
        unsigned long* end = reinterpret_cast<unsigned long*>(reinterpret_cast<unsigned int>(*upload) | 0x20000000);
        end[0] = 0x70000000;
        end[1] = 0;
        *upload += 0x10;
        *uploadHead = *upload;
    }
    unsigned long* end = reinterpret_cast<unsigned long*>(reinterpret_cast<unsigned int>(*upload) | 0x20000000);
    end[0] = 0x70000000;
    end[1] = 0;
    *upload += 0x10;
    p[0] = 0x70000000;
    p[1] = 0;
    p += 2;
    *chain = reinterpret_cast<unsigned long*>(reinterpret_cast<unsigned int>(p) & 0x0FFFFFFF);
    asm volatile("sync");
    texMan->mTexMem.func_00365FA8();
    ring->func_0038F300(mode);
}
#endif

INCLUDE_ASM("render/bxps2ds", func_00363C20__16cPS2DeferManagerPC14cDrawStateListiPPUl);
#ifdef SKIP_ASM
static inline const sDrawState* asState(const cDrawStateList* list)
{
    return reinterpret_cast<const sDrawState*>(list);
}

static inline int blendRank(const sDrawState* state)
{
    return static_cast<unsigned int>(state->Unknown0[0] & 0x3C0) >> 6;
}

// A word masked, with the mask given first (retail loads the word before it forms the other operands).
static inline unsigned int maskBits(unsigned int mask, unsigned int word)
{
    return word & mask;
}

static inline sDrawState* currentState(cPS2DeferManager* self)
{
    return &self->Unknown69CA8;
}

// Unnamed: sets up the draw state of a list for the entries that follow in the chain. A short block opens it, then
// the blend mode's setup is called when the mode, its parameter (unknown) or its address changes, and the
// registers that differ from the last state (scissor, depth mask, tests, clamp, alpha) are written as a packet.
void cPS2DeferManager::func_00363C20(const cDrawStateList* drawStateList, int unknown, unsigned long** chain)
{
    tUnknownGSPacket packet;
    (*chain)[0] = 0x10000001;
    (*chain)[1] = 0;
    (*chain)[2] = 0;
    (*chain)[3] = 0x1000000000000000UL;
    *chain += 4;
    if (blendRank(asState(drawStateList)) != 0) {
        unsigned int address = maskBits(0x3FFFFFFF, asState(drawStateList)->UnknownC);
        if (blendRank(currentState(this)) != blendRank(asState(drawStateList))) {
            Unknown69CC0 = unknown;
            Unknown69CBC = address;
            func_00364CD0(blendRank(asState(drawStateList)), 0, address, chain);
        } else if (unknown != Unknown69CC0) {
            Unknown69CC0 = unknown;
            Unknown69CBC = address;
            func_00364CD0(blendRank(asState(drawStateList)), 1, address, chain);
        }
        if (Unknown69CBC != address) {
            Unknown69CC0 = unknown;
            Unknown69CBC = address;
            func_00364CD0(blendRank(asState(drawStateList)), 2, address, chain);
        }
    }
    packet.Unknown0 = 0;
    packet.Unknown8 = *chain;
    packet.Unknown4 = *chain + 6;
    int port = asState(drawStateList)->Unknown8 & 0x1F;
    if (port != mActivePortIndex) {
        mActivePortIndex = port;
        if (port >= 0) {
            packet.func_003623D8(Unknown6AED4[port].X, Unknown6AED4[port].Width, Unknown6AED4[port].Y,
                                 Unknown6AED4[port].Height);
        }
    }
    if (((currentState(this)->Unknown0[1] & 0x400000) >> 22) != ((asState(drawStateList)->Unknown0[1] & 0x400000) >> 22)) {
        cPS2GraphicsMan* gfx = static_cast<cPS2GraphicsMan*>(D_004A5B80);
        packet.func_00362660(gfx->Unknown5A80, gfx->Unknown5A40, (asState(drawStateList)->Unknown0[1] & 0x400000) >> 22, 0);
        packet.func_00362660(gfx->Unknown5A80, gfx->Unknown5A40, (asState(drawStateList)->Unknown0[1] & 0x400000) >> 22, 1);
    }
    if ((currentState(this)->Unknown0[1] & 0x1800000) != (asState(drawStateList)->Unknown0[1] & 0x1800000) ||
        (currentState(this)->Unknown0[1] & 0x300000) != (asState(drawStateList)->Unknown0[1] & 0x300000) ||
        (currentState(this)->Unknown0[1] & 0xFF000) != (asState(drawStateList)->Unknown0[1] & 0xFF000)) {
        packet.func_003626D8((asState(drawStateList)->Unknown0[1] & 0x1800000) >> 23, (asState(drawStateList)->Unknown0[1] & 0x300000) >> 20,
                             (asState(drawStateList)->Unknown0[1] & 0xFF000) >> 12, 0);
        packet.func_003626D8((asState(drawStateList)->Unknown0[1] & 0x1800000) >> 23, (asState(drawStateList)->Unknown0[1] & 0x300000) >> 20,
                             (asState(drawStateList)->Unknown0[1] & 0xFF000) >> 12, 1);
    }
    if ((currentState(this)->Unknown0[0] & 0xC) != (asState(drawStateList)->Unknown0[0] & 0xC)) {
        packet.func_003625C0((asState(drawStateList)->Unknown0[0] & 0xC) >> 2, 0);
    }
    if (((currentState(this)->Unknown0[1] & 0x7C) >> 2) != ((asState(drawStateList)->Unknown0[1] & 0x7C) >> 2) ||
        (static_cast<unsigned int>(currentState(this)->Unknown0[0]) >> 12 & 0xFF) != (static_cast<unsigned int>(asState(drawStateList)->Unknown0[0]) >> 12 & 0xFF)) {
        packet.func_00362478((asState(drawStateList)->Unknown0[1] & 0x7C) >> 2, static_cast<unsigned int>(asState(drawStateList)->Unknown0[0]) >> 12 & 0xFF, 0);
    }
    if ((currentState(this)->Unknown0[0] & 0x30) != (asState(drawStateList)->Unknown0[0] & 0x30)) {
        packet.func_003625C0((asState(drawStateList)->Unknown0[0] & 0x30) >> 4, 1);
    }
    if (((currentState(this)->Unknown0[1] & 0xF80) >> 7) != ((asState(drawStateList)->Unknown0[1] & 0xF80) >> 7) ||
        (static_cast<unsigned int>(currentState(this)->Unknown0[0]) >> 20 & 0xFF) != (static_cast<unsigned int>(asState(drawStateList)->Unknown0[0]) >> 20 & 0xFF)) {
        packet.func_00362478((asState(drawStateList)->Unknown0[1] & 0xF80) >> 7, static_cast<unsigned int>(asState(drawStateList)->Unknown0[0]) >> 20 & 0xFF, 1);
    }
    Unknown69CA8 = *asState(drawStateList);
    packet.func_003627A8(*chain, 1);
}
#endif

INCLUDE_ASM("render/bxps2ds", func_00364050__16cPS2DeferManager);
#ifdef SKIP_ASM
extern tUnknownDeferSortSlot D_00505B70[]; // the radix sort's second buffer (no source name)

// Unnamed: sorts the used sort slots by their keys (a radix sort, a byte at a time).
void cPS2DeferManager::func_00364050()
{
    tUnknownScratchpadRing* ring = D_004A4474;
    tUnknownDeferSortSlot* src = SortSlots;
    tUnknownDeferSortSlot* dst = D_00505B70;
    int count = NumSortSlots;
    int (*counts)[257] = reinterpret_cast<int (*)[257]>(ring->func_0038F460(0, -1, 0));
    int i;
    int shift;
    int j;
    int k;

    MEM_fill(counts, 0, 4 * sizeof(counts[0]));
    for (i = 0; i < count; i++) {
        unsigned int key = src[i].Unknown0;
        counts[0][(key & 0xFF) + 1]++;
        counts[1][((key >> 8) & 0xFF) + 1]++;
        counts[2][((key >> 16) & 0xFF) + 1]++;
        counts[3][(key >> 24) + 1]++;
    }
    for (j = 1; j < 256; j++) {
        counts[0][j] += counts[0][j - 1];
        counts[1][j] += counts[1][j - 1];
        counts[2][j] += counts[2][j - 1];
        counts[3][j] += counts[3][j - 1];
    }
    for (shift = 0; shift < 32; shift += 8) {
        int* offsets = &counts[0][shift * 32 + (shift >> 3)];
        for (k = 0; k < count; k++) {
            int n = offsets[(static_cast<unsigned int>(src[k].Unknown0) >> shift) & 0xFF]++;
            dst[n] = src[k];
        }
        tUnknownDeferSortSlot* other = dst;
        dst = src;
        src = other;
    }
    ring->func_0038F6A8();
}
#endif

INCLUDE_ASM("render/bxps2ds", func_00364240__FPC14cDrawStateListG7cTexKey);
#ifdef SKIP_ASM
// Sort key of a draw state list and texture: the draw layer (reversed), the alpha sort reference, the blend mode
// (mapped to a rank) and the texture, inverted so that bigger keys draw first. The list starts with an sDrawState.
int func_00364240(const cDrawStateList* drawStateList, cTexKey texKey)
{
    const sDrawState* state = reinterpret_cast<const sDrawState*>(drawStateList);
    int layer = 31 - state->getDrawLayer();
    unsigned int alphaRef;
    int sortMode = state->Unknown0[1] & 3;
    switch (sortMode) {
    case 0:
        alphaRef = 0x3FF;
        break;
    case 1:
        alphaRef = 0x3FE;
        break;
    case 2:
        alphaRef = static_cast<unsigned int>(state->Unknown8 & 0x1FFFFC00) >> 10;
        break;
    default:
        alphaRef = 0;
        break;
    }
    int rank;
    switch (static_cast<unsigned int>(state->Unknown0[0] & 0x3C0) >> 6) {
    case 5:
        rank = 6;
        break;
    case 2:
        rank = 5;
        break;
    case 1:
        rank = 4;
        break;
    case 3:
        rank = 3;
        break;
    case 6:
    case 7:
        rank = 2;
        break;
    case 4:
    case 8:
        rank = 1;
        break;
    case 0:
    default:
        rank = 0;
        break;
    }
    int low = static_cast<short>(texKey.Value);
    int high = static_cast<int>(texKey.Value) >> 16;
    int tex = 0;
    if (!(low < 0)) {
        tex = low;
    }
    if (high >= 0) {
        tex |= (high & 0xF) << 6;
    }
    tex &= 0x3FF;
    return ~(((layer << 26) | (alphaRef << 16) | (rank << 13)) | (tex << 3));
}
#endif
