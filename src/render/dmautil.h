#ifndef RENDER_DMAUTIL_H
#define RENDER_DMAUTIL_H

#include "common.h"

// Starts a chain DMA transfer from data (main memory, or the scratchpad above 0x70000000).
// flags: 1 enables tag transfer (TTE), 2 waits for the transfer to end, 4 waits for the channel first.
void func_00371EA0(void* data, int flags); // VIF1 (channel 1); see docs/unnamed_symbols.md
void func_00371F98(void* data, int flags); // GIF (channel 2), in PATH3 mode
// Sends qwc quadwords from data to the GIF (channel 2, normal mode); flags as above.
void func_00371940(void* data, int qwc, int flags);
void func_00372098(int enable);            // sets or clears the DMA controller's enable bit

#endif /* RENDER_DMAUTIL_H */
