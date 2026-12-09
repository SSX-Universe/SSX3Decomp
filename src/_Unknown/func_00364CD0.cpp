#include "common.h"
#include "render/ps2defermanager.h"
#include "render/ps2bezierman.h"

// .data
unsigned int D_0044B080[48] = {0x0, 0x0, 0x0, 0x6C0B0006, 0x80, 0x80, 0x80, 0x80, 0x8000, 0x302E4000, 0x412, 0x0, 0x8000, 0x312E4000, 0x412, 0x0, 0x8000, 0x302EC000, 0x412, 0x0, 0x8000, 0x312EC000, 0x412, 0x0, 0x2, 0x1, 0x8, 0x8, 0x10, 0x8, 0x30, 0x18, 0x3, 0x2, 0xC, 0x12, 0x24, 0x18, 0x6C, 0x48, 0x4, 0x3, 0x10, 0x20, 0x40, 0x30, 0xC0, 0x90};
unsigned int D_0044B140[48] = {0x0, 0x0, 0x0, 0x6C02001F, 0x8000, 0x312E4000, 0x412, 0x0, 0x8000, 0x312EC000, 0x412, 0x0, 0x0, 0x0, 0x0, 0x6C0103C8, 0x8000, 0x302EC000, 0x412, 0x0, 0x0, 0x0, 0x0, 0x6C0103E4, 0x8000, 0x302EC000, 0x412, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0};

INCLUDE_ASM("_Unknown/func_00364CD0", func_00364CD0__16cPS2DeferManageriiUiPPUl);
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
    return (static_cast<unsigned long>(address) << 32) | 0x50000000;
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
void cPS2DeferManager::func_00364CD0(int type, int mode, unsigned int call, unsigned long** chain)
{
    unsigned long* packet = *chain;
    tUnknownDeferViewState* view = &ViewStates[Unknown69CC0];
    const tQuadWord* quads = reinterpret_cast<const tQuadWord*>(view);
    switch (type) {
    case 0:
        break;
    case 1:
        switch (mode) {
        case 0:
            packet[0] = DeferDmaCall(reinterpret_cast<unsigned int>(D_0042E590));
            packet[1] = 0;
            packet[2] = (static_cast<unsigned long>(reinterpret_cast<int>(D_0044B080)) << 32) | 0x3000000C;
            packet[3] = 0;
            packet += 4;
        case 1:
            packet[0] = 0x10000007;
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
            packet[2] = 0x1000000D;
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
            packet[30] = (static_cast<unsigned long>(reinterpret_cast<int>(bezierMan->mCache.Unknown190[0])) << 32) | 0x30000012;
            packet[31] = 0;
            unsigned long normals = (static_cast<unsigned long>(reinterpret_cast<int>(bezierMan->mCache.Unknown310[0])) << 32) | 0x30000012;
            packet += 32;
            packet[0] = normals;
            packet[1] = 0;
            packet += 2;
            packet[0] = 0x10000006;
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
            packet[0] = 0x10000007;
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
            packet[2] = 0x10000008;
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
            packet[0] = (static_cast<unsigned long>(reinterpret_cast<int>(D_0044B140)) << 32) | 0x30000007;
            packet[1] = 0;
            packet += 2;
            break;
        case 1:
            packet[0] = 0x10000007;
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
            packet[2] = 0x10000008;
            packet[3] = 0;
            packet[4] = 0;
            packet[5] = 0x6C07000000000000;
            packet += 6;
            DeferPutQuads(packet, &view->WorldView, 4);
            t4Vector scale = view->GuardScale;
            scale.z *= 0.0625f;
            DeferPutQuads(packet, &scale, 1);
            t4Vector offset = view->GuardOffset;
            offset.z *= 0.0625f;
            DeferPutQuads(packet, &offset, 1);
            t4Vector projection;
            projection.x = view->View.Unknown00[0][0];
            projection.y = view->View.Unknown00[1][1];
            projection.z = 0;
            projection.w = 0;
            DeferPutQuads(packet, &projection, 1);
            break;
        }
        case 1: {
            packet[0] = 0x10000008;
            packet[1] = 0;
            packet[2] = 0;
            packet[3] = 0x6C07000000000000;
            packet += 4;
            DeferPutQuads(packet, &view->WorldClip, 4);
            t4Vector scale = view->ScreenScale;
            scale.z *= 0.0625f;
            DeferPutQuads(packet, &scale, 1);
            t4Vector offset = view->ScreenOffset;
            offset.z *= 0.0625f;
            DeferPutQuads(packet, &offset, 1);
            t4Vector projection;
            projection.x = view->ViewProj.Unknown00[0][0];
            projection.y = view->ViewProj.Unknown00[1][1];
            projection.z = 0;
            projection.w = 0;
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
            packet[2] = 0x10000004;
            packet[3] = 0;
            packet[4] = 0;
            packet[5] = 0x6C03000000000000;
            packet += 6;
            t4Vector scale = view->ScreenScale;
            scale.z *= 0.0625f;
            DeferPutQuads(packet, &scale, 1);
            t4Vector offset = view->ScreenOffset;
            offset.z *= 0.0625f;
            DeferPutQuads(packet, &offset, 1);
            t4Vector projection;
            projection.x = view->ViewProj.Unknown00[0][0];
            projection.y = view->ViewProj.Unknown00[1][1];
            projection.z = 0;
            projection.w = 0;
            DeferPutQuads(packet, &projection, 1);
            break;
        }
        case 1: {
            packet[0] = 0x10000004;
            packet[1] = 0;
            packet[2] = 0;
            packet[3] = 0x6C03000000000000;
            packet += 4;
            t4Vector scale = view->ScreenScale;
            scale.z *= 0.0625f;
            DeferPutQuads(packet, &scale, 1);
            t4Vector offset = view->ScreenOffset;
            offset.z *= 0.0625f;
            DeferPutQuads(packet, &offset, 1);
            t4Vector projection;
            projection.x = view->ViewProj.Unknown00[0][0];
            projection.y = view->ViewProj.Unknown00[1][1];
            projection.z = 0;
            projection.w = 0;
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
            packet[2] = 0x10000007;
            packet[3] = 0;
            packet[4] = 0;
            packet[5] = 0x6C06000000000000;
            reinterpret_cast<tQuadWord*>(packet)[3] = quads[8];
            reinterpret_cast<tQuadWord*>(packet)[4] = quads[9];
            reinterpret_cast<tQuadWord*>(packet)[5] = quads[10];
            reinterpret_cast<tQuadWord*>(packet)[6] = quads[11];
            reinterpret_cast<tQuadWord*>(packet)[7] = quads[12];
            reinterpret_cast<tQuadWord*>(packet)[8] = quads[13];
            packet[18] = 0x10000005;
            packet[19] = 0;
            packet[20] = 0;
            packet[21] = 0x6C04039200000000;
            packet[22] = 0x312E400000008000;
            packet[23] = 1042;
            t4Matrix biased = view->World;
            biased = biased * bias;
            reinterpret_cast<tQuadWord*>(packet)[12] = *reinterpret_cast<tQuadWord*>(biased.Unknown00[0]);
            reinterpret_cast<tQuadWord*>(packet)[13] = *reinterpret_cast<tQuadWord*>(biased.Unknown00[1]);
            reinterpret_cast<tQuadWord*>(packet)[14] = *reinterpret_cast<tQuadWord*>(biased.Unknown00[2]);
            packet += 30;
            if (call != 0) {
                packet[0] = DeferDmaCall(call);
                packet[1] = 0;
                packet += 2;
            }
            break;
        }
        case 1: {
            packet[0] = 0x10000007;
            packet[1] = 0;
            packet[2] = 0;
            packet[3] = 0x6C06000000000000;
            reinterpret_cast<tQuadWord*>(packet)[2] = quads[8];
            reinterpret_cast<tQuadWord*>(packet)[3] = quads[9];
            reinterpret_cast<tQuadWord*>(packet)[4] = quads[10];
            reinterpret_cast<tQuadWord*>(packet)[5] = quads[11];
            reinterpret_cast<tQuadWord*>(packet)[6] = quads[12];
            reinterpret_cast<tQuadWord*>(packet)[7] = quads[13];
            packet[16] = 0x10000005;
            packet[17] = 0;
            packet[18] = 0;
            packet[19] = 0x6C04039200000000;
            packet[20] = 0x312E400000008000;
            packet[21] = 1042;
            t4Matrix biased = view->World;
            biased = biased * bias;
            reinterpret_cast<tQuadWord*>(packet)[11] = *reinterpret_cast<tQuadWord*>(biased.Unknown00[0]);
            reinterpret_cast<tQuadWord*>(packet)[12] = *reinterpret_cast<tQuadWord*>(biased.Unknown00[1]);
            reinterpret_cast<tQuadWord*>(packet)[13] = *reinterpret_cast<tQuadWord*>(biased.Unknown00[2]);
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
