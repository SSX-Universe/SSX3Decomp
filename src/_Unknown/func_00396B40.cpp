#include "common.h"
#include "render/ps2graphicsman.h"

INCLUDE_ASM("_Unknown/func_00396B40", InitCharMatrices__15cPS2GraphicsManf);
#ifdef SKIP_ASM
typedef int tUnknownQuadword __attribute__((mode(TI)));
extern char D_1150[]; // the VU1 microprogram address the packet calls (an absolute symbol)

// Starts a character model batch: sets the top draw state's mode bits to 6, points it at the packet cursor and
// writes a 12 quadword packet (a GIF/VIF header, the ten quadwords of irradiance at 0x6BB0 and a call of the
// microprogram D_1150); the scale is ignored (devvy: cPS2GraphicsMan::InitCharMatrices).
void cPS2GraphicsMan::InitCharMatrices(float scale)
{
    sDrawState* state = m_pCurrentDrawState;
    unsigned int addressMask = 0x3FFFFFFF;
    state->Unknown0[0] = (state->Unknown0[0] & ~0x3C0) | 0x180;
    sDrawState* state2 = m_pCurrentDrawState;
    state2->UnknownC = (state2->UnknownC & 0xC0000000) | ((unsigned int)VifPtr & addressMask);
    unsigned long* packet = (unsigned long*)((unsigned int)VifPtr | 0x30000000);
    packet[0] = 0x6000000C;
    packet[2] = (unsigned long)0x8000 << 45;
    packet[3] = 0x6C0A000701000101;
    packet[1] = 0;
    packet += 4;
    tUnknownQuadword* source = (tUnknownQuadword*)mIrradiance;
    for (int i = 0; i < 10; i++) {
        ((tUnknownQuadword*)packet)[i] = source[i];
    }
    packet[20] = 0;
    packet[21] = (unsigned long)(((unsigned int)D_1150 >> 3) | 0x14000000) << 32;
    packet += 22;
    VifPtr = (unsigned long*)((unsigned int)packet & 0x0FFFFFFF);
}
#endif
