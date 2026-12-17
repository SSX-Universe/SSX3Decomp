#ifndef RENDER_VIFPACKET_H
#define RENDER_VIFPACKET_H

#include "common.h"

// A DMA buffer builder. The class name is the prototypes' (the September demo's ps2dmabuffer.cpp asserts
// "sizeof(cDMABuffer) <= (u_int)SPRMan->GetTempSize()"); these functions sit between render/playerlights and
// render/graphicsman, where July 17 has render/ps2dmabuffer.cpp, and nothing in retail calls them. An unpack block is
// opened by openUnpack, which reserves one quadword for the STCYCL and UNPACK codes that closeUnpack writes when the
// block is closed. m_dmabuffer, m_dmatagptr, m_mode, m_cyclelength, m_writelength and m_unpackformattype are
// July 17's names: its ps2dmabuffer.h asserts "!( ( m_dmabuffer - m_dmatagptr ) & 1 )" (0x0 and 0x4), its
// ps2dmabuffer.cpp asserts "m_mode == eDBM_Normal" (0x2C == 0) in openUnpack, "m_mode == eDBM_VifUnpack"
// (0x2C == 1) and "( m_writelength * m_cyclelength ) == 0" in closeUnpack, over the same offsets; the September
// demo's "m_unpackformattype == V4_32" names the format.
class cDMABuffer {
public:
    void openUnpack(int writeLength, int cycleLength, int format, int vuAddr); // descriptive
    void closeUnpack(int count); // descriptive (devvy: vifPacket_closeUnpack)

    /* 0x00 */ char* m_dmabuffer;   // the write position
    /* 0x04 */ char* m_dmatagptr;   // the start: July 17's datasize() is m_dmabuffer minus this
    /* 0x08 */ char* UnpackStart;  // descriptive: where the open unpack block's codes go
    /* 0x0C */ char Unknown0C[0xC];
    /* 0x18 */ int m_cyclelength;      // STCYCL CL
    /* 0x1C */ int m_writelength;      // STCYCL WL
    /* 0x20 */ int m_unpackformattype; // UNPACK vn/vl (0-15; V4_32 is 12)
    /* 0x24 */ int VuAddr;         // descriptive
    /* 0x28 */ int UseTops;        // descriptive: the UNPACK FLG bit, set when VuAddr is nonzero
    /* 0x2C */ int m_mode;         // eDBM_Normal (0), or eDBM_VifUnpack (1) while an unpack block is open
};

#endif /* RENDER_VIFPACKET_H */
