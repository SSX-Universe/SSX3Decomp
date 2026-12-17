#include "common.h"
#include "render/dmautil.h"
#include "render/ps2bezierman.h"
#include "render/ps2defermanager.h"
#include "render/ps2graphicsman.h"
#include "render/bxps2ds.h"

INCLUDE_ASM("render/bxps2deferman", WriteDrawState__16cPS2DeferManagerPPUl);
#ifdef SKIP_ASM
// Writes the packet that sets up a draw state for the chain: a VIF/GIF header, the blend mode, the register
// writes for the draw state's two contexts (clamp, alpha, z buffer, test) and the closing tags.
void cPS2DeferManager::WriteDrawState(unsigned long** chain)
{
    cPS2GraphicsMan* graphics = static_cast<cPS2GraphicsMan*>(GrMan);
    sDrawState state;
    cGSPacket packet;
    state = sDrawState::s_defaultDrawState;
    (*chain)[0] = DMA_TAG_CNT | 1;
    (*chain)[1] = 0;
    (*chain)[2] = 0;
    (*chain)[3] = 0x8000UL << 45;
    *chain += 4;
    WriteVu1ProgramSetup((state.m_bitGroups[0] & DS_VIFCODESTATE_BITS) >> DS_VIFCODESTATE_SHIFT, 0,
                         state.m_bitGroups[3] & DS_DMADATAPTR_BITS, chain);
    packet.Unknown0 = 0;
    packet.Unknown8 = *chain;
    packet.Unknown4 = reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(*chain) + 0x30);
    packet.setClamp((state.m_bitGroups[0] & DS_CLAMP_BITS) >> DS_CLAMP_SHIFT, 0);
    packet.setAlpha((state.m_bitGroups[1] & DS_ABLEND_BITS) >> DS_ABLEND_SHIFT,
                    (static_cast<unsigned int>(state.m_bitGroups[0]) >> DS_ALPHAFIX_SHIFT) & 0xFF, 0);
    packet.setZBuffer(graphics->ZBufferPage, graphics->mZPSM,
                      (static_cast<unsigned int>(state.m_bitGroups[1]) >> DS_ZWRITE_SHIFT) & 1, 0);
    packet.setTest((static_cast<unsigned int>(state.m_bitGroups[1]) >> DS_ZTEST_SHIFT) & 3,
                   (static_cast<unsigned int>(state.m_bitGroups[1]) >> DS_ATEST_SHIFT) & 3,
                   (state.m_bitGroups[1] & DS_ATESTREF_BITS) >> DS_ATESTREF_SHIFT, 0);
    packet.setClamp((state.m_bitGroups[0] & (DS_CLAMP_BITS << 2)) >> (DS_CLAMP_SHIFT + 2), 1);
    packet.setAlpha((state.m_bitGroups[1] & (DS_ABLEND_BITS << 5)) >> (DS_ABLEND_SHIFT + 5),
                    (static_cast<unsigned int>(state.m_bitGroups[0]) >> (DS_ALPHAFIX_SHIFT + 8)) & 0xFF, 1);
    // Context 1 reads the depth and alpha test fields one field width higher, as per-context masks would; the PS2
    // has one copy of them, so these bits belong to the neighbouring fields.
    packet.setZBuffer(graphics->ZBufferPage, graphics->mZPSM,
                      (static_cast<unsigned int>(state.m_bitGroups[1]) >> (DS_ZWRITE_SHIFT + 1)) & 1, 1);
    packet.setTest((static_cast<unsigned int>(state.m_bitGroups[1]) >> (DS_ZTEST_SHIFT + 2)) & 3,
                   (static_cast<unsigned int>(state.m_bitGroups[1]) >> (DS_ATEST_SHIFT + 2)) & 3,
                   (state.m_bitGroups[1] & DS_ATESTREF_BITS) >> DS_ATESTREF_SHIFT, 1);
    packet.closeList(*chain, 1);
}
#endif

INCLUDE_ASM("render/bxps2deferman", SelectViewState__16cPS2DeferManagerPC8t4Matrix);
#ifdef SKIP_ASM
static inline bool isSameMatrix(const t4Matrix& a, const t4Matrix& b)
{
    return a.Matrix.M[0][0] == b.Matrix.M[0][0] && a.Matrix.M[0][1] == b.Matrix.M[0][1] &&
           a.Matrix.M[0][2] == b.Matrix.M[0][2] && a.Matrix.M[0][3] == b.Matrix.M[0][3] &&
           a.Matrix.M[1][0] == b.Matrix.M[1][0] && a.Matrix.M[1][1] == b.Matrix.M[1][1] &&
           a.Matrix.M[1][2] == b.Matrix.M[1][2] && a.Matrix.M[1][3] == b.Matrix.M[1][3] &&
           a.Matrix.M[2][0] == b.Matrix.M[2][0] && a.Matrix.M[2][1] == b.Matrix.M[2][1] &&
           a.Matrix.M[2][2] == b.Matrix.M[2][2] && a.Matrix.M[2][3] == b.Matrix.M[2][3] &&
           a.Matrix.M[3][0] == b.Matrix.M[3][0] && a.Matrix.M[3][1] == b.Matrix.M[3][1] &&
           a.Matrix.M[3][2] == b.Matrix.M[3][2] && a.Matrix.M[3][3] == b.Matrix.M[3][3];
}

static inline bool isSameVector(const t4Vector& a, const t4Vector& b)
{
    return a.Vector.X == b.Vector.X && a.Vector.Y == b.Vector.Y && a.Vector.Z == b.Vector.Z && a.Vector.W == b.Vector.W;
}

// Finds the cached view state with the same projection, clip matrix and screen scale and offset as the one given
// (the graphics manager's, read as a tDeferViewState) and makes it current, or adds a copy (unnamed). There
// is no capacity check.
void cPS2DeferManager::SelectViewState(const t4Matrix* matrices)
{
    const tDeferViewState* in = reinterpret_cast<const tDeferViewState*>(matrices);
    mCurViewState = -1;
    for (int i = 0; i < mIndexView; i++) {
        if (isSameMatrix(ViewStates[i].ViewProj, in->ViewProj) && isSameMatrix(ViewStates[i].WorldClip, in->WorldClip) &&
            isSameVector(ViewStates[i].ScreenScale, in->ScreenScale) &&
            isSameVector(ViewStates[i].ScreenOffset, in->ScreenOffset)) {
            mCurViewState = i;
            break;
        }
    }
    if (mCurViewState < 0) {
        ViewStates[mIndexView].World = in->World;
        ViewStates[mIndexView].View = in->View;
        ViewStates[mIndexView].WorldView = in->WorldView;
        ViewStates[mIndexView].GuardScale = in->GuardScale;
        ViewStates[mIndexView].GuardOffset = in->GuardOffset;
        ViewStates[mIndexView].ViewProj = in->ViewProj;
        ViewStates[mIndexView].WorldClip = in->WorldClip;
        ViewStates[mIndexView].ScreenScale = in->ScreenScale;
        ViewStates[mIndexView].ScreenOffset = in->ScreenOffset;
        mCurViewState = mIndexView;
        mIndexView++;
    }
}
#endif

INCLUDE_ASM("render/bxps2deferman", SetScissor__16cPS2DeferManagerRC12tScissorRect);
#ifdef SKIP_ASM
// Finds the scissor in the table and makes it current, or appends it (there is no capacity check).
void cPS2DeferManager::SetScissor(const tScissorRect& scissor)
{
    int i;
    mActivePortIndex = -1;
    for (i = 0; i < mIndexPort; i++) {
        if (mPorts[i].X == scissor.X && mPorts[i].Y == scissor.Y && mPorts[i].W == scissor.W &&
            mPorts[i].H == scissor.H) {
            mActivePortIndex = i;
            break;
        }
    }
    if (mActivePortIndex < 0) {
        mPorts[mIndexPort].X = scissor.X;
        mPorts[mIndexPort].Y = scissor.Y;
        mPorts[mIndexPort].W = scissor.W;
        mPorts[mIndexPort].H = scissor.H;
        mActivePortIndex = mIndexPort;
        mIndexPort++;
    }
}
#endif

INCLUDE_ASM("render/bxps2deferman", SetDrawState__16cPS2DeferManagerRC10sDrawState);
#ifdef SKIP_ASM
void cPS2DeferManager::SetDrawState(const sDrawState& state)
{
    mCurDrawState = state;
}
#endif

// .data
unsigned int gDeferGSPacketA[48] = {0x0, 0x0, 0x0, 0x6C0B0006, 0x80, 0x80, 0x80, 0x80, 0x8000, 0x302E4000, 0x412, 0x0, 0x8000, 0x312E4000, 0x412, 0x0, 0x8000, 0x302EC000, 0x412, 0x0, 0x8000, 0x312EC000, 0x412, 0x0, 0x2, 0x1, 0x8, 0x8, 0x10, 0x8, 0x30, 0x18, 0x3, 0x2, 0xC, 0x12, 0x24, 0x18, 0x6C, 0x48, 0x4, 0x3, 0x10, 0x20, 0x40, 0x30, 0xC0, 0x90};
unsigned int gDeferGSPacketB[48] = {0x0, 0x0, 0x0, 0x6C02001F, 0x8000, 0x312E4000, 0x412, 0x0, 0x8000, 0x312EC000, 0x412, 0x0, 0x0, 0x0, 0x0, 0x6C0103C8, 0x8000, 0x302EC000, 0x412, 0x0, 0x0, 0x0, 0x0, 0x6C0103E4, 0x8000, 0x302EC000, 0x412, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0};

INCLUDE_ASM("render/bxps2deferman", WriteVu1ProgramSetup__16cPS2DeferManageriiUiPPUl);
#ifdef SKIP_ASM
// Static DMA chains that upload and start the VU1 programs of the defer manager's draw types (no source names).
extern char D_0042E590[]; // type 1
extern char D_00430A80[]; // type 2
extern char D_00435BD0[]; // type 3
extern char D_00439A40[]; // type 4
extern char D_0043B3F0[]; // type 5
extern char D_00434990[]; // types 6 and 7

// A DMA call tag to a chain.
static inline unsigned long DeferDmaCall(unsigned int address)
{
    return (static_cast<unsigned long>(address) << 32) | DMA_TAG_CALL;
}

// Copies count quadwords to the packet and moves it past them.
static inline void DeferPutQuads(unsigned long*& packet, const void* source, int count)
{
    tQuadWord* to = reinterpret_cast<tQuadWord*>(packet);
    tQuadWord* end = to + count;
    const tQuadWord* from = static_cast<const tQuadWord*>(source);
    while (to != end) {
        *to++ = *from++;
    }
    packet = reinterpret_cast<unsigned long*>(to);
}

// Writes the VU1 program set-up of a draw type (DevvyDont: writeVu1ProgramSetup). Mode 0 calls the type's
// program chain and sends its constants, mode 1 only the per-view constants, mode 2 only the per-draw call of
// types 6 and 7. The constants come from the current entry of ViewStates.
void cPS2DeferManager::WriteVu1ProgramSetup(int type, int mode, unsigned int call, unsigned long** chain)
{
    unsigned long* packet = *chain;
    tDeferViewState* view = &ViewStates[mCurViewState];
    const tQuadWord* quads = reinterpret_cast<const tQuadWord*>(view);
    switch (type) {
    case 0:
        break;
    case 1:
        switch (mode) {
        case 0:
            packet[0] = DeferDmaCall(reinterpret_cast<unsigned int>(D_0042E590));
            packet[1] = 0;
            packet[2] = (static_cast<unsigned long>(reinterpret_cast<int>(gDeferGSPacketA)) << 32) | (DMA_TAG_REF | 12);
            packet[3] = 0;
            packet += 4;
        case 1:
            packet[0] = DMA_TAG_CNT | 7;
            packet[1] = 0;
            packet[2] = 0;
            packet[3] = 0x6C06000000000000;
            reinterpret_cast<tQuadWord*>(packet)[2] = quads[8];
            reinterpret_cast<tQuadWord*>(packet)[3] = quads[9];
            reinterpret_cast<tQuadWord*>(packet)[4] = quads[10];
            reinterpret_cast<tQuadWord*>(packet)[5] = quads[11];
            reinterpret_cast<tQuadWord*>(packet)[6] = quads[12];
            reinterpret_cast<tQuadWord*>(packet)[7] = quads[13];
            packet += 16;
            break;
        case 2:
            break;
        }
        break;
    case 2:
        switch (mode) {
        case 0: {
            float k[4];
            int* ki = reinterpret_cast<int*>(k);
            packet[0] = DeferDmaCall(reinterpret_cast<unsigned int>(D_00430A80));
            packet[1] = 0;
            packet[2] = DMA_TAG_CNT | 13;
            packet[3] = 0;
            packet[4] = 0;
            packet[5] = 0x6C0B000000000000;
            reinterpret_cast<tQuadWord*>(packet)[3] = quads[8];
            reinterpret_cast<tQuadWord*>(packet)[4] = quads[9];
            reinterpret_cast<tQuadWord*>(packet)[5] = quads[10];
            reinterpret_cast<tQuadWord*>(packet)[6] = quads[11];
            reinterpret_cast<tQuadWord*>(packet)[7] = quads[12];
            reinterpret_cast<tQuadWord*>(packet)[8] = quads[13];
            packet[18] = 0x0000008000000080;
            packet[19] = 0x0000008000000080;
            packet[20] = 0x302E400000008000;
            packet[21] = 1042;
            packet[22] = 0x312E400000008000;
            packet[23] = 1042;
            packet[24] = 0x302EC00000008000;
            packet[25] = 1042;
            packet[26] = 0x312EC00000008000;
            packet[27] = 1042;
            packet[28] = 0;
            packet[29] = 0x6C2A020000000000;
            cPS2BezierMan* bezierMan = static_cast<cPS2BezierMan*>(cBezierMan::TheBezierMan);
            packet[30] = (static_cast<unsigned long>(reinterpret_cast<int>(bezierMan->mCache.mBezST[0])) << 32) | (DMA_TAG_REF | 18);
            packet[31] = 0;
            unsigned long normals = (static_cast<unsigned long>(reinterpret_cast<int>(bezierMan->mCache.mBezdST[0])) << 32) | (DMA_TAG_REF | 18);
            packet += 32;
            packet[0] = normals;
            packet[1] = 0;
            packet += 2;
            packet[0] = DMA_TAG_CNT | 6;
            packet[1] = 0;
            k[0] = 0.3333333432674408f;
            k[1] = 0.20000000298023224f;
            k[2] = 0.1428571492433548f;
            k[3] = 0;
            packet[2] = 0x0000021200000200;
            packet[3] = 0;
            packet[4] = static_cast<unsigned long>(ki[0]) | (static_cast<unsigned long>(ki[0]) << 32);
            packet[5] = static_cast<unsigned long>(ki[0]) | (static_cast<unsigned long>(ki[0]) << 32);
            packet[6] = 0x0000021600000204;
            packet[7] = 0;
            packet[8] = static_cast<unsigned long>(ki[1]) | (static_cast<unsigned long>(ki[1]) << 32);
            packet[9] = static_cast<unsigned long>(ki[1]) | (static_cast<unsigned long>(ki[1]) << 32);
            packet[10] = 0x0000021C0000020A;
            packet[11] = 0;
            packet[12] = static_cast<unsigned long>(ki[2]) | (static_cast<unsigned long>(ki[2]) << 32);
            packet[13] = static_cast<unsigned long>(ki[2]) | (static_cast<unsigned long>(ki[2]) << 32);
            packet += 14;
            break;
        }
        case 1:
            packet[0] = DMA_TAG_CNT | 7;
            packet[1] = 0;
            packet[2] = 0;
            packet[3] = 0x6C06000000000000;
            reinterpret_cast<tQuadWord*>(packet)[2] = quads[8];
            reinterpret_cast<tQuadWord*>(packet)[3] = quads[9];
            reinterpret_cast<tQuadWord*>(packet)[4] = quads[10];
            reinterpret_cast<tQuadWord*>(packet)[5] = quads[11];
            reinterpret_cast<tQuadWord*>(packet)[6] = quads[12];
            reinterpret_cast<tQuadWord*>(packet)[7] = quads[13];
            packet += 16;
            break;
        case 2:
            break;
        }
        break;
    case 3:
        switch (mode) {
        case 0:
            packet[0] = DeferDmaCall(reinterpret_cast<unsigned int>(D_00435BD0));
            packet[1] = 0;
            packet[2] = DMA_TAG_CNT | 8;
            packet[3] = 0;
            packet[4] = 0;
            packet[5] = 0x6C07000000000000;
            reinterpret_cast<tQuadWord*>(packet)[3] = quads[8];
            reinterpret_cast<tQuadWord*>(packet)[4] = quads[9];
            reinterpret_cast<tQuadWord*>(packet)[5] = quads[10];
            reinterpret_cast<tQuadWord*>(packet)[6] = quads[11];
            reinterpret_cast<tQuadWord*>(packet)[7] = quads[12];
            reinterpret_cast<tQuadWord*>(packet)[8] = quads[13];
            packet[18] = 0x000002C20000010C;
            packet[19] = 0;
            packet += 20;
            packet[0] = (static_cast<unsigned long>(reinterpret_cast<int>(gDeferGSPacketB)) << 32) | (DMA_TAG_REF | 7);
            packet[1] = 0;
            packet += 2;
            break;
        case 1:
            packet[0] = DMA_TAG_CNT | 7;
            packet[1] = 0;
            packet[2] = 0;
            packet[3] = 0x6C06000000000000;
            reinterpret_cast<tQuadWord*>(packet)[2] = quads[8];
            reinterpret_cast<tQuadWord*>(packet)[3] = quads[9];
            reinterpret_cast<tQuadWord*>(packet)[4] = quads[10];
            reinterpret_cast<tQuadWord*>(packet)[5] = quads[11];
            reinterpret_cast<tQuadWord*>(packet)[6] = quads[12];
            reinterpret_cast<tQuadWord*>(packet)[7] = quads[13];
            packet += 16;
            break;
        case 2:
            break;
        }
        break;
    case 4:
        switch (mode) {
        case 0: {
            packet[0] = DeferDmaCall(reinterpret_cast<unsigned int>(D_00439A40));
            packet[1] = 0;
            packet[2] = DMA_TAG_CNT | 8;
            packet[3] = 0;
            packet[4] = 0;
            packet[5] = 0x6C07000000000000;
            packet += 6;
            DeferPutQuads(packet, &view->WorldView, 4);
            t4Vector scale = view->GuardScale;
            scale.Vector.Z *= 0.0625f;
            DeferPutQuads(packet, &scale, 1);
            t4Vector offset = view->GuardOffset;
            offset.Vector.Z *= 0.0625f;
            DeferPutQuads(packet, &offset, 1);
            t4Vector projection;
            projection.Vector.X = view->View.Matrix.M[0][0];
            projection.Vector.Y = view->View.Matrix.M[1][1];
            projection.Vector.Z = 0;
            projection.Vector.W = 0;
            DeferPutQuads(packet, &projection, 1);
            break;
        }
        case 1: {
            packet[0] = DMA_TAG_CNT | 8;
            packet[1] = 0;
            packet[2] = 0;
            packet[3] = 0x6C07000000000000;
            packet += 4;
            DeferPutQuads(packet, &view->WorldClip, 4);
            t4Vector scale = view->ScreenScale;
            scale.Vector.Z *= 0.0625f;
            DeferPutQuads(packet, &scale, 1);
            t4Vector offset = view->ScreenOffset;
            offset.Vector.Z *= 0.0625f;
            DeferPutQuads(packet, &offset, 1);
            t4Vector projection;
            projection.Vector.X = view->ViewProj.Matrix.M[0][0];
            projection.Vector.Y = view->ViewProj.Matrix.M[1][1];
            projection.Vector.Z = 0;
            projection.Vector.W = 0;
            DeferPutQuads(packet, &projection, 1);
            break;
        }
        case 2:
            break;
        }
        break;
    case 5:
        switch (mode) {
        case 0: {
            packet[0] = DeferDmaCall(reinterpret_cast<unsigned int>(D_0043B3F0));
            packet[1] = 0;
            packet[2] = DMA_TAG_CNT | 4;
            packet[3] = 0;
            packet[4] = 0;
            packet[5] = 0x6C03000000000000;
            packet += 6;
            t4Vector scale = view->ScreenScale;
            scale.Vector.Z *= 0.0625f;
            DeferPutQuads(packet, &scale, 1);
            t4Vector offset = view->ScreenOffset;
            offset.Vector.Z *= 0.0625f;
            DeferPutQuads(packet, &offset, 1);
            t4Vector projection;
            projection.Vector.X = view->ViewProj.Matrix.M[0][0];
            projection.Vector.Y = view->ViewProj.Matrix.M[1][1];
            projection.Vector.Z = 0;
            projection.Vector.W = 0;
            DeferPutQuads(packet, &projection, 1);
            break;
        }
        case 1: {
            packet[0] = DMA_TAG_CNT | 4;
            packet[1] = 0;
            packet[2] = 0;
            packet[3] = 0x6C03000000000000;
            packet += 4;
            t4Vector scale = view->ScreenScale;
            scale.Vector.Z *= 0.0625f;
            DeferPutQuads(packet, &scale, 1);
            t4Vector offset = view->ScreenOffset;
            offset.Vector.Z *= 0.0625f;
            DeferPutQuads(packet, &offset, 1);
            t4Vector projection;
            projection.Vector.X = view->ViewProj.Matrix.M[0][0];
            projection.Vector.Y = view->ViewProj.Matrix.M[1][1];
            projection.Vector.Z = 0;
            projection.Vector.W = 0;
            DeferPutQuads(packet, &projection, 1);
            break;
        }
        case 2:
            break;
        }
        break;
    case 6: {
        // The bias from clip space to texture space for the projected texture.
        static t4Matrix bias(0.5f, 0, 0, 0.5f, 0, -0.5f, 0, 0.5f, 0, 0, 0, 1.0f, 0, 0, 0, 1.0f);
        switch (mode) {
        case 0: {
            packet[0] = DeferDmaCall(reinterpret_cast<unsigned int>(D_00434990));
            packet[1] = 0;
            packet[2] = DMA_TAG_CNT | 7;
            packet[3] = 0;
            packet[4] = 0;
            packet[5] = 0x6C06000000000000;
            reinterpret_cast<tQuadWord*>(packet)[3] = quads[8];
            reinterpret_cast<tQuadWord*>(packet)[4] = quads[9];
            reinterpret_cast<tQuadWord*>(packet)[5] = quads[10];
            reinterpret_cast<tQuadWord*>(packet)[6] = quads[11];
            reinterpret_cast<tQuadWord*>(packet)[7] = quads[12];
            reinterpret_cast<tQuadWord*>(packet)[8] = quads[13];
            packet[18] = DMA_TAG_CNT | 5;
            packet[19] = 0;
            packet[20] = 0;
            packet[21] = 0x6C04039200000000;
            packet[22] = 0x312E400000008000;
            packet[23] = 1042;
            t4Matrix biased = view->World;
            biased = biased * bias;
            reinterpret_cast<tQuadWord*>(packet)[12] = *reinterpret_cast<tQuadWord*>(&biased.Rows.XAxis);
            reinterpret_cast<tQuadWord*>(packet)[13] = *reinterpret_cast<tQuadWord*>(&biased.Rows.YAxis);
            reinterpret_cast<tQuadWord*>(packet)[14] = *reinterpret_cast<tQuadWord*>(&biased.Rows.ZAxis);
            packet += 30;
            if (call != 0) {
                packet[0] = DeferDmaCall(call);
                packet[1] = 0;
                packet += 2;
            }
            break;
        }
        case 1: {
            packet[0] = DMA_TAG_CNT | 7;
            packet[1] = 0;
            packet[2] = 0;
            packet[3] = 0x6C06000000000000;
            reinterpret_cast<tQuadWord*>(packet)[2] = quads[8];
            reinterpret_cast<tQuadWord*>(packet)[3] = quads[9];
            reinterpret_cast<tQuadWord*>(packet)[4] = quads[10];
            reinterpret_cast<tQuadWord*>(packet)[5] = quads[11];
            reinterpret_cast<tQuadWord*>(packet)[6] = quads[12];
            reinterpret_cast<tQuadWord*>(packet)[7] = quads[13];
            packet[16] = DMA_TAG_CNT | 5;
            packet[17] = 0;
            packet[18] = 0;
            packet[19] = 0x6C04039200000000;
            packet[20] = 0x312E400000008000;
            packet[21] = 1042;
            t4Matrix biased = view->World;
            biased = biased * bias;
            reinterpret_cast<tQuadWord*>(packet)[11] = *reinterpret_cast<tQuadWord*>(&biased.Rows.XAxis);
            reinterpret_cast<tQuadWord*>(packet)[12] = *reinterpret_cast<tQuadWord*>(&biased.Rows.YAxis);
            reinterpret_cast<tQuadWord*>(packet)[13] = *reinterpret_cast<tQuadWord*>(&biased.Rows.ZAxis);
            packet += 28;
            if (call != 0) {
                packet[0] = DeferDmaCall(call);
                packet[1] = 0;
                packet += 2;
            }
            break;
        }
        case 2:
            if (call != 0) {
                packet[0] = DeferDmaCall(call);
                packet[1] = 0;
                packet += 2;
            }
            break;
        }
        break;
    }
    case 7:
        switch (mode) {
        case 0:
            packet[0] = DeferDmaCall(reinterpret_cast<unsigned int>(D_00434990));
            packet[1] = 0;
            packet += 2;
            if (call != 0) {
                packet[0] = DeferDmaCall(call);
                packet[1] = 0;
                packet += 2;
            }
            break;
        case 1:
            if (call != 0) {
                packet[0] = DeferDmaCall(call);
                packet[1] = 0;
                packet += 2;
            }
            break;
        case 2:
            if (call != 0) {
                packet[0] = DeferDmaCall(call);
                packet[1] = 0;
                packet += 2;
            }
            break;
        }
        break;
    case 8:
        break;
    }
    *chain = packet;
}
#endif
