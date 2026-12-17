#include "common.h"
#include "render/dmautil.h"
#include "libgraph.h"
#include "eeasm.h"
#include "render/bxps2ds.h"
#include "render/ps2defermanager.h"
#include "render/ps2graphicsman.h"
#include "render/bxps2tex.h"
#include "render/ps2scratchpad.h"
#include "realmem.h"
#include "eekernel.h"


INCLUDE_ASM("render/bxps2ds", setScissor__9cGSPacketiiii);
#ifdef SKIP_ASM
// Sets SCISSOR_1 and SCISSOR_2 to the w by h rectangle at (x, y).
void cGSPacket::setScissor(int x, int w, int y, int h)
{
    int x1 = x + (w - 1);
    int y1 = y + (h - 1);
    unsigned long scissor = (unsigned long)x | ((unsigned long)x1 << 16) | ((unsigned long)y << 32) |
                            ((unsigned long)y1 << 48);
    Unknown4[0] = scissor;
    Unknown4[1] = SCE_GS_SCISSOR_1;
    Unknown4[2] = scissor;
    Unknown4[3] = SCE_GS_SCISSOR_2;
    Unknown4 += 4;
    Unknown0 += 2;
}
#endif

INCLUDE_ASM("render/bxps2ds", texFlush__9cGSPacket);
#ifdef SKIP_ASM
void cGSPacket::texFlush()
{
    Unknown4[0] = 0;
    Unknown4[1] = SCE_GS_TEXFLUSH;
    Unknown4 += 2;
    Unknown0++;
}
#endif

INCLUDE_ASM("render/bxps2ds", setAlpha__9cGSPacketiii);
#ifdef SKIP_ASM
void cGSPacket::setAlpha(int mode, int fix, int context)
{
    switch (context) {
    case 0:
        Unknown4[1] = SCE_GS_ALPHA_1;
        break;
    case 1:
        Unknown4[1] = SCE_GS_ALPHA_2;
        break;
    default:
        Unknown4[1] = SCE_GS_ALPHA_1;
        break;
    }
    switch (mode) {
    case GM_SRCxZERO__DSTxZERO:
        Unknown4[0] = 0xAA;
        break;
    case GM_SRCxONE__DSTxZERO:
        Unknown4[0] = 0x2A;
        break;
    case GM_SRCxSRC_ALPHA__DSTxONE_MINUS_SRC_ALPHA:
        Unknown4[0] = 0x44;
        break;
    case GM_SRCxZERO__DSTxONE_MINUS_SRC_ALPHA:
        Unknown4[0] = 0x46;
        break;
    case GM_SRCxSRC_ALPHA__DSTxONE:
        Unknown4[0] = 0x48;
        break;
    case GM_SRCxMINUS_SRC_ALPHA__DSTxSRC_ALPHA:
        Unknown4[0] = 0x81;
        break;
    case GM_SRCxMINUS_SRC_ALPHA__DSTxONE:
        Unknown4[0] = 0x42;
        break;
    case GM_SRCxZERO__DSTxSRC_ALPHA:
        Unknown4[0] = 0x89;
        break;
    case GM_SRCxZERO__DSTxONE:
        Unknown4[0] = 0x6A;
        break;
    case GM_SRCxFIX__DSTxONE_MINUS_FIX:
        Unknown4[0] = static_cast<unsigned long>(fix) << 32 | 0x64;
        break;
    case GM_SRCxFIX__DSTxONE:
        Unknown4[0] = static_cast<unsigned long>(fix) << 32 | 0x68;
        break;
    case GM_SRCxFIX__DSTxZERO:
    case GM_SRCxONE__FIX:
        Unknown4[0] = static_cast<unsigned long>(fix) << 32 | 0x88;
        break;
    case GM_SRCxONE__DSTxONE:
        Unknown4[0] = static_cast<unsigned long>(0x80) << 32 | 0x68;
        break;
    case GM_SRCxDST_ALPHA__DSTxZERO:
        Unknown4[0] = 0x98;
        break;
    case GM_SRCxDST_ALPHA__DSTxONE:
        Unknown4[0] = 0x58;
        break;
    case GM_SRCxZERO__DSTxONE_PLUS_SRC_ALPHA:
    case GM_DSTxSRC_ALPHA__DSTxONE:
        Unknown4[0] = 0x49;
        break;
    }
    Unknown4 += 2;
    Unknown0++;
}
#endif

INCLUDE_ASM("render/bxps2ds", setClamp__9cGSPacketii);
#ifdef SKIP_ASM
void cGSPacket::setClamp(int mode, int context)
{
    int reg;
    switch (context) {
    case 0:
        reg = SCE_GS_CLAMP_1;
        break;
    case 1:
        reg = SCE_GS_CLAMP_2;
        break;
    default:
        reg = SCE_GS_CLAMP_1;
        break;
    }
    switch (mode) {
    case GM_CLAMP_CLAMPU_CLAMPV:
        Unknown4[0] = 5;
        break;
    case GM_CLAMP_WRAPU_CLAMPV:
        Unknown4[0] = 4;
        break;
    case GM_CLAMP_CLAMPU_WRAPV:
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

INCLUDE_ASM("render/bxps2ds", setZBuffer__9cGSPacketiiii);
#ifdef SKIP_ASM
void cGSPacket::setZBuffer(int zbp, int psm, int zmsk, int context)
{
    int reg;
    switch (context) {
    case 0:
        reg = SCE_GS_ZBUF_1;
        break;
    case 1:
        reg = SCE_GS_ZBUF_2;
        break;
    default:
        reg = SCE_GS_ZBUF_1;
        break;
    }
    unsigned long zbuf = (unsigned long)(unsigned int)zbp | ((unsigned long)(unsigned int)(psm - 0x30) << 24);
    Unknown4[0] = zmsk == 1 ? zbuf | (1UL << 32) : zbuf;
    Unknown4[1] = reg;
    Unknown4 += 2;
    Unknown0++;
}
#endif

INCLUDE_ASM("render/bxps2ds", setTest__9cGSPacketiiii);
#ifdef SKIP_ASM
// Appends a TEST register write (alpha test and depth test) to the packet: context 1 selects TEST_2, else TEST_1.
void cGSPacket::setTest(int depthTest, int alphaTest, int aref, int context)
{
    int reg;
    switch (context) {
    case 0:
        reg = SCE_GS_TEST_1;
        break;
    case 1:
        reg = SCE_GS_TEST_2;
        break;
    default:
        reg = SCE_GS_TEST_1;
        break;
    }
    int atst;
    switch (alphaTest) {
    case GM_ATEST_NONE:
    case GM_ATEST_EQUAL:
        atst = 1;
        break;
    case GM_ATEST_LESS:
        atst = 2;
        break;
    case GM_ATEST_GREATER:
        atst = 6;
        break;
    default:
        atst = 1;
        break;
    }
    int ztst = 1;
    switch (depthTest) {
    case GM_DEPTH_GREATER_EQUAL:
        ztst = 2;
        break;
    case GM_DEPTH_GREATER:
        ztst = 3;
        break;
    case GM_DEPTH_ALWAYS:
        break;
    }
    Unknown4[0] = 1 | ((unsigned long)atst << 1) | ((unsigned long)(unsigned int)aref << 4) | (1 << 12) | (1 << 16) |
                  ((unsigned long)ztst << 17);
    Unknown4[1] = reg;
    Unknown4 += 2;
    Unknown0++;
}
#endif

// Where closeList builds the tags of a list sent as a DMA subroutine (no source name).
extern unsigned long gGSPacketCall[];

INCLUDE_ASM("render/bxps2ds", closeList__9cGSPacketRPUli);
#ifdef SKIP_ASM
void cGSPacket::closeList(unsigned long*& chain, int type)
{
    if (Unknown0 == 0) {
        return;
    }
    switch (type) {
    case 0:
        Unknown4 = gGSPacketCall;
        Unknown4[0] = (Unknown0 + 2) | DMA_TAG_RET;
        Unknown4[1] = 0;
        Unknown4[2] = 0;
        Unknown4[3] = static_cast<unsigned long>(static_cast<unsigned int>((Unknown0 + 1) | VIF_DIRECT)) << 32;
        Unknown4[4] = SCE_GIF_SET_TAG(Unknown0, 1, 0, 0, SCE_GIF_PACKED, 1);
        Unknown4[5] = SCE_GIF_PACKED_AD;
        Unknown4 += 6;
        chain[0] = static_cast<unsigned long>(reinterpret_cast<unsigned int>(gGSPacketCall)) << 32 | DMA_TAG_CALL;
        chain[1] = 0;
        chain += 2;
        break;
    case 1:
        chain = Unknown4;
        Unknown4 = Unknown8;
        Unknown4[0] = (Unknown0 + 2) | DMA_TAG_CNT;
        Unknown4[1] = 0;
        Unknown4[2] = 0;
        Unknown4[3] = static_cast<unsigned long>(static_cast<unsigned int>((Unknown0 + 1) | VIF_DIRECT)) << 32;
        Unknown4[4] = SCE_GIF_SET_TAG(Unknown0, 1, 0, 0, SCE_GIF_PACKED, 1);
        Unknown4[5] = SCE_GIF_PACKED_AD;
        Unknown4 += 6;
        break;
    case 2:
        chain = Unknown4;
        Unknown4 = Unknown8;
        Unknown4[0] = (Unknown0 + 2) | DMA_TAG_CNT;
        Unknown4[1] = 0;
        Unknown4[2] = 0;
        Unknown4[3] = static_cast<unsigned long>(static_cast<unsigned int>(((Unknown0 + 1) << 16) | 0x6C0003F2)) << 32; // VIF UNPACK
        Unknown4[4] = SCE_GIF_SET_TAG(Unknown0, 1, 0, 0, SCE_GIF_PACKED, 1);
        Unknown4[5] = SCE_GIF_PACKED_AD;
        Unknown4 += 6;
        break;
    }
}
#endif

INCLUDE_ASM("render/bxps2ds", append__11tDMAChainerUiUi);
#ifdef SKIP_ASM
void tDMAChainer::append(unsigned int address, unsigned int tail)
{
    if (Unknown0C) {
        unsigned long* tag = UNCACHED_ACCEL(unsigned long*, Unknown10);
        tag[0] = ((unsigned long)address << 32) | DMA_TAG_NEXT;
        tag[1] = 0;
        Unknown10 = tail;
        return;
    }
    Unknown0C = address;
    Unknown10 = tail;
}
#endif

INCLUDE_ASM("render/bxps2ds", Init__16cPS2DeferManager);
#ifdef SKIP_ASM
void cPS2DeferManager::Init()
{
    mNumInitDrawStates = 0;
    Clear();
    cPS2GraphicsMan* gfx = static_cast<cPS2GraphicsMan*>(GrMan);
    gfx->SetDefaultDrawState();
    gfx->SetAlphaSort(GM_SORT_OPAQUE, 0);
    gfx->SetPixelTest(GM_DEPTH_GREATER_EQUAL, GM_ATEST_NONE, 0x14);
    gfx->SetTextureClamp(GM_CLAMP_CLAMPU_CLAMPV, 1);
    gfx->CurrentDrawState()->m_bitGroups[0] =
        (gfx->CurrentDrawState()->m_bitGroups[0] & ~DS_VIFCODESTATE_BITS) | (VIFCODE_OBJECT << DS_VIFCODESTATE_SHIFT);
    gfx->SetBlendMode(GM_SRCxONE__DSTxZERO);
    gfx->SetBlendMode(GM_SRCxDST_ALPHA__DSTxONE, DS_CONTEXT_1);
    sDrawState* stateUnknown57488 = gfx->CurrentDrawState();
    tDeferStateSlot* slotUnknown57488 = &StateSlots[mUsedDrawStates++];
    slotUnknown57488->State = *stateUnknown57488;
    Unknown57488 = slotUnknown57488;
    gfx->SetBlendMode(GM_SRCxONE__DSTxONE, DS_CONTEXT_1);
    sDrawState* stateUnknown5748C = gfx->CurrentDrawState();
    tDeferStateSlot* slotUnknown5748C = &StateSlots[mUsedDrawStates++];
    slotUnknown5748C->State = *stateUnknown5748C;
    Unknown5748C = slotUnknown5748C;
    gfx->SetBlendMode(GM_SRCxSRC_ALPHA__DSTxONE_MINUS_SRC_ALPHA);
    gfx->SetBlendMode(GM_SRCxZERO__DSTxONE, DS_CONTEXT_1);
    gfx->SetAlphaSort(GM_SORT_TRANSPARENT, 0);
    gfx->SetPixelTest(GM_DEPTH_GREATER_EQUAL, GM_ATEST_GREATER, 0x5C);
    sDrawState* stateUnknown57490 = gfx->CurrentDrawState();
    tDeferStateSlot* slotUnknown57490 = &StateSlots[mUsedDrawStates++];
    slotUnknown57490->State = *stateUnknown57490;
    Unknown57490 = slotUnknown57490;
    mNumInitDrawStates = mUsedDrawStates;
}
#endif

INCLUDE_ASM("render/bxps2ds", Clear__16cPS2DeferManager);
#ifdef SKIP_ASM
// Retail takes the destination address first, as an inline copy through references does.
static inline void copyDrawState(sDrawState& to, const sDrawState& from)
{
    to = from;
}

// Unnamed: clears the packet queue and invalidates the hash tables (start of a frame).
void cPS2DeferManager::Clear()
{
    mNumSubmitDMA = 0;
    mUsedDrawStates = mNumInitDrawStates;
    mUsedStates = 0;
    InvalidDCache(mDrawStateBuckets, reinterpret_cast<char*>(mDrawStateBuckets) + sizeof(mDrawStateBuckets) - 1);
    InvalidDCache(Buckets, reinterpret_cast<char*>(Buckets) + sizeof(Buckets) - 1);
    MEM_fill(gpScratchpadWork, 0, 0x400);
    storeScratchpad(mDrawStateBuckets, sizeof(mDrawStateBuckets), 2);
    storeScratchpad(Buckets, sizeof(Buckets), 2);
    NumSortSlots = 0;
    copyDrawState(mCurDrawState, sDrawState::s_defaultDrawState);
    mCurViewState = -1;
    mActivePortIndex = -1;
    mIndexView = 0;
    mIndexPort = 0;
}
#endif

INCLUDE_ASM("render/bxps2ds", SortPackets__16cPS2DeferManager);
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

// Takes the next entry of the pool and clears it (no source name).
static inline tDeferEntry* newEntry(cPS2DeferManager* self, const cDrawStateList* list, cTexKey key, int unknown)
{
    tDeferEntry* created = &self->mStates[self->mUsedStates++];
    created->DrawStateList = list;
    created->TexKey = key;
    created->ViewState = unknown;
    created->ChainHead = 0;
    created->Unknown14 = 0;
    created->mImmState = 0;
    return created;
}

// Adds one queued packet: finds or makes its draw state list and entry, sorts a new entry in, and chains the
// packet's DMA data to it.
static inline void addPacket(cPS2DeferManager* self, const tDeferPacket* packet)
{
    const sDrawState* state = &packet->DrawState;
    const cDrawStateList* list = self->Find(
        state, deferHash(state->m_bitGroups[0] ^ state->m_bitGroups[1] ^ state->m_bitGroups[2] ^ state->m_bitGroups[3]));
    tTexKeyPair pair;
    pair.set(state->m_textureState.m_texid[0], state->m_textureState.m_texid[1]);
    cTexKey key;
    key.Value = pair.Value;
    tDeferEntry* entry;
    if (packet->Flag != 0) {
        entry = 0;
    } else {
        entry = self->Find(list, key, deferTexHash(list, key), packet->ViewState);
    }
    if (entry == 0) {
        tDeferEntry* created = newEntry(self, list, key, packet->ViewState);
        entry = created;
        if (packet->Flag != 0 && self->mLastEntry != 0) {
            entry->Unknown14 = 1;
        } else {
            int sortKey = getSortKey(list, key);
            int hash = deferTexHash(list, key);
            created->Next = self->Buckets[hash];
            self->Buckets[hash] = created;
            self->SortSlots[self->NumSortSlots].Key = sortKey;
            self->SortSlots[self->NumSortSlots++].Head = created;
        }
    }
    reinterpret_cast<tDMAChainer*>(entry)->append(reinterpret_cast<unsigned int>(packet->Start),
                                                                reinterpret_cast<unsigned int>(packet->End));
    if (packet->Flag != 0) {
        tDeferEntry* previous = self->mLastEntry;
        if (previous != 0) {
            previous->mImmState = entry;
            previous->Unknown14 = 1;
        }
    }
    self->mLastEntry = entry;
}

void cPS2DeferManager::SortPackets()
{
    mLastEntry = 0;
    SyncDCache(Packets, reinterpret_cast<char*>(&Packets[mNumSubmitDMA]) - 1);
    tScratchpadRing* ring = SPRMan;
    int bytes = ring->mBlockSize << 4;
    int chunk = bytes / sizeof(tDeferPacket);
    int chunks = mNumSubmitDMA / chunk;
    int chunkBytes = chunk * sizeof(tDeferPacket);
    tDeferPacket* buffer = reinterpret_cast<tDeferPacket*>(
        ring->Load(reinterpret_cast<char*>(Packets), chunkBytes, 4));
    for (int i = 0; i < chunks; i++) {
        tDeferPacket* next = reinterpret_cast<tDeferPacket*>(
            ring->Load(reinterpret_cast<char*>(&Packets[(i + 1) * chunk]), chunkBytes, 4));
        for (int j = 0; j < chunk; j++) {
            addPacket(this, &buffer[j]);
        }
        buffer = next;
        ring->Next();
        waitToScratchpad();
    }
    waitToScratchpad();
    for (int j = 0; j < mNumSubmitDMA - chunk * chunks; j++) {
        addPacket(this, &buffer[j]);
    }
    ring->Next();
}
#endif

INCLUDE_ASM("render/bxps2ds", BuildChain__16cPS2DeferManagerPPUlPUiPPcT3);
#ifdef SKIP_ASM
// Puts the manager's current draw state back to the default.
static inline void resetDrawState(sDrawState* state)
{
    *state = sDrawState::s_defaultDrawState;
}

void cPS2DeferManager::BuildChain(unsigned long** chain, unsigned int* head, char** upload, char** uploadHead)
{
    SortPackets();
    *head = 0;
    *uploadHead = 0;
    unsigned long* p = UNCACHED_ACCEL(unsigned long*, *chain);
    resetDrawState(&mCurDrawState);
    WriteDrawState(&p);
    RadixSortSlots();
    resetTextureUsage();
    tScratchpadRing* ring = SPRMan;
    int mode = ring->Unknown00;
    ring->SetMode(5);
    cPS2GraphicsMan* gfx = static_cast<cPS2GraphicsMan*>(GrMan);
    cPS2TexMan* texMan = gfx->mTexMan;
    texMan->ClearActiveTextures();
    texMan->mTexMem.copyToScratchpad();
    if (NumSortSlots != 0) {
        int index = 0;
        for (int i = 0; i < NumSortSlots; i++) {
            for (tDeferEntry* entry = SortSlots[i].Head; entry != 0; entry = entry->mImmState) {
                short id = static_cast<short>(entry->TexKey.Value);
                if (id >= 0) {
                    mTexStats[id].Frame = index;
                    mTexStats[id].Count++;
                }
                id = static_cast<short>(entry->TexKey.Value >> 16);
                if (id >= 0) {
                    mTexStats[id].Frame = index;
                    mTexStats[id].Count++;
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
                if (reinterpret_cast<const sDrawState*>(SortSlots[mid].Head->DrawStateList)->drawLayer() >=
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
            long end = ends[seg];
            for (int i = start; i < end; i++) {
                for (tDeferEntry* entry = SortSlots[i].Head; entry != 0; entry = entry->mImmState) {
                    const cDrawStateList* drawStateList = entry->DrawStateList;
                    if (drawStateList != current) {
                        SetupDrawState(drawStateList, entry->ViewState, &p);
                        current = drawStateList;
                    }
                    cTexKey key = entry->TexKey;
                    texMan->EnsureResident(reinterpret_cast<short*>(&key)[0], reinterpret_cast<short*>(&key)[1],
                                          index++, p, *upload);
                    if (entry->ChainHead != 0) {
                        p[0] = (static_cast<unsigned long>(entry->ChainHead) << 32) | DMA_TAG_CALL;
                        p[1] = 0;
                        p += 2;
                        unsigned long* ret = reinterpret_cast<unsigned long*>(
                            reinterpret_cast<unsigned int>(entry->ChainTail) | 0x30000000);
                        ret[0] = DMA_TAG_RET;
                        ret[1] = 0;
                    }
                }
            }
            switch (layers[seg]) {
            case 6:
                for (int i = 0; i < gfx->NumPathEventsCur0; i++) {
                    gfx->QueueDepthFogPass(i, &p, upload);
                }
                mActivePortIndex = -1;
                resetDrawState(&mCurDrawState);
                current = 0;
                WriteDrawState(&p);
                for (int i = 1; i >= 0; i--) {
                    texMan->Unknown1F4C[i] = -1;
                }
                texMan->Unknown1F54 = -1;
                break;
            case 9: {
                p[0] = DMA_TAG_END;
                p[1] = 0;
                p += 2;
                unsigned long* end = reinterpret_cast<unsigned long*>(reinterpret_cast<unsigned int>(*upload) | 0x20000000);
                end[0] = DMA_TAG_END;
                end[1] = 0;
                *upload += 0x10;
                *head = reinterpret_cast<unsigned int>(p) & 0x0FFFFFFF;
                *uploadHead = *upload;
                for (int i = 0; i < gfx->NumPathEventsCur0; i++) {
                    gfx->QueueGlowPass(i, &p, upload);
                }
                for (int i = 0; i < gfx->NumPathEventsCur0; i++) {
                    gfx->QueueScreenTintPass(i, &p, upload);
                }
                mActivePortIndex = -1;
                resetDrawState(&mCurDrawState);
                current = 0;
                WriteDrawState(&p);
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
        p[0] = DMA_TAG_END;
        p[1] = 0;
        p += 2;
        *head = reinterpret_cast<unsigned int>(p) & 0x0FFFFFFF;
    }
    if (*uploadHead == 0) {
        unsigned long* end = reinterpret_cast<unsigned long*>(reinterpret_cast<unsigned int>(*upload) | 0x20000000);
        end[0] = DMA_TAG_END;
        end[1] = 0;
        *upload += 0x10;
        *uploadHead = *upload;
    }
    unsigned long* end = reinterpret_cast<unsigned long*>(reinterpret_cast<unsigned int>(*upload) | 0x20000000);
    end[0] = DMA_TAG_END;
    end[1] = 0;
    *upload += 0x10;
    p[0] = DMA_TAG_END;
    p[1] = 0;
    p += 2;
    *chain = reinterpret_cast<unsigned long*>(reinterpret_cast<unsigned int>(p) & 0x0FFFFFFF);
    EE_SYNC();
    texMan->mTexMem.copyFromScratchpad();
    ring->SetMode(mode);
}
#endif

INCLUDE_ASM("render/bxps2ds", SetupDrawState__16cPS2DeferManagerPC14cDrawStateListiPPUl);
#ifdef SKIP_ASM
static inline const sDrawState* asState(const cDrawStateList* list)
{
    return reinterpret_cast<const sDrawState*>(list);
}

static inline int vifCodeState(const sDrawState* state)
{
    return static_cast<unsigned int>(state->m_bitGroups[0] & DS_VIFCODESTATE_BITS) >> DS_VIFCODESTATE_SHIFT;
}

// A word masked, with the mask given first (retail loads the word before it forms the other operands).
static inline unsigned int maskBits(unsigned int mask, unsigned int word)
{
    return word & mask;
}

static inline sDrawState* currentState(cPS2DeferManager* self)
{
    return &self->mCurDrawState;
}

// Unnamed: sets up the draw state of a list for the entries that follow in the chain. A short block opens it, then
// the VU1 program's setup is called when the program (the VifCodeState), the view state or the program's data
// address (DMADataPtr) changes, and the registers that differ from the last state (scissor, depth mask, tests,
// clamp, alpha) are written as a packet.
void cPS2DeferManager::SetupDrawState(const cDrawStateList* drawStateList, int unknown, unsigned long** chain)
{
    cGSPacket packet;
    (*chain)[0] = DMA_TAG_CNT | 1;
    (*chain)[1] = 0;
    (*chain)[2] = 0;
    (*chain)[3] = static_cast<unsigned long>(VIF_FLUSHE) << 32;
    *chain += 4;
    if (vifCodeState(asState(drawStateList)) != 0) {
        unsigned int address = maskBits(DS_DMADATAPTR_BITS, asState(drawStateList)->m_bitGroups[3]);
        if (vifCodeState(currentState(this)) != vifCodeState(asState(drawStateList))) {
            mCurViewState = unknown;
            mCurProgramAddr = address;
            WriteVu1ProgramSetup(vifCodeState(asState(drawStateList)), 0, address, chain);
        } else if (unknown != mCurViewState) {
            mCurViewState = unknown;
            mCurProgramAddr = address;
            WriteVu1ProgramSetup(vifCodeState(asState(drawStateList)), 1, address, chain);
        }
        if (mCurProgramAddr != address) {
            mCurViewState = unknown;
            mCurProgramAddr = address;
            WriteVu1ProgramSetup(vifCodeState(asState(drawStateList)), 2, address, chain);
        }
    }
    packet.Unknown0 = 0;
    packet.Unknown8 = *chain;
    packet.Unknown4 = *chain + 6;
    int port = asState(drawStateList)->m_bitGroups[2] & DS_VIEWPORT_BITS;
    if (port != mActivePortIndex) {
        mActivePortIndex = port;
        if (port >= 0) {
            packet.setScissor(mPorts[port].X, mPorts[port].W, mPorts[port].Y,
                                 mPorts[port].H);
        }
    }
    if (((currentState(this)->m_bitGroups[1] & DS_ZWRITE_BITS) >> DS_ZWRITE_SHIFT) != ((asState(drawStateList)->m_bitGroups[1] & DS_ZWRITE_BITS) >> DS_ZWRITE_SHIFT)) {
        cPS2GraphicsMan* gfx = static_cast<cPS2GraphicsMan*>(GrMan);
        packet.setZBuffer(gfx->ZBufferPage, gfx->mZPSM, (asState(drawStateList)->m_bitGroups[1] & DS_ZWRITE_BITS) >> DS_ZWRITE_SHIFT, 0);
        packet.setZBuffer(gfx->ZBufferPage, gfx->mZPSM, (asState(drawStateList)->m_bitGroups[1] & DS_ZWRITE_BITS) >> DS_ZWRITE_SHIFT, 1);
    }
    if ((currentState(this)->m_bitGroups[1] & DS_ZTEST_BITS) != (asState(drawStateList)->m_bitGroups[1] & DS_ZTEST_BITS) ||
        (currentState(this)->m_bitGroups[1] & DS_ATEST_BITS) != (asState(drawStateList)->m_bitGroups[1] & DS_ATEST_BITS) ||
        (currentState(this)->m_bitGroups[1] & DS_ATESTREF_BITS) != (asState(drawStateList)->m_bitGroups[1] & DS_ATESTREF_BITS)) {
        packet.setTest((asState(drawStateList)->m_bitGroups[1] & DS_ZTEST_BITS) >> DS_ZTEST_SHIFT, (asState(drawStateList)->m_bitGroups[1] & DS_ATEST_BITS) >> DS_ATEST_SHIFT,
                             (asState(drawStateList)->m_bitGroups[1] & DS_ATESTREF_BITS) >> DS_ATESTREF_SHIFT, 0);
        packet.setTest((asState(drawStateList)->m_bitGroups[1] & DS_ZTEST_BITS) >> DS_ZTEST_SHIFT, (asState(drawStateList)->m_bitGroups[1] & DS_ATEST_BITS) >> DS_ATEST_SHIFT,
                             (asState(drawStateList)->m_bitGroups[1] & DS_ATESTREF_BITS) >> DS_ATESTREF_SHIFT, 1);
    }
    if ((currentState(this)->m_bitGroups[0] & DS_CLAMP_BITS) != (asState(drawStateList)->m_bitGroups[0] & DS_CLAMP_BITS)) {
        packet.setClamp((asState(drawStateList)->m_bitGroups[0] & DS_CLAMP_BITS) >> DS_CLAMP_SHIFT, 0);
    }
    if (((currentState(this)->m_bitGroups[1] & DS_ABLEND_BITS) >> DS_ABLEND_SHIFT) != ((asState(drawStateList)->m_bitGroups[1] & DS_ABLEND_BITS) >> DS_ABLEND_SHIFT) ||
        (static_cast<unsigned int>(currentState(this)->m_bitGroups[0]) >> DS_ALPHAFIX_SHIFT & 0xFF) != (static_cast<unsigned int>(asState(drawStateList)->m_bitGroups[0]) >> DS_ALPHAFIX_SHIFT & 0xFF)) {
        packet.setAlpha((asState(drawStateList)->m_bitGroups[1] & DS_ABLEND_BITS) >> DS_ABLEND_SHIFT, static_cast<unsigned int>(asState(drawStateList)->m_bitGroups[0]) >> DS_ALPHAFIX_SHIFT & 0xFF, 0);
    }
    if ((currentState(this)->m_bitGroups[0] & (DS_CLAMP_BITS << 2)) != (asState(drawStateList)->m_bitGroups[0] & (DS_CLAMP_BITS << 2))) {
        packet.setClamp((asState(drawStateList)->m_bitGroups[0] & (DS_CLAMP_BITS << 2)) >> (DS_CLAMP_SHIFT + 2), 1);
    }
    if (((currentState(this)->m_bitGroups[1] & (DS_ABLEND_BITS << 5)) >> (DS_ABLEND_SHIFT + 5)) != ((asState(drawStateList)->m_bitGroups[1] & (DS_ABLEND_BITS << 5)) >> (DS_ABLEND_SHIFT + 5)) ||
        (static_cast<unsigned int>(currentState(this)->m_bitGroups[0]) >> (DS_ALPHAFIX_SHIFT + 8) & 0xFF) != (static_cast<unsigned int>(asState(drawStateList)->m_bitGroups[0]) >> (DS_ALPHAFIX_SHIFT + 8) & 0xFF)) {
        packet.setAlpha((asState(drawStateList)->m_bitGroups[1] & (DS_ABLEND_BITS << 5)) >> (DS_ABLEND_SHIFT + 5), static_cast<unsigned int>(asState(drawStateList)->m_bitGroups[0]) >> (DS_ALPHAFIX_SHIFT + 8) & 0xFF, 1);
    }
    mCurDrawState = *asState(drawStateList);
    packet.closeList(*chain, 1);
}
#endif

INCLUDE_ASM("render/bxps2ds", RadixSortSlots__16cPS2DeferManager);
#ifdef SKIP_ASM
extern tDeferSortSlot temparray[]; // the radix sort's second buffer (July 17 assert "dst == temparray")

// Unnamed: sorts the used sort slots by their keys (a radix sort, a byte at a time).
void cPS2DeferManager::RadixSortSlots()
{
    tScratchpadRing* ring = SPRMan;
    tDeferSortSlot* src = SortSlots;
    tDeferSortSlot* dst = temparray;
    int count = NumSortSlots;
    int (*counts)[257] = reinterpret_cast<int (*)[257]>(ring->GetBuffer(0, -1, 0));
    int i;
    int shift;
    int j;
    int k;

    MEM_fill(counts, 0, 4 * sizeof(counts[0]));
    for (i = 0; i < count; i++) {
        unsigned int key = src[i].Key;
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
            int n = offsets[(static_cast<unsigned int>(src[k].Key) >> shift) & 0xFF]++;
            dst[n] = src[k];
        }
        tDeferSortSlot* other = dst;
        dst = src;
        src = other;
    }
    ring->Next();
}
#endif

INCLUDE_ASM("render/bxps2ds", getSortKey__FPC14cDrawStateListG7cTexKey);
#ifdef SKIP_ASM
// Sort key of a draw state list and texture: the draw layer (reversed), the alpha sort key, the VU1 program
// (the VifCodeState, mapped to a rank) and the texture, inverted so that bigger keys draw first. The list starts with an sDrawState.
int getSortKey(const cDrawStateList* drawStateList, cTexKey texKey)
{
    const sDrawState* state = reinterpret_cast<const sDrawState*>(drawStateList);
    int layer = 31 - state->drawLayer();
    unsigned int alphaRef;
    int sortMode = state->m_bitGroups[1] & DS_ASORT_BITS;
    switch (sortMode) {
    case GM_SORT_OPAQUE:
        alphaRef = 0x3FF;
        break;
    case GM_SORT_TRANSPARENT:
        alphaRef = 0x3FE;
        break;
    case GM_SORT_TRANSLUCENT:
        alphaRef = static_cast<unsigned int>(state->m_bitGroups[2] & DS_ALPHASORTKEY_BITS) >> DS_ALPHASORTKEY_SHIFT;
        break;
    default:
        alphaRef = 0;
        break;
    }
    int rank;
    switch (static_cast<unsigned int>(state->m_bitGroups[0] & DS_VIFCODESTATE_BITS) >> DS_VIFCODESTATE_SHIFT) {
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
