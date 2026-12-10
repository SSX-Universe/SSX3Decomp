#ifndef RENDER_DMAUTIL_H
#define RENDER_DMAUTIL_H

#include "common.h"

// Starts a chain DMA transfer from data (main memory, or the scratchpad above 0x70000000).
// flags: 1 enables tag transfer (TTE), 2 waits for the transfer to end, 4 waits for the channel first.
void sendVif1Chain(void* data, int flags); // VIF1 (channel 1); see docs/unnamed_symbols.md
void sendGifChain(void* data, int flags); // GIF (channel 2), in PATH3 mode
// Sends qwc quadwords from data to the GIF (channel 2, normal mode); flags as above.
void sendGifDma(void* data, int qwc, int flags);
void setDmaEnable(int enable);            // sets or clears the DMA controller's enable bit

#endif /* RENDER_DMAUTIL_H */
