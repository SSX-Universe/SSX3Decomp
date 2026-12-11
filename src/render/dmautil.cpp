#include "common.h"
#include "realmem.h"
#include "render/dmautil.h"

// EE hardware registers (names from Sony's eeregs.h).
#define EE_REG(addr) reinterpret_cast<volatile unsigned int*>(addr)
#define D1_CHCR EE_REG(0x10009000)
#define D1_QWC EE_REG(0x10009020)
#define D1_TADR EE_REG(0x10009030)
#define D2_CHCR EE_REG(0x1000A000)
#define D2_TADR EE_REG(0x1000A030)
#define GIF_MODE EE_REG(0x10003010)
#define D_CTRL EE_REG(0x1000E000)
#define D_PCR EE_REG(0x1000E020)

// One quadword (no source name).
struct tGifQuad {
    unsigned int Words[4];
} __attribute__((aligned(16)));

// .data: written to the VIF1 FIFO before each GIF DMA (a path 3 unmask).
tGifQuad kGifDmaVifQuad = {{0x6000000, 0x0, 0x0, 0x0}};

INCLUDE_ASM("render/dmautil", sendGifDma__FPvii);
#ifdef SKIP_ASM
// Starts a normal mode GIF DMA (D2) of qwc quadwords from data: first writes kGifDmaVifQuad to the VIF1 FIFO and 4 to
// GIF_MODE (intermittent mode); an address above 0x6FFFFFFF (the scratchpad) becomes its scratchpad form. flags & 4
// waits for the channel to be idle first, flags & 2 waits for the transfer to finish (devvy: dma_sendGifNormal).
void sendGifDma(void* data, int qwc, int flags)
{
    unsigned int madr = reinterpret_cast<unsigned int>(data);
    if (flags & 4) {
        while (*reinterpret_cast<volatile unsigned int*>(0x1000A000) & 0x100) {
        }
    }
    *reinterpret_cast<tGifQuad*>(0x10005000) = kGifDmaVifQuad;
    *reinterpret_cast<volatile unsigned int*>(0x10003010) = 4;
    if (madr > 0x6FFFFFFF) {
        *reinterpret_cast<volatile unsigned int*>(0x1000A010) = (madr & 0x3FF0) | 0x80000000;
    } else {
        *reinterpret_cast<volatile unsigned int*>(0x1000A010) = madr;
    }
    *reinterpret_cast<volatile unsigned int*>(0x1000A020) = qwc;
    *reinterpret_cast<volatile unsigned int*>(0x1000A000) = 0x101;
    if (flags & 2) {
        while (*reinterpret_cast<volatile unsigned int*>(0x1000A000) & 0x100) {
        }
    }
}
#endif

INCLUDE_ASM("render/dmautil", sendVif0Dma__FUiii);
#ifdef SKIP_ASM
// Starts a normal mode VIF0 DMA (D0) of qwc quadwords at madr: an address above 0x6FFFFFFF (the scratchpad) becomes
// its scratchpad form. flags & 4 waits for the channel to be idle first, flags & 2 waits for the transfer to finish
// (devvy: dma_sendVif0Normal).
void sendVif0Dma(unsigned int madr, int qwc, int flags)
{
    if (flags & 4) {
        while (*(volatile unsigned int*)0x10008000 & 0x100) {
        }
    }
    if (madr > 0x6FFFFFFF) {
        *(volatile unsigned int*)0x10008010 = (madr & 0x3FF0) | 0x80000000;
    } else {
        *(volatile unsigned int*)0x10008010 = madr;
    }
    *(volatile unsigned int*)0x10008020 = qwc;
    *(volatile unsigned int*)0x10008000 = 0x100;
    if (flags & 2) {
        while (*(volatile unsigned int*)0x10008000 & 0x100) {
        }
    }
}
#endif

INCLUDE_ASM("render/dmautil", dmaSendVif1Normal__FUiii);
#ifdef SKIP_ASM
// Starts a normal mode VIF1 DMA (D1) of qwc quadwords from madr (CHCR 0x101): an address above 0x6FFFFFFF (the
// scratchpad) becomes its scratchpad form. flags & 4 waits for the channel to be idle first, flags & 2 waits for the
// transfer to finish (devvy: dma_sendVif1Normal).
void dmaSendVif1Normal(unsigned int madr, int qwc, int flags)
{
    if (flags & 4) {
        while (*(volatile unsigned int*)0x10009000 & 0x100) {
        }
    }
    if (madr > 0x6FFFFFFF) {
        *(volatile unsigned int*)0x10009010 = (madr & 0x3FF0) | 0x80000000;
    } else {
        *(volatile unsigned int*)0x10009010 = madr;
    }
    *(volatile unsigned int*)0x10009020 = qwc;
    *(volatile unsigned int*)0x10009000 = 0x101;
    if (flags & 2) {
        while (*(volatile unsigned int*)0x10009000 & 0x100) {
        }
    }
}
#endif

// EE hardware registers (names from Sony eeregs.h).
#define EE_REG(addr) reinterpret_cast<volatile unsigned int*>(addr)
#define D1_CHCR EE_REG(0x10009000)
#define D1_MADR EE_REG(0x10009010)
#define D1_QWC EE_REG(0x10009020)

INCLUDE_ASM("render/dmautil", dmaRecvVif1Normal__FUiii);
#ifdef SKIP_ASM
// Starts a normal-mode VIF1 DMA of qwc quadwords to madr (CHCR 0x100: direction to memory). An address above
// 0x6FFFFFFF (the scratchpad) becomes its DMA form, (address & 0x3FF0) | 0x80000000. Flag 4 waits for the channel to
// be idle first, flag 2 waits for the transfer to finish. No caller.
void dmaRecvVif1Normal(unsigned int madr, int qwc, int flags)
{
    if (flags & 4) {
        while (*D1_CHCR & 0x100) {
        }
    }
    if (madr > 0x6FFFFFFF) {
        *D1_MADR = (madr & 0x3FF0) | 0x80000000;
    } else {
        *D1_MADR = madr;
    }
    *D1_QWC = qwc;
    *D1_CHCR = 0x100;
    if (flags & 2) {
        while (*D1_CHCR & 0x100) {
        }
    }
}
#endif

INCLUDE_ASM("render/dmautil", dmaToScratchpad__FPvT0ii);
#ifdef SKIP_ASM
// Copies qwc quadwords from main memory at madr to the scratchpad offset sadr with the toSPR DMA channel (D9).
// flags & 4 waits for the channel to be idle first, flags & 2 waits for the transfer to finish. Devvy:
// dma_copyToScratchpad.
void dmaToScratchpad(void* madr, void* sadr, int qwc, int flags)
{
    if (flags & 4) {
        while (*(volatile unsigned int*)0x1000D400 & 0x100) {
        }
    }
    *(volatile unsigned int*)0x1000D410 = (unsigned int)madr;
    *(volatile unsigned int*)0x1000D480 = (unsigned int)sadr & 0x3FFF;
    *(volatile unsigned int*)0x1000D420 = qwc;
    *(volatile unsigned int*)0x1000D400 = 0x100;
    if (flags & 2) {
        while (*(volatile unsigned int*)0x1000D400 & 0x100) {
        }
    }
}
#endif

INCLUDE_ASM("render/dmautil", dmaFromScratchpad__FPvT0ii);
#ifdef SKIP_ASM
// Copies qwc quadwords from the scratchpad offset sadr to main memory at madr with the fromSPR DMA channel (D8).
// flags & 4 waits for the channel to be idle first, flags & 2 waits for the transfer to finish. Devvy:
// dma_copyFromScratchpad.
void dmaFromScratchpad(void* sadr, void* madr, int qwc, int flags)
{
    if (flags & 4) {
        while (*(volatile unsigned int*)0x1000D000 & 0x100) {
        }
    }
    *(volatile unsigned int*)0x1000D010 = (unsigned int)madr;
    *(volatile unsigned int*)0x1000D080 = (unsigned int)sadr & 0x3FFF;
    *(volatile unsigned int*)0x1000D020 = qwc;
    *(volatile unsigned int*)0x1000D000 = 0x100;
    if (flags & 2) {
        while (*(volatile unsigned int*)0x1000D000 & 0x100) {
        }
    }
}
#endif

INCLUDE_ASM("render/dmautil", sendVif1Chain__FPvi);
#ifdef SKIP_ASM
void sendVif1Chain(void* data, int flags)
{
    if (flags & 4) {
        while (*D1_CHCR & 0x100) {
        }
    }
    if (reinterpret_cast<unsigned int>(data) > 0x6FFFFFFF) {
        *D1_TADR = (reinterpret_cast<unsigned int>(data) & 0x3FF0) | 0x80000000;
    } else {
        *D1_TADR = reinterpret_cast<unsigned int>(data);
    }
    *D1_QWC = 0;
    if (flags & 1) {
        *D1_CHCR = 0x145;
    } else {
        *D1_CHCR = 0x105;
    }
    if (flags & 2) {
        while (*D1_CHCR & 0x100) {
        }
    }
}
#endif

INCLUDE_ASM("render/dmautil", sendGifChain__FPvi);
#ifdef SKIP_ASM
void sendGifChain(void* data, int flags)
{
    if (flags & 4) {
        while (*D2_CHCR & 0x100) {
        }
    }
    *GIF_MODE = 4;
    if (reinterpret_cast<unsigned int>(data) > 0x6FFFFFFF) {
        *D2_TADR = (reinterpret_cast<unsigned int>(data) & 0x3FF0) | 0x80000000;
    } else {
        *D2_TADR = reinterpret_cast<unsigned int>(data);
    }
    if (flags & 1) {
        *D2_CHCR = 0x144;
    } else {
        *D2_CHCR = 0x104;
    }
    if (flags & 2) {
        while (*D2_CHCR & 0x100) {
        }
    }
}
#endif

INCLUDE_ASM("render/dmautil", setDmaEnable__Fi);
#ifdef SKIP_ASM
void setDmaEnable(int enable)
{
    if (enable) {
        *D_CTRL |= 1;
        *D_PCR;
        *D_PCR = 1;
    } else {
        *D_CTRL &= ~1u;
    }
}
#endif

INCLUDE_ASM("render/dmautil", RebaseChainRefs__FPUl);
#ifdef SKIP_ASM
// Walks a DMA chain and rebases every REF tag's address onto the chain start, returning the address after the RET
// tag's data (devvy: dma_rebaseChainRefs). Tag ids 0, 2, 4, 5 and 7 don't advance, so a chain with one never ends.
ulong* RebaseChainRefs(ulong* chain)
{
    ulong* tagPtr = chain;
    int done = 0;

    do {
        ulong tag = *tagPtr;
        int id = (int)(tag >> 28) & 7;
        int addr = (long)tag >> 32;
        int qwc = (int)tag & 0xFFFF;

        switch (id) {
        case 0:
        case 2:
        case 4:
        case 5:
        case 7:
            break;
        case 1: // CNT
            tagPtr += 2;
            tagPtr += qwc * 2;
            break;
        case 3: // REF
            *tagPtr = ((ulong)(unsigned int)((char*)chain + addr) << 32) | (*tagPtr & 0xFFFFFFFF);
            tagPtr += 2;
            break;
        case 6: // RET
            tagPtr += 2;
            tagPtr += qwc * 2;
            done = 1;
            break;
        }
    } while (done == 0);
    return tagPtr;
}
#endif

INCLUDE_ASM("render/dmautil", FlattenChain__FPciii);
#ifdef SKIP_ASM
// Flattens a DMA chain in place into one block (devvy: dma_flattenChain): copies the cnt payloads after the first
// quadword, blanks the ref tags that point at addrA or addrB, turns the one at addrC into the fixed quadword
// 0x3000000005000001, copies the ret tag and its data last and writes the quadword count into the first tag. A tag
// id outside cnt, ref and ret does not advance the walk (so such a chain never ends), nor does a ref tag matching
// none of the addresses. Nothing calls it.
void FlattenChain(char* buf, int addrA, int addrB, int addrC)
{
    char* dst = buf + 0x10;
    char* src = buf;
    int count = 0;
    int done = 0;
    unsigned long tag;

    while (done == 0) {
        tag = *(unsigned long*)src;
        int id = (int)(tag >> 28) & 7;
        int addr = (long)tag >> 32;
        int qwc = (int)tag & 0xFFFF;

        switch (id) {
        case 0:
        case 2:
        case 4:
        case 5:
        case 7:
            break;
        case 1: {
            int size = qwc << 4;
            src += 0x10;
            MEM_copy(dst, src, size);
            src += size;
            dst += size;
            count += qwc;
            break;
        }
        case 3:
            if (addr == addrA) {
                *(unsigned long*)dst = 0;
                count++;
                dst += 8;
                src += 0x10;
                *(unsigned long*)dst = 0;
                dst += 8;
            } else if (addr == addrB) {
                *(unsigned long*)dst = 0;
                count++;
                dst += 8;
                src += 0x10;
                *(unsigned long*)dst = 0;
                dst += 8;
            } else if (addr == addrC) {
                *(unsigned long*)dst = 0x3000000005000001;
                count++;
                src += 0x10;
                dst += 8;
                *(unsigned long*)dst = 0;
                dst += 8;
            }
            break;
        case 6:
            MEM_copy(dst, src, (qwc + 1) * 0x10);
            src += 0x10;
            dst += 0x10;
            src += qwc * 0x10;
            dst += qwc * 0x10;
            done = 1;
            break;
        }
    }

    tag = *(unsigned long*)buf;
    *(unsigned long*)buf = (tag & 0xFFFF0000) | (count & 0xFFFF);
}
#endif

INCLUDE_ASM("render/dmautil", PackChainCntBlocks__FPciii);
#ifdef SKIP_ASM
// Rewrites a DMA chain in place as cnt blocks (devvy: dma_packChainCntBlocks): copies the cnt payloads, blanks the
// ref tags that point at addrA or addrB, and closes the block at the ref to addrC (rebased onto buf) to open a new
// one; at the ret tag it closes the open block and copies the ret tag with its data. Like FlattenChain, a tag id
// outside cnt, ref and ret, or an unmatched ref, does not advance the walk. Nothing calls it.
void PackChainCntBlocks(char* buf, int addrA, int addrB, int addrC)
{
    char* src = buf;
    char* dst = buf + 0x10;
    int count = 0;
    unsigned long* hdr = (unsigned long*)buf;
    int done = 0;

    while (done == 0) {
        unsigned long tag = *(unsigned long*)src;
        int id = (int)(tag >> 28) & 7;
        int addr = (long)tag >> 32;
        int qwc = (int)tag & 0xFFFF;

        switch (id) {
        case 0:
        case 2:
        case 4:
        case 5:
        case 7:
            break;
        case 1: {
            int size = qwc << 4;
            src += 0x10;
            MEM_copy(dst, src, size);
            src += size;
            dst += size;
            count += qwc;
            break;
        }
        case 3:
            if (addr == addrA || addr == addrB) {
                *(unsigned long*)dst = 0;
                count++;
                dst += 8;
                src += 0x10;
                *(unsigned long*)dst = 0;
                dst += 8;
            } else if (addr == addrC) {
                hdr[0] = count | 0x10000000;
                hdr[1] = 0;
                count = 0;
                *(unsigned long*)dst = ((unsigned long)(int)(buf + addr) << 32) | *(unsigned int*)src;
                src += 0x10;
                dst += 8;
                *(unsigned long*)dst = 0;
                dst += 8;
                hdr = (unsigned long*)dst;
                dst += 0x10;
            }
            break;
        case 6:
            if (count > 0) {
                hdr[0] = count | 0x10000000;
                hdr[1] = 0;
                count = 0;
            }
            MEM_copy(dst, src, (qwc + 1) * 0x10);
            src += 0x10;
            dst += 0x10;
            src += qwc * 0x10;
            dst += qwc * 0x10;
            done = 1;
            break;
        }
    }
}
#endif

INCLUDE_RODATA("render/dmautil", D_00492710);

