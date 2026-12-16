#ifndef RENDER_DMAUTIL_H
#define RENDER_DMAUTIL_H

#include "common.h"

// DMA source-chain tag IDs, as ORed into a tag's first word (bits 28-30; descriptive names after the DMAC's tag
// IDs). The quadword count is in bits 0-15 and, for the reference IDs, the address in the second word.
#define DMA_TAG_REFE (0 << 28) // transfer ADDR, then end
#define DMA_TAG_CNT (1 << 28)  // transfer the quadwords after the tag
#define DMA_TAG_NEXT (2 << 28) // transfer the quadwords after the tag, then go to ADDR
#define DMA_TAG_REF (3 << 28)  // transfer ADDR
#define DMA_TAG_REFS (4 << 28) // transfer ADDR, with stall control
#define DMA_TAG_CALL (5 << 28) // transfer the quadwords after the tag, then go to ADDR, pushing the return
#define DMA_TAG_RET (6 << 28)  // transfer the quadwords after the tag, then return
#define DMA_TAG_END (7 << 28)  // transfer the quadwords after the tag, then end

// VIF codes (descriptive names after the VIF commands; ORed with their immediate fields).
#define VIF_NOP 0
#define VIF_STCYCL 0x01000000 // | WL << 8 | CL
#define VIF_FLUSHE 0x10000000 // wait for the VU program to end
#define VIF_FLUSH 0x11000000  // ... and for PATH1/PATH2 transfers
#define VIF_FLUSHA 0x13000000 // ... and for all GIF paths
#define VIF_MSCAL 0x14000000  // | the microprogram's VU address in doublewords (VU_ADDR)
#define VIF_DIRECT 0x50000000 // | the quadword count
#define VIF_UNPACK 0x60000000 // | vn/vl << 24 | count << 16 | VU address
// The doubleword address a VU1 microprogram entry point (a symbol in VU memory) is called at.
#define VU_ADDR(entry) (reinterpret_cast<unsigned int>(entry) >> 3)

// An address in the uncached-accelerated segment (0x30000000), where the packet builders write.
#define UNCACHED_ACCEL(type, address) reinterpret_cast<type>(reinterpret_cast<unsigned int>(address) | 0x30000000)

// One quadword of a DMA chain: the tag (quadword count in bits 0-15, ID in bits 28-30, the address in the
// second word), then two VIF codes. No source name.
struct tDmaTagVif {
    union {
        unsigned long Dword[2]; // the tag, then the two VIF codes
        int Word[4];            // the tag's two words, then VIF code 0 and VIF code 1
    };
};

// A shared one-quadword DMA packet: a zero tag word and VIF NOP, then a VIF MSCAL of a VU1 microprogram (no source
// name). world/ps2chunkresolve chains them by reference (world/worldinterface defines them).
struct tMscalPacket : public tDmaTagVif {
    tMscalPacket(const char* program)
    {
        Dword[0] = 0;
        Dword[1] = static_cast<unsigned long>(VU_ADDR(program) | VIF_MSCAL) << 32;
    }
} __attribute__((aligned(16)));

// Starts a chain DMA transfer from data (main memory, or the scratchpad above 0x70000000).
// flags: 1 enables tag transfer (TTE), 2 waits for the transfer to end, 4 waits for the channel first.
void sendVif1Chain(void* data, int flags); // VIF1 (channel 1); see docs/unnamed_symbols.md
void sendGifChain(void* data, int flags); // GIF (channel 2), in PATH3 mode
// Sends qwc quadwords from data to the GIF (channel 2, normal mode); flags as above.
void sendGifDma(void* data, int qwc, int flags);
void setDmaEnable(int enable);            // sets or clears the DMA controller's enable bit

#endif /* RENDER_DMAUTIL_H */
