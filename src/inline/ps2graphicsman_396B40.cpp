#include "common.h"
#include "render/ps2graphicsman.h"

INCLUDE_ASM("inline/ps2graphicsman_396B40", InitCharMatrices__15cPS2GraphicsManf);
#ifdef SKIP_ASM
typedef int tQuadword __attribute__((mode(TI)));
extern char D_1150[]; // the VU1 microprogram address the packet calls (an absolute symbol)

// Starts a character model batch: sets the top draw state's mode bits to 6, points it at the packet cursor and
// writes a 12 quadword packet (a GIF/VIF header, the ten quadwords of irradiance at 0x6BB0 and a call of the
// microprogram D_1150); the scale is ignored (devvy: cPS2GraphicsMan::InitCharMatrices).
void cPS2GraphicsMan::InitCharMatrices(float scale)
{
    sDrawState* state = m_pCurrentDrawState;
    unsigned int addressMask = DS_DMADATAPTR_BITS;
    state->m_bitGroups[0] =
        (state->m_bitGroups[0] & ~DS_VIFCODESTATE_BITS) | (VIFCODE_CHARACTER << DS_VIFCODESTATE_SHIFT);
    sDrawState* state2 = m_pCurrentDrawState;
    state2->m_bitGroups[3] = (state2->m_bitGroups[3] & ~DS_DMADATAPTR_BITS) | ((unsigned int)VifPtr & addressMask);
    unsigned long* packet = UNCACHED_ACCEL(unsigned long*, VifPtr);
    packet[0] = DMA_TAG_RET | 12;
    packet[2] = (unsigned long)VIF_FLUSHE << 32;
    packet[3] = 0x6C0A000701000101;
    packet[1] = 0;
    packet += 4;
    tQuadword* source = (tQuadword*)&mIrradiance;
    for (int i = 0; i < 10; i++) {
        ((tQuadword*)packet)[i] = source[i];
    }
    packet[20] = 0;
    packet[21] = (unsigned long)(VU_ADDR(D_1150) | VIF_MSCAL) << 32;
    packet += 22;
    VifPtr = (unsigned long*)((unsigned int)packet & 0x0FFFFFFF);
}
#endif

#include "render/ps2graphicsman.h"
#include "animation/mdfarchive.h"

INCLUDE_ASM("inline/ps2graphicsman_396B40", SetBlendMatrices__15cPS2GraphicsManP15tMpfMatrixBlockP8t4MatrixPPUl);
#ifdef SKIP_ASM
extern char D_80[]; // VU1 microprogram addresses (absolute symbols)
extern char D_70[];

// Appends a VIF packet that uploads matrices[list->Index[i]] for each i to the packet at *cursor: a DMA header,
// STCYCL and UNPACK V4-32 codes, the matrices (copied with VU0), then UNPACK S-32 of the count and two microprogram
// calls (D_80, D_70); advances *cursor (devvy: cPS2GraphicsMan::SetBlendMatrices).
void cPS2GraphicsMan::SetBlendMatrices(tMpfMatrixBlock* block, t4Matrix* matrices, unsigned long** cursor)
{
    int count = block->Count;
    int* index = block->Ids;
    unsigned long* packet = *cursor;
    packet[0] = (count << 2) | 0x10000002;
    packet[2] = (unsigned long)VIF_FLUSHE << 32;
    packet[3] = ((unsigned long)(unsigned int)((count << 18) | 0x6C000011) << 32) | 0x1000101;
    packet[1] = 0;
    packet += 4;
    for (int i = 0; i < count; i++) {
        *(t4Matrix*)packet = matrices[index[i]];
        packet += 8;
    }
    packet[0] = ((unsigned long)count << 32) | 0x600103FF;
    packet[1] = (unsigned long)(VU_ADDR(D_80) | VIF_MSCAL) |
                ((unsigned long)(VU_ADDR(D_70) | VIF_MSCAL) << 32);
    packet += 2;
    *cursor = packet;
}
#endif
