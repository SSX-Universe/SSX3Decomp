#ifndef EEASM_H
#define EEASM_H

// EE instructions that GCC never generates itself. Game code that needs one of them (retail has it in the
// middle of compiled code) uses these macros instead of loose inline asm (docs/style_guide.md).

// Waits for all outstanding memory accesses, as before starting a DMA transfer.
#define EE_SYNC() asm volatile("sync")

#endif /* EEASM_H */
